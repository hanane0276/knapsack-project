#pragma once

#include "knapsack.h"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <new>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#ifdef _WIN32     
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <psapi.h>
#else
#include <sys/resource.h>
#endif

using std::string;
using std::vector;


// 1. The algorithm to run, and the settings


// A pointer to an algorithm function (this is how we pass "bfs" or "greedyRatio" to the runner).
typedef Result01 (*Function01)(const vector<Item>&, int, double);
typedef ResultFrac (*FunctionFrac)(const vector<Item>&, int);

// Exactly one of the two functions is set.
struct Algorithm {
    string name;
    Function01 f01;        // set for the five 0/1 algorithms
    FunctionFrac ffrac;    // set for the three Fractional algorithms
};

struct Settings {
    string instancesFile;
    string itemsFile;
    string outFile;            // empty = print on the screen
    int perFamily = 3;
    double timeLimit = 10.0;
    int reps = 3;
    int memoryLimitMB = 2048;  // protects the computer: 0 = no limit
    bool showItems = true;
    bool allSizes = false;     // --all: go through every size in the data folder
    bool stopWhenAllFail = true;
    string onlyId;             // --only: run just this instance (empty = normal selection)
    bool append = false;       // --append: add to the --out file instead of replacing it
    string dataFolder;         // used by --all
};

// What we learn from running one instance.
struct Outcome {
    string status;             // OK, TIMEOUT, OUT_OF_MEMORY, NOT_IMPLEMENTED
    double heapKB = 0;         // peak memory allocated by the algorithm during this instance (KB)
    double timeMs = 0;         // average time (only when status is OK)
    string value;              // total value as text
    string valid = "-";        // YES / NO: is the answer consistent?
    string items = "-";        // selected items as text
};


// 2. Small helper functions

// Windows files end each line with \r\n. getline removes the \n but leaves the \r: remove it.
inline void removeCarriageReturn(string& s) {
    while (!s.empty() && (s.back() == '\r' || s.back() == '\n')) s.pop_back();
}

// Cuts "a,b,c" into {"a","b","c"}.
inline vector<string> splitByComma(const string& line) {
    vector<string> parts;
    string piece;
    std::stringstream ss(line);
    while (std::getline(ss, piece, ',')) parts.push_back(piece);
    return parts;
}

// Turns a number into text, for example formatNumber(3.14159, "%.2f") gives "3.14".
inline string formatNumber(double v, const char* format) {
    char buffer[64];
    snprintf(buffer, sizeof(buffer), format, v);
    return buffer;
}

// Looks for the data folder from the project folder, from src/ or from bin/.
inline string findDataFolder() {
    const char* folders[] = {"data/datasets/", "../data/datasets/", "../../data/datasets/"};
    for (const char* folder : folders) {
        std::error_code ec;
        if (std::filesystem::is_directory(folder, ec)) return folder;
    }
    return "";
}

// Looks for one dataset file inside the data folder.
inline string findDataFile(const string& fileName) {
    string folder = findDataFolder();
    if (folder.empty()) return "";
    string path = folder + fileName;
    std::ifstream test(path);
    return test ? path : "";
}

// One benchmark size = one instances file + one items file.
struct SizeFiles {
    int n;
    string instances;
    string items;
};

// Finds every pair instances_nXXXX.csv / items_nXXXX.csv in the folder, sorted by n.
// (Files like instances_n2500_1.csv are ignored: only digits are allowed after the "n".)
inline vector<SizeFiles> listSizes(const string& folder) {
    vector<SizeFiles> sizes;
    const string prefix = "instances_n", suffix = ".csv";
    std::error_code ec;
    for (const auto& entry : std::filesystem::directory_iterator(folder, ec)) {
        string name = entry.path().filename().string();
        if (name.size() <= prefix.size() + suffix.size()) continue;
        if (name.compare(0, prefix.size(), prefix) != 0) continue;
        if (name.compare(name.size() - suffix.size(), suffix.size(), suffix) != 0) continue;
        string digits = name.substr(prefix.size(), name.size() - prefix.size() - suffix.size());
        if (digits.empty() || digits.find_first_not_of("0123456789") != string::npos) continue;

        string itemsPath = folder + "items_n" + digits + ".csv";
        std::ifstream test(itemsPath);
        if (!test) {
            std::cerr << "Skipping n=" << atoi(digits.c_str()) << ": " << itemsPath << " not found\n";
            continue;
        }
        sizes.push_back({atoi(digits.c_str()), folder + name, itemsPath});
    }
    std::sort(sizes.begin(), sizes.end(), [](const SizeFiles& a, const SizeFiles& b) { return a.n < b.n; });
    return sizes;
}

