//
// Created by mouad-sehli on 12/26/26.
//

#include "dual_tau.h"

#include <vector>
#include <random>
#include <algorithm>
#include <optional>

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



Result dual_tau(const Option& option,const std::vector<std::vector<double>>& rule, int numberPaths, int numberSubPaths, std::mt19937_64& gen) {

    double sum{0.0};
    double sumsquares{0.0};

    for (int p = 0; p < numberPaths; ++p) {

        double M{0.0};
        double best{-std::numeric_limits<double>::infinity()};

        std::vector<double> path{PricePath(option, gen, std::nullopt, 0)};
        Result Q_prev{};
        Q_prev = WaitingValueQ(option, rule, path[0], 0, numberSubPaths, gen);

        for (int date = 1; date <= option.m; ++date) {

            double h{discount(option, date) * PayOff(option.strike, path[date])};
            double value;

            Result Q{};
            if (date != option.m) {
                Q = WaitingValueQ(option, rule, path[date], date, numberSubPaths, gen);
            }

            if (date == option.m or execute(option, rule , date , path[date]) )  value = h;
            else value = Q.price;
            M = M + value - Q_prev.price;
            best = std::max(best, h - M);
            Q_prev = Q;
        }
    sum += best;
    sumsquares += best * best;
    }
    return PriceStdErr(sum, sumsquares, numberPaths);
}










