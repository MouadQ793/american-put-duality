//
// Created by mouad-sehli on 12/26/26.
//

#include "../include/dual_tau.h"

#include <vector>
#include <random>

#include "longstaff_shwartz.h"
#include "params.h"
#include "paths.h"


Result WaitingValueQ(const Option& option, const std::vector<std::vector<double>>& rule, double startPrice,int startdate, int numberSubPaths, std::mt19937_64& gen) {
    double sum{0.0};
    double sumsquares{0.0};
    for (int k = 0; k < numberSubPaths; ++k) {

        double newprice {startPrice};
        int executedate{startdate};
        double payoff{0.0};

        for (int date = startdate + 1 ; date <= option.m; ++date) {
            newprice = PriceMove(option, newprice, gen);
            if (execute(option ,rule , date, newprice)) {
                 payoff = PayOff(option.strike, newprice) * discount(option, date);
                break ;
            }
        }

        sum += payoff;
        sumsquares += payoff * payoff ;
    }

    return PriceStdErr(sum, sumsquares, numberSubPaths);
}

