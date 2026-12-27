#include <iostream>
#include <string>
#include "calculator.hpp"

using namespace std;

int main() {
    cout << "Welcome to my simple calculator, I have created this with 5 operations, + - * / % as well as brackets, enjoy!" << endl;
    while (true) {
        CalcTree* tree = new CalcTree();
        string input;
        cout << "Please enter the equation to evaluate: ";
        getline(cin, input, '\n');

        tree->build(input);

        cout << "This is the evaluate: " << tree->evaluate() << endl;

        delete tree;
    }
    return 0;
}
