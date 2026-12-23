#include "solution.hpp"

#include <Eigen/Dense>
#include <cmath>
#include <fmt/ranges.h>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <unordered_map>
#include <vector>

#include "grid_geometry.hpp"
#include "placement_rules.hpp"

/// Solves a system of linear placement constraints and returns the position
/// of the requested target node.
Point SolveLinearSystem(const std::vector<PlacementRule>& rules, const std::string& target)
{
    std::unordered_map<std::string, Eigen::Index> name2Column;

    auto get_column = [&name2Column](const std::string& name) -> Eigen::Index {
        auto [it, _] = name2Column.try_emplace(name, name2Column.size());
        return it->second;
    };

    for (const PlacementRule& rule : rules)
    {
        // clang-format off
        std::visit(
        [&](const auto& r)
        {
            using T = std::decay_t<decltype(r)>;

            get_column(r.node);

            if constexpr (std::is_same_v<T, RelativePointRule>)
            {
                get_column(r.ref);
            }
            else if constexpr (std::is_same_v<T, MidPointRule>)
            {
                get_column(r.ref1);
                get_column(r.ref2);
            }
        }, rule);
        // clang-format on
    }

    const auto targetIt = name2Column.find(target);
    if (targetIt == name2Column.end())
    {
        throw std::runtime_error(fmt::format("Unknown variable '{}' not found in rules", target));
    }

    // This is a linear constraint problem
    // AP = B
    // where A is the constraint coefficient matrix (the rules)
    // P is the solution, and
    // B is the constraint value matrix

    const int32_t numOfEquations = rules.size();
    const int32_t numOfVariables = name2Column.size();

    Eigen::MatrixXd A(numOfEquations, numOfVariables);
    A.setZero();
    Eigen::MatrixXd B(numOfEquations, 2);
    B.setZero();

    for (int32_t row = 0; row < numOfEquations; ++row)
    {
        // clang-format off
        std::visit(
        [&](const auto& r)
        {
            using T = std::decay_t<decltype(r)>;

            if constexpr (std::is_same_v<T, AbsolutePointRule>)
            {
                // ABC is at 10606,13707
                A(row, get_column(r.node)) = 1.0f;
                B(row, 0) = r.x;
                B(row, 1) = r.y;
            }
            else if constexpr (std::is_same_v<T, RelativePointRule>)
            {
                // BCD is +17,-161 from ABC
                // e.g. ABC - BCD = (17, -161)
                A(row, get_column(r.node)) = 1.0f;
                A(row, get_column(r.ref)) = -1.0f;
                B(row, 0) = r.dx;
                B(row, 1) = r.dy;
            }
            else if constexpr (std::is_same_v<T, MidPointRule>)
            {
                // XYZ is between FGH and CDE
                // e.g., 0.5 * (FGH + CDE) = XYZ
                // e.g., 2 * XYZ - FGH - CDE = 0
                A(row, get_column(r.node)) = 2.0f;
                A(row, get_column(r.ref1)) = -1.0f;
                A(row, get_column(r.ref2))  = -1.0f;
            }
        }, rules[row]);
        // clang-format on
    }

    // Create a solver using orthogonal decomposition and use that to solve matrix P
    Eigen::CompleteOrthogonalDecomposition<Eigen::MatrixXd> solver(A);
    const Eigen::MatrixXd P = solver.solve(B);

    // Find the values of Px and Py
    int32_t targetCol = targetIt->second;
    int32_t targetX = std::llround(P(targetCol, 0));
    int32_t targetY = std::llround(P(targetCol, 1));

    return {targetX, targetY};
}

Point SolvePartTwo(std::istream& input)
{
    const std::string TARGET {"X"};
    const std::vector<PlacementRule> rules = ParseRules(input);

    return SolveLinearSystem(rules, TARGET);
}
