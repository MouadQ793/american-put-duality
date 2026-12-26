//
// Created by mouad-sehli on 12/25/26.
//

#pragma once
#include <algorithm>
#include <cmath>

struct Option {
    double stockInit {0.0};
    double strike {0.0};
    double r {0.0};
    double sigma {0.0};
    double maturity {0.0};
    int m {0}; // number of exercise dates
};

struct Asset {
    double price {0.0};
};

struct Result {
    double price {0.0};
    double stdError {0.0};
};

inline double PayOff(double K, double price) {
    return std::max(K-price, 0.0);
}

inline double discount (const Option& option, int date) {
    return std::exp(- option.r * date * option.maturity / option.m);
};

inline Result PriceStdErr (double sum, double sumsquares, int n) {
    double price  {sum / n};
    double variance{sumsquares/ n - price * price};
    return {price, std::sqrt(variance/n) };
}