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

int main() {
    calc_test_main();

    matrix_test_main();

    return 0;
}
