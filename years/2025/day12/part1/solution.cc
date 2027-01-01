#include "solution.hpp"

#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fmt/core.h>
#include <fmt/ranges.h>
#include <iostream>
#include <istream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#include "farm.hpp"

namespace
{

struct Placement
{
    std::vector<uint64_t> mask;
};

struct PlacementRef
{
    size_t shape;
    size_t placement;
};

/// @brief A
///
/// PlacementGroups[i] contains all the placements of ith shape
using PlacementGroups = std::unordered_map<uint8_t, std::vector<Placement>>;

/// @brief Checks if the area of the region is large enough for all the shapes.
///
/// @param shapes All the pointers of the shapes.
/// @param region The region.
/// @return TRUE if all the shapes can be fitted within the region.
bool CheckArea(const std::vector<const Shape*>& shapes, const Region& region)
{
    size_t requiredArea = 0;

    for (size_t i = 0; i < shapes.size(); ++i)
    {
        requiredArea += shapes[i]->GetArea() * region.cnts[i];
    }

    return requiredArea <= region.row * region.col;
}

/// @brief Checks if the area of the region has enough 3-by-3 blocks.
///
/// @param region The region.
/// @return TRUE if there are enough blocks.
bool CheckBlocks(const Region& region)
{
    // Sum up the required number of presents using std::ranges::fold_left (similar to std::accumulate)
    const size_t requiredPresents = std::ranges::fold_left(region.cnts, 0, std::plus {});

    const size_t availableBlocks = (region.row / 3) * (region.col / 3);

    return requiredPresents <= availableBlocks;
}

/// @brief Generates all placements for each shape.
///
/// @param shapes All the pointers of the shapes.
/// @param region The region.
/// @return A list of
PlacementGroups GeneratePlacements(const std::vector<const Shape*>& shapes, const Region& region)
{
    const size_t cellCnt = region.row * region.col;
    const size_t wordCnt = (cellCnt + 63) / 64;

    PlacementGroups ret;

    for (size_t i = 0; i < shapes.size(); ++i)
    {
        const auto variations = shapes[i]->GenerateAllVariations();

        // Insert a new key-value pair to the unordered map and grab the reference to the value (placements)
        // Later we can then modify placements directly
        auto& placements = ret.try_emplace(static_cast<uint8_t>(i)).first->second;

        for (const Shape& variation : variations)
        {
            const size_t height = variation.GetHeight();
            const size_t width = variation.GetWidth();

            // Skip variations that cannot fit inside the region
            if (height > region.row || width > region.col)
            {
                continue;
            }

            // Precompute point offsets
            std::vector<size_t> offsets;
            offsets.reserve(variation.GetPoints().size());

            for (const Point& point : variation.GetPoints())
            {
                offsets.push_back(point.row * region.col + point.col);
            }

            // Generate all valid placements
            for (size_t row = 0; row <= region.row - height; ++row)
            {
                for (size_t col = 0; col <= region.col - width; ++col)
                {
                    Placement placement;
                    placement.mask.resize(wordCnt, 0);

                    const size_t base = row * region.col + col;

                    for (size_t offset : offsets)
                    {
                        const size_t cell = base + offset;

                        placement.mask[cell / 64] |= uint64_t {1} << (cell % 64);
                    }

                    placements.push_back(std::move(placement));
                }
            }
        }
    }

    return ret;
}

/// @brief Checks if the current placement overlaps with other existing placements.
///
/// @param placement The desired placement.
/// @param occupied The other existing placements represented in a mask.
/// @return TRUE if the desired placement overlaps with the exising ones; FALSE otherwise.
bool Overlaps(const Placement& placement, const std::vector<uint64_t>& occupied)
{
    for (size_t i = 0; i < occupied.size(); ++i)
    {
        if (placement.mask[i] & occupied[i])
        {
            return true;
        }
    }

    return false;
}

/// @brief Applies the given placement on the region.
///
/// @param placement The given placement.
/// @param occupied The region with other existing placements.
void ApplyPlacement(const Placement& placement, std::vector<uint64_t>& occupied)
{
    for (size_t i = 0; i < occupied.size(); ++i)
    {
        occupied[i] |= placement.mask[i];
    }
}

/// @brief Removes the given placement on the region.
///
/// @param placement The given placement.
/// @param occupied The region with other existing placements.
void RemovePlacement(const Placement& placement, std::vector<uint64_t>& occupied)
{
    for (size_t i = 0; i < occupied.size(); ++i)
    {
        occupied[i] &= ~placement.mask[i];
    }
}

class ExactSolver
{
  public:
    ExactSolver(const Region& region, const PlacementGroups& placementGroups)
        : _region(region), _placementGroups(placementGroups), _occupied((region.row * region.col + 63) / 64, 0)
    {
        _byCell.resize(region.row * region.col);

        // Initialize remaining counts
        for (const auto& [shape, placements] : placementGroups)
        {
            _remaining[shape] = region.cnts[shape];

            // Index every placement by the cells it covers
            for (size_t p = 0; p < placements.size(); ++p)
            {
                const Placement& placement = placements[p];

                for (size_t word = 0; word < placement.mask.size(); ++word)
                {
                    uint64_t bits = placement.mask[word];

                    while (bits)
                    {
                        const size_t bit = static_cast<size_t>(std::countr_zero(bits));

                        const size_t cell = word * 64 + bit;

                        if (cell < _byCell.size())
                        {
                            _byCell[cell].push_back({shape, p});
                        }

                        bits &= bits - 1; // removes the lowest set bit
                    }
                }
            }
        }
    }

