#include "solution.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <fmt/core.h>
#include <fmt/ranges.h>
#include <iostream>
#include <istream>
#include <iterator>
#include <optional>
#include <stdexcept>
#include <vector>

#include "manual.hpp"
#include "ortools/sat/cp_model.h"

namespace
{
    std::optional<int64_t> SolveMiniumPresses(const Manual& manual)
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

        // Each button can only be either switched on or off
        // Therefore each group can only be pressed or not pressed
        for (size_t i = 0; i < N; ++i)
        {
            x.push_back(model.NewIntVar(Domain(0, 1)));
        }

        // Each light needs to be in the final state
        // Loop through each light and see what variable can turn it on
        for (size_t j = 0; j < manual.lights.size(); ++j)
        {
            LinearExpr expr;
            int64_t btnCnt = 0;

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
                        ++btnCnt;
                        break;  // early returns since we found the light
                    }
                }
            }

            // If a button is pressed an even number of times,
            // it gets back to its original state
            // If a button is pressed an odd number of times,
            // it flips its original state
            // There are many groups and by pressing multiple groups of buttons
            // some buttons might change to a different state or maintain the same state
            // Therefore, we can write the equation as:
            // (x_2 + x_3 + x_4) mod 2 = 1
            // However, there is no 'mod' operation here, hence we need to create a new variable k
            // k can be any integer number ranges from 0 to btnCnt / 2

            IntVar k = model.NewIntVar(Domain(0, btnCnt / 2));

            expr -= 2 * k;

            model.AddEquality(expr, manual.lights[j]);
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

uint64_t SolvePartOne(std::istream& input)
{
    uint64_t ret = 0;

    std::vector<Manual> manuals = ParseManual(input);

    for (const Manual& manual : manuals)
    {
        auto result = SolveMiniumPresses(manual);

        if (!result)
        {
            throw std::runtime_error("Error");
        }

        // fmt::println("Cost: {}", *result);

        ret += *result;
    }

    return ret;
}
