#include "postfix_form.h"

#include <gtest/gtest.h>
#include <utility>
#include <stdexcept>

TEST(postfix_Symbol, can_create_number)
{
	ASSERT_NO_THROW(Symbol(5, 0));
}

TEST(postfix_Symbol, can_create_variable)
{
	ASSERT_NO_THROW(Symbol('x', 0));
}

TEST(postfix_Symbol, can_create_bracket)
{
	ASSERT_NO_THROW(Symbol(lbracket, 0));
}

TEST(postfix_Symbol, can_create_operation)
{
	ASSERT_NO_THROW(Symbol('+', 1, 0));
}

TEST(postfix_Symbol, can_get_symbol_type)
{
	Symbol s(5, 0);
	ASSERT_TRUE(s.get_type() == number);
}

TEST(postfix_Symbol, can_compare_symbols)
{
	Symbol s(5, 0);
	Symbol m(5, 1);
	ASSERT_NO_THROW(s == m);
}

TEST(postfix_Symbol, can_compare_different_types_of_symbols)
{
	Symbol s(5, 0);
	Symbol m('x', 0);
	ASSERT_NO_THROW(s == m);
}

TEST(postfix_Symbol, can_Get_ID)
{
	Symbol s(5, 0);
	ASSERT_TRUE(s.get_ID() == 0);
}

TEST(postfix_Symbol, can_Get_number_body)
{
	Symbol s(5, 0);
	ASSERT_TRUE(s.get_number() == 5);
}

TEST(postfix_Symbol, can_Get_bracket_body)
{
	Symbol s(lbracket, 0);
	ASSERT_TRUE(s.get_bracket_kind() == lbracket);
}

TEST(postfix_Symbol, can_Get_operation_body)
{
	Symbol s('+', 0, 0);
	ASSERT_TRUE(s.get_op_kind() == '+');
	ASSERT_TRUE(s.get_priority() == 0);
}

TEST(postfix_Symbol, can_Get_variable_body)
{
	Symbol s('x', 0);
	ASSERT_TRUE(s.get_variable() == 'x');
}

TEST(postfix_Symbol, cant_use_different_kind_operator)
{
	Symbol s(5, 0);
	EXPECT_ANY_THROW(s.get_op_kind());
}

TEST(postfix_Symbol, can_conwert_variable)
{
	Symbol s('x', 0);
	ASSERT_NO_THROW(s.convert(5));
}

TEST(postfix_Symbol, conwert_makes_number)
{
	Symbol s('x', 0);
	s.convert(5);
	ASSERT_TRUE(s.get_type() == number);
}

TEST(postfix_Symbol, convert_sets_number_correctly)
{
	Symbol s('x', 0);
	s.convert(5);
	EXPECT_TRUE(s.get_number() == 5);
}

TEST(postfix_Symbol, cant_convert_not_variable)
{
	Symbol s(5, 0);
	EXPECT_ANY_THROW(s.convert(5));
}

TEST(postfix_Symbol, can_set_ID)
{
	Symbol s(5, 0);
	ASSERT_NO_THROW(s.set_ID(1));
}

TEST(postfix_Symbol, ID_set_is_correct)
{
	Symbol s(5, 0);
	s.set_ID(1);
	EXPECT_TRUE(s.get_ID() == 1);
}

TEST(postfix_Expression, can_create_Expression)
{
	ASSERT_NO_THROW(Expression exp());
}

TEST(postfix_Expression, can_move_construct_Expression)
{
	Expression original;
	ASSERT_NO_THROW(Expression moved(std::move(original)));
}

TEST(postfix_Expression, can_move_assign_Expression)
{
	Expression a;
	Expression b;
	ASSERT_NO_THROW(b = std::move(a));
}

TEST(postfix_Expression, move_constructed_is_empty)
{
	Expression original;
	Expression moved(std::move(original));
	EXPECT_NO_THROW(moved.size());
}

TEST(postfix_Expression, copy_constructor_is_deleted)
{
	static_assert(!std::is_copy_constructible<Expression>::value,
		"Expression must not be copy constructible");
	SUCCEED();
}

