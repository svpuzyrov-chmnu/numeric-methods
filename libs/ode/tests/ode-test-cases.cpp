#include "ode-test-cases.hpp"
#include <cmath>

namespace numeric::ode::testing
{
    std::vector<TestOdeScope> generate_test_cases()
    {
        static const std::vector<TestOdeScope> test_cases {
            {
                "dy/dx = 1, y(0) = 0, exact solution: y(x) = x",
                [](double x, const State& y) -> State
                {
                    return {1.0};
                },
                0.0,
                10.0,
                0.01,
                {0.0},
                [](double x) { return x; }
            },
            {
                "dy/dx = -y, y(0) = 1, exact solution: y(x) = e^(-x)",
                [](double x, const State& y) -> State
                {
                    return {-y[0]};
                },
                0.0,
                10.0,
                0.001,
                {1.0},
                [](double x) { return std::exp(-x); }
            },
            {
                "dy/dx = y, y(0) = 1, exact solution: y(x) = e^(x)",
                [](double x, const State& y) -> State
                {
                    return {y[0]};
                },
                0.0,
                5.0,
                1e-5,
                {1.0},
                [](double x) { return std::exp(x); }
            },
            /*
                 * Exact solution by Bernoulli method
                 * y'=2y-x^2, y(0)=2
                 * y=uv, y'=u'v+uv'
                 * 2uv-x^2= u'v+uv'
                 * u'v+uv'-2uv=-x^2
                 * u'v+u(v'-2v)=-x^2
                 * v'-2v=0, v=e^(2x)
                 * u'v=-x^2, u'=-x^2/v=-x^2/e^(2x)=-x^2*(e^(-2x))
                 * u=1/2 ∫x^2 d(e^(-2x))=1/2(x^2*e^(-2x) - 2∫xe^(-2x)dx)
                 * -2∫xe^(-2x)dx=∫x d(e^(-2x))= xe^(-2x) - ∫e^(-2x)dx=xe^(-2x)+1/2e^(-2x)
                 * u=1/2(x^2*e^(-2x) + xe^(-2x)+1/2e^(-2x))=1/2(x^2+x+1/2)*e^(-2x) + C
                 * y=uv=(1/2(x^2+x+1/2)*e^(-2x) + C)*e^(2x)=1/2(x^2+x+1/2)+Ce^(2x)
                 * y(0)=1/4+C=2, C=7/4
                 * y=x^2/2+x/2+1/4+7/4*e^(2x)
                 * y=1/2(x^2+x+1/2+7/2*e^(2x))
                 */
            {
                "dy/dx = 2y-x^2, y(0) = 2, exact solution: y(x) = 1/2(x^2+x+1/2+7/2*e^(2x))",
                [](double x, const State& y) -> State
                {
                    return {2 * y[0] - x * x};
                },
                0.0,
                2.0,
                1e-6,
                {2.0},
                [](double x) { return 0.5 * (x * x + x + 0.5 + 3.5 * std::exp(2 * x)); }
            },
            {
                "y''-2y'+4y=2cos(2x), y(0)=1, y'(0)=0, exact solution: y(x)=exp(x)cos(√3x)-0.5sin(2x)",
                [](double t, const State& y) -> State
                {
                    return {y[1], 2 * y[1] - 4 * y[0] + 2 * std::cos(2 * t)};
                },
                0.0,
                5.0,
                1e-5,
                {1.0, 0.0},
                [](double x) { return std::exp(x) * std::cos(std::sqrt(3) * x) - 0.5 * std::sin(2 * x); }
            },
            {
                "2y''-y'+y=x*cos(2x), y(0)=0.5, y'(0)=1, exact solution: y = exp(0.25 * x) * ((3167.0 / 5618.0) * cos((sqrt(7.0) / 4.0) * x) + ((2295.0 * sqrt(7.0)) / 5618.0) * sin((sqrt(7.0) / 4.0) * x)) - ((7.0 / 53.0) * x + 179.0 / 2809.0) * cos(2.0 * x) + ((-2.0 / 53.0) * x + 388.0 / 2809.0) * sin(2.0 * x);",
                [](double t, const State& y) -> State {
                    return {y[1], 0.5*(y[1] - y[0] + t * std::cos(2*t))};
                },
                0.0,
                5.0,
                1e-4,
                {0.5, 1.0},
                [](double x) { return std::exp(0.25 * x) * ((3167.0 / 5618.0) * std::cos((sqrt(7.0) / 4.0) * x) + ((2295.0 * std::sqrt(7.0)) / 5618.0) * std::sin((sqrt(7.0) / 4.0) * x)) - ((7.0 / 53.0) * x + 179.0 / 2809.0) * std::cos(2.0 * x) + ((-2.0 / 53.0) * x + 388.0 / 2809.0) * std::sin(2.0 * x); }
            }
        };

        return test_cases;
    }
}
