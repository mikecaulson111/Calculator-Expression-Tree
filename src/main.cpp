#include <iostream>
#include <string>
#include "calculator.hpp"
#include "vectors/vectors.hpp"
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

int get_menu_option() {
    string input;
    int choice = 0;
    cout << "\n\n\nPlease choose an option from below:\n";
    cout << "[1] Calculator - input equation and get result\n";
    cout << "[2] Vector Operations\n";
    cout << "[3] Matrix Operations\n";
    cout << "[4] Quit\n";
    cout << "Input: ";
    getline(cin, input);
    try {
        choice = stoi(input);
    } catch (exception& e) {
        cerr << "Error: " << e.what() << endl;
    }

    return choice;
}

int main() {
    cout << "Welcome to my simple calculator, I have created this with 5 operations, + - * / % as well as brackets, enjoy!" << endl;
    int choice = 0;
    while (true) {
        choice = get_menu_option();

        if (choice == 4) {
            break;
        }

        if (choice == 1) {
            caluclator_enter();
        } else if (choice == 2) {
            vector_enter();
        } else if (choice == 3) {
            // matrix_enter();
        }
    }

    cout << "Thank you for using my app!\n";
    return 0;
}
