//
// Created by mouad-sehli on 12/26/26.
//

#include "longstaff_shwartz.h"

#include "paths.h"
#include "regression.h"

std::vector<std::vector<double>> rule(const Option& option, int numberPaths, int nbrFunc, std::mt19937_64& gen) {

    std::vector<std::vector<double>> rule(option.m +1 );
    std::vector<std::vector<double>> paths;
    std::vector<double> payoffs;

    double discountFactor {discount(option,option.m)};
    // simulation n paths and computing maturity payoffs
    for (int j = 0; j < numberPaths; ++j) {
        std::vector<double> path{PricePath(option,gen,std::nullopt ,0)};
        paths.push_back(path);
        payoffs.push_back(PayOff(option.strike, path.back()) * discountFactor);
    }

    // linear reg, each time more than 50 points satisfy the conditions
    for (int j = option.m - 1 ; j > 0; --j) {

        discountFactor = discount(option, j);
        int counter {0};
        std::vector<double> x;
        std::vector<double> y;
        std::vector<int> positions;

        for (int p = 0; p < numberPaths; ++p) {
            if (paths[p][j] < option.strike ) { // check if ITM
                positions.push_back(p);
                counter += 1 ;
                x.push_back(paths[p][j] / option.strike);
                y.push_back(payoffs[p]);
            }
        }
        if (counter < 50) continue;
        else{
            rule[j] = linearReg(x, y, nbrFunc);
            for (int k = 0; k < static_cast<int>(positions.size()); ++k) {
                int pos {positions[k]};
                double waitingValue {evaluate(x[k], rule[j])};
                double exerciceNow {PayOff(option.strike , paths[pos][j]) * discountFactor};
                if (exerciceNow >= waitingValue) payoffs[pos] = exerciceNow;

            }
        }
    }

    return rule;
}


bool execute(const Option& option,const std::vector<std::vector<double>>& rule, int date, double price) {
    double payoff {PayOff(option.strike, price)};
    if (payoff == 0 ) return false;
    if (date == option.m) return true;
    if (rule[date].empty()) return false;

    double waiting {evaluate(price / option.strike, rule[date])};
    double discountFactor {discount(option,date)};

    return payoff * discountFactor >= waiting;

}

Result lowBound(const Option& option, const std::vector<std::vector<double>>& rule, int numberPaths, std::mt19937_64& gen) {

    double sum{0.0};
    double sumsquares{0.0};

    for (int p = 0; p < numberPaths; ++p) {
        double cashFlow {0.0};
        std::vector<double> path {PricePath(option,gen,std::nullopt ,0)};
        for (int k = 1; k <= option.m; ++k) {
            if (execute(option, rule, k, path[k])) {
                double discountFactor {discount(option,k)};
                cashFlow = discountFactor * PayOff(option.strike, path[k]);
                break;
            }
        }
        sum += cashFlow;
        sumsquares += cashFlow * cashFlow;
    }
    double price{sum/numberPaths};
    double Variance{sumsquares/ numberPaths - price * price};
    return {price, std::sqrt(Variance /numberPaths)};
}
