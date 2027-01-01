#include <string>
#include "vectors/vectors.hpp"
#include "test_main.hpp"

namespace {
    int g_failures = 0;

    void test_vectors() {
        expect_near(g_failures, "vector dot product", vectors_dot(std::vector<double>{1,2}, std::vector<double>{3,4}), 11.0);
    }
}

void vector_test_main() {
    test_vectors();
    print_result("Vectors", g_failures);
}
