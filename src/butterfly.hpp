#pragma once

#include <cstdint>
#include <vector>

using Grid = std::vector<uint8_t>;

std::vector<Grid> runButterfly(int k, int threadCount);
int threadOfPair(int pair, int pairCount, int threadCount);
int pairOfRow(int row, int bit);
bool isSierpinski(const Grid& grid, int n);
