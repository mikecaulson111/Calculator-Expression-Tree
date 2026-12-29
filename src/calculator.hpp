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

namespace color {
    inline constexpr std::string_view reset   = "\033[0m";
    inline constexpr std::string_view red     = "\033[31m";
    inline constexpr std::string_view green   = "\033[32m";
    inline constexpr std::string_view yellow  = "\033[33m";
    inline constexpr std::string_view blue    = "\033[34m";
    inline constexpr std::string_view magenta = "\033[35m";
    inline constexpr std::string_view cyan    = "\033[36m";
    inline constexpr std::string_view bold    = "\033[1m";
}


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


#endif /* CALCULATOR_HPP */
