//
// Created by mouad-sehli on 12/25/26.
//

#include "../include/regression.h"
#include "params.h"
#include <cmath>
#include <stdexcept>
#include <utility>

std::vector<double> basis(double x, int nbrFunc) {
    std::vector<double> result;
    result.reserve(nbrFunc);
    double rollingX{1.0};
    for (int j = 0; j < nbrFunc ; j++) {
        result.push_back(rollingX);
        rollingX *= x;
    }
    return result;
}

std::vector<double> solveLinearSystem(std::vector<std::vector<double>> A, std::vector<double> b) {
    int n = static_cast<int>(b.size());

    for (int c = 0 ; c < n; ++c) {
    // Finding best pivot
        int p = c;
        for (int row = c + 1 ; row < n  ; ++row) {
            if (std::abs(A[row][c]) > std::abs(A[p][c])) p = row;
        }
        std::swap(A[p],A[c]);
        std::swap(b[p],b[c]);
        if (std::abs(A[c][c]) < 1e-12) throw std::invalid_argument("Singular linear system");

        for (int row = c + 1 ; row < n ; ++row ) {
            double factor = A[row][c] / A[c][c];
            for (int col = c; col < n ; ++col) {
                A[row][col] = A[row][col] - factor * A[c][col];
            }
            b[row] = b[row] - factor * b[c];
        }
    }
    std::vector<double> beta(n ,0.0);
    double sum {0.0};
    for (int row = n-1 ; row >= 0 ; --row) {
        sum = b[row];
        for (int col = row + 1 ; col < n  ; ++col) {
            sum = sum - A[row][col] * beta[col];
        }
        beta[row] = sum/A[row][row];
    }
    return beta;
}

std::vector<double> linearReg(const std::vector<double>& x, const std::vector<double>& y, int nbrFunc) {
    std::vector<std::vector<double>> A(nbrFunc, std::vector<double>(nbrFunc, 0.0));
    std::vector<double> b(nbrFunc, 0.0);
    int n = static_cast<int>(x.size());

    if (x.size() != y.size()) throw std::invalid_argument("LinearReg : x and y aren't the same size in the linear regression");
    if (n < nbrFunc) throw std::invalid_argument("LinearReg : n should be at least the number of functions");

    for (int p = 0 ; p < n ; ++p) {
        std::vector <double> psi {basis(x[p], nbrFunc)};
        for (int j = 0 ; j < nbrFunc ; ++j) {
            b[j] += psi[j] * y[p];
            for (int k = 0 ; k < nbrFunc ; ++k) A[j][k] += psi[j] * psi[k];
        }
    }
    return solveLinearSystem(A, b);
}

double evaluate(double x, const std::vector<double>& beta) {
    int n = static_cast<int>(beta.size());
    std::vector<double> psi{basis(x, n)};
    double sum {0.0};

    for (int k = 0 ; k < n ; ++k) {
        sum += beta[k] * psi[k];
    }
    return sum;
}