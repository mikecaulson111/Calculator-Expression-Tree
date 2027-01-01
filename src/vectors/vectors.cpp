#include <iostream>
#include <iomanip>
#include <vector>

void printVector(const std::vector<double> &vect) {
    for (std::size_t i = 0; i < vect.size(); i++) {
        std::cout << std::right << std::setw(8) << vect.at(i) << std::endl;
    }
}