// Asks the operating system to refuse any memory beyond the limit.
// When the program asks for more, the request FAILS (std::bad_alloc) instead of filling the RAM,
// and the runner records OUT_OF_MEMORY. Returns false if the limit could not be activated.
inline bool applyMemoryLimit(int limitMB) {
#ifdef _WIN32
    HANDLE job = CreateJobObjectA(NULL, NULL);
    if (!job) return false;
    JOBOBJECT_EXTENDED_LIMIT_INFORMATION info;
    ZeroMemory(&info, sizeof(info));
    info.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_PROCESS_MEMORY;
    info.ProcessMemoryLimit = (SIZE_T)limitMB * 1024 * 1024;
    if (!SetInformationJobObject(job, JobObjectExtendedLimitInformation, &info, sizeof(info))) return false;
    return AssignProcessToJobObject(job, GetCurrentProcess()) != 0;
#else
    struct rlimit limit;
    limit.rlim_cur = limit.rlim_max = (rlim_t)limitMB * 1024 * 1024;
    return setrlimit(RLIMIT_AS, &limit) == 0;
#endif
}

// Peak memory used by this program so far, in KB. It never goes down.
inline long peakMemoryKB() {
#ifdef _WIN32
    // Ask Windows. (We look the function up at run time so no extra library is needed.)
    typedef BOOL(WINAPI * MemoryFunction)(HANDLE, PPROCESS_MEMORY_COUNTERS, DWORD);
    HMODULE kernel = GetModuleHandleA("kernel32.dll");
    if (!kernel) return -1;
    MemoryFunction getMemory = reinterpret_cast<MemoryFunction>(
        reinterpret_cast<void*>(GetProcAddress(kernel, "K32GetProcessMemoryInfo")));
    if (!getMemory) return -1;
    PROCESS_MEMORY_COUNTERS info;
    info.cb = sizeof(info);
    if (!getMemory(GetCurrentProcess(), &info, sizeof(info))) return -1;
    return (long)(info.PeakWorkingSetSize / 1024);
#else
    struct rusage usage;
    getrusage(RUSAGE_SELF, &usage);
    return usage.ru_maxrss;     // already in KB on Linux
#endif
}

// ----------------------------------------------------------------------------
// 2b. Counting the memory that the algorithm allocates
//     We replace the global new/delete (used by vector, queue, string...) by versions that keep
//     two numbers: the bytes allocated right now, and the highest value they reached (the peak).
//     The runner resets the peak before each run, so we get the peak memory of THAT instance.
//     The same code also refuses an allocation that would go over the memory limit.
//     (Memory taken by the call stack, for example by recursion, is not counted here.)
// ----------------------------------------------------------------------------
struct HeapCounter {
    long long current = 0;     // bytes allocated now
    long long peak = 0;        // highest value of `current` since the last reset
};
inline HeapCounter& heap() {
    static HeapCounter counter;
    return counter;
}

constexpr std::size_t HEAP_HEADER = 16;    // we store the block size just before the block

inline void* countedAllocate(std::size_t size) {
    HeapCounter& h = heap();
    long long limit = memoryLimitBytes();
    if (limit > 0 && h.current + (long long)size > limit) throw std::bad_alloc();   // over the limit
    void* raw = std::malloc(size + HEAP_HEADER);
    if (!raw) throw std::bad_alloc();
    *static_cast<std::size_t*>(raw) = size;
    h.current += (long long)size;
    if (h.current > h.peak) h.peak = h.current;
    return static_cast<char*>(raw) + HEAP_HEADER;
}

inline void countedFree(void* block) noexcept {
    if (!block) return;
    void* raw = static_cast<char*>(block) - HEAP_HEADER;
    heap().current -= (long long)*static_cast<std::size_t*>(raw);
    std::free(raw);
}

// The replacements (all the forms that the standard library can call).
void* operator new(std::size_t size) { return countedAllocate(size); }
void* operator new[](std::size_t size) { return countedAllocate(size); }
void* operator new(std::size_t size, const std::nothrow_t&) noexcept {
    try { return countedAllocate(size); } catch (...) { return nullptr; }
}
void* operator new[](std::size_t size, const std::nothrow_t&) noexcept {
    try { return countedAllocate(size); } catch (...) { return nullptr; }
}
void operator delete(void* block) noexcept { countedFree(block); }
void operator delete[](void* block) noexcept { countedFree(block); }
void operator delete(void* block, std::size_t) noexcept { countedFree(block); }
void operator delete[](void* block, std::size_t) noexcept { countedFree(block); }
void operator delete(void* block, const std::nothrow_t&) noexcept { countedFree(block); }
void operator delete[](void* block, const std::nothrow_t&) noexcept { countedFree(block); }

