#include "postfix_form.h"
#include <array>
#include <utility>
#include <cmath>
#include <cctype>
#include "stack.h"

unsigned short MAX_KNOWN_SYMBOLS = 30000;
int MAX_EXPRESSION_LENGTH = 1000000000;

using OperationEntry = std::pair<char, unsigned short>;

static constexpr std::array<OperationEntry, 6> KNOWN_OPERATIONS = { {
	{ '+', 1 },
	{ '-', 1 },
	{ '*', 2 },
	{ '/', 2 },
	{ '%', 2 },
	{ '^', 3 }
} };


Symbol::Symbol(int value, unsigned short id)
		: type(number), number_value(value), ID(id) {

	}

Symbol::Symbol(char kind, unsigned short id)
		: type(variable), var_kind(kind), ID(id) {

	}

Symbol::Symbol(char kind, unsigned short prio, unsigned short id)
		: type(operation), oper{ kind, prio }, ID(id) {

	}

Symbol::Symbol(Bracket_type B_type, unsigned short id)
		: type(bracket), bracket_kind(B_type), ID(id) {

	}

bool Symbol::operator==(const Symbol& sym) const{
		if (type != sym.type) return false;
		switch (type) {
		case number:    return number_value == sym.number_value;
		case variable:  return var_kind == sym.var_kind;
		case operation: return oper.op_kind == sym.oper.op_kind
			&& oper.priority == sym.oper.priority;
		case bracket:   return bracket_kind == sym.bracket_kind;
		}
		return false;
	}

bool Symbol::operator!=(const Symbol& sym) const { return !(*this == sym); }

std::ostream& operator<<(std::ostream& os, const Symbol& sym) {
	switch (sym.type) {
	case number:    os << sym.number_value; break;
	case variable:  os << sym.var_kind;     break;
	case operation: os << sym.oper.op_kind; break;
	case bracket:
		os << (sym.bracket_kind == lbracket ? "(" : ")");
		break;
	}
	return os;
}

Expression::Expression() {
	unsigned short id = 0;
	for (const auto& [op, prio] : KNOWN_OPERATIONS) {
		knownsymbols.emplace_back(op, prio, id++);
	}
	operation_count = id;
}

Symbol* Expression::find_operation(char c) {
	for (int i = 0; i < operation_count; i++) {
		if (knownsymbols[i].get_op_kind() == c) {
			return &knownsymbols[i];
		}
	}
	return nullptr;
}

void Expression::add(Symbol* sym) {
	if (sym == nullptr) throw std::invalid_argument("null pointer");
	if (symbol_list.size() >= MAX_EXPRESSION_LENGTH) throw std::invalid_argument("Expression is to long");
	unsigned short sym_id = sym->get_ID();
	if (sym_id >= knownsymbols.size() || &knownsymbols[sym_id] != sym) {
		int i;
		for (i = 0; i < knownsymbols.size(); i++) {
			if (*sym == knownsymbols[i]) {
				break;
			}
		}
		if (i == knownsymbols.size()) {
			knownsymbols.push_back(*sym);
		}
		Symbol* copy = &knownsymbols[i];
		copy->set_ID(i);
		symbol_list.push_back(copy);
	}
	else {
		symbol_list.push_back(sym);
	}
}
Symbol* Expression::take(int pos) const {
	if(pos < 0 || pos >= symbol_list.size()) throw std::invalid_argument("wrong position");
	return symbol_list[pos];
}

std::ostream& operator<<(std::ostream& os, const Expression& exp) {
	for (int i = 0; i < exp.size(); i++) {
		os << *(exp.take(i));
	}
	return os;
}

