#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>

using namespace std;

const double TOL = 1e-6;
const double STEP = 0.1;
const double X0 = 0.0;
const double XF = 1.0;

struct Values {
    double y_val;
    double dy_val;
};

Values compute_derivative(double x, Values vals) {
    double ddy = exp(2 * x) + (vals.y_val + vals.dy_val) / 2.0;
    return {vals.dy_val, ddy};
}

Values rk2_step(double x, Values vals, double h) {
    Values k1 = compute_derivative(x, vals);
    Values k2 = compute_derivative(x + h, {vals.y_val + h * k1.y_val, vals.dy_val + h * k1.dy_val});
    return {
        vals.y_val + h * (k1.y_val + k2.y_val) / 2.0,
        vals.dy_val + h * (k1.dy_val + k2.dy_val) / 2.0
    };
}

Values rk4_step(double x, Values vals, double h) {
    Values k1 = compute_derivative(x, vals);
    Values k2 = compute_derivative(x + h / 2.0, {vals.y_val + h * k1.y_val / 2.0, vals.dy_val + h * k1.dy_val / 2.0});
    Values k3 = compute_derivative(x + h / 2.0, {vals.y_val + h * k2.y_val / 2.0, vals.dy_val + h * k2.dy_val / 2.0});
    Values k4 = compute_derivative(x + h, {vals.y_val + h * k3.y_val, vals.dy_val + h * k3.dy_val});

    return {
        vals.y_val + h * (k1.y_val + 2.0 * k2.y_val + 2.0 * k3.y_val + k4.y_val) / 6.0,
        vals.dy_val + h * (k1.dy_val + 2.0 * k2.dy_val + 2.0 * k3.dy_val + k4.dy_val) / 6.0
    };
}

vector<pair<double, double>> solve_with_rk2() {
    vector<pair<double, double>> result;
    double x = X0;
    Values state = {1.0, 0.0};
    double h = STEP;

    while (x <= XF) {
        result.push_back({x, state.y_val});
        state = rk2_step(x, state, h); // Используем rk2_step
        x += h;
    }

    return result;
}

vector<pair<double, double>> solve_with_rk4() {
    vector<pair<double, double>> result;
    double x = X0;
    Values state = {1.0, 0.0};
    double h = STEP;

    while (x <= XF) {
        result.push_back({x, state.y_val});
        state = rk4_step(x, state, h); // Используем rk4_step
        x += h;
    }

    return result;
}

double interpolate_newton(const vector<pair<double, double>>& points, double x_target) {
    int n = points.size();
    vector<double> coeffs(n);

    for (int i = 0; i < n; ++i)
        coeffs[i] = points[i].second;

    for (int j = 1; j < n; ++j) {
        for (int i = n - 1; i >= j; --i) {
            coeffs[i] = (coeffs[i] - coeffs[i - 1]) / (points[i].first - points[i - j].first);
        }
    }

    double result = coeffs[n - 1];
    for (int i = n - 2; i >= 0; --i)
        result = result * (x_target - points[i].first) + coeffs[i];

    return result;
}

int main() {
    vector<pair<double, double>> sol_rk2 = solve_with_rk2();
    vector<pair<double, double>> sol_rk4 = solve_with_rk4();

    vector<pair<double, double>> interp_points_rk2 = {
        {0.0, 0.0}, {0.2, 0.0}, {0.4, 0.0}, {0.6, 0.0}, {0.8, 0.0}, {1.0, 0.0}
    };

    vector<pair<double, double>> interp_points_rk4 = interp_points_rk2;

    // Заполняем значениями из решения RK2
    for (auto& pt : interp_points_rk2) {
        for (const auto& val : sol_rk2) {
            if (fabs(val.first - pt.first) < TOL) {
                pt.second = val.second;
                break;
            }
        }
    }

    // Заполняем значениями из решения RK4
    for (auto& pt : interp_points_rk4) {
        for (const auto& val : sol_rk4) {
            if (fabs(val.first - pt.first) < TOL) {
                pt.second = val.second;
                break;
            }
        }
    }

    cout << fixed << setprecision(6);
    cout << "y(1) via RK4: " << sol_rk4.back().second << "\n";
    cout << "x\t\tRK2\t\tRK4\n";

    for (double x = 0.0; x <= 1.0; x += 0.1) {
        double y_rk2 = interpolate_newton(interp_points_rk2, x);
        double y_rk4 = interpolate_newton(interp_points_rk4, x);
        cout << x << "\t" << y_rk2 << "\t" << y_rk4 << "\n";
    }

    return 0;
}