#include <exception>
#include <iostream>
#include <string>
#include "vectors/vectors.hpp"
#include "test_main.hpp"

namespace {
    int g_failures = 0;

    void test_vectors_dot() {
        expect_near(g_failures, "vector dot product", vectors_dot(std::vector<double>{1,2}, std::vector<double>{3,4}), 11.0);
    }

    void test_vectors_cross() {
        std::vector<double> v1{1, 2};
        std::vector<double> v2{3, 4};
        std::vector<double> v3{1, 2, 3};
        std::vector<double> v4{4, 5, 6};
        try {
            expect_vector_near(g_failures, "2x2 vector cross product", vectors_cross(v1, v2), std::vector<double>{0, 0, -2});
            expect_vector_near(g_failures, "3x3 vector cross product", vectors_cross(v3, v4), std::vector<double>{-3, 6, -3});
            expect_throws(g_failures, "Mismatching vector size cross product", [&] { vectors_cross(v1, v3); });
        } catch (std::exception& e) {
            std::cerr << "Caught exception in test_vectors_cross\n";
        }
    }
}

void vector_test_main() {
    test_vectors_dot();
    test_vectors_cross();
    print_result("Vectors", g_failures);
}
