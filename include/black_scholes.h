//
// Black-Scholes closed form for the European put
//

#pragma once
#include "params.h"

double NormalCdf(double x);
double BlackScholesPut(const Option& option);
