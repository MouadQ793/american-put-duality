//
// Created by mouad-sehli on 12/25/26.
//

#include <iostream>
#include <chrono>
#include "black_scholes.h"
#include "dual_tau.h"
#include "finite_difference.h"
#include "longstaff_shwartz.h"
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
    return PriceStdErr(sum, sumSquares, n_paths);
}

int main() {
    Option put {
        .stockInit {36.0},
        .strike {40.0},
        .r {0.06},
        .sigma {0.2},
        .maturity {1.0},
        .m {50}
    };
    std::mt19937_64 rng{42};

    // total time of dual_tau, in seconds
    std::chrono::duration<double> totalNoSkip {0.0};
    std::chrono::duration<double> totalSkip {0.0};

    for (double s0 : {36.0, 38.0, 40.0, 42.0, 44.0}) {
        put.stockInit = s0;

        // the same rule is used for both versions
        auto r = rule(put, 50000, 3, rng);
        Result low {lowBound(put, r, 100000, rng)};

        // original version: every date
        auto start = std::chrono::steady_clock::now();
        Result up {dual_tau(put, r, 500, 100, rng, false)};
        std::chrono::duration<double> timeNoSkip = std::chrono::steady_clock::now() - start;
        totalNoSkip += timeNoSkip;

        // improved version: only dates with a positive payoff, and maturity
        start = std::chrono::steady_clock::now();
        Result upSkip {dual_tau(put, r, 500, 100, rng, true)};
        std::chrono::duration<double> timeSkip = std::chrono::steady_clock::now() - start;
        totalSkip += timeSkip;

        std::cout << "S0 = " << s0 << "\n"
                  << "   lower:            " << low.price << " +/- " << low.stdError << "\n"
                  << "   upper, all dates: " << up.price << " +/- " << up.stdError
                  << "   (" << timeNoSkip.count() << " s)\n"
                  << "   upper, skipping:  " << upSkip.price << " +/- " << upSkip.stdError
                  << "   (" << timeSkip.count() << " s)" << std::endl;

        // European put, closed form 
        double european {BlackScholesPut(put)};
        std::cout << "   european (BS):    " << european << std::endl;

        // finite differences, Crank-Nicolson : 1000 space steps, 1000 time steps
        std::cout << "   european (FD):    " << FiniteDifferencePut(put, 1000, 1000, Exercise::European) << "\n"
                  << "   american (FD):    " << FiniteDifferencePut(put, 1000, 1000, Exercise::American) << "\n"
                  << "   bermudan (FD):    " << FiniteDifferencePut(put, 1000, 1000, Exercise::Bermudan) << std::endl;
    }

    std::cout << "\nTotal, all dates: " << totalNoSkip.count() << " s\n"
              << "Total, skipping:  " << totalSkip.count() << " s" << std::endl;
}