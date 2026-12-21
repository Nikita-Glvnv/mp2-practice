
enum Symbol_type {
	operation,
	variable
};

class Symbol {
protected:
	Symbol_type type;
	int ID;
	static int count;
	char viev;
public:
	Symbol(char c, Symbol_type tip);
	Symbol(Symbol& sm);
	Symbol(Symbol*& sm);
	~Symbol();
	char getviev();
};

class operation : public Symbol
