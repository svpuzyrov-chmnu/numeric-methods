#include "ode.hpp"
#include <map>
#include <cmath>
#include <stdexcept>

namespace numeric::ode
{
    using core::State;
    using core::OdeSolution;
    using core::OdeStepResult;
    using core::VectorFunction;
    using core::ScalarFunction;

    static std::map<OdeSystemOneSolver::Method, OdeStepFunction> ode_step_function_map = {
        {OdeSystemOneSolver::Method::EULER, euler},
        {OdeSystemOneSolver::Method::RK2, rk2},
        {OdeSystemOneSolver::Method::HEUN, heun},
        {OdeSystemOneSolver::Method::RK4, rk4}
    };

    OdeSolution OdeSystemOneSolver::solve(Method method) const
    {
        OdeSolution result;

        double x = scope_.start;

        State y = scope_.init_state;

        result.push_back({x, y});

        const auto step_function = ode_step_function_map.at(method);

        while (x < scope_.end)
        {
            const double h = std::min(scope_.step, scope_.end - x);

            const double next_x = std::min(x + h, scope_.end);

            if (next_x <= x)
            {
                throw std::runtime_error(
                    "Integration step is too small"
                );
            }

            y = step_function(scope_.rhs, x, y, next_x - x);

            x = next_x;

            result.push_back({x, y});
        }

        return result;
    }

    void OdeSystemOneSolver::validate() const
    {
        if (!scope_.rhs)
        {
            throw std::invalid_argument(
                "RHS function is not defined"
            );
        }

        if (!std::isfinite(scope_.start) ||
            !std::isfinite(scope_.end) ||
            !std::isfinite(scope_.step))
        {
            throw std::invalid_argument(
                "Integration parameters must be finite"
            );
        }

        if (scope_.step <= 0)
            throw std::invalid_argument("Step must be positive");

        if (scope_.end <= scope_.start)
            throw std::invalid_argument("End must be greater than start");

        if (scope_.init_state.empty())
            throw std::invalid_argument("Initial state must not be empty");
    }

    State euler(const VectorFunction& f, double x, const State& y, double h)
    {
        core::validate(y, h);

        return core::next_state(y, core::eval(f, x, y), h);
    }

    State rk2(const VectorFunction& f, double x, const State& y, double h)
    {
        core::validate(y, h);

        const auto& k1 = core::eval(f, x, y);

        const auto& k2 = core::eval(f, x + h / 2, core::next_state(y, k1, h / 2));

        return core::next_state(y, k2, h);
    }

    State heun(const VectorFunction& f, double x, const State& y, double h)
    {
        core::validate(y, h);

        const auto k1 = core::eval(f, x, y);

        const auto k2 = core::eval(f, x + h, core::next_state(y, k1, h));

        auto result = y;

        for (size_t i = 0; i < y.size(); ++i)
            result[i] += h * (k1[i] + k2[i]) / 2;

        return result;
    }

    State rk4(const VectorFunction& f, double t, const State& y, double h)
    {
        core::validate(y, h);

        const auto k1 = core::eval(f, t, y);

        const auto k2 = core::eval(f, t + h / 2, core::next_state(y, k1, h / 2));

        const auto k3 = core::eval(f, t + h / 2, core::next_state(y, k2, h / 2));

        const auto k4 = core::eval(f, t + h, core::next_state(y, k3, h));

        auto result = y;

        for (size_t i = 0; i < y.size(); ++i)
        {
            auto delta = (k1[i] + 2 * k2[i] + 2 * k3[i] + k4[i]);

            result[i] += h * delta / 6;
        }

        return result;
    }

    State ab2(const State& yn, const State& fn, const State& fn1, double h)
    {
        core::validate(yn, h);

        if (yn.size() != fn.size() || yn.size() != fn1.size())
            throw std::invalid_argument("Dimension mismatch");

        State next = yn;

        for (size_t i = 0; i < yn.size(); ++i)
            next[i] += h * (3 * fn[i] - fn1[i]) / 2;

        return next;
    }

    State ab4(const State& yn, const State& fn, const State& fn1,
              const State& fn2, const State& fn3, double h)
    {
        core::validate(yn, h);

        if (yn.size() != fn.size() || yn.size() != fn1.size()
            || yn.size() != fn2.size() || yn.size() != fn3.size())
            throw std::invalid_argument("Dimension mismatch");

        State next = yn;

        for (size_t i = 0; i < yn.size(); ++i)
        {
            const auto& delta = 55 * fn[i] - 59 * fn1[i] + 37 * fn2[i] - 9 * fn3[i];
            next[i] += h * delta / 24;
        }

        return next;
    }

    State pece2(const VectorFunction& f, double t, const State& yn,
                const State& fn, const State& fn1, double h)
    {
        const State& predicted = ab2(yn, fn, fn1, h);

        const State& fp = core::eval(f, t + h, predicted);

        State corrected = yn;

        for (size_t i = 0; i < yn.size(); ++i)
            corrected[i] += h * (fn[i] + fp[i]) / 2;

        return corrected;
    }

    static double newton(const std::function<double(double)>& g, double z, double tol = 1e-12, int maxIter = 30)
    {
        for (int k = 0; k < maxIter; ++k)
        {
            double gz = g(z);
            if (!std::isfinite(gz))
                throw std::runtime_error(
                    "Non-finite residual"
                );
            if (std::abs(gz) <= tol)
                return z;
            double eps = 1e-7 * (1.0 + std::abs(z));
            double dg = (g(z + eps) - g(z - eps)) / (2 * eps);
            if (!std::isfinite(dg) || std::abs(dg) < 1e-14)

                throw std::runtime_error(
                    "Singular Newton derivative"
                );

            z -= gz / dg;
        }
        throw std::runtime_error("Newton did not converge");
    }

    double implicit_euler(const ScalarFunction& f, double t, double y, double h)
    {
        if (!std::isfinite(h) || h <= 0)
            throw std::invalid_argument("Invalid step");

        auto g = [&](double z) { return z - y - h * f(t + h, z); };

        return newton(g, y + h * f(t, y));
    }

    double am2(const ScalarFunction& f, double t, double y, double h)
    {
        if (!std::isfinite(h) || h <= 0)
            throw std::invalid_argument("Invalid step");
        auto g = [&](double z)
        {
            return z - y - h * (f(t, y) + f(t + h, z)) / 2;
        };
        return newton(g, y + h * f(t, y));
    }
}
