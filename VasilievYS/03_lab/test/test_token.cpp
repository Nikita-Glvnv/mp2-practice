#include "token.h"
#include <gtest/gtest.h>

TEST(Token, operand_has_operand_type)
{
	Operand t("a");
	EXPECT_EQ(Token_type::Operand, t.type());
}

TEST(Token, number_has_num_type)
{
	Number t("2");
	EXPECT_EQ(Token_type::Num, t.type());
}

TEST(Token, plus_has_operation_type)
{ 
	Plus t;
	EXPECT_EQ(Token_type::Operation, t.type());
}

TEST(Token, minus_has_operation_type)
{
	Minus t;
	EXPECT_EQ(Token_type::Operation, t.type());
}

TEST(Token, mult_has_operation_type)
{
	Mult t;
	EXPECT_EQ(Token_type::Operation, t.type());
}

TEST(Token, div_has_operation_type)
{
	Div t;
	EXPECT_EQ(Token_type::Operation, t.type());
}

TEST(Token, left_bracket_has_bracket_type)
{
	L_Bracket t;
	EXPECT_EQ(Token_type::Bracket, t.type());
}

TEST(Token, right_bracket_has_bracket_type)
{
	R_Bracket t;
	EXPECT_EQ(Token_type::Bracket, t.type());
}

TEST(Token, operand_str_returns_name)
{
	Operand t("test");
	EXPECT_EQ("test", t.str());
}

TEST(Token, operand_str_with_digit)
{
	Operand t("x1");
	EXPECT_EQ("x1", t.str());
}

TEST(Token, operand_str_with_underscore)
{
	Operand t("_a");
	EXPECT_EQ("_a", t.str());
}

TEST(Token, number_str_returns_integer_str)
{
	Number t("42");
	EXPECT_EQ("42", t.str());
}

TEST(Token, number_str_returns_fraction_str)
{
	Number t("2.5");
	EXPECT_EQ("2.5", t.str());
}

TEST(Token, plus_str)
{
	Plus t;
	EXPECT_EQ("+", t.str());
}

TEST(Token, minus_str)
{
	Minus t;
	EXPECT_EQ("-", t.str());
}

TEST(Token, mult_str)
{
	Mult t;
	EXPECT_EQ("*", t.str());
}

TEST(Token, div_str)
{
	Div t;
	EXPECT_EQ("/", t.str());
}

TEST(Token, left_bracket_str)
{
	L_Bracket t;
	EXPECT_EQ("(", t.str());
}

TEST(Token, right_bracket_str)
{
	R_Bracket t;
	EXPECT_EQ(")", t.str());
}

TEST(Token, number_value_of_integer)
{
	Number t("42");
	EXPECT_DOUBLE_EQ(42.0, t.value());
}

TEST(Token, number_value_of_fraction)
{
	Number t("2.5");
	EXPECT_DOUBLE_EQ(2.5, t.value());
}

TEST(Token, number_value_of_multi_digit_fraction)
{
	Number t("10.125");
	EXPECT_DOUBLE_EQ(10.125, t.value());
}

TEST(Token, number_of_text_throws)
{
	ASSERT_ANY_THROW(Number t("abc"));
}

TEST(Token, plus_priority_is_2)
{
	Plus t;
	EXPECT_EQ(2, t.priority());
}

TEST(Token, minus_priority_is_2)
{
	Minus t;
	EXPECT_EQ(2, t.priority());
}

TEST(Token, mult_priority_is_3)
{
	Mult t;
	EXPECT_EQ(3, t.priority());
}

TEST(Token, div_priority_is_3)
{
	Div t;
	EXPECT_EQ(3, t.priority());
}

TEST(Token, plus_calc_adds_numbers)
{
	Plus t;
	EXPECT_DOUBLE_EQ(5.0, t.calc(2.0, 3.0));
}

TEST(Token, plus_calc_adds_negative_numbers)
{
	Plus t;
	EXPECT_DOUBLE_EQ(-5.0, t.calc(-2.0, -3.0));
}

TEST(Token, plus_calc_adds_fractions)
{
	Plus t;
	EXPECT_DOUBLE_EQ(3.75, t.calc(1.25, 2.5));
}

TEST(Token, minus_calc_subtracts_numbers)
{
	Minus t;
	EXPECT_DOUBLE_EQ(2.0, t.calc(5.0, 3.0));
} 

TEST(Token, minus_calc_subtracts_negative_number)
{
	Minus t;
	EXPECT_DOUBLE_EQ(7.0, t.calc(4.0, -3.0));
}

TEST(Token, minus_calc_subtracts_fractions)
{
	Minus t;
	EXPECT_DOUBLE_EQ(1.25, t.calc(3.75, 2.5));
}

TEST(Token, mult_calc_multiplies_numbers)
{
	Mult t;
	EXPECT_DOUBLE_EQ(12.0, t.calc(4.0, 3.0));
}

TEST(Token, mult_calc_with_negative_number)
{
	Mult t;
	EXPECT_DOUBLE_EQ(-6.0, t.calc(-2.0, 3.0));
}

TEST(Token, mult_calc_multiplies_fractions)
{
	Mult t;
	EXPECT_DOUBLE_EQ(5.0, t.calc(2.5, 2.0));
}

TEST(Token, div_calc_divides_numbers)
{
	Div t;
	EXPECT_DOUBLE_EQ(4.0, t.calc(8.0, 2.0));
}

TEST(Token, div_calc_gives_fraction)
{
	Div t;
	EXPECT_DOUBLE_EQ(2.5, t.calc(10.0, 4.0));
}

TEST(Token, div_calc_with_negative_numbers)
{
	Div t;
	EXPECT_DOUBLE_EQ(-2.0, t.calc(6.0, -3.0));
}

TEST(Token, div_calc_of_zero_by_number_is_zero)
{
	Div t;
	EXPECT_DOUBLE_EQ(0.0, t.calc(0.0, 5.0));
}

TEST(Token, div_calc_by_zero_throws)
{
	Div t;
	ASSERT_THROW(t.calc(1.0, 0.0), std::invalid_argument);
}

TEST(Token, unary_plus_calc_one_argument)
{
	Unary_Plus t;
	EXPECT_DOUBLE_EQ(1.25, t.calc(1.25));
}

TEST(Token, unary_minus_calc_one_argument)
{
	Unary_Minus t;
	EXPECT_DOUBLE_EQ(-1.25, t.calc(1.25));
}