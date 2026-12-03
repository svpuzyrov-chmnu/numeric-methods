#include "ode-core.hpp"

#include <cmath>
#include <stdexcept>

namespace numeric::ode::core
{
    void validate(const State& y, double h)
    {
        if (y.empty() || !std::isfinite(h) || h <= 0)
            throw std::invalid_argument(
                "Invalid state or step"
            );

        for (double v : y)
            if (!std::isfinite(v))
                throw std::invalid_argument(
                    "Non-finite state"
                );
    }

    State next_state(const State& a, const State& b, double factor)
    {
        if (a.size() != b.size())
            throw std::invalid_argument("Dimension mismatch");

        State r= a;

        for (size_t i = 0; i < r.size(); ++i)
            r[i] += factor * b[i];

        return r;
    }

    State eval(const VectorFunction& f, double t, const State& y)
    {
        State k = f(t, y);

        if (k.size() != y.size())
            throw std::invalid_argument(
                "Derivative dimension mismatch"
            );

        for (double v : k)
            if (!std::isfinite(v))
                throw std::runtime_error("Non-finite derivative");

        return k;
    }
}