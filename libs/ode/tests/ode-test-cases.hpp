#pragma once

#include "ode.hpp"
#include <vector>

namespace numeric::ode::testing
{
    using core::State;
    using core::VectorFunction;

    struct TestOdeScope: OdeSolutionScope
    {
        std::function<double(double)> etalon;
    };

    std::vector<TestOdeScope> generate_test_cases();
}
