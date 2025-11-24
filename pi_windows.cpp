#include <windows.h>
#include <iostream>
#include <vector>
#include <iomanip>
#include <chrono>
#include <cstdint>

constexpr std::size_t N = 10000000;
constexpr std::size_t BLOCK_SIZE = 3312290;


struct Shared {
    CRITICAL_SECTION cs{};
    volatile std::size_t done{};
    long double sum{};
    std::size_t nextBlock{};
};

struct ThreadInfo {
    HANDLE hThread{};
    HANDLE hDoneEvent{};
    std::size_t begin{};
    std::size_t end{};
    bool terminate{};
    Shared *shared{};
};

struct Result {
    long double pi;
    std::uint64_t ns;
};


DWORD WINAPI Worker(LPVOID lpParam) {
    auto *ti = static_cast<ThreadInfo *>(lpParam);
    Shared *s = ti->shared;

    for (;;) {
        long double local = 0.0L;
        for (std::size_t i = ti->begin; i < ti->end; ++i) {
            long double x = (static_cast<long double>(i) + 0.5L) / N;
            local += 4.0L / (1.0L + x * x);
        }

        EnterCriticalSection(&s->cs);
        s->sum += local;
        s->done += ti->end - ti->begin;
        LeaveCriticalSection(&s->cs);

        SetEvent(ti->hDoneEvent);
        SuspendThread(ti->hThread);
        if (ti->terminate) break;
    }
    return 0;
}

Result compute_pi(int threadCount) {
    Shared sh;
    InitializeCriticalSection(&sh.cs);

    std::vector<ThreadInfo> threads(threadCount);
    std::vector<HANDLE> events;
    events.reserve(threadCount);

    for (int i = 0; i < threadCount; ++i) {
        threads[i].shared = &sh;
        threads[i].hDoneEvent = CreateEvent(nullptr, TRUE, FALSE, nullptr);
        events.push_back(threads[i].hDoneEvent);

        threads[i].hThread = CreateThread(nullptr, 0, Worker, &threads[i], CREATE_SUSPENDED, nullptr);
    }

    auto giveBlock = [&](ThreadInfo &t) {
        t.begin = sh.nextBlock;
        t.end = std::min(sh.nextBlock + BLOCK_SIZE, N);
        sh.nextBlock += BLOCK_SIZE;
    };

    for (int i = 0; i < threadCount && sh.nextBlock < N; ++i) {
        giveBlock(threads[i]);
        ResetEvent(threads[i].hDoneEvent);
        ResumeThread(threads[i].hThread);
    }

    const auto t0 = std::chrono::high_resolution_clock::now();

    while (sh.done < N) {
        DWORD idx = WaitForMultipleObjects(static_cast<DWORD>(events.size()), events.data(), FALSE, INFINITE);

        int i = static_cast<int>(idx - WAIT_OBJECT_0);
        if (i < 0 || i >= threadCount) continue;

        ResetEvent(events[i]);

        if (sh.nextBlock < N) {
            giveBlock(threads[i]);
            ResumeThread(threads[i].hThread);
        } else {
            threads[i].terminate = true;
            ResumeThread(threads[i].hThread);
            WaitForSingleObject(threads[i].hThread, INFINITE);

            CloseHandle(threads[i].hThread);
            CloseHandle(threads[i].hDoneEvent);

            events[i] = events.back();
            events.pop_back();
        }
    }

    const auto t1 = std::chrono::high_resolution_clock::now();
    const std::uint64_t ns = std::chrono::duration_cast<std::chrono::nanoseconds>(t1 - t0).count();

    DeleteCriticalSection(&sh.cs);

    long double pi = sh.sum / static_cast<long double>(N);
    return {pi, ns};
}

int main() {
    std::cout << std::fixed << std::setprecision(15);
    std::cout << "Threads\tpi\t\t\tTime, ns\n";

    for (int threads: {1, 2, 4, 8, 12, 16}) {
        auto res = compute_pi(threads);
        std::cout << threads << '\t' << static_cast<double>(res.pi) << '\t' << res.ns << '\n';
    }
    return 0;
}
