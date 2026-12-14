#include "postfix_form.h"
#include<stdexcept>
#include<iostream>

ArithmeticExpression::ArithmeticExpression(const std::string& exp)
{
	try
	{
		tokenize(exp);
		validate();
		BuildPostfix();
	}
	catch (...)
	{
		for (Token* tkn : expression_tkn) delete tkn;
		throw;
	}
};

ArithmeticExpression::ArithmeticExpression(const ArithmeticExpression& exp)
{
	try 
	{
		for (Token* p : exp.expression_tkn)
		{
			expression_tkn.push_back(p->clone());
		}
		BuildPostfix();
	}
	catch (...)
	{
		for (Token* tkn : expression_tkn) delete tkn;
		throw;
	}
};

const ArithmeticExpression& ArithmeticExpression::operator=(const ArithmeticExpression& exp)
{
	if (this != &exp)
	{
		ArithmeticExpression tmp(exp);
		expression_tkn.swap(tmp.expression_tkn);
		postfix.swap(tmp.postfix);
	}
	return *this;
}

bool ArithmeticExpression::isLetter(char c) const
{
	return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == '_';
}

bool ArithmeticExpression::isDigit(char c) const
{
	return (c >= '0' && c <= '9');
}

bool ArithmeticExpression::expectOperand() const
{
	if (expression_tkn.empty()) return true;
	if (expression_tkn.back()->type() == 
		Token_type::Operation) return true;
	return expression_tkn.back()->str()=="(";
}

void ArithmeticExpression::Parse_word(const std::string& exp, size_t& i)
{
	size_t start = i;
	while (i < exp.length() && (isLetter(exp[i]) || isDigit(exp[i]))) { i++; }
	std::string new_var = exp.substr(start, i - start);
	expression_tkn.push_back(new Operand(new_var));
}

void ArithmeticExpression::Parse_number(const std::string& exp, size_t& i)
{
	size_t start = i;
	bool point = false;
	while (i < exp.length() && (isDigit(exp[i]) || (exp[i] == '.' && !point)))
	{
		if (exp[i] == '.') point = true;
		i++;
	}
	std::string num = exp.substr(start, i - start);
	if (num.back() == '.')
		throw std::invalid_argument("Number can't end with '.'");
	expression_tkn.push_back(new Number(num));
}

void ArithmeticExpression::tokenize(const std::string& exp)
{
	size_t i = 0;
	while (i < exp.length())
	{
		if (isLetter(exp[i])) { Parse_word(exp, i); continue;}
		if (isDigit(exp[i])) { Parse_number(exp, i); continue;}	
		switch (exp[i])
		{
		case('+'):
			if (expectOperand())
			{ expression_tkn.push_back(new Unary_Plus()); break; }
			expression_tkn.push_back(new Plus()); break;
		case('-'):
			if (expectOperand())
			{ expression_tkn.push_back(new Unary_Minus()); break; }
			expression_tkn.push_back(new Minus()); break;
		case('*'):
			expression_tkn.push_back(new Mult()); break;
		case('/'):
			expression_tkn.push_back(new Div()); break;
		case('('):
			expression_tkn.push_back(new L_Bracket()); break;
		case(')'):
			expression_tkn.push_back(new R_Bracket()); break;
		case (' '): break;
		default: throw std::invalid_argument("Unexpected symbol");
		}
		i++;
	}
}

void ArithmeticExpression::Validate_Operand(bool& Expect_Operand, Token* p_tkn) const
{
	if (p_tkn->type() == Token_type::Operand || p_tkn->type() == Token_type::Num)
		Expect_Operand = false;

	else if (p_tkn->str() == ")" ||
		( p_tkn->type() == Token_type::Operation &&
		!static_cast<Operation*>(p_tkn)->is_unary() )
			) 
		throw std::invalid_argument("Operation or ')' when operand expected");
}

void ArithmeticExpression::Validate_Operation(bool& Expect_Operand, Token* p_tkn) const
{
	if (p_tkn->type() == Token_type::Operation)
	{
		Expect_Operand = true;
	}
	else if (p_tkn->str() != ")") 
		throw std::invalid_argument("Operand or '(' when operation expected");
}

void ArithmeticExpression::validate() const
{
	int balance = 0;
	bool Expect_Operand = true;
	for (Token* p_tkn : expression_tkn)
	{
		if (p_tkn->str() == "(") balance++;
		else if (p_tkn->str() == ")") balance--;
		if (balance < 0) throw std::invalid_argument("Wrong bracket order");
		if (Expect_Operand)
		{
			Validate_Operand(Expect_Operand, p_tkn);
			continue;
		}
		else
		{
			Validate_Operation(Expect_Operand, p_tkn);
			continue;
		}
	}
	if(balance != 0) throw std::invalid_argument("Wrong bracket order");
	if (Expect_Operand)
		throw std::invalid_argument("Expression is empty or ends with operation");
}

