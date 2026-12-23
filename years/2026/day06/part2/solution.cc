#include "solution.hpp"

#include <Eigen/Dense>
#include <array>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <unordered_map>
#include <unordered_set>
#include <vector>

/// @brief Maps a 2D point from an affine coordinate space into real-world coordinates using three corresponding reference points.
///
/// Constructs a 2D affine transformation matrix from two sets of three corresponding reference vertices.
/// Using homogeneous coordinates, the transformation matrix $T$ is solved directly via:
///
/// $$T = W \cdot A^{-1}$$
///
/// where $A$ and $W$ are $3 \times 3$ matrices whose columns are the homogeneous coordinates $(x, y, 1)^T$ of the affine and world reference points,
/// respectively. The input point is then projected by $T$ and rounded to the nearest non-negative integer grid index.
///
/// @param worldRefPts  Three reference points in real-world space.
/// @param affineRefPts Three corresponding reference points in the affine space.
/// @param pt           Input point in affine space to transform.
/// @return Rounded non-negative index coordinates in world space.
/// @throws std::runtime_error If the affine reference points are collinear or produce a singular matrix.
/// @throws std::out_of_range If a transformed coordinate is non-finite, negative, or exceeds std::size_t max.
Point FindRealCoordinate(const std::array<Point, 3>& worldRefPts, const std::array<Point, 3>& affineRefPts, const Point& pt)
{
    // Build homogeneous coordinate matrices (points stored as columns).
    Eigen::Matrix3d affineM;
    Eigen::Matrix3d worldM;

    for (int i = 0; i < 3; ++i)
    {
        affineM(0, i) = affineRefPts[i].x;
        affineM(1, i) = affineRefPts[i].y;
        affineM(2, i) = 1.0;

        worldM(0, i) = worldRefPts[i].x;
        worldM(1, i) = worldRefPts[i].y;
        worldM(2, i) = 1.0;
    }

    // Calculate the affine transformation (from affinity to real world)
    Eigen::FullPivLU<Eigen::Matrix3d> lu(affineM);
    if (!lu.isInvertible())
    {
        throw std::runtime_error("Affinity reference points are collinear or degenerate.");
    }
    Eigen::Matrix3d T = worldM * lu.inverse();

    // Transform affinity point into real-world coordinates.
    Eigen::Vector3d p(pt.x, pt.y, 1.0);
    Eigen::Vector3d result = T * p;

    auto toSizeT = [](double value) -> std::size_t {
        if (!std::isfinite(value) || value < 0.0 || value > static_cast<double>(std::numeric_limits<std::size_t>::max()))
        {
            throw std::out_of_range("Transformed coordinate is out of range.");
        }

        return static_cast<std::size_t>(std::round(value));
    };

    return {toSizeT(result.x()), toSizeT(result.y())};
}
Point SolvePartTwo(std::istream& input, const std::array<Point, 3>& knowns, size_t target)
{
    std::unordered_map<size_t, std::vector<size_t>> map = GenerateMap(input);

    // Make the graph undirected
    std::unordered_map<size_t, std::unordered_set<size_t>> graph = GenerateAdjacenyGraph(map);

    const size_t N = graph.size();
    const std::size_t sqrtN = static_cast<std::size_t>(std::llround(std::sqrt(static_cast<double>(N))));
    if (sqrtN * sqrtN != N)
    {
        throw std::invalid_argument("The size of the graph must be a perfect square");
    }

    // Find any corner node (degree of 2)
    size_t startCornerIdx = 0;
    for (const auto& [u, neighbours] : graph)
    {
        if (neighbours.size() == 2)
        {
            startCornerIdx = u;
            break;
        }
    }

    std::vector<std::vector<size_t>> affineMap(sqrtN, std::vector<size_t>(sqrtN));
    std::unordered_set<size_t> visited;

    affineMap[0][0] = startCornerIdx;
    visited.insert(startCornerIdx);

    // Pick any neighbour of start corner node
    // and put it in the same row to the right of the corner
    size_t nextIdx = *graph[startCornerIdx].begin();
    affineMap[0][1] = nextIdx;
    visited.insert(nextIdx);

    // Fill the 0th row
    for (size_t i = 2; i < sqrtN; ++i)
    {
        // The node to the left of the current position
        size_t prev = affineMap[0][i - 1];

        // Loop through all neighbours of the node to the left
        // and grab the first node that is on the boundary (degree of 2 and 3)
        for (size_t neighbour : graph[prev])
        {
            if (!visited.count(neighbour) && (graph[neighbour].size() == 2 || graph[neighbour].size() == 3))
            {
                affineMap[0][i] = neighbour;
                visited.insert(neighbour);
                break;
            }
        }
    }

    // Fill the rest of the rows
    for (size_t row = 1; row < sqrtN; ++row)
    {
        for (size_t col = 0; col < sqrtN; ++col)
        {
            size_t above = affineMap[row - 1][col];
            for (size_t neighbour : graph[above])
            {
                if (!visited.count(neighbour))
                {
                    affineMap[row][col] = neighbour;
                    visited.insert(neighbour);
                    break;
                }
            }
        }
    }

    // Record the ID of each node on the affine map
    std::unordered_map<size_t, Point> pts;
    for (size_t row = 0; row < sqrtN; ++row)
    {
        for (size_t col = 0; col < sqrtN; ++col)
        {
            pts[affineMap[row][col]] = {row, col};
        }
    }

    std::array<Point, 3> affinity {pts[1], pts[2], pts[3]};

    return FindRealCoordinate(knowns, affinity, pts[target]);
}
