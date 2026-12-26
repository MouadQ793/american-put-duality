//
// Created by mouad-sehli on 12/26/26.
//

#pragma once
#include <vector>
#include <random>
#include "params.h"


Result WaitingValueQ(const Option& option, const std::vector<std::vector<double>>& rule, double startPrice,int startdate, int numberSubPaths, std::mt19937_64& gen);
Result dual_tau(const Option& option, const std::vector<std::vector<double>>& rule, int numberPaths, int numberSubPaths, std::mt19937_64& gen, bool skipDates);