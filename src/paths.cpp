//
// Created by mouad-sehli on 12/25/26.
//

#include "paths.h"
#include <random>
#include <cmath>
#include <optional>
#include <stdexcept>


double PriceMove(const Option& option, double price, std::mt19937_64& rng) {
    double step {option.maturity / option.m };
    std::normal_distribution<double> dist {0.0, 1};
    return price * std::exp(step * (option.r - option.sigma * option.sigma/2) + option.sigma * std::sqrt(step) * dist(rng));
}

std::vector<double> PricePath(const Option& option,std::mt19937_64& rng, std::optional<double> S0, int currentStep) {
    std::vector<double> path {};
    int steps{option.m - currentStep};
    path.reserve(steps + 1); // to prevent having to re allocate memory each step

    if (S0.has_value()) {
        path.push_back(S0.value());
    }
    else {
        path.push_back(option.stockInit);
        if (currentStep != 0) throw std::invalid_argument("Path starts from step " + std::to_string(currentStep) + " but no price was provided");
    }
    for (int j = 1 ; j <= steps ; ++j){
        path.push_back(PriceMove(option,path[j-1],rng));
    }
    return path;
    // note hamza : when working with subpath, path[0] = price at current step
};


