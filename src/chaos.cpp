#include "chaos.hpp"

#include <thread>

std::vector<Chain> makeChains(int threadCount, Vector2 start) {
    std::random_device seed;
    std::vector<Chain> chains(threadCount);
    for (Chain& chain : chains) {
        chain.rng.seed(seed());
        chain.current = start;
    }
    return chains;
}

static void extendChain(Chain& chain, const std::array<Vector2, 3>& corners, int count) {
    std::uniform_int_distribution<int> pickCorner(0, 2);
    for (int i = 0; i < count; i++) {
        Vector2 corner = corners[pickCorner(chain.rng)];
        chain.current = {(chain.current.x + corner.x) / 2, (chain.current.y + corner.y) / 2};
        chain.points.push_back(chain.current);
    }
}

void extendChains(std::vector<Chain>& chains, const std::array<Vector2, 3>& corners, int count) {
    std::vector<std::thread> threads;
    for (Chain& chain : chains) {
        threads.emplace_back([&chain, &corners, count] { extendChain(chain, corners, count); });
    }
    for (std::thread& thread : threads) {
        thread.join();
    }
}