// ----------------------------------------------------------------------------
// 3. Checking an answer
//    An algorithm can print the right value but return the wrong items.
//    So we recompute the value and the weight from the returned items.
// ----------------------------------------------------------------------------

// 0/1 Knapsack: the items must be real, used once, fit in W, and add up to the value.
inline void check01(const vector<Item>& items, int W, const Result01& result, bool showItems, Outcome& out) {
    int n = (int)items.size();
    vector<char> used(n + 1, 0);
    long long totalValue = 0, totalWeight = 0;
    bool ok = true;

    for (int id : result.selected) {
        if (id < 1 || id > n || used[id]) { ok = false; continue; }   // unknown or repeated item
        used[id] = 1;
        totalValue += items[id - 1].value;
        totalWeight += items[id - 1].weight;
    }
    if (totalWeight > W) ok = false;                 // does not fit in the bag
    if (totalValue != result.value) ok = false;      // items do not add up to the value

    out.value = std::to_string(result.value);
    out.valid = ok ? "YES" : "NO";
    if (showItems) {
        string text;
        for (size_t i = 0; i < result.selected.size(); i++) {
            if (i > 0) text += ";";
            text += std::to_string(result.selected[i]);
        }
        out.items = text.empty() ? "none" : text;
    }
}

// Fractional Knapsack: one fraction per item (0 to 1), fits in W, adds up to the value.
inline void checkFrac(const vector<Item>& items, int W, const ResultFrac& result, bool showItems, Outcome& out) {
    int n = (int)items.size();
    bool ok = ((int)result.fractions.size() == n);
    double totalValue = 0, totalWeight = 0;
    string text;

    if (ok) {
        for (int i = 0; i < n; i++) {
            double f = result.fractions[i];
            if (f < -1e-9 || f > 1 + 1e-9) ok = false;
            totalValue += f * items[i].value;
            totalWeight += f * items[i].weight;
            if (showItems && f > 0) {
                if (!text.empty()) text += ";";
                text += std::to_string(items[i].id) + ":" + formatNumber(f, "%.6g");
            }
        }
        double tolerance = 1e-6 * (result.value > 1 ? result.value : 1);   // allow tiny rounding errors
        if (totalWeight > W + 1e-6) ok = false;
        if (totalValue - result.value > tolerance || result.value - totalValue > tolerance) ok = false;
    }

    out.value = formatNumber(result.value, "%.6f");
    out.valid = ok ? "YES" : "NO";
    if (showItems) out.items = text.empty() ? "none" : text;
}

// ----------------------------------------------------------------------------
// 4. Running the algorithm on ONE instance
// ----------------------------------------------------------------------------
inline Outcome runOneInstance(const Algorithm& algo, const vector<Item>& items, int W, const Settings& s) {
    Outcome out;
    double totalMs = 0;

    for (int rep = 0; rep < s.reps; rep++) {
        Result01 result01;
        ResultFrac resultFrac;
        string status = "OK";
        double ms = 0;
        int batch = 1;                         // calls inside one timed run (only the Fractional algorithms use more than 1)
        double heapAfterFirstCall = -1;        // memory used by the FIRST call of the algorithm (KB)

        long long baseline = heap().current;   // memory already used (the instance itself)
        heap().peak = baseline;                // measure only what the algorithm allocates from now on

        try {
            if (algo.f01) {
                auto start = std::chrono::steady_clock::now();
                result01 = algo.f01(items, W, s.timeLimit);
                auto stop = std::chrono::steady_clock::now();
                status = result01.status;
                ms = std::chrono::duration<double, std::milli>(stop - start).count();
                heapAfterFirstCall = (heap().peak - baseline) / 1024.0;
            } else {
                // First call: not timed. It gives the memory used and the answer to check.
                resultFrac = algo.ffrac(items, W);
                status = resultFrac.status;
                heapAfterFirstCall = (heap().peak - baseline) / 1024.0;

                // A greedy call takes microseconds, below what the clock measures well.
                // So we time a batch of calls and divide by the batch size (every call gives the same result).
                if (status == "OK") {
                    batch = std::max(1, 100000 / ((int)items.size() + 1));
                    auto start = std::chrono::steady_clock::now();
                    for (int k = 0; k < batch; k++) resultFrac = algo.ffrac(items, W);
                    auto stop = std::chrono::steady_clock::now();
                    ms = std::chrono::duration<double, std::milli>(stop - start).count() / batch;
                }
            }
        } catch (const std::bad_alloc&) {
            status = "OUT_OF_MEMORY";          // the algorithm asked for more memory than allowed
        } catch (const std::length_error&) {
            status = "OUT_OF_MEMORY";          // a container was asked to be impossibly large
        }

        if (rep == 0) {                        // memory of this instance (if the call failed, the peak reached)
            out.heapKB = (heapAfterFirstCall >= 0) ? heapAfterFirstCall : (heap().peak - baseline) / 1024.0;
        }

        if (status != "OK") {                  // TIMEOUT, OUT_OF_MEMORY or NOT_IMPLEMENTED:
            out.status = status;               // report it, leave the time empty, do not repeat
            return out;
        }

        if (rep == 0) {                        // check the answer of the first run
            if (algo.f01) check01(items, W, result01, s.showItems, out);
            else          checkFrac(items, W, resultFrac, s.showItems, out);
        }
        totalMs += ms;
    }

    out.status = "OK";
    out.timeMs = totalMs / s.reps;             // average over the repetitions
    return out;
}

