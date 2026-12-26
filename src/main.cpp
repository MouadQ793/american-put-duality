//
// Created by mouad-sehli on 12/25/26.
//

#include <iostream>

#include "dual_tau.h"
#include "longstaff_shwartz.h"
#include "paths.h"

Result EuropeanPutMC (const Option& option, int n_paths, std::mt19937_64& rng) {

    double sumSquares{0.0};
    double sum{0.0};
    double discount{std::exp(- option.r * option.maturity)};
    for (int j = 0; j < n_paths; ++j) {
        double lastPrice {PricePath(option, rng,std::nullopt, 0).back()};
        double X { discount * PayOff(option.strike,lastPrice) };
        sum += X;
        sumSquares += X * X;
    }
    double putPrice {sum/n_paths};
    double variance {sumSquares / n_paths - putPrice * putPrice };
    double stdErr {std::sqrt(variance / n_paths)};
    return {putPrice, stdErr};
}


int main() {
    Option put {
         .stockInit {36.0},
         .strike {40.0},
         .r {0.06},
         .sigma {0.2},
         .maturity {1.0},
         .m {50}
    };
    std::mt19937_64 rng{42};

    for (double s0 : {36.0, 38.0, 40.0,42.0, 44.0}) {
        put.stockInit = s0;
        auto r = rule(put,50000,3,rng);
        Result low {lowBound(put,r,100000,rng)};
        Result up {dual_tau(put, r , 500, 100, rng)};
        std::cout << "S0 = " << s0
          << "   lower: " << low.price << " +/- " << low.stdError
          << "   upper: " << up.price << " +/- " << up.stdError
          << std::endl;
    }
}