    bool Solve()
    {
        return Backtrack();
    }

  private:
    /// @brief Creates a deterministic binary key representing the current state.
    ///
    /// The key consists of two sections:
    /// 1. Occupied cells: The raw bytes of each uint64_t word in _occupied.
    /// 2. Remaining shapes: Shape/count pairs sorted by shape, with each pair
    /// encoded as a uint8_t shape followed by a uint16_t count.
    ///
    /// @return A key can be used for state comparison, hashing, or memoization.
    std::string MakeStateKey() const
    {
        std::string key;
        key.reserve(_occupied.size() * sizeof(uint64_t) + _remaining.size() * (sizeof(uint8_t) + sizeof(uint16_t)));

        // Occupied cells
        for (const uint64_t word : _occupied)
        {
            key.append(reinterpret_cast<const char*>(&word), sizeof(word));
        }

        // Remaining counts, in deterministic shape order
        std::vector<std::pair<uint8_t, uint16_t>> remaining;
        remaining.reserve(_remaining.size());

        for (const auto& [shape, count] : _remaining)
        {
            remaining.emplace_back(shape, count);
        }

        std::sort(remaining.begin(), remaining.end());

        for (const auto& [shape, count] : remaining)
        {
            key.push_back(static_cast<char>(shape));
            key.append(reinterpret_cast<const char*>(&count), sizeof(count));
        }

        return key;
    }

    bool Backtrack()
    {
        // Calculate the total area of remaining presents.
        size_t remainingArea = 0;

        for (const auto& [shape, count] : _remaining)
        {
            if (count == 0)
            {
                continue;
            }

            const auto it = _placementGroups.find(shape);

            if (it == _placementGroups.end() || it->second.empty())
            {
                return false;
            }

            uint16_t area = 0;

            for (uint64_t word : it->second.front().mask)
            {
                area += static_cast<uint16_t>(std::popcount(word));
            }

            remainingArea += area * count;
        }

        if (remainingArea == 0)
        {
            return true;
        }

        // Count free cells
        const size_t totalCells = _region.row * _region.col;

        size_t freeCells = 0;

        // Loop through all the cells
        // NOTE: We can only look into at MOST 64 bits (a word) at any given time
        // therefore, we need to use a mask to filter the bits that we are interested in
        for (size_t i = 0; i < _occupied.size(); ++i)
        {
            const size_t remainingBits = totalCells - i * 64;

            const size_t validBits = std::min<size_t>(64, remainingBits); // grabs at MOST 64 bits

            // Create a mask based on the number of bits left
            const uint64_t validMask = (validBits == 64) ? ~uint64_t {0} : ((uint64_t {1} << validBits) - 1);

            freeCells += static_cast<size_t>(std::popcount(~_occupied[i] & validMask));
        }

        if (remainingArea > freeCells)
        {
            return false;
        }

        // Memoization
        const std::string key = MakeStateKey();

        if (_failed.contains(key))
        {
            return false;
        }

        // Select the uncovered cell with the fewest valid placements
        // This is an implementation of a heuristic called MRV (Minimum Remaining Values)
        size_t bestCell = totalCells;
        std::vector<PlacementRef> bestMoves;

        for (size_t cell = 0; cell < totalCells; ++cell)
        {
            if (_occupied[cell / 64] & (uint64_t {1} << (cell % 64)))
            {
                continue;
            }

            std::vector<PlacementRef> moves;

            for (const PlacementRef& ref : _byCell[cell])
            {
                if (_remaining.at(ref.shape) == 0)
                {
                    continue;
                }

                const Placement& placement = _placementGroups.at(ref.shape)[ref.placement];

                if (!Overlaps(placement, _occupied))
                {
                    moves.push_back(ref);
                }
            }

            // No present can cover this cell.
            // It must remain empty.
            if (moves.empty())
            {
                _occupied[cell / 64] |= uint64_t {1} << (cell % 64);

                const bool solved = Backtrack();

                _occupied[cell / 64] &= ~(uint64_t {1} << (cell % 64));

                if (solved)
                {
                    return true;
                }

                _failed.insert(key);
                return false;
            }

            if (bestCell == totalCells || moves.size() < bestMoves.size())
            {
                bestCell = cell;
                bestMoves = std::move(moves);
            }

            if (bestMoves.size() == 1)
            {
                break;
            }
        }

        if (bestCell == totalCells)
        {
            return true;
        }

        // Try every placement covering the selected cell
        for (const PlacementRef& ref : bestMoves)
        {
            const Placement& placement = _placementGroups.at(ref.shape)[ref.placement];

            --_remaining.at(ref.shape);

            ApplyPlacement(placement, _occupied);

            if (Backtrack())
            {
                return true;
            }

            RemovePlacement(placement, _occupied);

            ++_remaining.at(ref.shape);
        }

        // Also consider leaving the selected cell empty
        _occupied[bestCell / 64] |= uint64_t {1} << (bestCell % 64);

        if (Backtrack())
        {
            return true;
        }

        _occupied[bestCell / 64] &= ~(uint64_t {1} << (bestCell % 64));

        _failed.insert(key);

        return false;
    }

