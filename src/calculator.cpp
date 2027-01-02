#include <cctype>
#include <cmath>
#include <iostream>
#include <queue>
#include <stack>
#include <stdexcept>
#include <string>
#include "calculator.hpp"
#include "utils.hpp"

using namespace std;

namespace {

void destroyNodes(Node* n) {
    if (!n) return;
    destroyNodes(n->left);
    destroyNodes(n->right);
    delete n;
}

void drainNodeStack(stack<Node*>& nodes) {
    while (!nodes.empty()) {
        destroyNodes(nodes.top());
        nodes.pop();
    }
}

/*
* Function to return precedence of an operator (PEMDAS + unary ops)
*/
int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/' || op == '%') return 2;
    if (op == '|' || op == '@') return 3;
    return 0;
}

/*
* Function to check if a character is an accepted operator
*/
bool isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '%' ||
           c == '|' || c == '@';
}

/*
* Converts char to Operator Enum
*/
Operator toOperator(char c) {
    switch (c) {
        case '+': return Operator::add;
        case '-': return Operator::subtract;
        case '*': return Operator::multiply;
        case '/': return Operator::divide;
        case '%': return Operator::modulo;
        case '|': return Operator::absolute;
        case '@': return Operator::square_root;
    }
    throw invalid_argument("Unknown Operator");
}

/*
* Function to apply operator when needed
*/
void applyOp(stack<Node*>& nodes, stack<char>& ops) {
    if (ops.empty()) {
        throw runtime_error("Missing operator");
    }

    char op = ops.top();
    ops.pop();

    if (op == '(') {
        throw runtime_error("Mismatched parentheses");
    }

    if (op == '|' || op == '@') {
        if (nodes.empty()) {
            throw runtime_error("Missing operand for unary operator");
        }
        Node* operand = nodes.top();
        nodes.pop();

        Node* opNode = new Node();
        opNode->operation = toOperator(op);
        opNode->value = 0.0;
        opNode->left = operand;
        opNode->right = nullptr;
        nodes.push(opNode);
        return;
    }

    if (nodes.size() < 2) {
        throw runtime_error("Malformed expression");
    }

    Node* right = nodes.top();
    nodes.pop();
    Node* left = nodes.top();
    nodes.pop();

    Node* opNode = new Node();
    opNode->operation = toOperator(op);
    opNode->value = 0.0;
    opNode->left = left;
    opNode->right = right;

    nodes.push(opNode);
}

/*
* Private helper to run evaluation of nodes
*/
double evaluater(Node* node) {
    if (!node) return 0.0;
    if (!node->left && !node->right && node->operation == Operator::number) {
        return node->value;
    }

    double leftVal = evaluater(node->left);
    double rightVal = evaluater(node->right);

    if (node->operation == Operator::add) {
        return leftVal + rightVal;
    }
    if (node->operation == Operator::subtract) {
        return leftVal - rightVal;
    }
    if (node->operation == Operator::multiply) {
        return leftVal * rightVal;
    }
    if (node->operation == Operator::divide) {
        return leftVal / rightVal;
    }
    if (node->operation == Operator::modulo) {
        return fmod(leftVal, rightVal);
    }
    if (node->operation == Operator::absolute) {
        return fabs(leftVal);
    }
    if (node->operation == Operator::square_root) {
        return sqrt(leftVal);
    }

    return 0.0;
}

} // namespace

/*
* Private function to insert node to correct spot with expected Operator
*/
bool CalcTree::insertNode(string value, Operator operation) {
    Node* newNode = new Node();
    newNode->operation = operation;
    newNode->left = nullptr;
    newNode->right = nullptr;
    newNode->value = 0.0;
    if (Operator::number == operation) {
        newNode->value = stod(value);
    }

    if (root == nullptr) {
        root = newNode;
        return true;
    }

    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        Node* current = q.front();
        q.pop();

        if (current->left == nullptr) {
            current->left = newNode;
            return true;
        }
        q.push(current->left);

        if (current->right == nullptr) {
            current->right = newNode;
            return true;
        }
        q.push(current->right);
    }

    destroyNodes(newNode);
    return false;
}

/*
* Private function to destroy a node and recursively call down left and right
*/
void CalcTree::destroy(Node* n) {
    destroyNodes(n);
}

/*
* CalcTree destructor
*/
CalcTree::~CalcTree() {
    destroyNodes(root);
    root = nullptr;
}

