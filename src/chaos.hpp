#pragma once

#include <raylib.h>

#include <array>
#include <random>
#include <vector>

struct Chain {
    std::mt19937 rng;
    Vector2 current;
    std::vector<Vector2> points;
};

std::vector<Chain> makeChains(int threadCount, Vector2 start);
void extendChains(std::vector<Chain>& chains, const std::array<Vector2, 3>& corners, int count);
