#include<vector>
#include"postfix_form.h"
using namespace std;
int main()
{
    cout << "Arithmetic expression calculator\n";
    cout << "Enter your expression: ";
    string line;
    getline(cin, line);
    try 
    {
        ArithmeticExpression exp(line);
        cout << "Postfix form: " << exp.GetPostfixStr();
        double res = exp.Compute(exp.MakeVectorPair());
        cout << "Result: " << res;
    }
    catch (const exception& ex)
    {
        cout << ex.what();
    }
    return 0;
}