TEST(postfix_Expression, copy_assignment_is_deleted)
{
	static_assert(!std::is_copy_assignable<Expression>::value,
		"Expression must not be copy assignable");
	SUCCEED();
}

TEST(postfix_Expression, move_constructor_is_available)
{
	static_assert(std::is_move_constructible<Expression>::value,
		"Expression must be move constructible");
	SUCCEED();
}

TEST(postfix_Expression, move_assignment_is_available)
{
	static_assert(std::is_move_assignable<Expression>::value,
		"Expression must be move assignable");
	SUCCEED();
}

TEST(postfix_Expression, find_operation_returns_non_null_for_known_op)
{
	Expression exp;
	Symbol* op = exp.find_operation('+');
	ASSERT_NE(op, nullptr);
	EXPECT_EQ(op->get_type(), Symbol_type::operation);
	EXPECT_EQ(op->get_op_kind(), '+');
}

TEST(postfix_Expression, find_operation_returns_null_for_unknown)
{
	Expression exp;
	EXPECT_EQ(exp.find_operation('@'), nullptr);
}

TEST(postfix_Expression, find_operation_finds_with_priority)
{
	Expression exp;
	Symbol* plus = exp.find_operation('+');
	Symbol* mul = exp.find_operation('*');
	EXPECT_LT(plus->get_priority(), mul->get_priority());
}

TEST(postfix_Expression, find_operation_returns_pointer_into_knownsymbols)
{
	Expression exp;
	Symbol* op = exp.find_operation('+');
	EXPECT_EQ(exp.find_operation('+'), op);
}

TEST(postfix_Expression, find_operation_does_not_find_digits)
{
	Expression exp;
	EXPECT_EQ(exp.find_operation('a'), nullptr);
}

TEST(postfix_Expression, can_get_size)
{
	Expression exp;
	ASSERT_NO_THROW(exp.size());
}

TEST(postfix_Expression, add_throws_on_null)
{
	Expression exp;
	ASSERT_THROW(exp.add(nullptr), std::invalid_argument);
}

TEST(postfix_Expression, add_increases_size_by_one)
{
	Expression exp;
	int before = exp.size();
	Symbol s(5, 0);
	exp.add(&s);
	EXPECT_EQ(exp.size(), before + 1);
}

TEST(postfix_Expression, add_does_not_increase_size_on_throw)
{
	Expression exp;
	int before = exp.size();
	ASSERT_THROW(exp.add(nullptr), std::invalid_argument);
	EXPECT_EQ(exp.size(), before);
}

TEST(postfix_Expression, add_known_symbol_keeps_its_id)
{
	Expression exp;
	Symbol* op = exp.find_operation('+');
	ASSERT_NE(op, nullptr);
	unsigned short original_id = op->get_ID();
	exp.add(op);
	EXPECT_EQ(exp.take(0)->get_ID(), original_id);
}

TEST(postfix_Expression, add_twice_increases_size_by_two)
{
	Expression exp;
	int before = exp.size();
	Symbol a(1, 0), b(2, 0);
	exp.add(&a);
	exp.add(&b);
	EXPECT_EQ(exp.size(), before + 2);
}

TEST(postfix_Expression, add_nullptr_does_not_modify_symbol_list)
{
	Expression exp;
	Symbol s(5, 0);
	exp.add(&s);
	int size_after_valid = exp.size();
	ASSERT_THROW(exp.add(nullptr), std::invalid_argument);
	EXPECT_EQ(exp.size(), size_after_valid);
}

TEST(postfix_Expression, can_take)
{
	Expression exp;
	Symbol s(5, 0);
	exp.add(&s);
	ASSERT_NO_THROW(exp.take(0));
}

TEST(postfix_Expression, take_throws_on_negative_index)
{
	Expression exp;
	Symbol s(5, 0);
	exp.add(&s);
	ASSERT_ANY_THROW(exp.take(-1));
}

