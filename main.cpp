#include <iostream>
#include <string>
#include "calculator.hpp"

using namespace std;

int main() {
  while (true) {
    CalcTree* tree = new CalcTree();
    string input;
    // tree->insertNode("24", Operator::number);
    // tree->insertNode("+", Operator::divide);
    // tree->insertNode("100", Operator::number);
    // tree->insertNode("x", Operator::multiply);
    // tree->insertNode("43", Operator::number);
    // tree->insertNode("/", Operator::add);
    // tree->insertNode("76", Operator::number);

    // tree->build("24+6/(5*8)");
    // tree->build("3+4*(2-1)");

    // tree->printNodes();
    cout << "Please enter the equation to evaluate: ";
    getline(cin, input, '\n');

    tree->build(input);

    cout << "This is the evaluate: " << tree->evaluate() << endl;

    delete tree;
  }
  return 0;
}
