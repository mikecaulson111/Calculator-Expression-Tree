#include <cmath>
#include <string>
#include <iostream>
#include "utils.hpp"
#include "test_main.hpp"

void print_result(const std::string& name, int num_failures) {
    if (num_failures == 0) {
        std::cout << "All " << name << " tests" << color::green << " passed.\n" << color::reset;
    } else {
        std::cerr << name << " " << color::red << num_failures << " test(s) failed.\n" << color::reset;
    }
}

void expect_near(int& failures, const std::string& name, double actual, double expected, double eps) {
    if (std::isnan(actual) || std::fabs(actual-expected) > eps) {
        std::cerr << color::red << "[FAIL] " << color::reset << name << ": expected " << expected << ", got " << actual << "\n";
        ++failures;
    }
}

bool expect_vector_near(int& failures, const std::string& name, const std::vector<double>& actual, const std::vector<double>& expected, double eps) {
    if (actual.size() != expected.size()) {
        std::cerr << color::red << "[FAIL] " << color::reset << name << ": vector sizes are not equal expected size " << expected.size() << ", got size " << actual.size() << "\n";
        ++failures;
        return false;
    }
    for (std::size_t i = 0; i < actual.size(); i++) {
        if (std::fabs(actual.at(i)-expected.at(i)) > eps) {
            std::cerr << color::red << "[FAIL] " << color::reset << name << ": vector values: expected " << expected.at(i) << ", got " << actual.at(i) << "\n";
            ++failures;
            return false;
        }
    }
    return true;
}

void expect_Matrix_near(int& failures, const std::string& name, const Matrix& actual, const Matrix& expected, double eps) {
    if (actual.size() != expected.size()) {
        std::cerr << color::red << "[FAIL] " << color::reset << name << ": vector sizes are not equal expected size " << expected.size() << ", got size " << actual.size() << "\n";
        ++failures;
        return;
    }

    for (std::size_t i = 0; i < actual.size(); i++) {
        expect_vector_near(failures, "Vector equal row: " + i, actual.at(i), expected.at(i), eps);
    }
}

int main() {
    calc_test_main();

    matrix_test_main();

    vector_test_main();

    return 0;
}
