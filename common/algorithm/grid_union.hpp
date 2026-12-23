#pragma once

#include <algorithm>
#include <cstdarg>
#include <cstddef>
#include <numeric>
#include <string_view>
#include <utility>
#include <vector>

struct DSU
{
    std::vector<size_t> parents;
    std::vector<size_t> sizes;
    size_t N;

    DSU(size_t n) : parents(n), sizes(n, 1), N(n)
    {
        std::iota(parents.begin(), parents.end(), 0);
    }

    size_t Find(size_t x)
    {
        if (parents[x] != x)
        {
            parents[x] = Find(parents[x]);
        }

        return parents[x];
    }

    bool Union(size_t a, size_t b)
    {
        a = Find(a);
        b = Find(b);

        if (a == b)
        {
            return false;
        }

        // Make sure the size of group A is larger than that of group B
        if (sizes[a] < sizes[b])
        {
            std::swap(a, b);
        }

        // Make group B a part of group A
        parents[b] = a;
        sizes[a] += sizes[b];

        --N;

        return true;
    }
};
