//
// Created by mouad-sehli on 12/25/26.
//

#pragma once
#include <cstdint>
#include <optional>
#include <random>
#include <vector>
#include "params.h"


double PriceMove(const Option& option,double price,std::mt19937_64& rng);

std::vector<double> PricePath(const Option& option,std::mt19937_64& rng, std::optional<double> S0, int currentStep);