TEST(postfix_Expression, take_throws_on_index_equal_to_size)
{
	Expression exp;
	Symbol s(5, 0);
	exp.add(&s);
	ASSERT_ANY_THROW(exp.take(1));
}

TEST(postfix_Expression, take_throws_on_empty_expression)
{
	Expression exp;
	ASSERT_ANY_THROW(exp.take(0));
}

TEST(postfix_Expression, take_does_not_change_size)
{
	Expression exp;
	Symbol s(5, 0);
	exp.add(&s);
	exp.take(0);
	EXPECT_EQ(exp.size(), 1);
}

TEST(postfix_Expression, take_returns_same_pointer_as_added_known_symbol)
{
	Expression exp;
	Symbol* op = exp.find_operation('+');
	exp.add(op);
	EXPECT_EQ(exp.take(0), op);
}

TEST(postfix_Expression, take_returns_pointer_to_symbol_with_correct_type)
{
	Expression exp;
	Symbol s(5, 0);
	exp.add(&s);
	EXPECT_EQ(exp.take(0)->get_type(), Symbol_type::number);
}

TEST(postfix_Expression, can_clear_expression)
{
	Expression exp;
	ASSERT_NO_THROW(exp.clear());
}

TEST(postfix_Expression, actualy_clears)
{
	Expression exp;
	Symbol s(5, 0);
	exp.add(&s);
	exp.clear();
	EXPECT_EQ(exp.size(), 0);
}

TEST(ParserTest, parser_works) {
	Expression exp;
	ASSERT_NO_THROW(parser(exp, "1+2"));
}

TEST(ParserTest, parses_simple_expression) {
	Expression exp;
	parser(exp, "5+3");

	ASSERT_EQ(exp.size(), 3);
	EXPECT_EQ(exp.take(0)->get_type(), number);
	EXPECT_EQ(exp.take(0)->get_number(), 5);
	EXPECT_EQ(exp.take(1)->get_type(), operation);
	EXPECT_EQ(exp.take(1)->get_op_kind(), '+');
	EXPECT_EQ(exp.take(2)->get_type(), number);
	EXPECT_EQ(exp.take(2)->get_number(), 3);
}

TEST(ParserTest, parses_expression_with_priorities) {
	Expression exp;
	parser(exp, "5+3*2*4+1");

	ASSERT_EQ(exp.size(), 9);
	EXPECT_EQ(exp.take(0)->get_number(), 5);
	EXPECT_EQ(exp.take(1)->get_op_kind(), '+');
	EXPECT_EQ(exp.take(2)->get_number(), 3);
	EXPECT_EQ(exp.take(3)->get_op_kind(), '*');
	EXPECT_EQ(exp.take(4)->get_number(), 2);
	EXPECT_EQ(exp.take(5)->get_op_kind(), '*');
	EXPECT_EQ(exp.take(6)->get_number(), 4);
	EXPECT_EQ(exp.take(7)->get_op_kind(), '+');
	EXPECT_EQ(exp.take(8)->get_number(), 1);
}

TEST(ParserTest, parses_expression_with_brackets) {
	Expression exp;
	parser(exp, "(5+3)*2");

	ASSERT_EQ(exp.size(), 7);
	EXPECT_EQ(exp.take(0)->get_type(), bracket);
	EXPECT_EQ(exp.take(0)->get_bracket_kind(), lbracket);
	EXPECT_EQ(exp.take(1)->get_number(), 5);
	EXPECT_EQ(exp.take(2)->get_op_kind(), '+');
	EXPECT_EQ(exp.take(3)->get_number(), 3);
	EXPECT_EQ(exp.take(4)->get_type(), bracket);
	EXPECT_EQ(exp.take(4)->get_bracket_kind(), rbracket);
	EXPECT_EQ(exp.take(5)->get_op_kind(), '*');
	EXPECT_EQ(exp.take(6)->get_number(), 2);
}

TEST(ParserTest, error_empty_expression) {
	Expression exp;
	EXPECT_ANY_THROW(parser(exp, ""));
}

TEST(ParserTest, error_whitespace_only) {
	Expression exp;
	EXPECT_ANY_THROW(parser(exp, "   \t\n"));
}

