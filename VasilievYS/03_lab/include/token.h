#ifndef _TOKEN_H_
#define _TOKEN_H_

#include<string>
#include<iostream>
#include<ostream>

enum class Token_type { Operand, Operation, Bracket, Num };

struct Token
{
	const Token_type t_type;
	friend std::ostream& operator<<(std::ostream& os, const Token&);
	Token_type type() const;

	virtual std::string str() const = 0;
	virtual ~Token() = default;
	virtual Token* clone() const = 0;
protected:
	Token(Token_type t) : t_type(t) {};
};

struct Number : Token
{
	const std::string num_str;
	const double num_value;
	Number(const std::string& n) :
		Token(Token_type::Num), num_str(n), num_value(stod(n)) {
	};
	std::string str() const override;
	double value() const;
	Token* clone() const override 
	{ return new Number(*this); }
};

struct Operand : Token
{
	const std::string name;
	Operand(const std::string& n) :
		Token(Token_type::Operand), name(n) {};
	std::string str() const override;
	Token* clone() const override
	{ return new Operand(*this); }
};

struct Operation : Token
{
	const char tkn; 
	const int tkn_priority;
	std::string str() const override;
	int priority() const;
	virtual bool is_unary() const { return false; }
	virtual double calc(double a, double b) const = 0;
protected:
	Operation(char s, int p)
		: Token(Token_type::Operation), tkn(s), tkn_priority(p) {
	}
};

struct Unary_Plus : Operation
{
	Unary_Plus() : Operation('+', 4) {};
	std::string str() const override;
	bool is_unary() const override { return true; }
	double calc(double a, double b = 0.0) const override;
	Token* clone() const override
	{ return new Unary_Plus(*this); }
};

struct Unary_Minus : Operation
{
	Unary_Minus() : Operation('-', 4) {};
	std::string str() const override;
	bool is_unary() const override { return true; }
	double calc(double a, double b = 0.0) const override;
	Token* clone() const override
	{ return new Unary_Minus(*this); }
};

struct Plus : Operation
{
	Plus() : Operation('+', 2) {};
	double calc(double a, double b) const override;
	Token* clone() const override
	{ return new Plus(*this); }
};
struct Minus : Operation
{
	Minus() : Operation('-', 2) {};
	double calc(double a, double b) const override;
	Token* clone() const override
	{ return new Minus(*this); }
};
struct Mult : Operation
{
	Mult() : Operation('*', 3) {};
	double calc(double a, double b) const override;
	Token* clone() const override
	{ return new Mult(*this); }
};
struct Div : Operation
{
	Div() : Operation('/', 3) {};
	double calc(double a, double b) const override;
	Token* clone() const override
	{ return new Div(*this); }
};

struct L_Bracket : Token
{
	const char tkn;
	std::string str() const override;
	L_Bracket() :
		Token(Token_type::Bracket), tkn('(') {
	};
	Token* clone() const override
	{ return new L_Bracket(*this); }
};

struct R_Bracket : Token
{
	const char tkn;
	std::string str() const override;
	R_Bracket() :
		Token(Token_type::Bracket), tkn(')') {
	};
	Token* clone() const override
	{ return new R_Bracket(*this); }
};
#endif 