// ----------------------------------------------------------------------------
// 5. Reading the options
// ----------------------------------------------------------------------------
inline void printUsage(const string& name) {
    std::cerr << "Usage: " << name << " [instances.csv items.csv | --all] [--per-family K] [--time-limit S]\n"
              << "          [--reps R] [--out FILE] [--no-items] [--no-stop] [--memory-limit MB]\n"
              << "          [--only INSTANCE_ID] [--append]\n"
              << "With no arguments: quick test on the n=10 data.\n"
              << "With --all: every size in data/datasets, saved in results/" << name << "_results.txt\n";
}

// Returns false if something is wrong (a message has already been printed).
inline bool readOptions(int argc, char* argv[], const string& name, Settings& s) {
    if (argc == 1) {              // no arguments at all (for example the Run button): quick test
        s.perFamily = 1;
        s.reps = 1;
    }

    // First come the file names (none or two), then the options that start with "--".
    int i = 1;
    vector<string> fileNames;
    while (i < argc && string(argv[i]).rfind("--", 0) != 0) fileNames.push_back(argv[i++]);

    for (; i < argc; i++) {
        string option = argv[i];
        bool hasValue = (i + 1 < argc);
        if (option == "--no-items") s.showItems = false;
        else if (option == "--all") s.allSizes = true;
        else if (option == "--no-stop") s.stopWhenAllFail = false;
        else if (option == "--append") s.append = true;
        else if (option == "--only" && hasValue) s.onlyId = argv[++i];
        else if (option == "--per-family" && hasValue) s.perFamily = atoi(argv[++i]);
        else if (option == "--time-limit" && hasValue) s.timeLimit = atof(argv[++i]);
        else if (option == "--reps" && hasValue) s.reps = atoi(argv[++i]);
        else if (option == "--memory-limit" && hasValue) s.memoryLimitMB = atoi(argv[++i]);
        else if (option == "--out" && hasValue) s.outFile = argv[++i];
        else {
            std::cerr << "Unknown or incomplete option: " << option << "\n";
            printUsage(name);
            return false;
        }
    }
    if (s.reps < 1) s.reps = 1;

    if (s.allSizes) {
        if (!fileNames.empty()) {
            std::cerr << "Do not give file names together with --all.\n";
            printUsage(name);
            return false;
        }
        s.dataFolder = findDataFolder();
        if (s.dataFolder.empty()) {
            std::cerr << "Cannot find the data/datasets folder. Run the program from the project folder.\n";
            return false;
        }
        if (s.outFile.empty()) {     // default: results/<algorithm>_results.txt in the project folder
            string projectFolder = s.dataFolder.substr(0, s.dataFolder.size() - string("data/datasets/").size());
            std::error_code ec;
            std::filesystem::create_directories(projectFolder + "results", ec);
            s.outFile = projectFolder + "results/" + name + "_results.txt";
        }
    } else if (fileNames.size() == 2) {
        s.instancesFile = fileNames[0];
        s.itemsFile = fileNames[1];
    } else if (fileNames.empty()) {
        s.instancesFile = findDataFile("instances_n0010.csv");
        s.itemsFile = findDataFile("items_n0010.csv");
        if (s.instancesFile.empty() || s.itemsFile.empty()) {
            std::cerr << "Cannot find data/datasets/instances_n0010.csv and items_n0010.csv.\n"
                         "Run the program from the project folder, or give the two file paths.\n";
            return false;
        }
    } else {
        printUsage(name);
        return false;
    }
    return true;
}

