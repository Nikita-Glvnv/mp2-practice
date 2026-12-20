#include "postfix_form.h"

#include "stack.h"

#include <cctype>
#include <iostream>
#include <stdexcept>

namespace {

inline bool isSpace(char c) {
    unsigned char u = static_cast<unsigned char>(c);
    return std::isspace(u) != 0;
}

inline bool isDigitChar(char c) {
    unsigned char u = static_cast<unsigned char>(c);
    return std::isdigit(u) != 0;
}

inline bool isLetter(char c) {
    unsigned char u = static_cast<unsigned char>(c);
    return std::isalpha(u) != 0;
}

inline bool isOperatorChar(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

int precedence(char op) {
    switch (op) {
        case '+':
        case '-': return 1;
        case '*':
        case '/': return 2;
    }
    return 0;
}

// Пропускает число (цифры и точки), начиная с позиции i. Возвращает позицию после числа.
size_t skipNumber(const std::string& s, size_t i) {
    while (i < s.size() && (isDigitChar(s[i]) || s[i] == '.')) i++;
    return i;
}

} // namespace

std::string infixToPostfix(const std::string& expr) {
    Stack<char> ops;           // стек операторов (и скобок)
    Stack<std::string> out;    // стек токенов постфиксной формы

    size_t i = 0;
    while (i < expr.size()) {
        char c = expr[i];
        if (isSpace(c)) { i++; continue; }

        // число
        if (isDigitChar(c) || c == '.') {
            size_t j = skipNumber(expr, i);
            std::string num = expr.substr(i, j - i);
            bool hasDigit = false;
            for (char ch : num) if (isDigitChar(ch)) { hasDigit = true; break; }
            if (!hasDigit) throw std::invalid_argument("некорректное число: " + num);
            out.add(num);
            i = j;
            continue;
        }

        // переменная из одного символа
        if (isLetter(c)) {
            out.add(std::string(1, c));
            i++;
            continue;
        }

        // открывающая скобка
        if (c == '(') {
            ops.add('(');
            i++;
            continue;
        }

        // закрывающая скобка: выталкиваем операторы до соответствующей открывающей
        if (c == ')') {
            bool found = false;
            while (!ops.isEmpty()) {
                char op = ops.take();
                if (op == '(') { found = true; break; }
                out.add(std::string(1, op));
            }
            if (!found) throw std::invalid_argument("несбалансированные скобки");
            i++;
            continue;
        }

        // оператор
        if (isOperatorChar(c)) {
            while (!ops.isEmpty()) {
                char top = ops.take();
                if (top != '(' && precedence(top) >= precedence(c)) {
                    out.add(std::string(1, top));
                } else {
                    ops.add(top); // возвращаем обратно и выходим из цикла
                    break;
                }
            }
            ops.add(c);
            i++;
            continue;
        }

        throw std::invalid_argument(std::string("недопустимый символ: ") + c);
    }

    // выталкиваем оставшиеся операторы (скобки не должны остаться)
    while (!ops.isEmpty()) {
        char op = ops.take();
        if (op == '(') throw std::invalid_argument("несбалансированные скобки");
        out.add(std::string(1, op));
    }

    // собираем строку: выталкиваем токены и добавляем в начало (порядок разворачивается обратно)
    std::string postfix;
    while (!out.isEmpty()) {
        std::string tok = out.take();
        if (postfix.empty()) postfix = tok;
        else postfix = tok + " " + postfix;
    }

    if (postfix.empty()) throw std::invalid_argument("пустое выражение");
    return postfix;
}

double evaluateFromConsole(const std::string& expr) {
    // собираем переменные и запрашиваем их значения у пользователя (в порядке появления)
    double varVal[256] = {};
    bool varSet[256] = {};

    size_t i = 0;
    while (i < expr.size()) {
        char c = expr[i];
        if (isSpace(c)) { i++; continue; }
        if (isDigitChar(c) || c == '.') { i = skipNumber(expr, i); continue; }
        if (isOperatorChar(c) || c == '(' || c == ')') { i++; continue; }
        if (isLetter(c)) {
            int idx = static_cast<unsigned char>(c);
            if (!varSet[idx]) {
                std::cout << "Введите значение для переменной '" << c << "': ";
                double v = 0.0;
                if (!(std::cin >> v)) {
                    throw std::invalid_argument(std::string("некорректный ввод значения для переменной '") + c + "'");
                }
                varVal[idx] = v;
                varSet[idx] = true;
            }
            i++;
            continue;
        }
        throw std::invalid_argument(std::string("недопустимый символ: ") + c);
    }

    std::string postfix = infixToPostfix(expr);

    // вычисляем постфиксную форму, используя стек значений
    Stack<double> values;
    size_t p = 0;
    while (p < postfix.size()) {
        if (postfix[p] == ' ') { p++; continue; }
        size_t q = p;
        while (q < postfix.size() && postfix[q] != ' ') q++;
        std::string tok = postfix.substr(p, q - p);
        p = q;

        if (isDigitChar(tok[0]) || tok[0] == '.') {
            values.add(std::stod(tok));
        } else if (tok.size() == 1 && isOperatorChar(tok[0])) {
            if (values.isEmpty()) throw std::invalid_argument("некорректное выражение: недостаточно операндов");
            double b = values.take();
            if (values.isEmpty()) throw std::invalid_argument("некорректное выр
