#pragma once

#include "ode-core.hpp"

#include <string>

namespace numeric::ode
{
    using core::State;
    using core::OdeSolution;
    using core::VectorFunction;
    using core::ScalarFunction;

    using OdeStepFunction = std::function<State(const VectorFunction&, double, const State&, double)>;

    struct OdeSolutionScope
    {
        std::string title;

        VectorFunction rhs;

        double start;

        double end;

        double step;

        State init_state;

        OdeSolutionScope& step_factor(double factor)
        {
            this->step *= factor;
            return *this;
        }
    };

    class OdeSystemOneSolver
    {
    public:
        enum class Method
        {
            EULER,
            RK2,
            HEUN,
            RK4
        };

        explicit OdeSystemOneSolver(const OdeSolutionScope& scope)
            : scope_(scope)
        {
            validate();
        }

        [[nodiscard]] const OdeSolutionScope& scope() const { return scope_; }

        [[nodiscard]] OdeSolution solve(Method method) const;
    private:
        void validate() const;

        const OdeSolutionScope& scope_;
    };

    State euler(const VectorFunction&, double, const State&, double);

    State rk2(const VectorFunction&, double, const State&, double);

    State heun(const VectorFunction&, double, const State&, double);

    State rk4(const VectorFunction&, double, const State&, double);

    State ab2(const State&, const State&, const State&, double);

    State ab4(const State&, const State&, const State&, const State&, const State&, double);

    State pece2(const VectorFunction&, double, const State&, const State&, const State&, double);

    double implicit_euler(const ScalarFunction&, double, double, double);

    double am2(const ScalarFunction&, double, double, double h);
}
