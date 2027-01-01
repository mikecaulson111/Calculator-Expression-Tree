#include <iostream>
#include <string>
#include "utils.hpp"
#include "calculator.hpp"
#include "matrix/matrix.hpp"

using namespace std;

bool checkInputForQuit(string input) {
    if (input == "q" || input == "Q" || input == "quit") {
        return true;
    } else if (input == "m") {
        matrixMain();
    }
    return false;
}

int main() {
    cout << "Welcome to my simple calculator, I have created this with 5 operations, + - * / % as well as brackets, enjoy!" << endl;
    while (true) {
        string input;
        cout << "Please enter the equation to evaluate: ";
        getline(cin, input, '\n');

        if (checkInputForQuit(input)) {
            break;
        }

        CalcTree* tree = new CalcTree();

        try {
            tree->build(input);
        } catch (const invalid_argument& e) {
            cerr << color::red << "Invalid Argument: " << color::reset << e.what() << endl;
        } catch (const runtime_error& e) {
            cerr << color::red << "Runtime Error: " << color::reset << e.what() << endl;
        } catch (...) {
            cerr << color::red << "Failed Execution" << color::reset << "\n";
        }

        cout << "This is the evaluate: " << tree->evaluate() << endl;

        delete tree;
    }
    return 0;
}