/*
* Private function to go through and build the expression tree from the string
*/
Node* CalcTree::buildTree(const string& expr) {
    stack<Node*> nodes;
    stack<char> ops;

    try {
        for (size_t i = 0; i < expr.length(); ++i) {
            unsigned char ch = static_cast<unsigned char>(expr[i]);
            if (isspace(ch)) continue;

            if (isdigit(ch)) {
                string num;
                while (i < expr.length() && isdigit(static_cast<unsigned char>(expr[i]))) {
                    num += expr[i++];
                }
                --i;

                Node* tnode = new Node();
                tnode->operation = Operator::number;
                tnode->value = stod(num);
                tnode->left = nullptr;
                tnode->right = nullptr;
                nodes.push(tnode);
            } else if (expr[i] == '(') {
                ops.push('(');
            } else if (expr[i] == ')') {
                while (!ops.empty() && ops.top() != '(') {
                    applyOp(nodes, ops);
                }
                if (ops.empty() || ops.top() != '(') {
                    throw runtime_error("Mismatched closing parenthesis");
                }
                ops.pop();
            } else if (expr[i] == 'a') {
                if (i + 2 < expr.length() && expr[i + 1] == 'b' && expr[i + 2] == 's') {
                    while (!ops.empty() && ops.top() != '(' && precedence(ops.top()) >= precedence('|')) {
                        applyOp(nodes, ops);
                    }
                    ops.push('|');
                    i += 2;
                } else {
                    throw invalid_argument("Unknown operand/function");
                }
            } else if (expr[i] == 's') {
                if (i + 3 < expr.length() && expr[i + 1] == 'q' &&
                    expr[i + 2] == 'r' && expr[i + 3] == 't') {
                    while (!ops.empty() && ops.top() != '(' && precedence(ops.top()) >= precedence('@')) {
                        applyOp(nodes, ops);
                    }
                    ops.push('@');
                    i += 3;
                } else {
                    throw invalid_argument("Unknown operand/function");
                }
            } else if (isOperator(expr[i])) {
                while (!ops.empty() && ops.top() != '(' && precedence(ops.top()) >= precedence(expr[i])) {
                    applyOp(nodes, ops);
                }
                ops.push(expr[i]);
            } else {
                throw invalid_argument("Unknown operator or token");
            }
        }

        while (!ops.empty()) {
            applyOp(nodes, ops);
        }

        if (nodes.size() != 1) {
            throw runtime_error("Malformed expression");
        }

        return nodes.top();
    } catch (...) {
        drainNodeStack(nodes);
        throw;
    }

    drainNodeStack(nodes);
    return nullptr;
}

/*
* Public function to build/parse the given expression
*/
void CalcTree::build(const string& expr) {
    destroyNodes(root);
    root = nullptr;

    try {
        root = buildTree(expr);
    } catch (...) {
        destroyNodes(root);
        root = nullptr;
        throw;
    }
}

/*
* Private function to in-order print nodes
*/
void CalcTree::printer(Node* curr) {
    if (curr == nullptr) {
        return;
    }

    printer(curr->left);
    cout << "Operator: " << static_cast<int>(curr->operation)
         << " val: " << curr->value << '\n';
    printer(curr->right);
}

/*
* Public function to print nodes in in-order manner
*/
void CalcTree::printNodes() {
    if (root == nullptr) {
        cout << "(empty tree)\n";
        return;
    }
    cout << "ROOT NUM: " << root->value
         << " OP: " << static_cast<int>(root->operation) << '\n';
    printer(root);
}

/*
* Public function to evaluate equation
*/
double CalcTree::evaluate() {
    return evaluater(root);
}

void caluclator_enter() {
    string input;
    cout << "Please enter the equation to evaluate: ";
    getline(cin, input, '\n');

    CalcTree* tree = new CalcTree();

    try {
        tree->build(input);
    } catch (const invalid_argument& e) {
        std::cerr << color::red << "Invalid Argument: " << color::reset << e.what() << std::endl;
    } catch (const runtime_error& e) {
        std::cerr << color::red << "Runtime Error: " << color::reset << e.what() << std::endl;
    } catch (...) {
        std::cerr << color::red << "Failed Execution" << color::reset << "\n";
    }

    std::cout << "This is the evaluate: " << tree->evaluate() << std::endl;

    delete tree;
}

