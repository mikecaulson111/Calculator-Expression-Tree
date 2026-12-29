#include <iostream>
#include <string>
#include "calculator.hpp"

using namespace std;

bool checkInputForQuit(string input) {
    if (input == "q" || input == "Q" || input == "quit") {
        return true;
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
        } catch (...) {
            cerr << color::red << "Failed Execution" << color::reset << "\n";
        }

        cout << "This is the evaluate: " << tree->evaluate() << endl;

        delete tree;
    }
    return 0;
}
