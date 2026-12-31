# American put duality
Project done for the lecture Monte-Carlo and finite differences methods with applications to finance.

Pricing an American put in the Black-Scholes model with Monte Carlo, in C++20.

The price is trapped between two estimates:

- a **lower bound**, from the Longstaff-Schwartz exercise rule
- an **upper bound**, from the dual method of Andersen and Broadie (Dual-τ)

The option can be exercised at `m` equally spaced dates, not counting date 0.

## Build and run

Requires CMake 3.16 or later and a C++20 compiler. No external library is needed.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/american_put
```

Use Release mode: Debug is much slower.

## Files

| File | Content |
|---|---|
| `include/params.h` | Option parameters, payoff, discounting |
| `src/paths.cpp` | Simulation of the stock price, one step or a full path |
| `src/regression.cpp` | Polynomial least squares, with a Gaussian elimination solver |
| `src/longstaff_shwartz.cpp` | Exercise rule and lower bound |
| `src/dual_tau.cpp` | Upper bound with nested simulation |
| `src/main.cpp` | Runs the test cases and prints the results |

Each `.cpp` file except `main.cpp` has its header in `include/`.

## Method

**1. Exercise rule.** Paths are simulated, then processed backward from maturity. At each date, the value of waiting is estimated by regressing the future cash flows on 1, x, x², with x = S/K, using in-the-money paths only. The holder exercises when the payoff is at least this value. If fewer than 50 paths are in the money, the rule does not exercise at that date.

**2. Lower bound.** The rule is applied to new, independent paths. Since it is not perfect, the average payoff is at most the true price.

**3. Upper bound.** For any martingale M starting at 0, the average of max(discounted payoff − M) over the exercise dates is at least the true price. M is built from the exercise rule: at each date, subpaths estimate the value of waiting. Noise in the subpaths pushes the bound up, so it gets tighter as their number grows.

**4. Skipping dates.** Nobody exercises when the payoff is 0, so these dates can be left out of the maximum, except maturity. Their subpaths are not needed either, because the estimate cancels out at the next date. This is the `skipdates` option of `dual_tau`.

## Results

K = 40, r = 6%, σ = 20%, T = 1 year, m = 50, seed 42. The rule uses 50,000 paths and 3 basis functions, the lower bound 100,000 paths, and the upper bound 500 paths with 100 subpaths per date. Standard errors are in brackets.

| S₀ | Lower bound | Upper bound, all dates | Upper bound, skipping |
|---|---|---|---|
| 36 | 4.465 (0.009) | 4.722 (0.016) | 4.699 (0.018) |
| 38 | 3.237 (0.010) | 3.430 (0.016) | 3.419 (0.017) |
| 40 | 2.297 (0.009) | 2.421 (0.014) | 2.414 (0.015) |
| 42 | 1.607 (0.008) | 1.684 (0.013) | 1.686 (0.012) |
| 44 | 1.109 (0.007) | 1.132 (0.010) | 1.153 (0.010) |

Computing time of the upper bound:

| S₀ | All dates | Skipping | Speed-up |
|---|---|---|---|
| 36 | 1.88 s | 1.41 s | 1.3× |
| 38 | 2.20 s | 1.37 s | 1.6× |
| 40 | 2.28 s | 1.04 s | 2.2× |
| 42 | 2.45 s | 0.68 s | 3.6× |
| 44 | 2.39 s | 0.39 s | 6.1× |
| **Total** | **11.20 s** | **4.89 s** | **2.3×** |

Skipping dates saves the most time when the option is often out of the money. The two upper bounds differ by no more than the Monte Carlo noise.

## References

- P. Glasserman, *Monte Carlo Methods in Financial Engineering*, Springer, 2004, Sections 8.6 and 8.7
- J. Guyon and P. Henry-Labordère, *Nonlinear Option Pricing*, Section 6.8
- F. Longstaff and E. Schwartz, *Valuing American Options by Simulation*, 2001
- L. Andersen and M. Broadie, *Primal-Dual Simulation Algorithm for Pricing Multidimensional American Options*, 2004
