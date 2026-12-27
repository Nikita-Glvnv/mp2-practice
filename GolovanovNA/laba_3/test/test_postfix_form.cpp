#include "postfix_form.h"

#include <gtest/gtest.h>
#include <utility>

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
	ASSERT_TRUE(s.get_number() == 0);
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
	Symbol s(5, 0);
	ASSERT_TRUE(s.get_number() == 0);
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
	ASSERT_NO_THROW(Expression());
}

TEST(postfix_Expression, can_create_Expression)
{
	ASSERT_NO_THROW(Expression());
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
	ASSERT_THROW(exp.take(-1), std::out_of_range);
}

TEST(postfix_Expression, take_throws_on_index_equal_to_size)
{
	Expression exp;
	Symbol s(5, 0);
	exp.add(&s);
	ASSERT_THROW(exp.take(1), std::out_of_range);
}

TEST(postfix_Expression, take_throws_on_empty_expression)
{
	Expression exp;
	ASSERT_THROW(exp.take(0), std::out_of_range);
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