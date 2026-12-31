#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>

#include "calculator.hpp"
#include "test_main.hpp"

namespace {
    int g_failures = 0;

    void expect_near(const std::string& name, double actual, double expected, double eps = 1e-9) {
        if (std::isnan(actual) || std::fabs(actual-expected) > eps) {
            std::cerr << color::red << "[FAIL] " << color::reset << name << ": expected " << expected << ", got " << actual << "\n";
            ++g_failures;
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

    double eval_expr(const std::string& expr) {
        CalcTree tree;
        tree.build(expr);
        return tree.evaluate();
    }

    void test_basic_ops() {
        expect_near("5+7", eval_expr("5+7"), 12.0);
        expect_near("20-7", eval_expr("20-7"), 13.0);
        expect_near("6*7", eval_expr("6*7"), 42.0);
        expect_near("20/5", eval_expr("20/5"), 4.0);
        expect_near("10%3", eval_expr("10%3"), 1.0);
    }

    void test_precedence_and_parenthesis() {
        expect_near("2+3*4", eval_expr("2+3*4"), 14.0);
        expect_near("(2+3)*4", eval_expr("(2+3)*4"), 20.0);
        expect_near("whitespace", eval_expr("    5  +      7 "), 12.0);
        expect_near("sqrt(169)" , eval_expr("sqrt(169)"), 13.0);
        expect_near("1+abs(0-100)", eval_expr("1+abs(0-100)"), 101.0);
    }

    void test_function_and_rebuild() {
        CalcTree tree;
        tree.build("3+4");
        expect_near("first build", tree.evaluate(), 7.0);

        tree.build("10*2");
        expect_near("second build", tree.evaluate(), 20.0);
    }

    void test_invalid_expressions() {
        expect_throws("empty string", [] { eval_expr(""); });
        expect_throws("trailing operator", [] { eval_expr("5+"); });
        expect_throws("empty parens", [] { eval_expr("()"); });
        expect_throws("unclosed parens", [] { eval_expr("(5+7"); });
        expect_throws("unknown token", [] { eval_expr("abc"); });
        expect_throws("incomplete operator", [] { eval_expr("1+sq45"); });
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

    if (g_failures > 0) {
        std::cerr << color::red << g_failures << " test(s) failed.\n" << color::reset;
        return 1;
    }

    std::cout << "All CalcTree tests" << color::green << " passed.\n" << color::reset;

    return 0;
}
