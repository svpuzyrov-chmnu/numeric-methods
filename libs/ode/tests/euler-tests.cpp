#include <catch2/catch_approx.hpp>
#include <catch2/generators/catch_generators.hpp>
#include <catch2/generators/catch_generators_range.hpp>
#include <catch2/catch_test_macros.hpp>

#include "ode.hpp"
#include "ode-test-cases.hpp"

#include <array>
#include <cmath>
#include <stdexcept>
#include <vector>

using namespace numeric::ode;

TEST_CASE("Solve simple ODEs with Euler method")
{
    const auto scope = GENERATE(from_range(testing::generate_test_cases()));

    DYNAMIC_SECTION(scope.title)
    {
        const auto& resolver = OdeSystemOneSolver{scope};

        const auto solution = resolver.solve(OdeSystemOneSolver::Method::EULER);;

        REQUIRE_FALSE(solution.empty());

        for (auto [x, state] : solution)
        {
            REQUIRE(std::isfinite(state.at(0)));

            REQUIRE(state.at(0) == Catch::Approx(scope.etalon(x)).margin(1e-2));
        }
    }
}
