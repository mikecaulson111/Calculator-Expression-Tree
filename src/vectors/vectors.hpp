#ifndef VECTORS_HPP
#define VECTORS_HPP

#include <vector>

void printVector(const std::vector<double>& vect);

std::vector<double> get_vector(int n = 2);

double vectors_dot(const std::vector<double>& vect1, const std::vector<double>& vect2);

std::vector<double> vectors_cross(const std::vector<double>& vect1, const std::vector<double>& vect2);

void vector_enter();

#endif /* VECTORS_HPP */
