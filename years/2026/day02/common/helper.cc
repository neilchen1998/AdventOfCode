#include "helper.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <fmt/core.h>
#include <fmt/ranges.h>
#include <fstream>
#include <iostream>
#include <optional>
#include <ranges>
#include <sstream>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

size_t FindNextPosition(size_t cur, size_t step)
{
    // cur % numOfColours: On what colour of the colour-wheel am I right now
    // step - (cur % numOfColours): How many steps do I need to go in order to arrive at my destination (can be negative)
    // (step - (cur % numOfColours) + numOfColours) % numOfColours: if the previous result is negative, convert it into positive steps
    size_t ret = cur + (step - (cur % numOfColours) + numOfColours) % numOfColours;

    // If the next step is the same as current, that means we just jump to the next same colour
    if (ret == cur)
    {
        ret += numOfColours;
    }

    return ret;
}