void parser(Expression& exp, std::string str) {
	exp.clear();

	size_t i = 0;
	const size_t n = str.size();
	bool expect_operand = true;
	int depth = 0;

	try {
		while (i < n) {
			char c = str[i];

			if (c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\v' || c == '\f') {
				++i; continue;
			}

			if (std::isdigit(static_cast<unsigned char>(c))) {
				if (!expect_operand)
					throw std::invalid_argument("отсутствует оператор");
				int value = 0;
				while (i < n && std::isdigit(static_cast<unsigned char>(str[i]))) {
					value = value * 10 + (str[i] - '0');
					++i;
				}
				Symbol tmp(value, 0);
				exp.add(&tmp);
				expect_operand = false;
				continue;
			}
			if (std::isalpha(static_cast<unsigned char>(c))) {
				if (!expect_operand)
					throw std::invalid_argument("отсутствует оператор");
				Symbol tmp(c, 0);
				exp.add(&tmp);
				++i;
				expect_operand = false;
				continue;
			}
			if (c == '(') {
				if (!expect_operand)
					throw std::invalid_argument("отсутствует оператор перед '('");
				Symbol tmp(Bracket_type::lbracket, 0);
				exp.add(&tmp);
				++i;
				++depth;
				expect_operand = true;
				continue;
			}
			if (c == ')') {
				if (depth == 0)
					throw std::invalid_argument("несбалансированные скобки");
				if (expect_operand)
					throw std::invalid_argument("пустые скобки или отсутствует операнд");
				Symbol tmp(Bracket_type::rbracket, 0);
				exp.add(&tmp);
				++i;
				--depth;
				expect_operand = false;
				continue;
			}
			if (Symbol* op = exp.find_operation(c)) {
				if (expect_operand)
					throw std::invalid_argument("отсутствует операнд перед оператором");
				exp.add(op);
				++i;
				expect_operand = true;
				continue;
			}
			throw std::invalid_argument("неизвестный символ");
		}

		if (exp.size() == 0)
			throw std::invalid_argument("пустое выражение");
		if (depth != 0)
			throw std::invalid_argument("несбалансированные скобки");
		if (expect_operand)
			throw std::invalid_argument("выражение заканчивается оператором или '('");
	}
	catch (...) {
		exp.clear();
		throw;
	}
}

void convert_to_postfix(Expression& exp) {
	int e_size = exp.size();
	Stack<Symbol*> ops(e_size), out(e_size);
	for (int i = 0; i < e_size; i++) {
		Symbol* cur = exp.take(i);
		if (cur->get_type() == number || cur->get_type() == variable) {
			out.add(cur);
		}
		else if (cur->get_type() == bracket) {
			if (cur->get_bracket_kind() == lbracket) {
				ops.add(cur);
			}
			else {
				while (!ops.isEmpty() && ops.top()->get_type() != bracket) {
					out.add(ops.take());
				}
				ops.take();
			}
		}
		else {
			while (!ops.isEmpty() && ops.top()->get_type() == operation && ops.top()->get_priority() >= cur->get_priority()) {
				out.add(ops.take());
			}
			ops.add(cur);
		}
	}
	while (!ops.isEmpty()) {
		out.add(ops.take());
	}
	exp.clear();
	while (!out.isEmpty()) {
		ops.add(out.take());
	}
	while (!ops.isEmpty()) {
		exp.add(ops.take());
	}
}

int do_operation(Symbol* sym, int a, int b) {
	switch (sym->get_op_kind()) {
	case '+': return a + b;
	case '-': return a - b;
	case '*': return a * b;
	case '/':
		if (b == 0) throw std::runtime_error("division by zero");
		return a / b;
	case '%':
		if (b == 0) throw std::runtime_error("modulo by zero");
		return a % b;
	case '^': return static_cast<int>(std::pow(a, b));
	}
}



int calculate(Expression& exp) {
	int e_size = exp.size();
	Stack<int> calc(e_size);
	for (int i = 0; i < exp.size(); ++i) {
		Symbol* sym = exp.take(i);
		if (sym->get_type() == number) {
			calc.add(sym->get_number());
		}
		else if (sym->get_type() == variable) {
			int value;
			std::cout << "введите значение переменной " << sym->get_variable() << ":\n";
			std::cin >> value;
			std::cout << "\n";
			sym->convert(value);
			calc.add(sym->get_number());
		}
		else {
			int b = calc.take();
			int a = calc.take();
			calc.add(do_operation(sym, a, b));
		}
	}
	return calc.take();
}
