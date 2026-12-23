#include "solution.hpp"

#include <algorithm>
#include <string>
#include <vector>

#include "password_config.hpp"

struct Step
{
    size_t chunkStart;
    size_t sourceStart;
    size_t len;
};

char GetCharFromSteps(const std::vector<Step>& steps, const std::string& seed, size_t idx)
{
    // Loop through all the steps in reverse to find the step that the password was constructed
    // at each step, we find out how idx was constructed and trace back to the source
    // a_k = a_i + b
    for (auto itr = steps.rbegin(); itr != steps.rend(); ++itr)
    {
        // The index should be located between the start of the chunk and the end of the chunk
        if (idx >= itr->chunkStart && idx < itr->chunkStart + itr->len)
        {
            // Find the offset within the the chunk
            const size_t chunkOffset = idx - itr->chunkStart;

            // Find the offset of within the source
            // NOTE: the chunk was copied in reverse and do not forget to minus one
            const size_t sourceOffset = (itr->len - chunkOffset - 1);

            // Update the index
            idx = itr->sourceStart + sourceOffset;
        }
    }

    return seed.at(idx);
}

std::string SolvePartTwo(std::istream& input)
{
    const PasswordInfo info = ParseInput(input);
    const size_t offset = 100000000000000ULL;
    const size_t start = info.start + offset;
    const size_t len = info.length;
    const size_t targetLen = start + len;

    size_t curLen = info.seed.length();
    size_t i = 1;
    std::vector<Step> steps;

    while (curLen < targetLen)
    {
        const size_t sourceStart = i - 1; // i is 1-based
        const size_t chunckLen = std::min(i, (curLen > sourceStart ? curLen - sourceStart : 0));

        if (chunckLen == 0)
        {
            break;
        }

        steps.emplace_back(curLen, sourceStart, chunckLen);

        curLen += chunckLen;
        ++i;
    }

    std::string ret;
    ret.reserve(len);

    for (size_t i = 0; i < len; ++i)
    {
        const size_t idx = (start - 1) + i; // start is 1-based
        ret.push_back(GetCharFromSteps(steps, info.seed, idx));
    }

    return ret;
}
