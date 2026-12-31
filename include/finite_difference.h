//
// Put price by finite differences on the Black-Scholes PDE in log-price (Crank-Nicolson)
//

#pragma once
#include <vector>
#include "params.h"

// European: no early exercise, American: at every time step, Bermudan: only at the dates t_1..t_m
enum class Exercise { European, American, Bermudan };

std::vector<double> solveTridiagonal(const std::vector<double>& lower, std::vector<double> diag, const std::vector<double>& upper, std::vector<double> rhs);
double FiniteDifferencePut(const Option& option, int nbrSpace, int nbrTime, Exercise exercise);
