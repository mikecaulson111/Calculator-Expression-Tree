#ifndef CALCULATOR_HPP
#define CALCULATOR_HPP

#include <string>
#include <string_view>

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
    int value = -1.0;
    Node* left = nullptr;
    Node* right = nullptr;
};

class CalcTree {
    private:
        Node* root = nullptr;

        void printer(Node* curr);
        void destroy(Node* curr);
        bool insertNode(std::string value, Operator operation);
        Node* buildTree(const std::string& expr);

    public:
        CalcTree() = default; // constructor
        ~CalcTree(); // destructor

        CalcTree(const CalcTree&) = delete;
        CalcTree& operator=(const CalcTree&) = delete;

        // Public interface
        void build(const std::string& expr);
        double evaluate();
        void printNodes();

};



bool parseInput(std::string input, Node* root); // will return true if parsed correctly, false otherwise

void caluclator_enter();


#endif /* CALCULATOR_HPP */
