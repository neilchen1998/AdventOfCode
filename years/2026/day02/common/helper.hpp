#pragma once

#include <cstddef>

constexpr size_t redStep = 0;
constexpr size_t orangeStep = 1;
constexpr size_t yellowStep = 2;
constexpr size_t greenStep = 3;
constexpr size_t blueStep = 4;
constexpr size_t violetStep = 5;
constexpr size_t numOfColours = 6;

size_t FindNextPosition(size_t cur, size_t step);
