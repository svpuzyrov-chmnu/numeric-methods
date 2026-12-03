#pragma once

#include <vector>
#include <functional>

namespace numeric::ode::core
{
    using State = std::vector<double>;

    struct OdeStepResult
    {
        double x;
        State state;
    };

    using OdeSolution = std::vector<OdeStepResult>;

    using VectorFunction = std::function<State(double, const State&)>;

    using ScalarFunction = std::function<double(double,double)>;

    void validate(const State&, double);

    State next_state(const State& a, const State& b, double factor = 1.0);

    State eval(const VectorFunction&, double, const State&);
}
