//
// Created by mouad-sehli on 12/26/26.
//

#pragma once
#include <random>

#include "params.h"
#include <vector>

std::vector<std::vector<double>> rule(const Option& option, int numberPaths, int nbrFunc, std::mt19937_64& gen);
bool execute(const Option& option,const std::vector<std::vector<double>>& rule, int date, double price);
Result lowBound(const Option& option, const std::vector<std::vector<double>>& rule, int numberPaths, std::mt19937_64& gen);
