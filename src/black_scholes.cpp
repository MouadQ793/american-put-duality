//
// Black-Scholes closed form for the European put
//

#include "black_scholes.h"

#include <cmath>

// standard normal cumulative distribution function, N(x) = erfc(-x / sqrt(2)) / 2
double NormalCdf(double x) {
    return 0.5 * std::erfc(-x / std::sqrt(2.0));
}

// P = K exp(-rT) N(-d2) - S0 N(-d1)
double BlackScholesPut(const Option& option) {
    double S0 {option.stockInit};
    double K {option.strike};
    double T {option.maturity};
    double volSqrtT {option.sigma * std::sqrt(T)};

    double d1 {(std::log(S0 / K) + (option.r + option.sigma * option.sigma / 2) * T) / volSqrtT};
    double d2 {d1 - volSqrtT};

    return K * std::exp(- option.r * T) * NormalCdf(-d2) - S0 * NormalCdf(-d1);
}