// ----------------------------------------------------------------------------
// 6. The main loops
// ----------------------------------------------------------------------------

// Runs the algorithm on the instances of ONE size (one instances file + one items file).
// Adds to `finished` (instances run) and `okRuns` (instances with status OK).
// Returns false only if the files are broken.
inline bool runOneSize(const Algorithm& algo, const Settings& s, const string& instancesPath,
                       const string& itemsPath, std::ostream& out, int& finished, int& okRuns) {
    std::ifstream instancesFile(instancesPath), itemsFile(itemsPath);
    if (!instancesFile) { std::cerr << "Cannot open " << instancesPath << "\n"; return false; }
    if (!itemsFile) { std::cerr << "Cannot open " << itemsPath << "\n"; return false; }

    string line;
    std::getline(instancesFile, line);   // skip the header line of each file
    std::getline(itemsFile, line);

    std::map<string, int> runsPerFamily; // how many instances of each family we already ran

    // One line of the instances file = one instance.
    while (std::getline(instancesFile, line)) {
        removeCarriageReturn(line);
        if (line.empty()) continue;

        vector<string> fields = splitByComma(line);   // instance_id, family, n, replicate, capacity
        if (fields.size() < 5) { std::cerr << "Bad instance line: " << line << "\n"; continue; }
        string id = fields[0];
        string family = fields[1];
        int n = atoi(fields[2].c_str());
        int W = atoi(fields[4].c_str());

        bool runThisOne = s.onlyId.empty()
                              ? ((s.perFamily <= 0) || (runsPerFamily[family] < s.perFamily))
                              : (id == s.onlyId);          // --only: just that one instance

        // The items of this instance are the next n lines of the items file.
        // We must read them even if we skip the instance, to move forward in the file.
        vector<Item> items;
        for (int k = 0; k < n; k++) {
            if (!std::getline(itemsFile, line)) {
                std::cerr << "Items file ended too early at instance " << id << "\n";
                return false;
            }
            if (!runThisOne) continue;
            removeCarriageReturn(line);
            vector<string> f = splitByComma(line);    // instance_id, item_index, weight, profit
            if (f.size() < 4 || f[0] != id) {
                std::cerr << "Items file does not match instance " << id << "\n";
                return false;
            }
            items.push_back({atoi(f[1].c_str()), atoi(f[2].c_str()), atoi(f[3].c_str())});
        }
        if (!runThisOne) continue;
        runsPerFamily[family]++;

        Outcome o = runOneInstance(algo, items, W, s);

        // One result line. Time and value stay empty when the status is not OK.
        out << id << "|" << family << "|" << n << "|" << W << "|"
            << (o.status == "OK" ? formatNumber(o.timeMs, "%.4f") : "") << "|"
            << o.value << "|" << formatNumber(o.heapKB, "%.2f") << "|" << peakMemoryKB() << "|" << o.status << "|" << o.valid << "|" << o.items << "\n";
        out.flush();

        finished++;
        if (o.status == "OK") okRuns++;
        std::cerr << "[" << finished << "] " << id << " (" << family << ", n=" << n << ") -> " << o.status;
        if (o.status == "OK") std::cerr << ", " << formatNumber(o.timeMs, "%.3f") << " ms";
        std::cerr << "\n";
    }
    return true;
}

