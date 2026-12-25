//
// Created by mouad-sehli on 12/25/26.
//

#include <iostream>

#include "params.h"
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
    std::cout << PayOff(10.5, 8) << std::endl;
    Option put {
         .stockInit {36.0},
         .strike {40.0},
         .r {0.06},
         .sigma {0.2},
         .maturity {1.0},
         .m {50}
    };
    put.m = 10;
    std::mt19937_64 rng{42};
    std::cout << PriceMove(put, 10.0, rng) << std::endl;
    Result EuropeanPut {EuropeanPutMC(put, 200000,rng)};
    Result EuropeanPut2 {EuropeanPutMC(put, 400000,rng)};
    std::cout << EuropeanPut.price << "  " << EuropeanPut.stdError << std::endl;
    std::cout << EuropeanPut2.price << "  " << EuropeanPut2.stdError << std::endl;
}
