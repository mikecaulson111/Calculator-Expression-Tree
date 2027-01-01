#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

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

void printVector(const std::vector<double> &vect) {
    for (std::size_t i = 0; i < vect.size(); i++) {
        std::cout << std::right << std::setw(8) << vect.at(i) << std::endl;
    }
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
