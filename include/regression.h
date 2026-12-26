//
// Created by mouad-sehli on 12/25/26.
//

#pragma once
#include <vector>

std::vector<double> basis(double x, int nbrFunc);
std::vector<double> solveLinearSystem(std::vector<std::vector<double>> A, std::vector<double> b);
std::vector<double> linearReg(const std::vector<double>& x, const std::vector<double>& y, int nbrFunc);
double evaluate(double x, const std::vector<double>& beta);

