#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <vector>

#include "vectors.hpp"

void printVector(const std::vector<double> &vect) {
    for (std::size_t i = 0; i < vect.size(); i++) {
        std::cout << std::right << std::setw(8) << vect.at(i) << std::endl;
    }
}

double vectors_dot(const std::vector<double>& vect1, const std::vector<double>& vect2) {
    try {
        if (vect1.size() != vect2.size()) {
            throw std::runtime_error("Incompatible vector sizes");
        }

        double dot_val = 0.0;
        for (std::size_t i = 0; i < vect1.size(); i++) {
            dot_val += (vect1.at(i) * vect2.at(i));
        }

        return dot_val;

    } catch (std::runtime_error& e) {
        std::cerr << "Vectors dot: " << e.what() << "\n";
    }

    return 0.0;
}
