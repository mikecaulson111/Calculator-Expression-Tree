#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>
#include <sstream>

#include "utils.hpp"
#include "test_main.hpp"
#include "calculator.hpp"
#include "vectors/vectors.hpp"
#include "matrix/matrix.hpp"

namespace {
    int g_failures = 0;
    
    bool expect_vector_near(const std::string& name, const std::vector<double>& actual, const std::vector<double>& expected, double eps = 1e-9) {
        if (actual.size() != expected.size()) {
            std::cerr << color::red << "[FAIL] " << color::reset << name << ": vector sizes are not equal expected size " << expected.size() << ", got size " << actual.size() << "\n";
            ++g_failures;
            return false;
        }
        for (std::size_t i = 0; i < actual.size(); i++) {
            if (std::fabs(actual.at(i)-expected.at(i)) > eps) {
                std::cerr << color::red << "[FAIL] " << color::reset << name << ": vector values: expected " << expected.at(i) << ", got " << actual.at(i) << "\n";
                ++g_failures;
                return false;
            }
        }
        return true;
    }

    void expect_Matrix_near(const std::string& name, const Matrix& actual, const Matrix& expected, double eps = 1e-9) {
        if (actual.size() != expected.size()) {
            std::cerr << color::red << "[FAIL] " << color::reset << name << ": vector sizes are not equal expected size " << expected.size() << ", got size " << actual.size() << "\n";
            ++g_failures;
            return;
        }

        for (std::size_t i = 0; i < actual.size(); i++) {
            expect_vector_near("Vector equal row: " + i, actual.at(i), expected.at(i), eps);
        }
    }

    template <typename Fn>
    void expect_throws(const std::string& name, Fn&& fn) {
        try {
            fn();
            std::cerr << color::red << "[FAIL] " << color::reset << name << " expected: exception\n";
            ++g_failures;
        } catch (const std::exception&) {
            // Expected
        }
    }

    void test_Matrix() {
        std::istringstream input("5 7\n6 8");
        Matrix expected{{5,7},{6,8}};
        expect_Matrix_near("2x2 Matrix", readMatrix(2, 2, input), expected);
    }

    void test_applyMatrix() {
        std::istringstream input("5 7\n6 8");
        std::vector<double> vect{3, 4};
        std::vector<double> expected{43, 50};

        expect_vector_near("applymatrix", applyMatrix(readMatrix(2, 2, input), vect), expected);
    }

    void test_print_Matrix() {
        std::istringstream input("5 7\n6 8");
        printMatrix(readMatrix(2,2, input));
    }

    void test_vectors() {
        double actual = vectors_dot(std::vector<double>{1,2}, std::vector<double>{3,4});
        double expected = 11.0;
        if (std::fabs(actual-expected) > 1e-9) {
            std::cerr << "FAILED THE VECTOR " << expected << " but got " << actual << std::endl;
        } else {
            std::cout << "SUCCESS for VECTOR" << std::endl;
        }
    }
}

int matrix_test_main() {
    test_Matrix();
    test_applyMatrix();
    test_print_Matrix();
    print_result("Matrix", g_failures);
    test_vectors();
    return 0;
}
