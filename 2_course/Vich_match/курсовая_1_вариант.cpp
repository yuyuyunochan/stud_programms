#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
#include <algorithm>

using namespace std;

// Константы
const double ACCURACY = 1e-6;
const double INIT_STEP = 0.1;
const double START_X = 0.0;
const double END_X = 1.0;
const double TARGET_FINAL_Y = 2.718; // e^1

// Состояние системы: y и её производная
struct SystemState {
    double val;      // y
    double deriv;    // y'
};

// Правая часть уравнения y'' = exp(2x) + (y + y') / 2
SystemState equation(double x, SystemState s) {
    double dderiv = exp(2 * x) + (s.val + s.deriv) / 2;
    return {s.deriv, dderiv};
}

// Метод Рунге-Кутты второго порядка
SystemState step_rk2(double x, SystemState s, double h) {
    SystemState k1 = equation(x, s);
    SystemState k2 = equation(x + h, {s.val + h * k1.val, s.deriv + h * k1.deriv});
    return {
        s.val + h * (k1.val + k2.val) / 2,
        s.deriv + h * (k1.deriv + k2.deriv) / 2
    };
}

// Метод Рунге-Кутты четвертого порядка
SystemState step_rk4(double x, SystemState s, double h) {
    SystemState k1 = equation(x, s);
    SystemState k2 = equation(x + h/2, {s.val + h*k1.val/2, s.deriv + h*k1.deriv/2});
    SystemState k3 = equation(x + h/2, {s.val + h*k2.val/2, s.deriv + h*k2.deriv/2});
    SystemState k4 = equation(x + h, {s.val + h*k3.val, s.deriv + h*k3.deriv});

    return {
        s.val + h * (k1.val + 2*k2.val + 2*k3.val + k4.val) / 6,
        s.deriv + h * (k1.deriv + 2*k2.deriv + 2*k3.deriv + k4.deriv) / 6
    };
}

// Решение ОДУ двумя методами
pair<vector<pair<double, double>>, vector<pair<double, double>>> solve_ode(double init_deriv) {
    vector<pair<double, double>> rk2_sol, rk4_sol;
    SystemState state_rk2 = {1.0, init_deriv}; // y(0) = 1
    SystemState state_rk4 = {1.0, init_deriv};
    double x = START_X;
    double h = INIT_STEP;

    while (x <= END_X + ACCURACY) {
        rk2_sol.emplace_back(x, state_rk2.val);
        rk4_sol.emplace_back(x, state_rk4.val);

        state_rk2 = step_rk2(x, state_rk2, h);
        state_rk4 = step_rk4(x, state_rk4, h);
        x += h;
    }

    return {rk2_sol, rk4_sol};
}

// Метод стрельбы для подбора начального значения y'(0)
double find_initial_derivative() {
    double left = -10.0;
    double right = 10.0;
    const int MAX_ITER = 100;

    for (int iter = 0; iter < MAX_ITER; ++iter) {
        double mid = (left + right) / 2;
        auto [_, sol] = solve_ode(mid);
        double final_y = sol.back().second;

        if (abs(final_y - TARGET_FINAL_Y) < ACCURACY)
            break;

        if (final_y < TARGET_FINAL_Y)
            left = mid;
        else
            right = mid;
    }
    return (left + right) / 2;
}

// Получение значений в заданных точках
vector<double> get_values_at(const vector<pair<double, double>>& solution,
                             const vector<double>& points) {
    vector<double> result;
    for (double x : points) {
        auto it = find_if(solution.begin(), solution.end(),
                          [x](auto& p) { return abs(p.first - x) < ACCURACY; });
        result.push_back(it->second);
    }
    return result;
}

// Класс кубического сплайна
class CubicSpline {
    vector<double> knots_x, knots_y, b, c, d;

public:
    CubicSpline(const vector<double>& x, const vector<double>& y) : knots_x(x), knots_y(y) {
        size_t n = x.size();
        vector<double> h(n-1), alpha(n-1);
        b.resize(n); c.resize(n); d.resize(n);

        for (size_t i = 0; i < n-1; ++i)
            h[i] = x[i+1] - x[i];

        for (size_t i = 1; i < n-1; ++i)
            alpha[i] = 3*(y[i+1]-y[i])/h[i] - 3*(y[i]-y[i-1])/h[i-1];

        vector<double> l(n), mu(n), z(n);
        l[0] = 1; mu[0] = z[0] = 0;

        for (size_t i = 1; i < n-1; ++i) {
            l[i] = 2*(x[i+1]-x[i-1]) - h[i-1]*mu[i-1];
            mu[i] = h[i]/l[i];
            z[i] = (alpha[i] - h[i-1]*z[i-1])/l[i];
        }

        l[n-1] = 1; z[n-1] = 0; c[n-1] = 0;

        for (int i = n-2; i >= 0; --i) {
            c[i] = z[i] - mu[i]*c[i+1];
            b[i] = (y[i+1]-y[i])/h[i] - h[i]*(c[i+1]+2*c[i])/3;
            d[i] = (c[i+1]-c[i])/(3*h[i]);
        }
    }

    double interpolate(double xq) const {
        auto it = upper_bound(knots_x.begin(), knots_x.end(), xq);
        size_t i = max(int(it - knots_x.begin()) - 1, 0);
        double dx = xq - knots_x[i];
        return knots_y[i] + b[i]*dx + c[i]*dx*dx + d[i]*dx*dx*dx;
    }
};

int main() {
    // Подбор начального условия y'(0)
    double init_deriv = find_initial_derivative();

    // Решение ОДУ
    auto [sol_rk2, sol_rk4] = solve_ode(init_deriv);

    // Узлы интерполяции
    vector<double> interp_points = {0.0, 0.2, 0.4, 0.6, 0.8, 1.0};

    // Построение сплайнов
    CubicSpline spline_rk2(interp_points, get_values_at(sol_rk2, interp_points));
    CubicSpline spline_rk4(interp_points, get_values_at(sol_rk4, interp_points));

    // Вывод результата
    cout << "y(1) по RK4: " << sol_rk4.back().second << "\n";
    cout << fixed << setprecision(6);
    cout << "x\t\ty_RK2\t\ty_RK4\n";

    for (double x = 0.0; x <= 1.0; x += 0.1) {
        double y_rk2 = spline_rk2.interpolate(x);
        double y_rk4 = spline_rk4.interpolate(x);
        cout << x << "\t" << y_rk2 << "\t" << y_rk4 << "\n";
    }

    return 0;
}