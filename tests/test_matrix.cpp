#include <string>
#include <sstream>

#include "test_main.hpp"
#include "matrix/matrix.hpp"

namespace {
    int g_failures = 0;
    
    void test_Matrix() {
        std::istringstream input("5 7\n6 8");
        std::istringstream bad_input("5 7\n3");
        Matrix expected{{5,7},{6,8}};
        expect_Matrix_near(g_failures, "2x2 Matrix", readMatrix(2, 2, input), expected);
        expect_throws(g_failures, "matrix is not square", [&] { readMatrix(2, 2, bad_input); });
    }

    void test_applyMatrix() {
        std::istringstream input("5 7\n6 8");
        std::vector<double> vect{3, 4};
        std::vector<double> expected{43, 50};

        expect_vector_near(g_failures, "applymatrix", applyMatrix(readMatrix(2, 2, input), vect), expected);
    }

    void test_print_Matrix() {
        std::istringstream input("5 7\n6 8");
        printMatrix(readMatrix(2,2, input));
    }
}

int matrix_test_main() {
    test_Matrix();
    test_applyMatrix();
    test_print_Matrix();
    print_result("Matrix", g_failures);
    return 0;
}
