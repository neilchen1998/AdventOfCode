#include "solution.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "manual.hpp"
#include "ortools/sat/cp_model.h"

namespace
{
/// @brief Solves the Joltage optimization problem using OR-Tools CP-SAT
///
/// @param manual The manual
/// @return The minimum number of presses if an optimal solution is found; otherwise std::nullopt
std::optional<int64_t> SolveMinimumJoltage(const Manual& manual)
{
    using namespace operations_research;
    using namespace operations_research::sat;

    // Create a CP-SAT (constraint-programming satisfactory) model
    operations_research::sat::CpModelBuilder model;

    const size_t N = manual.groups.size();

    // Create decision variables
    // x_i represents if group i gets pressed
    std::vector<operations_research::sat::IntVar> x;
    x.reserve(N);

    // Each button can NOT be pressed more than the its goal
    for (const auto& group : manual.groups)
    {
        int16_t upper = std::numeric_limits<int16_t>::max();

        for (int16_t idx : group)
        {
            upper = std::min(manual.values[idx], upper);
        }

        x.push_back(model.NewIntVar(Domain(0, upper)));
    }

    // Each light needs to be in the final state
    // Loop through each light and see what variable can turn it on
    for (size_t j = 0; j < manual.lights.size(); ++j)
    {
        LinearExpr expr;

        // Loop through each group
        for (size_t i = 0; i < N; ++i)
        {
            // Loop through each button
            for (auto idx : manual.groups[i])
            {
                // Check if this button affects the state of the current light
                if (idx == j)
                {
                    // Build the express here
                    // (x_2 + x_3 + x_4)
                    expr += x[i];
                    break; // early returns since we found the light
                }
            }
        }

        // We want the sum of those variables to match the goal
        // (x_2 + x_3 + x_4) = 12
        model.AddEquality(expr, manual.values[j]);
    }

    // Construct the objective expression
    // The expression is the sum of all presses
    LinearExpr objective;
    for (const auto& var : x)
    {
        objective += var;
    }

    // Minimize the total number of presses
    model.Minimize(objective);

    const CpSolverResponse response = Solve(model.Build());
    if (response.status() != CpSolverStatus::OPTIMAL)
    {
        return std::nullopt;
    }

    return static_cast<int64_t>(response.objective_value());
}
} // namespace

std::uint64_t SolvePartTwo(std::istream& input)
{
    uint64_t ret = 0;

    std::vector<Manual> manuals = ParseManual(input);

    for (const Manual& manual : manuals)
    {
        auto result = SolveMinimumJoltage(manual);

        if (!result)
        {
            throw std::runtime_error("Error");
        }

        // fmt::println("Cost: {}", *result);

        ret += *result;
    }

    return ret;
}
