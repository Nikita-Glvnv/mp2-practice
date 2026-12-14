#include <iostream>
#include "stack.h"
#include "postfix_form.h"

int main()
{
    string expression;

    cout << "Enter an arithmetic expression: ";
    getline(cin, expression);

    try {
        PostfixForm postfix(expression);

        cout << "Postfix expression: "
            << postfix.getPostfix() << endl;

        vector<pair<char, double>> operands;
        postfix.setOperands(operands);

        double result = postfix.calculate(operands);

        cout << "Result: " << result << endl;
    }
    catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}