// The whole benchmark: one size (files given, or the quick test) or all sizes (--all).
inline int runBenchmark(const Algorithm& algo, int argc, char* argv[]) {
#ifndef __OPTIMIZE__
    std::cerr << "WARNING: built without optimization (-O2). Times are NOT official: do not use them in the report.\n";
#endif

    Settings s;
    if (!readOptions(argc, argv, algo.name, s)) return 1;

    // Memory protection: the time limit does not protect the RAM, so we also limit the memory.
    // First layer: our own counting new/delete refuses any allocation over the limit (section 2b).
    // Second layer: we also ask the operating system for the same limit (it can fail: that is not fatal).
    if (s.memoryLimitMB > 0) {
        memoryLimitBytes() = (long long)s.memoryLimitMB * 1024 * 1024;
        if (!applyMemoryLimit(s.memoryLimitMB)) {
            std::cerr << "Note: the operating-system memory limit could not be activated; "
                         "the program's own memory limit is still active.\n";
        }
    }

    std::ofstream resultFile;
    bool writeHeader = true;
    if (!s.outFile.empty()) {
        std::error_code ec;
        bool fileHasData = std::filesystem::exists(s.outFile, ec) && std::filesystem::file_size(s.outFile, ec) > 0;
        writeHeader = !(s.append && fileHasData);          // appending to a non-empty file: no second header
        resultFile.open(s.outFile, s.append ? std::ios::app : std::ios::out);
        if (!resultFile) { std::cerr << "Cannot write " << s.outFile << "\n"; return 1; }
    }
    std::ostream& out = s.outFile.empty() ? std::cout : resultFile;

    std::cerr << "Algorithm: " << algo.name << " | time limit " << s.timeLimit << " s | repetitions " << s.reps
              << " | instances per family " << s.perFamily
              << " | memory limit " << (s.memoryLimitMB > 0 ? std::to_string(s.memoryLimitMB) + " MB" : string("none")) << "\n";

    if (writeHeader) out << "instance|family|n|W|time_ms|value|heap_kb|memory_kb|status|valid|selected_items\n";

    // The list of sizes to run.
    vector<SizeFiles> sizes;
    if (s.allSizes) {
        sizes = listSizes(s.dataFolder);
        if (sizes.empty()) { std::cerr << "No instances_nXXXX.csv / items_nXXXX.csv pairs found in " << s.dataFolder << "\n"; return 1; }
        std::cerr << "Sizes found:";
        for (const auto& z : sizes) std::cerr << " " << z.n;
        std::cerr << "\nResults will be saved in " << s.outFile << "\n";
    } else {
        sizes.push_back({0, s.instancesFile, s.itemsFile});
    }

    int finished = 0;
    for (const auto& size : sizes) {
        int finishedBefore = finished, okRuns = 0;
        if (s.allSizes) std::cerr << "=== size n=" << size.n << " ===\n";
        if (!runOneSize(algo, s, size.instances, size.items, out, finished, okRuns)) return 1;

        // If EVERY instance of this size failed (timeout / memory), bigger sizes will fail too.
        if (s.allSizes && s.stopWhenAllFail && finished > finishedBefore && okRuns == 0) {
            std::cerr << "Every instance of n=" << size.n << " failed: stopping (use --no-stop to continue anyway).\n";
            break;
        }
    }
    if (!s.onlyId.empty() && finished == 0) std::cerr << "No instance with id " << s.onlyId << " was found.\n";
    std::cerr << "Finished: " << finished << " instances.\n";
    return 0;
}

// ----------------------------------------------------------------------------
// 7. Starting the runner
//    On Windows the normal stack is small (1 MB). Recursive algorithms can go thousands of
//    calls deep, so on Windows we run everything in a thread with a big stack (512 MB).
//    On other systems we simply call runBenchmark.
// ----------------------------------------------------------------------------
struct StartInfo {
    Algorithm algo;
    int argc;
    char** argv;
    int exitCode;
};

#ifdef _WIN32
inline DWORD WINAPI threadMain(LPVOID p) {
    StartInfo* info = static_cast<StartInfo*>(p);
    info->exitCode = runBenchmark(info->algo, info->argc, info->argv);
    return 0;
}
inline int startRunner(StartInfo& info) {
    HANDLE thread = CreateThread(NULL, (SIZE_T)512 * 1024 * 1024, threadMain, &info,
                                 STACK_SIZE_PARAM_IS_A_RESERVATION, NULL);
    if (!thread) return runBenchmark(info.algo, info.argc, info.argv);   // could not create it: run normally
    WaitForSingleObject(thread, INFINITE);
    CloseHandle(thread);
    return info.exitCode;
}
#else
inline int startRunner(StartInfo& info) { return runBenchmark(info.algo, info.argc, info.argv); }
#endif

// These two functions are the ones the algorithm files call from their main.
inline int runAlgorithm01(Function01 f, const string& name, int argc, char* argv[]) {
    StartInfo info{{name, f, nullptr}, argc, argv, 0};
    return startRunner(info);
}

inline int runAlgorithmFrac(FunctionFrac f, const string& name, int argc, char* argv[]) {
    StartInfo info{{name, nullptr, f}, argc, argv, 0};
    return startRunner(info);
}