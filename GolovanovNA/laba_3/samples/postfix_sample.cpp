#include "postfix_form.h"
#include <windows.h>
using namespace std;

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    string str;
    cout << "Пример работы постфиксной формы \n";
    cout << "введите выражение: \n";
    getline(cin, str);
    try {
        Expression exp;
        parser(exp, str);
        cout << "вы ввели: " << exp << "\n";
        convert_to_postfix(exp);
        cout << "постфиксная форма: " << exp << "\n";
        cout << "вычислим: \n";
        cout << calculate(exp);
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
    }
    return 0;
}
