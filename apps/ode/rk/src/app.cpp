#include "app.hpp"
#include <iostream>
#include <cmath>
#include <functional>
#include <vector>
#include <string>
#include "ode.hpp"
#include "plotter.hpp"

namespace
{
    using numeric::ode::OdeSolutionScope;
    using numeric::ode::core::OdeStepResult;
    using numeric::ode::core::OdeSolution;
    using numeric::ode::OdeSystemOneSolver;

    struct AppOdeScope : OdeSolutionScope
    {
        std::string etalon_title;

        std::function<double(double)> etalon;
    };

    std::vector<AppOdeScope> make_scopes()
    {
        using numeric::ode::State;

        static const std::vector<AppOdeScope> scopes{
            {
                "dy/dx = 2y-x^2, y(0) = 2",
                [](double x, const State& y) -> State
                {
                    return {2 * y[0] - x * x};
                },
                0.0,
                5.0,
                0.01,
                {2.0},
                "y(x) = 1/2(x^2+x+1/2+7/2*e^(2x))",
                [](double x) { return 0.5 * (x * x + x + 0.5 + 3.5 * std::exp(2 * x)); }
            },
            {
                "d^2y/dx^2-2dy/dx+4y-2cos(2x)=0, y(0)=1, dy/dx(0)=0",
                [](double t, const State& y) -> State
                {
                    return {y[1], 2 * y[1] - 4 * y[0] + 2 * std::cos(2 * t)};
                },
                0.0,
                10.0,
                0.1,
                {1.0, 0.0},
                "y(x)=e^(x)cos(√3x)-sin(2x)/2",
                [](double x) { return std::exp(x) * std::cos(std::sqrt(3) * x) - 0.5 * std::sin(2 * x); }
            },
            {
                "2d^2y/dx^2-dy/dx+y=x*cos(2x), y(0)=0.5, dy/dx(0)=1",
                [](double t, const State& y) -> State
                {
                    return {y[1], 0.5 * (y[1] - y[0] + t * std::cos(2 * t))};
                },
                0.0,
                10.0,
                0.01,
                {0.5, 1.0},
                // "y(x) = exp(0.25 * x) * ((3167.0 / 5618.0) * cos((sqrt(7.0) / 4.0) * x) + ((2295.0 * sqrt(7.0)) / 5618.0) * sin((sqrt(7.0) / 4.0) * x)) - ((7.0 / 53.0) * x + 179.0 / 2809.0) * cos(2.0 * x) + ((-2.0 / 53.0) * x + 388.0 / 2809.0) * sin(2.0 * x)y = exp(0.25 * x) * ((3167.0 / 5618.0) * cos((sqrt(7.0) / 4.0) * x) + ((2295.0 * sqrt(7.0)) / 5618.0) * sin((sqrt(7.0) / 4.0) * x)) - ((7.0 / 53.0) * x + 179.0 / 2809.0) * cos(2.0 * x) + ((-2.0 / 53.0) * x + 388.0 / 2809.0) * sin(2.0 * x)",
                "y(x) = exp(0.25 * x) * ((3167.0 / 5618.0) * cos((sqrt(7.0) / 4.0) * x) + ((2295.0 * sqrt(7.0)) / 5618.0) ....",
                [](double x)
                {
                    return std::exp(0.25 * x) * ((3167.0 / 5618.0) * std::cos((sqrt(7.0) / 4.0) * x) + ((2295.0 *
                            std::sqrt(7.0)) / 5618.0) * std::sin((sqrt(7.0) / 4.0) * x)) - ((7.0 / 53.0) * x + 179.0 /
                            2809.0) *
                        std::cos(2.0 * x) + ((-2.0 / 53.0) * x + 388.0 / 2809.0) * std::sin(2.0 * x);
                }
            }
        };

        return scopes;
    }

    OdeSystemOneSolver::Method select_method()
    {
        using numeric::ode::OdeSystemOneSolver;

        std::cout << "Select method:" << std::endl;
        std::cout << "1. Euler" << std::endl;
        std::cout << "2. RK2" << std::endl;
        std::cout << "3. Heun" << std::endl;
        std::cout << "4. RK4" << std::endl;

        int choice = 0;

        while (true)
        {
            std::cout << "Enter your choice (1-4): ";
            std::cin >> choice;

            if (choice >= 1 && choice <= 4)
                break;

            std::cout << "Invalid choice. Please try again." << std::endl;
        }

        switch (choice)
        {
        case 1:
            return OdeSystemOneSolver::Method::EULER;
        case 2:
            return OdeSystemOneSolver::Method::RK2;
        case 3:
            return OdeSystemOneSolver::Method::HEUN;
        case 4:
            return OdeSystemOneSolver::Method::RK4;
        default:
            throw std::invalid_argument("Invalid choice");
        }
    }

    size_t select_scope(const std::vector<AppOdeScope>& scopes)
    {
        std::cout << "Select ODE scope:" << std::endl;

        for (size_t i = 0; i < scopes.size(); ++i)
        {
            std::cout << (i + 1) << ". " << scopes[i].title << std::endl;
        }

        size_t choice = 0;

        while (true)
        {
            std::cout << "Enter your choice (1-" << scopes.size() << "): ";
            std::cin >> choice;

            if (choice >= 1 && choice <= scopes.size())
                break;

            std::cout << "Invalid choice. Please try again." << std::endl;
        }

        return choice - 1;
    }

    plane2d::Point make_point(const OdeStepResult& step_result, size_t index)
    {
        return {step_result.x, step_result.state.at(index)};
    }

    plane2d::Points make_points(const OdeSolution& solution, size_t index)
    {
        plane2d::Points points;

        for (const auto& step_result : solution)
        {
            points.emplace_back(make_point(step_result, index));
        }

        return points;
    }
}

void process_ode_rk()
{
    using std::cout;
    using std::cin;
    using std::endl;

    using plane2d::Points;
    using plane2d::tabulate;
    using plot2d::Plot;
    using plot2d::Plotter;

    using numeric::ode::OdeSystemOneSolver;

    struct NamedPointSet
    {
        std::string title;
        Points points;
    };

    struct ChartPointSet
    {
        NamedPointSet solution;
        NamedPointSet derivative;
        NamedPointSet etalon;
    };

    const auto method = select_method();

    const auto& scopes = make_scopes();

    const auto scope_index = select_scope(scopes);

    const auto& scope = scopes.at(scope_index);

    const auto& resolver = OdeSystemOneSolver{scope};

    const auto& results = resolver.solve(method);

    Points solution_points = make_points(results, 0);

    Points derivative_points;

    if (results.at(0).state.size() > 1)
    {
        derivative_points = make_points(results, 1);
    }

    Points etalon_points;

    for (auto [x, state] : results)
    {
        etalon_points.emplace_back(x, scope.etalon(x));
    }

    std::vector<ChartPointSet> chart_points;

    chart_points.push_back({
        {scope.title, solution_points},
        {"Derivative", derivative_points},
        {scope.etalon_title, etalon_points}
    });

    Plot plot("ODE 2nd degree comparison with exact and RK2 solution");

    plot
        .set_labels("X", "Y")
        .set_grid_enabled(true);

    for (const auto& [solution, derivative, etalon] : chart_points)
    {
        plot
            .add_curve({etalon.points, etalon.title, plot2d::CurveStyle::Line, 1})
            .add_curve({solution.points, solution.title, plot2d::CurveStyle::Line, 1});

        if (!derivative.points.empty())
        {
            plot.add_curve({derivative.points, derivative.title, plot2d::CurveStyle::Line, 1});
        }
    }

    constexpr Plotter plotter;

    plotter.show(plot);
}
