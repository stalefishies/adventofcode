#include "common.h"
#include "memory.h"

#ifdef _WIN32

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

typedef HMODULE Dll;
#define dllLoad LoadLibraryA
#define dllProc GetProcAddress

static s64 perfCounter(void) {
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    return counter.QuadPart;
}

static s64 perfTime(s64 time) {
    LARGE_INTEGER freq;
    QueryPerformanceFrequency(&freq);

    return (s64)(1e6 * time / (double)freq.QuadPart + 0.5);
}

#else

#include <dlfcn.h>
#include <time.h>

typedef void *Dll;

static Dll dllLoad(const char *path) {
    return dlopen(path, RTLD_LAZY);
}

static void *dllProc(Dll dll, const char *name) {
    return (void *)dlsym(dll, name);
}

static s64 perfCounter(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC_RAW, &t);

    return (s64)t.tv_sec * 1e6 + (s64)t.tv_nsec / 1e3;
}

static s64 perfTime(s64 time) {
    return time;
}

#endif

AllocCtx local_alloc;
double perf_freq;

bool run(char day[static 2], bool expected) {
#ifdef _WIN32
    char DLL_0[7] = "XX.dll";
    char DLL_1[9] = "XX-1.dll";
    char DLL_2[9] = "XX-2.dll";
    DLL_0[0] = DLL_1[0] = DLL_2[0] = day[0];
    DLL_0[1] = DLL_1[1] = DLL_2[1] = day[1];
#else
    char DLL_0[ 9] = "libXX.so";
    char DLL_1[11] = "libXX-1.so";
    char DLL_2[11] = "libXX-2.so";
    DLL_0[3] = DLL_1[3] = DLL_2[3] = day[0];
    DLL_0[4] = DLL_1[4] = DLL_2[4] = day[1];
#endif

    Solution solution;
    double perf_time;
    AllocCtx solver_alloc = {0};
    memSetCtx(&solver_alloc);

    Dll dll = dllLoad(DLL_0);
    if (dll) {
        Solver *solver = (Solver *)dllProc(dll, "_solver");
        if (!solver) {
            print("Could not load solver from {s}", DLL_0);
            return false;
        }

        print("\n{u} DAY {c}{c}", AOC_YEAR, day[0], day[1]);

        s64 t0 = perfCounter();
        solution = solver();
        s64 t1 = perfCounter();
        perf_time = (double)(t1 - t0);
    } else {
        dll = dllLoad(DLL_1);
        if (!dll) {
            if (expected) { print("Could not link to day {c}{c}", day[0], day[1]); }
            return !expected;
        }

        Solver *solver = (Solver *)dllProc(dll, "_solver");
        if (!solver) {
            print("Could not load solver from {s}", DLL_1);
            return false;
        }

        print("\n{u} DAY {c}{c}", AOC_YEAR, day[0], day[1]);

        s64 t0 = perfCounter();
        solution = solver();
        s64 t1 = perfCounter();
        perf_time = (double)(t1 - t0);

        dll = dllLoad(DLL_2);
        if (dll) {
            solver = (Solver *)dllProc(dll, "_solver");
            if (!solver) {
                print("Could not load solver from {s}", DLL_2);
                return false;
            }

            s64 t0 = perfCounter();
            solution.two = solver().one;
            s64 t1 = perfCounter();
            perf_time += (double)(t1 - t0);
        }
    }

    u64 time   = perfTime(perf_time);
    u64 memory = solver_alloc.used;

    print("    Part 1: {}", solution.one);
    print("    Part 2: {}", solution.two);
    print("      Time: {d}.{d,3,*0}ms", time / 1000, time % 1000);
    print("    Memory: {u}.{u,3,*0}MB", memory / 1048576,
        (u64)(memory * 1000.0 / 1048576.0 + 0.5) % 1000);

    memFreeAll();
    memSetCtx(&local_alloc);
    return true;
}

int main(int argc, char **argv) {
    memSetCtx(&local_alloc);

    if (argc > 1) {
        for (int i = 1; i < argc; ++i) {
            char day[2];
            if (argv[i][0] && !argv[i][1]) {
                day[0] = '0';
                day[1] = argv[i][0];
            } else if (argv[i][0] && argv[i][1] && !argv[i][2]) {
                day[0] = argv[i][0];
                day[1] = argv[i][1];
            } else {
                print("Invalid day {s}", argv[i]);
                continue;
            }

            run(day, true);
        }
    } else {
        char day[3] = "XX";

        for (int d = 1; d <= 25; ++d) {
            day[0] = '0' + (d / 10) % 10;
            day[1] = '0' + (d     ) % 10;

            if (!run(day, false)) { break; }
        }
    }
}
