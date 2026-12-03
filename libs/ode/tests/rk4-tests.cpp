#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>
#include <catch2/generators/catch_generators_range.hpp>
#include "ode.hpp"
#include "ode-test-cases.hpp"

#include <array>
#include <cmath>
#include <stdexcept>
#include <vector>

using namespace numeric::ode;

TEST_CASE("Solve simple ODEs with RK4 method")
{
    const auto scope = GENERATE(from_range(testing::generate_test_cases()));

    DYNAMIC_SECTION(scope.title)
    {
        auto scp = scope;
        scp.step_factor(10);

        const auto& resolver = OdeSystemOneSolver{scp};

        const auto result = resolver.solve(OdeSystemOneSolver::Method::RK4);

        REQUIRE_FALSE(result.empty());

        for (const auto& [x, y] : result)
        {
            REQUIRE(std::isfinite(y[0]));

            REQUIRE(y[0] == Catch::Approx(scp.etalon(x)).margin(1e-5));
        }
    }
}