void ArithmeticExpression::Binary_op_to_postfix
(Stack<Token*>& operations, Stack<Token*>& operands, Token* p_tkn) const
{
	while (!operations.is_empty() &&
		operations.top()->str() != "(" &&
		static_cast<Operation*>(operations.top())->priority() >=
		static_cast<Operation*>(p_tkn)->priority())
	{
		operands.push(operations.top());
		operations.pop();
	}
	operations.push(p_tkn);
}

void ArithmeticExpression::R_Bracket_to_postfix
(Stack<Token*>& operations, Stack<Token*>& operands) const
{
	while (operations.top()->str() != "(")
	{
		operands.push(operations.top());
		operations.pop();
	}
	operations.pop();
}

void ArithmeticExpression::BuildPostfix()
{
	Stack<Token*> operands(expression_tkn.size());
	Stack<Token*> operations(expression_tkn.size());
	postfix.clear();
	for (Token* p_tkn : expression_tkn)
	{
		if (p_tkn->type() == Token_type::Operand || p_tkn->type() == Token_type::Num) 
			operands.push(p_tkn);
		else 
		{
			if (p_tkn->str() == "(" ) 
				operations.push(p_tkn);
			else if (p_tkn->str() == ")") 
				R_Bracket_to_postfix(operations, operands);
			else if (static_cast<Operation*>(p_tkn)->is_unary())
				operations.push(p_tkn);
			else 
				Binary_op_to_postfix(operations, operands, p_tkn);
		}
	}
	while (!operations.is_empty())
	{
		operands.push(operations.top());
		operations.pop();
	}
	while (!operands.is_empty())
	{
		postfix.insert(postfix.begin(), operands.top());
		operands.pop();
	} 
}

std::string ArithmeticExpression::GetPostfixStr() const
{
	std::string res;
	for (const Token* p_tkn : postfix)
	{
		if (!res.empty()) res += ' ';
		res += p_tkn->str();
	}
	return res;
}

double ArithmeticExpression::Compute_un_op
(Stack<double>& operand_val, Operation* p_operation) const
{
	double op = operand_val.top();
	operand_val.pop();
	return p_operation->calc(op, 0.0);
}

double ArithmeticExpression::Compute_bin_op
(Stack<double>& operand_val, Operation* p_operation) const
{
	double op2 = operand_val.top();
	operand_val.pop();
	double op1 = operand_val.top();
	operand_val.pop();
	return p_operation->calc(op1, op2);
}

double ArithmeticExpression::Get_var_value
(const std::vector<std::pair<std::string, double>>& vars, Token* p_tkn) const
{
	double x;
	bool found = false;
	for (const auto& p : vars)
	{
		if (p.first == p_tkn->str())
		{
			x = p.second;
			found = true;
			break;
		}
	}
	if (!found) throw std::invalid_argument(std::string("No value for: ") + p_tkn->str());
	return x;
}

double ArithmeticExpression::
Compute(const std::vector<std::pair<std::string, double>>& vars) const
{
	Stack<double> operand_val(expression_tkn.size());
	for (Token* p_tkn : postfix)
	{
		switch (p_tkn->type())
		{
		case(Token_type::Operand):
			operand_val.push(Get_var_value(vars, p_tkn));
			break;
		case(Token_type::Num):
			operand_val.push(static_cast<Number*>(p_tkn)->value());
			break;
		default:
			Operation* p_operation = static_cast<Operation*>(p_tkn);
			if (p_operation->is_unary())
				operand_val.push(Compute_un_op(operand_val, p_operation));
			else
				operand_val.push(Compute_bin_op(operand_val, p_operation));
		}
	}
	return operand_val.top();
}

std::vector<std::string> ArithmeticExpression::GetUnique() const
{
	std::vector<std::string> uniq;
	for (Token* p_tkn : expression_tkn)
	{
		if (p_tkn->type() == Token_type::Operand)
		{
			bool is_uniq_var = true;
			for (std::string& var : uniq)
			{
				if (p_tkn->str() == var)
				{
					is_uniq_var = false;
					break;
				}
			}
			if (is_uniq_var) uniq.push_back(p_tkn->str());
		}
	}
	return uniq;
}

std::vector<std::pair<std::string, double>> ArithmeticExpression::MakeVectorPair() const
{
	std::vector<std::string> uniq_vars = GetUnique();
	std::vector<std::pair<std::string, double>> vars_val;
	if (!uniq_vars.empty())
	{
		std::cout << "\nEnter the variable values\n";
		for (std::string& c : uniq_vars)
		{
			double val;
			std::cout << c << " = ";
			if (!(std::cin >> val)) throw std::invalid_argument("Invalid value");
			vars_val.push_back(std::make_pair(c, val));
		}
	}
	return vars_val;
}