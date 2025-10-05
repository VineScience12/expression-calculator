#include <iostream>
#include <stack>
#include <string>
#include <cctype>

double apply_operation(double a, double b, char op) {
    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': return b != 0 ? a / b : throw std::runtime_error("Division by zero");
        default: throw std::runtime_error("Invalid operator");
    }
}

int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

double evaluate_expression(const std::string& expr) {
    std::stack<double> values;
    std::stack<char> operators;
    std::string number;

    for (size_t i = 0; i < expr.length(); ++i) {
        if (std::isspace(expr[i])) continue;

        if (std::isdigit(expr[i]) || expr[i] == '.') {
            number += expr[i];
        } else if (expr[i] == '+' || expr[i] == '-' || expr[i] == '*' || expr[i] == '/') {
            if (!number.empty()) {
                values.push(std::stod(number));
                number.clear();
            }
            while (!operators.empty() && precedence(operators.top()) >= precedence(expr[i])) {
                double b = values.top(); values.pop();
                double a = values.top(); values.pop();
                char op = operators.top(); operators.pop();
                values.push(apply_operation(a, b, op));
            }
            operators.push(expr[i]);
        }
    }

    if (!number.empty()) {
        values.push(std::stod(number));
    }

    while (!operators.empty()) {
        double b = values.top(); values.pop();
        double a = values.top(); values.pop();
        char op = operators.top(); operators.pop();
        values.push(apply_operation(a, b, op));
    }

    return values.top();
}

int main() {
    std::cout << "Калькулятор выражений\n";
    std::cout << "Введите математическое выражение (например, 2 + 3 * 4): ";
    std::string expression;
    std::getline(std::cin, expression);

    try {
        double result = evaluate_expression(expression);
        std::cout << "Результат: " << result << std::endl;
    } catch (const std::exception& e) {
        std::cout << "Ошибка: " << e.what() << std::endl;
    }

    return 0;
}
