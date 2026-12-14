#ifndef __POSTFIX_FORM_H__
#define __POSTFIX_FORM_H__
#include<vector>
#include<utility>
#include<string>
#include"stack.h"
#include"token.h"

class ArithmeticExpression
{
	std::vector<Token*> expression_tkn;
	std::vector<Token*> postfix;
	void tokenize(const std::string& exp);
	void validate() const;
	void BuildPostfix();

	bool isLetter(char) const;
	bool isDigit(char) const;
	bool expectOperand() const;
	void Parse_word(const std::string&, size_t&);
	void Parse_number(const std::string&, size_t&);
	void Validate_Operand(bool&, Token*) const;
	void Validate_Operation(bool&, Token*) const;
	void Binary_op_to_postfix(Stack<Token*>&, Stack<Token*>&, Token*) const;
	void R_Bracket_to_postfix(Stack<Token*>&, Stack<Token*>&) const;
	double Get_var_value(const std::vector<std::pair<std::string, double>>&, Token*) const;
	double Compute_un_op(Stack<double>& operand_val, Operation* p_operation) const;
	double Compute_bin_op(Stack<double>& operand_val, Operation* p_operation) const;
	std::vector<std::string> GetUnique() const;
public:
	ArithmeticExpression(const std::string& exp);
	ArithmeticExpression(const ArithmeticExpression&);
	const ArithmeticExpression& operator=(const ArithmeticExpression&); 
	double Compute(const std::vector<std::pair<std::string, double>>&) const;
	std::string GetPostfixStr() const;
	std::vector<std::pair<std::string, double>> MakeVectorPair() const;
	~ArithmeticExpression() { for (Token* tkn : expression_tkn) delete tkn; }
};

#endif 