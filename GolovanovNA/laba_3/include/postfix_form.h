#include <stdexcept>
#include <vector>
#include <iostream>
#include <deque>
#include <string>

unsigned short MAX_KNOWN_SYMBOLS = 30000;
int MAX_EXPRESSION_LENGTH = 1000000000;

enum Symbol_type {
	operation,
	variable,
	number,
	bracket
};

enum Bracket_type {
	lbracket,
	rbracket
};

class Symbol {
private:
	Symbol_type type;
	unsigned short ID;
	union {
		int  number_value;                          // для number
		char var_kind;                              // для variable
		struct {                                    // для operation
			char op_kind;
			unsigned short priority;
		} oper;
		Bracket_type bracket_kind;                          // для bracket
	};
public:
	explicit Symbol(int value, unsigned short id);
	explicit Symbol(char kind, unsigned short id);
	Symbol(Bracket_type type, unsigned short id);
	Symbol(char kind, unsigned short prio, unsigned short id);
	Symbol_type get_type() const { return type; }
	bool operator==(const Symbol& symbol) const;
	bool operator!=(const Symbol& sym) const;
	unsigned short get_ID() const { return ID; };
	int get_number() const {
		if (type != number) throw std::logic_error("wrong symbol type, not a number");
		return number_value;
	}
	char get_variable() const {
		if (type != variable) throw std::logic_error("wrong symbol type, not a variable");
		return var_kind;
	}

	char get_op_kind() const {
		if (type != operation) throw std::logic_error("wrong symbol type, not a operation");
		return oper.op_kind;
	}

	unsigned short get_priority() const {
		if (type != operation) throw std::logic_error("wrong symbol type, not a operation");
		return oper.priority;
	}

	Bracket_type get_bracket_kind() const {
		if (type != bracket) throw std::logic_error("wrong symbol type, not a bracket");
		return bracket_kind;
	}

	void convert(int value) {
		if (type == variable) {
			type = number;
			number_value = value;
		} else throw std::logic_error("wrong symbol type, not a variable");
	}

	void set_ID(unsigned short id) { ID = id; }

	friend std::ostream& operator<<(std::ostream& os, const Symbol& sym);

	~Symbol() = default;
};

class Expression {
private:
	std::deque<Symbol> knownsymbols;
	std::vector<Symbol*> symbol_list;
	unsigned short operation_count;
public:
	Expression();
	Expression(const Expression&) = delete;
	Expression& operator=(const Expression&) = delete;
	Expression(Expression&&) = default;
	Expression& operator=(Expression&&) = default;
	~Expression() = default;
	Symbol* find_operation(char c);
	void add(Symbol* sym);
	Symbol* take(int pos) const;
	int size() const { return symbol_list.size(); };
	void clear() { symbol_list.clear(); };
	friend std::ostream& operator<<(std::ostream& os, const Expression& exp);
};

void parser(Expression &exp, std::string str);

void convert_to_postfix(Expression& exp);

int calculate(Expression& exp);