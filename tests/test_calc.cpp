#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>

#include "utils.hpp"
#include "calculator.hpp"
#include "test_main.hpp"

namespace {
    int g_failures = 0;

    double eval_expr(const std::string& expr) {
        CalcTree tree;
        tree.build(expr);
        return tree.evaluate();
    }

    void test_basic_ops() {
        expect_near(g_failures, "5+7", eval_expr("5+7"), 12.0);
        expect_near(g_failures, "20-7", eval_expr("20-7"), 13.0);
        expect_near(g_failures, "6*7", eval_expr("6*7"), 42.0);
        expect_near(g_failures, "20/5", eval_expr("20/5"), 4.0);
        expect_near(g_failures, "10%3", eval_expr("10%3"), 1.0);
    }

    void test_precedence_and_parenthesis() {
        expect_near(g_failures, "2+3*4", eval_expr("2+3*4"), 14.0);
        expect_near(g_failures, "(2+3)*4", eval_expr("(2+3)*4"), 20.0);
        expect_near(g_failures, "whitespace", eval_expr("    5  +      7 "), 12.0);
        expect_near(g_failures, "sqrt(169)" , eval_expr("sqrt(169)"), 13.0);
        expect_near(g_failures, "1+abs(0-100)", eval_expr("1+abs(0-100)"), 101.0);
    }

    void test_function_and_rebuild() {
        CalcTree tree;
        tree.build("3+4");
        expect_near(g_failures, "first build", tree.evaluate(), 7.0);

        tree.build("10*2");
        expect_near(g_failures, "second build", tree.evaluate(), 20.0);
    }

    void test_invalid_expressions() {
        expect_throws(g_failures, "empty string", [] { eval_expr(""); });
        expect_throws(g_failures, "trailing operator", [] { eval_expr("5+"); });
        expect_throws(g_failures, "empty parens", [] { eval_expr("()"); });
        expect_throws(g_failures, "unclosed parens", [] { eval_expr("(5+7"); });
        expect_throws(g_failures, "unknown token", [] { eval_expr("abc"); });
        expect_throws(g_failures, "incomplete operator", [] { eval_expr("1+sq45"); });
    }

    void test_edge_cases() {
        double div_zero = eval_expr("10/0");
        if (!std::isinf(div_zero)) {
            std::cerr << color::red << "[FAIL] 10/0: expected inf, got " << color::reset << div_zero << "\n";
            ++g_failures;
        }
    }
}


int calc_test_main() {
    test_basic_ops();
    test_precedence_and_parenthesis();
    test_function_and_rebuild();
    test_edge_cases();
    test_invalid_expressions();

    print_result("Calculator", g_failures);

    return 0;
}