TEST(ParserTest, error_missing_operator_between_numbers) {
	Expression exp;
	EXPECT_ANY_THROW(parser(exp, "2 3"));
}

TEST(ParserTest, error_missing_operator_between_variables) {
	Expression exp;
	EXPECT_ANY_THROW(parser(exp, "x y"));
}

TEST(ParserTest, error_leading_operator) {
	Expression exp;
	EXPECT_ANY_THROW(parser(exp, "*2"));
}

TEST(ParserTest, error_trailing_operator) {
	Expression exp;
	EXPECT_ANY_THROW(parser(exp, "2+"));
}

TEST(ParserTest, error_two_operators_in_row) {
	Expression exp;
	EXPECT_ANY_THROW(parser(exp, "2+*3"));
}

TEST(ParserTest, error_missing_closing_bracket) {
	Expression exp;
	EXPECT_ANY_THROW(parser(exp, "(1+2"));
}

TEST(ParserTest, error_extra_closing_bracket) {
	Expression exp;
	EXPECT_ANY_THROW(parser(exp, "1+2)"));
}

TEST(ParserTest, error_empty_brackets) {
	Expression exp;
	EXPECT_ANY_THROW(parser(exp, "()"));
}

TEST(ParserTest, error_operator_after_open_bracket) {
	Expression exp;
	EXPECT_ANY_THROW(parser(exp, "(+2)"));
}

TEST(ParserTest, error_operator_before_close_bracket) {
	Expression exp;
	EXPECT_ANY_THROW(parser(exp, "(1+)"));
}

TEST(ParserTest, error_unknown_character) {
	Expression exp;
	EXPECT_ANY_THROW(parser(exp, "2 & 3"));
}

TEST(ParserTest, error_implicit_multiplication_before_bracket) {
	Expression exp;
	EXPECT_ANY_THROW(parser(exp, "2(3+4)"));
}

TEST(ParserTest, error_trailing_open_bracket) {
	Expression exp;
	EXPECT_ANY_THROW(parser(exp, "2+("));
}

TEST(ParserTest, parse_into_filled_expression) {
	Expression exp;
	parser(exp, "1+2+3");
	ASSERT_EQ(exp.size(), 5);

	parser(exp, "9");

	ASSERT_EQ(exp.size(), 1);
	EXPECT_EQ(exp.take(0)->get_type(), number);
	EXPECT_EQ(exp.take(0)->get_number(), 9);
}

TEST(ConvertToPostfixTest, convert_to_postfix_works) {
	Expression exp;
	parser(exp, "1+2");
	ASSERT_NO_THROW(convert_to_postfix(exp));
}

TEST(ConvertToPostfixTest, converts_simple_expression) {
	Expression exp;
	parser(exp, "1+2");
	convert_to_postfix(exp);

	ASSERT_EQ(exp.size(), 3);
	EXPECT_EQ(exp.take(0)->get_type(), number);
	EXPECT_EQ(exp.take(0)->get_number(), 1);
	EXPECT_EQ(exp.take(1)->get_type(), number);
	EXPECT_EQ(exp.take(1)->get_number(), 2);
	EXPECT_EQ(exp.take(2)->get_type(), operation);
	EXPECT_EQ(exp.take(2)->get_op_kind(), '+');
}

TEST(ConvertToPostfixTest, converts_left_associative_same_priority) {
	Expression exp;
	parser(exp, "1-2-3");
	convert_to_postfix(exp);

	ASSERT_EQ(exp.size(), 5);
	EXPECT_EQ(exp.take(0)->get_number(), 1);
	EXPECT_EQ(exp.take(1)->get_number(), 2);
	EXPECT_EQ(exp.take(2)->get_op_kind(), '-');
	EXPECT_EQ(exp.take(3)->get_number(), 3);
	EXPECT_EQ(exp.take(4)->get_op_kind(), '-');
}

