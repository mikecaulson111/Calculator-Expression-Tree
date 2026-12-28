#include <string>
#include <queue>
#include <stack>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include "calculator.hpp"

using namespace std;


/*
* Private function to insert node to correct spot with expected Operator
*/
bool CalcTree::insertNode(string value, Operator operation) {
    Node* newNode = new Node();
    newNode->operation = operation;
    newNode->left = nullptr;
    newNode->right = nullptr;
    if (Operator::number == operation) {
        newNode->value = stod(value);
    }

    if (root == nullptr) {
        root = newNode;
        return true;
    }

    queue<Node*> q;
    q.push(root);

    while(!q.empty()) {
        Node* current = q.front();
        q.pop();

        if (current->left == nullptr) {
            current->left = newNode;
            return true;
        } else {
            q.push(current->left);
        }

        if (current->right == nullptr) {
            current->right = newNode;
            return true;
        } else {
            q.push(current->right);
        }
    }

    return false;
}

/*
* Private function to destroy a node and recursively call down left and right
*/
void CalcTree::destroy(Node* n) {
    if (!n) return;
    destroy(n->left);
    destroy(n->right);
    delete n;
}

/*
* CalcTree destructor
*/
CalcTree::~CalcTree() { destroy(root); }

/*
* Function to return precedence of an operator PEMDAS
*/
int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/' || op == '%') return 2;
    return 0;
}

/*
* Function to check if a character is an accepted operator
*/
bool isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '%';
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
    if (ops.empty() || nodes.size() < 2) {
        if (nodes.size() < 2 && (ops.top() != '|' && ops.top() != '@')) {
            throw runtime_error("Malformed expression");
        }
    }

    char op = ops.top();
    ops.pop();

    Node* right;
    if (op == '|' || op == '@') {
        right = nullptr;
    } else {
        right = nodes.top(); nodes.pop();
    }
    Node* left = nodes.top(); nodes.pop();

    Node* opNode = new Node();
    opNode->operation = toOperator(op);

    opNode->left = left;
    opNode->right = right;

    nodes.push(opNode);
}


/*
* Private function to actually go through and build the expression tree from the string
*/
Node* CalcTree::buildTree(const string& expr) {
    stack<Node*> nodes;
    stack<char> ops;

    for (size_t i = 0; i < expr.length(); ++i) {
        if (isspace(expr[i])) continue;

        if (isdigit(expr[i])) {
            string num;
            while(i < expr.length() && isdigit(expr[i])) {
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
            if (!ops.empty()) ops.pop();
        } else if (expr[i] == 'a') {
            if (i + 2 < expr.length() && expr[i+1] == 'b' && expr[i+2] == 's') {
                ops.push('|');
                i+=2;
            } else {
                cout << "Unknown operand UNKNOWN calculation (may be incorrect)" << endl;
                return nullptr;
            }
        } else if (expr[i] == 's') {
            if (i + 3 < expr.length() && expr[i+1] == 'q' && expr[i+2] == 'r' && expr[i+3] == 't') {
                ops.push('@');
                i+=3;
            } else {
                cout << "Unknown operand UNKNOWN calculation (may be incorrect)" << endl;
                return nullptr;
            }
        } else {
            while (!ops.empty() && precedence(ops.top()) >= precedence(expr[i])) {
                applyOp(nodes, ops);
            }
            ops.push(expr[i]);
        }
    }
    while (!ops.empty()) {
        applyOp(nodes, ops);
    }

    return nodes.top();
}

/*
* Public function to build/parse the given expression
*/
void CalcTree::build(const string& expr) {
    try {
        root = new Node();
        root = CalcTree::buildTree(expr);
    } catch (invalid_argument& e) {
        cout << "Error with invald argument (often missing closing bracket): " << e.what() << endl;
    } catch (runtime_error& e) {
        cout << "Error with input/parsing: " << e.what() << endl;
    }
}

/*
* Private function to in order print nodes
*/
void CalcTree::printer(Node* curr) {
    if (curr == nullptr) {
        return;
    }

    printer(curr->left);
    cout << "Operator: " << static_cast<int>(curr->operation) << " val: " << curr->value << endl;
    printer(curr->right);
}

/*
* Public function to print nodes in in order manner
*/
void CalcTree::printNodes() {
    cout << "ROOT NUM: " << root->value << " OP: " << static_cast<int>(root->operation) << endl;
    printer(root);
}

/*
* Private function to run evaluation of nodes
*/
double evaluater(Node* root) {
    if (!root) return 0;
    if (!root->left && !root->right && root->operation == Operator::number) return root->value;

    double leftVal = evaluater(root->left);
    double rightVal = evaluater(root->right);

    if (root->operation == Operator::add) {
        return leftVal + rightVal;
    }
    if (root->operation == Operator::subtract) {
        return leftVal - rightVal;
    }
    if (root->operation == Operator::multiply) {
        return leftVal * rightVal;
    }
    if (root->operation == Operator::divide) {
        return leftVal / rightVal;
    }
    if (root->operation == Operator::modulo) {
        return fmod(leftVal, rightVal);
    }
    if (root->operation == Operator::absolute) {
        return abs(leftVal);
    }
    if (root->operation == Operator::square_root) {
        return sqrt(leftVal);
    }

    return 0;
}

/*
* Public function to evaluate equation
*/
double CalcTree::evaluate() {
   return evaluater(root);
}

