#pragma once
// Shared benchmark runner. Written once, used by all 8 algorithm programs.
// Each algorithm file only needs:
//     #include "../include/runner_common.h"
//     <the algorithm function>
//     int main(int argc, char* argv[]) { return runAlgorithm01(myFunction, "my_name", argc, argv); }
//
// Usage of the compiled program:
//     <program> [instances.csv items.csv] [options]
// With no arguments at all it runs a quick test: the n=10 data, 1 instance per family, 1 repetition.
// Options:
//     --per-family K   run only the first K instances of each family (default 3, 0 = all)
//     --time-limit S   time limit in seconds for one run (default 10)
//     --reps R         number of repetitions used to average the time (default 3)
//     --out FILE       write the results to FILE instead of the screen
//     --no-items       do not print the selected items
#include "knapsack.h"

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <map>
#include <new>
#include <sstream>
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

namespace rc {

using Fn01 = Result01 (*)(const std::vector<Item>&, int, double);
using FnFrac = ResultFrac (*)(const std::vector<Item>&, int);

struct Job {
    Fn01 f01;
    FnFrac ffrac;
    std::string name;
    int argc;
    char** argv;
    int exitCode;
};

struct Options {
    std::string instFile, itemsFile, outFile;
    int perFamily = 3;
    double timeLimit = 10.0;
    int reps = 3;
    bool showItems = true;
};

struct Outcome {
    std::string status;
    double timeMs = 0;
    std::string value;
    std::string valid = "-";
    std::string items = "-";
};

// ------------------------------------------------------------------ helpers
inline void strip(std::string& s) {  // remove the \r left by Windows line endings
    while (!s.empty() && (s.back() == '\r' || s.back() == '\n')) s.pop_back();
}

inline std::vector<std::string> splitCsv(const std::string& s) {
    std::vector<std::string> out;
    std::string cur;
    std::stringstream ss(s);
    while (std::getline(ss, cur, ',')) out.push_back(cur);
    return out;
}

inline std::string fmtDouble(double v, const char* fmt) {
    char buf[64];
    snprintf(buf, sizeof(buf), fmt, v);
    return buf;
}

// Looks for a dataset file from the project root, from src/ or from bin/.
inline std::string findDataFile(const std::string& name) {
    const char* prefixes[] = {"data/datasets/", "../data/datasets/", "../../data/datasets/"};
    for (const char* p : prefixes) {
        std::string path = std::string(p) + name;
        std::ifstream f(path);
        if (f) return path;
    }
    return "";
}

// Peak memory of the whole process so far, in KB (this value never goes down).
inline long peakMemoryKB() {
#ifdef _WIN32
    typedef BOOL(WINAPI * GetPMI)(HANDLE, PPROCESS_MEMORY_COUNTERS, DWORD);
    HMODULE k = GetModuleHandleA("kernel32.dll");
    GetPMI fn = k ? reinterpret_cast<GetPMI>(reinterpret_cast<void*>(GetProcAddress(k, "K32GetProcessMemoryInfo"))) : nullptr;
    if (!fn) return -1;
    PROCESS_MEMORY_COUNTERS pmc;
    pmc.cb = sizeof(pmc);
    if (fn(GetCurrentProcess(), &pmc, sizeof(pmc))) return (long)(pmc.PeakWorkingSetSize / 1024);
    return -1;
#else
    struct rusage ru;
    getrusage(RUSAGE_SELF, &ru);
    return ru.ru_maxrss;  // KB on Linux
#endif
}

// -------------------------------------------- checking and describing a result
// Checks that the returned items are consistent with the returned value and the capacity.
inline void describe01(const std::vector<Item>& items, int W, const Result01& r, bool showItems, Outcome& o) {
    int n = (int)items.size();
    std::vector<char> seen(n + 1, 0);
    long long sv = 0, sw = 0;
    bool ok = true;
    for (int id : r.selected) {
        if (id < 1 || id > n || seen[id]) { ok = false; continue; }
        seen[id] = 1;
        sv += items[id - 1].value;
        sw += items[id - 1].weight;
    }
    if (sw > W || sv != r.value) ok = false;
    o.value = std::to_string(r.value);
    o.valid = ok ? "YES" : "NO";
    if (showItems) {
        std::string s;
        for (size_t i = 0; i < r.selected.size(); i++) {
            if (i) s += ";";
            s += std::to_string(r.selected[i]);
        }
        o.items = s.empty() ? "none" : s;
    }
}

inline void describeFrac(const std::vector<Item>& items, int W, const ResultFrac& r, bool showItems, Outcome& o) {
    int n = (int)items.size();
    bool ok = ((int)r.fractions.size() == n);
    double sv = 0, sw = 0;
    std::string s;
    if (ok) {
        for (int i = 0; i < n; i++) {
            double f = r.fractions[i];
            if (f < -1e-9 || f > 1 + 1e-9) ok = false;
            sv += f * items[i].value;
            sw += f * items[i].weight;
            if (showItems && f > 0) {
                if (!s.empty()) s += ";";
                s += std::to_string(items[i].id) + ":" + fmtDouble(f, "%.6g");
            }
        }
        double tol = 1e-6 * (r.value > 1 ? r.value : 1);
        if (sw > W + 1e-6 || sv - r.value > tol || r.value - sv > tol) ok = false;
    }
    o.value = fmtDouble(r.value, "%.6f");
    o.valid = ok ? "YES" : "NO";
    if (showItems) o.items = s.empty() ? "none" : s;
}

// Runs the algorithm on one instance `reps` times and returns the averaged outcome.
inline Outcome runInstance(const Job& job, const std::vector<Item>& items, int W, const Options& opt) {
    Outcome out;
    double totalMs = 0;
    int okRuns = 0;

    for (int rep = 0; rep < opt.reps; rep++) {
        Result01 r01;
        ResultFrac rf;
        std::string status = "OK";
        double ms = 0;
        try {
            auto t0 = std::chrono::steady_clock::now();
            if (job.f01) { r01 = job.f01(items, W, opt.timeLimit); status = r01.status; }
            else         { rf = job.ffrac(items, W);               status = rf.status; }
            auto t1 = std::chrono::steady_clock::now();
            ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
        } catch (const std::bad_alloc&) {
            status = "OUT_OF_MEMORY";
        }

        if (status != "OK") {   // timeout / memory / not implemented: report it, do not repeat
            out.status = status;
            out.timeMs = 0;
            out.value = "";
            return out;
        }
        if (rep == 0) {         // describe and check the solution of the first run
            if (job.f01) describe01(items, W, r01, opt.showItems, out);
            else         describeFrac(items, W, rf, opt.showItems, out);
        }
        totalMs += ms;
        okRuns++;
    }
    out.status = "OK";
    out.timeMs = totalMs / okRuns;
    return out;
}

inline void usage(const std::string& name) {
    std::cerr << "Usage: " << name << " [instances.csv items.csv] [--per-family K] [--time-limit S]\n"
              << "          [--reps R] [--out FILE] [--no-items]\n"
              << "With no arguments: quick test on the n=10 data.\n";
}

// ------------------------------------------------------------------ the real main
inline int realMain(Job& job) {
    int argc = job.argc;
    char** argv = job.argv;
    Options opt;

#ifndef __OPTIMIZE__
    std::cerr << "WARNING: built without optimization (-O2). Times are NOT official: do not use them in the report.\n";
#endif

    if (argc == 1) {            // quick test mode (for example the Run button)
        opt.perFamily = 1;
        opt.reps = 1;
    }

    int i = 1;
    std::vector<std::string> positional;
    while (i < argc && std::string(argv[i]).rfind("--", 0) != 0) positional.push_back(argv[i++]);
    if (positional.size() == 2) {
        opt.instFile = positional[0];
        opt.itemsFile = positional[1];
    } else if (positional.empty()) {
        opt.instFile = findDataFile("instances_n0010.csv");
        opt.itemsFile = findDataFile("items_n0010.csv");
        if (opt.instFile.empty() || opt.itemsFile.empty()) {
            std::cerr << "Cannot find data/datasets/instances_n0010.csv and items_n0010.csv.\n"
                         "Run the program from the project folder, or give the two file paths.\n";
            return 1;
        }
    } else {
        usage(job.name);
        return 1;
    }

    for (; i < argc; i++) {
        std::string a = argv[i];
        if (a == "--no-items") opt.showItems = false;
        else if (i + 1 < argc && a == "--per-family") opt.perFamily = atoi(argv[++i]);
        else if (i + 1 < argc && a == "--time-limit") opt.timeLimit = atof(argv[++i]);
        else if (i + 1 < argc && a == "--reps") opt.reps = atoi(argv[++i]);
        else if (i + 1 < argc && a == "--out") opt.outFile = argv[++i];
        else { std::cerr << "Unknown or incomplete option: " << a << "\n"; usage(job.name); return 1; }
    }
    if (opt.reps < 1) opt.reps = 1;

    std::ifstream fi(opt.instFile), ft(opt.itemsFile);
    if (!fi) { std::cerr << "Cannot open " << opt.instFile << "\n"; return 1; }
    if (!ft) { std::cerr << "Cannot open " << opt.itemsFile << "\n"; return 1; }

    std::ofstream fout;
    if (!opt.outFile.empty()) {
        fout.open(opt.outFile);
        if (!fout) { std::cerr << "Cannot write " << opt.outFile << "\n"; return 1; }
    }
    std::ostream& out = opt.outFile.empty() ? std::cout : fout;

    std::cerr << "Algorithm: " << job.name << " | time limit " << opt.timeLimit << " s | reps " << opt.reps
              << " | per family " << opt.perFamily << "\n";

    out << "instance|family|n|W|time_ms|value|memory_kb|status|valid|selected_items\n";

    std::string line;
    std::getline(fi, line);  // header of instances file
    std::getline(ft, line);  // header of items file

    std::map<std::string, int> familyCount;
    int done = 0;

    while (std::getline(fi, line)) {
        strip(line);
        if (line.empty()) continue;
        std::vector<std::string> f = splitCsv(line);
        if (f.size() < 5) { std::cerr << "Bad instance line: " << line << "\n"; continue; }
        std::string id = f[0], family = f[1];
        int n = atoi(f[2].c_str());
        int W = atoi(f[4].c_str());

        bool run = (opt.perFamily <= 0) || (familyCount[family] < opt.perFamily);

        // The items of this instance are the next n lines of the items file.
        // We always read them to move forward, but only parse them if we run this instance.
        std::vector<Item> items;
        if (run) items.reserve(n);
        bool bad = false;
        for (int k = 0; k < n; k++) {
            if (!std::getline(ft, line)) { bad = true; break; }
            if (!run) continue;
            strip(line);
            std::vector<std::string> g = splitCsv(line);
            if (g.size() < 4 || g[0] != id) { bad = true; break; }
            items.push_back({atoi(g[1].c_str()), atoi(g[2].c_str()), atoi(g[3].c_str())});
        }
        if (bad) { std::cerr << "Items file does not match instance " << id << " - stopping.\n"; return 1; }
        if (!run) continue;

        familyCount[family]++;
        Outcome o = runInstance(job, items, W, opt);
        long mem = peakMemoryKB();

        out << id << "|" << family << "|" << n << "|" << W << "|"
            << (o.status == "OK" ? fmtDouble(o.timeMs, "%.4f") : "") << "|"
            << o.value << "|" << mem << "|" << o.status << "|" << o.valid << "|" << o.items << "\n";
        out.flush();

        done++;
        std::cerr << "[" << done << "] " << id << " (" << family << ", n=" << n << ") -> " << o.status;
        if (o.status == "OK") std::cerr << ", " << fmtDouble(o.timeMs, "%.3f") << " ms";
        std::cerr << "\n";
    }
    std::cerr << "Finished: " << done << " instances.\n";
    return 0;
}

// On Windows the default stack is small (1 MB). Recursive algorithms can go thousands of calls
// deep, so the whole run happens in a thread with a large stack (512 MB reserved).
#ifdef _WIN32
inline DWORD WINAPI threadEntry(LPVOID p) {
    Job* j = static_cast<Job*>(p);
    j->exitCode = realMain(*j);
    return 0;
}
inline int launch(Job& job) {
    HANDLE h = CreateThread(NULL, (SIZE_T)512 * 1024 * 1024, threadEntry, &job, STACK_SIZE_PARAM_IS_A_RESERVATION, NULL);
    if (!h) return realMain(job);
    WaitForSingleObject(h, INFINITE);
    CloseHandle(h);
    return job.exitCode;
}
#else
inline int launch(Job& job) { return realMain(job); }
#endif

}  // namespace rc

// ---------------------------------------------------------- what the algorithm files call
inline int runAlgorithm01(rc::Fn01 f, const std::string& name, int argc, char* argv[]) {
    rc::Job job{f, nullptr, name, argc, argv, 0};
    return rc::launch(job);
}

inline int runAlgorithmFrac(rc::FnFrac f, const std::string& name, int argc, char* argv[]) {
    rc::Job job{nullptr, f, name, argc, argv, 0};
    return rc::launch(job);
}