TEST(ConvertToPostfixTest, converts_expression_with_priorities) {
	Expression exp;
	parser(exp, "1+2*3");
	convert_to_postfix(exp);

	ASSERT_EQ(exp.size(), 5);
	EXPECT_EQ(exp.take(0)->get_number(), 1);
	EXPECT_EQ(exp.take(1)->get_number(), 2);
	EXPECT_EQ(exp.take(2)->get_number(), 3);
	EXPECT_EQ(exp.take(3)->get_op_kind(), '*');
	EXPECT_EQ(exp.take(4)->get_op_kind(), '+');
}

TEST(ConvertToPostfixTest, converts_priority_operator_first) {
	Expression exp;
	parser(exp, "1*2+3");
	convert_to_postfix(exp);

	ASSERT_EQ(exp.size(), 5);
	EXPECT_EQ(exp.take(0)->get_number(), 1);
	EXPECT_EQ(exp.take(1)->get_number(), 2);
	EXPECT_EQ(exp.take(2)->get_op_kind(), '*');
	EXPECT_EQ(exp.take(3)->get_number(), 3);
	EXPECT_EQ(exp.take(4)->get_op_kind(), '+');
}

TEST(ConvertToPostfixTest, converts_expression_with_brackets) {
	Expression exp;
	parser(exp, "(1+2)*3");
	convert_to_postfix(exp);

	ASSERT_EQ(exp.size(), 5);
	EXPECT_EQ(exp.take(0)->get_number(), 1);
	EXPECT_EQ(exp.take(1)->get_number(), 2);
	EXPECT_EQ(exp.take(2)->get_op_kind(), '+');
	EXPECT_EQ(exp.take(3)->get_number(), 3);
	EXPECT_EQ(exp.take(4)->get_op_kind(), '*');
}

TEST(ConvertToPostfixTest, converts_brackets_change_priority) {
	Expression exp;
	parser(exp, "1*(2+3)");
	convert_to_postfix(exp);

	ASSERT_EQ(exp.size(), 5);
	EXPECT_EQ(exp.take(0)->get_number(), 1);
	EXPECT_EQ(exp.take(1)->get_number(), 2);
	EXPECT_EQ(exp.take(2)->get_number(), 3);
	EXPECT_EQ(exp.take(3)->get_op_kind(), '+');
	EXPECT_EQ(exp.take(4)->get_op_kind(), '*');
}

TEST(ConvertToPostfixTest, converts_nested_brackets) {
	Expression exp;
	parser(exp, "((1+2))");
	convert_to_postfix(exp);

	ASSERT_EQ(exp.size(), 3);
	EXPECT_EQ(exp.take(0)->get_number(), 1);
	EXPECT_EQ(exp.take(1)->get_number(), 2);
	EXPECT_EQ(exp.take(2)->get_op_kind(), '+');
}

TEST(ConvertToPostfixTest, converts_expression_with_variables) {
	Expression exp;
	parser(exp, "a+b*c");
	convert_to_postfix(exp);

	ASSERT_EQ(exp.size(), 5);
	EXPECT_EQ(exp.take(0)->get_type(), variable);
	EXPECT_EQ(exp.take(0)->get_variable(), 'a');
	EXPECT_EQ(exp.take(1)->get_type(), variable);
	EXPECT_EQ(exp.take(1)->get_variable(), 'b');
	EXPECT_EQ(exp.take(2)->get_type(), variable);
	EXPECT_EQ(exp.take(2)->get_variable(), 'c');
	EXPECT_EQ(exp.take(3)->get_op_kind(), '*');
	EXPECT_EQ(exp.take(4)->get_op_kind(), '+');
}

TEST(ConvertToPostfixTest, converts_complex_expression) {
	Expression exp;
	parser(exp, "1+2*3-4/5");
	convert_to_postfix(exp);

	ASSERT_EQ(exp.size(), 9);
	EXPECT_EQ(exp.take(0)->get_number(), 1);
	EXPECT_EQ(exp.take(1)->get_number(), 2);
	EXPECT_EQ(exp.take(2)->get_number(), 3);
	EXPECT_EQ(exp.take(3)->get_op_kind(), '*');
	EXPECT_EQ(exp.take(4)->get_op_kind(), '+');
	EXPECT_EQ(exp.take(5)->get_number(), 4);
	EXPECT_EQ(exp.take(6)->get_number(), 5);
	EXPECT_EQ(exp.take(7)->get_op_kind(), '/');
	EXPECT_EQ(exp.take(8)->get_op_kind(), '-');
}

