#ifndef TEST_MATRIX_HPP
#define TEST_MATRIX_HPP

#include <string>
#include <vector>
#include <iostream>
#include <stdexcept>

#include "utils.hpp"

using Matrix = std::vector<std::vector<double>>;

void print_result(const std::string& name, int num_failures);

void expect_near(int& failures, const std::string& name, double actual, double expected, double eps = 1e-9);

template <typename Fn>
void expect_throws(int& failures, const std::string& name, Fn&& fn) {
    try {
        fn();
        std::cerr << color::red << "[FAIL] " << color::reset << name << " expected: exception\n";
        ++failures;
    } catch (const std::exception&) {
        // Expected
    }
}

bool expect_vector_near(int& failures, const std::string& name, const std::vector<double>& actual, const std::vector<double>& expected, double eps = 1e-9);

void expect_Matrix_near(int& failures, const std::string& name, const Matrix& actual, const Matrix& expected, double eps = 1e-9);

int matrix_test_main();

int calc_test_main();

void vector_test_main();

#endif /* TEST_MATRIX_HPP */
