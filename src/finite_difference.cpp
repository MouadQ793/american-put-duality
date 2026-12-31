//
// Put price by finite differences on the Black-Scholes PDE in log-price (Crank-Nicolson)
//

#include "finite_difference.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <vector>

// solves the tridiagonal system
std::vector<double> solveTridiagonal(const std::vector<double>& lower, std::vector<double> diag, const std::vector<double>& upper, std::vector<double> rhs) {
    int n = static_cast<int>(diag.size());

    // forward elimination of the lower diagonal
    for (int i = 1; i < n; ++i) {
        double factor {lower[i] / diag[i - 1]};
        diag[i] = diag[i] - factor * upper[i - 1];
        rhs[i] = rhs[i] - factor * rhs[i - 1];
    }

    // back substitution
    std::vector<double> u(n, 0.0);
    u[n - 1] = rhs[n - 1] / diag[n - 1];
    for (int i = n - 2; i >= 0; --i) {
        u[i] = (rhs[i] - upper[i] * u[i + 1]) / diag[i];
    }
    return u;
}

// u(theta, x) = put price with time to maturity theta and log-price x = ln(S)

double FiniteDifferencePut(const Option& option, int nbrSpace, int nbrTime, Exercise exercise) {
    if (nbrSpace % 2 != 0) throw std::invalid_argument("FiniteDifferencePut : nbrSpace must be even so that S0 is a grid point");
    if (exercise == Exercise::Bermudan and nbrTime % option.m != 0) throw std::invalid_argument("FiniteDifferencePut : nbrTime must be a multiple of m for the bermudan put");

    double K {option.strike};
    double sigma2 {option.sigma * option.sigma};
    double mu {option.r - sigma2 / 2};

    // log-price grid centered on ln(S0), 6 standard deviations on each side
    double halfWidth {6.0 * option.sigma * std::sqrt(option.maturity)};
    double xMin {std::log(option.stockInit) - halfWidth};
    double h {2 * halfWidth / nbrSpace};
    double dt {option.maturity / nbrTime};

    std::vector<double> S(nbrSpace + 1);
    std::vector<double> payoff(nbrSpace + 1);
    for (int i = 0; i <= nbrSpace; ++i) {
        S[i] = std::exp(xMin + i * h);
        payoff[i] = PayOff(K, S[i]);
    }
    std::vector<double> u {payoff}; // value at maturity (theta = 0)

    // discrete operator: (A u)_i = a u_{i-1} + b u_i + c u_{i+1}
    double a {sigma2 / (2 * h * h) - mu / (2 * h)};
    double b {- sigma2 / (h * h) - option.r};
    double c {sigma2 / (2 * h * h) + mu / (2 * h)};

    // Crank-Nicolson: (I - dt/2 A) u_new = (I + dt/2 A) u_old, unknowns u_1 .. u_{nbrSpace-1}
    int n {nbrSpace - 1};
    std::vector<double> lower(n, - dt / 2 * a);
    std::vector<double> diag(n, 1 - dt / 2 * b);
    std::vector<double> upper(n, - dt / 2 * c);

    int stepsPerDate {nbrTime / option.m}; // time steps between two exercise dates

    for (int k = 1; k <= nbrTime; ++k) {
        double theta {k * dt};

        // boundary values: deep in the money and deep out of the money
        double left {K * std::exp(- option.r * theta) - S[0]};
        if (exercise != Exercise::European) left = K - S[0];
        double right {0.0};

        std::vector<double> rhs(n);
        for (int i = 1; i < nbrSpace; ++i) {
            rhs[i - 1] = dt / 2 * a * u[i - 1] + (1 + dt / 2 * b) * u[i] + dt / 2 * c * u[i + 1];
        }
        rhs[0] += dt / 2 * a * left;
        rhs[n - 1] += dt / 2 * c * right;

        std::vector<double> interior {solveTridiagonal(lower, diag, upper, rhs)};
        u[0] = left;
        u[nbrSpace] = right;
        for (int i = 1; i < nbrSpace; ++i) u[i] = interior[i - 1];

        // early exercise constraint u >= payoff
        // bermudan: theta = T - t_j for j = m-1, ..., 1 (no exercise at t_0)
        bool canExercise {exercise == Exercise::American
                          or (exercise == Exercise::Bermudan and k % stepsPerDate == 0 and k < nbrTime)};
        if (canExercise) {
            for (int i = 0; i <= nbrSpace; ++i) u[i] = std::max(u[i], payoff[i]);
        }
    }

    return u[nbrSpace / 2]; // S0 is the middle of the grid
}