TEST(ConvertToPostfixTest, converts_two_bracket_groups) {
	Expression exp;
	parser(exp, "(a+b)*(c-d)");
	convert_to_postfix(exp);

	ASSERT_EQ(exp.size(), 7);
	EXPECT_EQ(exp.take(0)->get_variable(), 'a');
	EXPECT_EQ(exp.take(1)->get_variable(), 'b');
	EXPECT_EQ(exp.take(2)->get_op_kind(), '+');
	EXPECT_EQ(exp.take(3)->get_variable(), 'c');
	EXPECT_EQ(exp.take(4)->get_variable(), 'd');
	EXPECT_EQ(exp.take(5)->get_op_kind(), '-');
	EXPECT_EQ(exp.take(6)->get_op_kind(), '*');
}

TEST(CalculateTest, calculate_works) {
	Expression exp;
	parser(exp, "1+2");
	convert_to_postfix(exp);
	ASSERT_NO_THROW(calculate(exp));
}

TEST(CalculateTest, calculates_addition) {
	Expression exp;
	parser(exp, "1+2");
	convert_to_postfix(exp);
	EXPECT_EQ(calculate(exp), 3);
}

TEST(CalculateTest, calculates_subtraction) {
	Expression exp;
	parser(exp, "5-3");
	convert_to_postfix(exp);
	EXPECT_EQ(calculate(exp), 2);
}

TEST(CalculateTest, calculates_multiplication) {
	Expression exp;
	parser(exp, "5*3");
	convert_to_postfix(exp);
	EXPECT_EQ(calculate(exp), 15);
}

TEST(CalculateTest, calculates_division) {
	Expression exp;
	parser(exp, "6/3");
	convert_to_postfix(exp);
	EXPECT_EQ(calculate(exp), 2);
}

TEST(CalculateTest, calculates_modulo) {
	Expression exp;
	parser(exp, "7%3");
	convert_to_postfix(exp);
	EXPECT_EQ(calculate(exp), 1);
}

TEST(CalculateTest, calculates_power) {
	Expression exp;
	parser(exp, "2^3");
	convert_to_postfix(exp);
	EXPECT_EQ(calculate(exp), 8);
}

TEST(CalculateTest, calculates_with_priorities) {
	Expression exp;
	parser(exp, "1+2*3");
	convert_to_postfix(exp);
	EXPECT_EQ(calculate(exp), 7);
}

TEST(CalculateTest, calculates_with_brackets) {
	Expression exp;
	parser(exp, "(1+2)*3");
	convert_to_postfix(exp);
	EXPECT_EQ(calculate(exp), 9);
}

TEST(CalculateTest, calculates_left_associative_subtraction) {
	Expression exp;
	parser(exp, "10-3-2");
	convert_to_postfix(exp);
	EXPECT_EQ(calculate(exp), 5);
}

TEST(CalculateTest, calculates_negative_result) {
	Expression exp;
	parser(exp, "1-5");
	convert_to_postfix(exp);
	EXPECT_EQ(calculate(exp), -4);
}

TEST(CalculateTest, calculates_complex_expression) {
	Expression exp;
	parser(exp, "1+2*3-4/2");
	convert_to_postfix(exp);
	EXPECT_EQ(calculate(exp), 5);
}

TEST(CalculateTest, error_division_by_zero) {
	Expression exp;
	parser(exp, "1/0");
	convert_to_postfix(exp);
	EXPECT_ANY_THROW(calculate(exp));
}

TEST(CalculateTest, error_modulo_by_zero) {
	Expression exp;
	parser(exp, "1%0");
	convert_to_postfix(exp);
	EXPECT_ANY_THROW(calculate(exp));
}