  private:
    /// @brief Reference to the region being solved.
    ///
    /// Provides the dimensions and required quantities of each shape.
    /// The referenced region must outlive this solver instance.
    const Region& _region;

    /// @brief Reference to the available placement groups.
    ///
    /// Maps each shape to the list of valid placements for that shape.
    /// The referenced placement groups must outlive this solver instance.
    const PlacementGroups& _placementGroups;

    /// @brief Bitset representing occupied and unavailable cells.
    ///
    /// Each bit corresponds to a cell in the region:
    /// - 0: The cell is available for placement.
    /// - 1: The cell is occupied or has been explicitly left empty.
    ///
    /// The vector uses 64-bit words to store the cell states efficiently.
    std::vector<uint64_t> _occupied;

    /// @brief Number of remaining presents required for each shape.
    ///
    /// Maps each shape identifier to the number of instances that still
    /// need to be placed. The count is decremented when a placement is
    /// applied and restored when backtracking.
    std::unordered_map<uint8_t, uint16_t> _remaining;

    /// @brief Reverse index mapping cells to placements that cover them.
    ///
    /// _byCell[i] represents the placement groups at cell i.
    std::vector<std::vector<PlacementRef>> _byCell;

    /// @brief Memoization cache containing previously failed search states.
    ///
    /// Stores serialized state keys representing configurations that have
    /// already been determined to have no valid solution. These states can
    /// be skipped when encountered again, avoiding redundant backtracking.
    std::unordered_set<std::string> _failed;
};

bool CanFit(const std::vector<const Shape*>& shapes, const Region& region)
{
    if (!CheckArea(shapes, region))
    {
        return false;
    }

    // Guaranteed valid constructive packing.
    if (CheckBlocks(region))
    {
        return true;
    }

    // Exact geometric packing for undecided cases.
    const PlacementGroups placements = GeneratePlacements(shapes, region);

    ExactSolver solver(region, placements);

    return solver.Solve();
}

} // namespace

uint64_t SolvePartOne(std::istream& input)
{
    auto [shapeMap, regions] = ParseShapesAndRegions(input);

    std::vector<const Shape*> shapes;

    shapes.reserve(shapeMap.size());

    for (size_t i = 0; i < shapeMap.size(); ++i)
    {
        auto it = shapeMap.find(static_cast<uint8_t>(i));

        if (it == shapeMap.end())
        {
            return 0;
        }

        shapes.push_back(&it->second);
    }

    return static_cast<uint64_t>(std::ranges::count_if(regions, [&](const Region& region) { return CanFit(shapes, region); }));
}
