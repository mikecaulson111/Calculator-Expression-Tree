#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <vector>
#include <string>

#include "utils.hpp"
#include "vectors.hpp"

void printVector(const std::vector<double> &vect) {
    for (std::size_t i = 0; i < vect.size(); i++) {
        std::cout << std::right << std::setw(8) << vect.at(i) << std::endl;
    }
}

std::vector<double> get_vector(int n) {
    std::vector<double> ret;
    std::string input;
    std::cout << "\nNew vector:\n";
    int i = 0;
    while (i < n) {
        input = "";
        std::cout << "Please enter the next number in the vector (or press enter to signify vector is done):\nInput: ";
        std::getline(std::cin, input);
        if (input == "") {
            break;
        }

        ret.push_back(get_double(input));
        i++;
    }
    return ret;
}

double vectors_dot(const std::vector<double>& vect1, const std::vector<double>& vect2) {
    if (vect1.size() != vect2.size()) {
        throw std::runtime_error("Incompatible vector sizes");
    }

    double dot_val = 0.0;
    for (std::size_t i = 0; i < vect1.size(); i++) {
        dot_val += (vect1.at(i) * vect2.at(i));
    }

    return dot_val;

}

std::vector<double> vectors_cross(const std::vector<double> &vect1, const std::vector<double> &vect2) {
    std::vector<double> ret;
    // The vectors can either be 2 d or 3 d, if its only 2 d, then append zeros to the third dimension
    double third1 = 0.0;
    double third2 = 0.0;
    if (vect1.size() != vect2.size()) {
        throw std::runtime_error("Incomtaptible vector sizes");
    } else if (vect1.size() == 3 && vect2.size() == 3) {
        third1 = vect1.at(2);
        third2 = vect2.at(2);
    }

    double ihat = (vect1.at(1)*third2) - (third1*vect2.at(1));
    double jhat = (third1*vect2.at(0)) - (vect1.at(0)*third2);
    double khat = (vect1.at(0)*vect2.at(1)) - (vect1.at(1)*vect2.at(0));

    ret.push_back(ihat);
    ret.push_back(jhat);
    ret.push_back(khat);

    return ret;

}

void vector_enter() {
    std::string input;
    int choice = 0;
    std::cout << "\n\nPlease enter what operation you would like to perform with vectors\n";
    std::cout << "[1] Vector Dot Product\n";
    std::cout << "[2] Vector Cross Product\n";
    std::cout << "[3] Back to Main Menu\n";
    std::cout << "Input: ";
    std::getline(std::cin, input);
    try {
        choice = stoi(input);
    } catch (std::exception& e) {
        std::cerr << "Error from input: " << e.what() << "\n";
    }

    if (choice == 1) {
        std::vector<double> vect1 = get_vector();
        std::vector<double> vect2 = get_vector();

        int result = vectors_dot(vect1, vect2);

        std::cout << "Entered vectors:\n";
        printVector(vect1);
        printVector(vect2);

        std::cout << "Here is the result of the dot product: " << result << "\n";
    }
    return;
}

