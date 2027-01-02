#include <string>
#include <iostream>

#include "utils.hpp"


int get_int(const std::string& s) {
    int val = 0;
    try {
        val = std::stoi(s);
    } catch (std::exception& e) {
        std::cerr << "Error with int input: " << e.what() << " returning 0\n";
    }
    return val;
}

double get_double(const std::string& s) {
    double val = 0.0;
    try {
        val = std::stod(s);
    } catch (std::exception& e) {
        std::cerr << "Error with double input: " << e.what() << " returning 0\n";
    }
    return val;
}

