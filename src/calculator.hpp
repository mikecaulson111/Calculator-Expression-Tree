#include <string>


#ifndef CALCULATOR_HPP
#define CALCULATOR_HPP

using namespace std;


enum class Operator {
    INVALID,
    number,
    add,
    subtract,
    multiply,
    divide,
    modulo,
    absolute,
    square_root,
};

// remember PEMDAS


struct Node {
    Operator operation = Operator::INVALID;
    int value = -1;
    Node* left;
    Node* right;
};

class CalcTree {
    private:
        Node* root;

        void printer(Node* curr);
        void destroy(Node* curr);

    public:
        CalcTree() : root(nullptr) {}; // constructor
        ~CalcTree(); // destructor

        // Public interface
        bool insertNode(string value, Operator operation);
        Node* buildTree(const string& expr);
        void build(const string& expr);
        double evaluate();
        void printNodes();

};



bool parseInput(string input, Node* root); // will return true if parsed correctly, false otherwise


#endif /* CALCULATOR_HPP */
