#ifndef MATRIX_HPP
#define MATRIX_HPP

#include <vector>

using Matrix = std::vector<std::vector<double>>;

Matrix readMatrix(std::size_t rows, std::size_t cols, std::istream& in = std::cin);

std::vector<double> applyMatrix(const Matrix& mat, const std::vector<double>& vect);

void printMatrix(const Matrix& mat);

void printVector(const std::vector<double> &vect);

int matrixMain();

void matrix_enter();

#endif /* MATRIX_HPP */

