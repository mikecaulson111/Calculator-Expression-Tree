#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

#include "utils.hpp"
#include "vectors/vectors.hpp"
#include "matrix.hpp"

using Matrix = std::vector<std::vector<double>>;

Matrix readMatrix(std::size_t rows, std::size_t cols, std::istream& in) {
    Matrix mat(rows, std::vector<double>(cols));
    std::string line;

    for (std::size_t i = 0; i < rows; i++) {
        while (true) {
            std::cout << "Row " << (i + 1) << " (" << cols << " values):\n";

            if (!std::getline(in, line)) {
                throw std::runtime_error("Unexpected end of input");
            }

            std::istringstream iss(line);

            bool cont = true;

            for (std::size_t c = 0; c < cols; c++) {
                if (!(iss >> mat[i][c])) {
                    cont = false;
                    break;
                }
            }

            double extra = 0.0;
            if (cont && !(iss >> std::ws).eof()) {
                cont = false;
                (void)extra;
            }

            if (cont) {
                break;
            }

            std::cerr << "Invalid row. Enter exactly " << cols << " numbers separated by spaces." << std::endl;
        }
    }

    return mat;
}

std::vector<double> applyMatrix(const Matrix& mat, const std::vector<double>& vect) {
    std::vector<double> v;
    for (std::vector<double> row : mat) {
        double calc = 0.0;
        if (row.size() != vect.size()) {
            throw std::runtime_error("Incompatible matrix and vector size");
        }

        for (std::size_t i = 0; i < row.size(); i++) {
            calc += row.at(i) * vect.at(i);
        }

        v.push_back(calc);
    }

    return v;
}

void printMatrix(const Matrix &mat) {
    std::size_t sizer = mat.at(0).size();
    sizer = (sizer * 11) + 1;
    for (std::size_t i = 0; i < sizer ; i++) {
        std::cout << "-";
    }
    std::cout << std::endl;

    for (std::vector<double> row : mat) {
        std::cout << "| ";
        for (double d : row) {
            std::cout << std::right << std::setw(8) << d << " | ";
        }
        std::cout << std::endl;
    }

    for (std::size_t i = 0; i < sizer ; i++) {
        std::cout << "-";
    }
    std::cout << std::endl;
}

int matrixMain() {
    std::cout << "For now well begin with just creating a 2x2 matrix and applying it to the vector: (3, 4) or 3i + 4j" << std::endl;
    Matrix mat = readMatrix(2,2);
    std::vector<double> vect{3, 4};
    printMatrix(mat);
    std::cout << "Applying that matrix to (3, 4) results in:\n";
    printVector(applyMatrix(mat, vect));

    return 0;
}


// Test, this can be moved to a dedicated test file::
int test() {
    Matrix mat = readMatrix(2, 2);
    printMatrix(mat);


    // I am going to create a temp vector to do manipulations on of (3, 4) (3i + 4j)
    std::vector<double> vect{3, 4};

    std::vector<double> temp = applyMatrix(mat, vect);
    // printVector(vect);
    printVector(temp);

    std::vector<double> thowing_error{2, 3, 8};
    // this should throw error:
    std::vector<double> error_vect = applyMatrix(mat,thowing_error);
    return 0;
}

void matrix_enter() {
    std::string input;
    int choice = 0;
    std::cout << "\n\nPlease choose an option from below to do with Matrices\n";
    std::cout << "[1] Apply Matrix to Vector\n";
    std::cout << "[2] Print a nxm matrix\n";
    std::cout << "[3] Return to Main Menu\nInput: ";
    std::getline(std::cin, input);
    choice = get_int(input);
    if (choice == 3) {
        return;
    }

    if (choice == 1) {
        int n = 0;
        std::cout << "Please enter the square dimension of your matrix/vector: n (in nxn):\nInput: ";
        std::getline(std::cin, input);
        n = get_int(input);
        std::cout << "Now enter the values for your matrix:\n";
        Matrix mat = readMatrix(n, n);
        std::vector<double> vect = get_vector(n);
        std::vector<double> res = applyMatrix(mat, vect);
        std::cout << "Applying that matrix to the vector provided results in a vector:\n";
        printVector(res);
    } else if (choice == 2) {
        int n = 0;
        int m = 0;
        std::cout << "Please enter the first dimension for your matrix: n (in nxm):\nInput: ";
        std::getline(std::cin, input);
        n = get_int(input);
        std::cout << "Please enter the second dimension for your matrix: m (in nxm):\nInput: ";
        std::getline(std::cin, input);
        m = get_int(input);
        Matrix mat = readMatrix(n, m);

        std::cout << "Entered Matrix:\n";
        printMatrix(mat);
    }
}

