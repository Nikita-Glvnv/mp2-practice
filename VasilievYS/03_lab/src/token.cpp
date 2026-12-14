#include "token.h"
#include <stdexcept>

std::ostream& operator<<(std::ostream& os, const Token& tkn)
{
	os << tkn.str();
	return os;
}

Token_type Token::type() const
{
	return t_type;
}

std::string Operand::str() const
{
	return name;
}

std::string Number::str() const
{
	return num_str;
}

double Number::value() const
{
	return num_value;
}

std::string Operation::str() const
{
	return std::string(1, tkn);
}

int Operation::priority() const
{
	return tkn_priority;
}

double Plus::calc(double a, double b) const
{
	return a + b;
}

double Minus::calc(double a, double b) const
{
	return a - b;
}

double Mult::calc(double a, double b) const
{
	return a * b;
}

double Div::calc(double a, double b) const
{
	if (b == 0) throw std::invalid_argument("Division by zero!");
	return a / b;
}

double Unary_Plus::calc(double a, double b) const
{
	return a;
}

double Unary_Minus::calc(double a, double b) const
{
	return -a;
}

std::string Unary_Plus::str() const
{
	return std::string("u+");
}

std::string Unary_Minus::str() const
{
	return std::string("u-");
}

std::string L_Bracket::str() const
{
	return std::string(1, tkn);
}

std::string R_Bracket::str() const
{
	return std::string(1, tkn);
}