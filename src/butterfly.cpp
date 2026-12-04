#include "butterfly.hpp"

#include <barrier>
#include <thread>

static int firstPair(int thread, int pairCount, int threadCount) {
    return thread * pairCount / threadCount;
}

static int lowRowOfPair(int pair, int bit) {
    int dist = 1 << bit;
    return ((pair >> bit) << (bit + 1)) | (pair & (dist - 1));
}

int pairOfRow(int row, int bit) {
    int dist = 1 << bit;
    return ((row >> (bit + 1)) << bit) | (row & (dist - 1));
}

int threadOfPair(int pair, int pairCount, int threadCount) {
    int thread = 0;
    while (pair >= firstPair(thread + 1, pairCount, threadCount)) thread++;
    return thread;
}

std::vector<Grid> runButterfly(int k, int threadCount) {
    int n = 1 << k;
    int pairCount = n / 2;

    Grid grid(n * n, 0);
    for (int i = 0; i < n; i++) grid[i * n + i] = 1;

    std::vector<Grid> stages;
    stages.reserve(k + 1);
    stages.push_back(grid);

    std::barrier stageDone(threadCount, [&]() noexcept { stages.push_back(grid); });

    std::vector<std::thread> threads;
    for (int t = 0; t < threadCount; t++) {
        threads.emplace_back([&, t] {
            for (int bit = 0; bit < k; bit++) {
                int dist = 1 << bit;
                for (int pair = firstPair(t, pairCount, threadCount); pair < firstPair(t + 1, pairCount, threadCount); pair++) {
                    int low = lowRowOfPair(pair, bit);
                    int high = low + dist;
                    for (int col = 0; col < n; col++) {
                        grid[high * n + col] ^= grid[low * n + col];
                    }
                }
                stageDone.arrive_and_wait();
            }
        });
    }
    for (std::thread& thread : threads) {
        thread.join();
    }

    return stages;
}

bool isSierpinski(const Grid& grid, int n) {
    for (int row = 0; row < n; row++) {
        for (int col = 0; col < n; col++) {
            bool expected = (row & col) == col;
            if (grid[row * n + col] != expected) return false;
        }
    }
    return true;
}
