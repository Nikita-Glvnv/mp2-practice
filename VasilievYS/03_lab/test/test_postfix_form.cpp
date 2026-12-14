#include"postfix_form.h"
#include<gtest/gtest.h>

TEST(ArithmeticExpression, can_create_expression_with_single_operand)
{
	ASSERT_NO_THROW(ArithmeticExpression e("a"));
}

TEST(ArithmeticExpression, can_create_valid_expressions)
{
	const std::string good[] = {
		"a", "A", "(a)", "((a))", "a+b", "a - b", " a + b ", "a+b*c",
		"(a+b)*c", "a*(b+c)/d", "(a)+(b)", "a-(b-c)", "((((a+b))))*c"
	};
	for (const std::string& s : good)
	{
		EXPECT_NO_THROW(ArithmeticExpression exp(s));
	}
}

TEST(ArithmeticExpression, cant_create_empty_expression)
{
	ASSERT_ANY_THROW(ArithmeticExpression exp(""));
}

TEST(ArithmeticExpression, throws_with_wrong_brackets)
{
	const std::string bad[] = {
		"(a", "a)", "(a+b", "a+b)", "(a+b))", ")a(", "a+b)(", "((a)"
	};
	for (const std::string& s : bad)
	{
		EXPECT_ANY_THROW(ArithmeticExpression e(s));
	}
}

TEST(ArithmeticExpression, throws_with_wrong_operations)
{
	const std::string bad[] = {
		 "*a", "a+", "a-", "a+*b", "a*/b", "(a+)", "a+)b("
	};
	for (const std::string& s : bad)
	{
		EXPECT_ANY_THROW(ArithmeticExpression exp(s));
	}
}

TEST(ArithmeticExpression, throws_without_operations)
{
	const std::string bad[] = { "a b", "a(b)", "(a)(b)", "(a)b", "a()" };
	for (const std::string& s : bad)
	{
		EXPECT_ANY_THROW(ArithmeticExpression exp(s));
	}
}

TEST(ArithmeticExpression, throws_when_unknown_symbols)
{
	const std::string bad[] = { "a$", "a+b#", "a.b" };
	for (const std::string& s : bad)
	{
		EXPECT_ANY_THROW(ArithmeticExpression exp(s));
	}
}

TEST(ArithmeticExpression, postfix_of_single_operand)
{
	EXPECT_EQ("a", ArithmeticExpression("a").GetPostfixStr());
}

TEST(ArithmeticExpression, postfix_of_operand_in_brackets)
{
	EXPECT_EQ("a", ArithmeticExpression("((a))").GetPostfixStr());
}

TEST(ArithmeticExpression, postfix_of_simple_sum)
{
	EXPECT_EQ("a b +", ArithmeticExpression("a+b").GetPostfixStr());
}

TEST(ArithmeticExpression, postfix_of_mixed_expression)
{
	EXPECT_EQ("a b c + * d /", ArithmeticExpression("a*(b+c)/d").GetPostfixStr());
}

TEST(ArithmeticExpression, postfix_complex_expression)
{
	EXPECT_EQ("a b / k a - k b + / s * -", ArithmeticExpression("a/b-(k-a)/(k+b)*s").GetPostfixStr());
}

TEST(ArithmeticExpression, can_compute_single_operand)
{
	EXPECT_DOUBLE_EQ(5.0, ArithmeticExpression("a").Compute({ { "a", 5.0 } }));
}

TEST(ArithmeticExpression, can_compute_negative_values)
{
	EXPECT_DOUBLE_EQ(-2.0, ArithmeticExpression("a-b").Compute({ { "a", -5.0 }, {"b", -3.0} }));
}

TEST(ArithmeticExpression, zero_divided_by_number_is_zero)
{
	EXPECT_DOUBLE_EQ(0.0, ArithmeticExpression("a/b").Compute({ { "a", 0.0 }, {"b", 5.0} }));
}

TEST(ArithmeticExpression, cant_divide_by_zero)
{
	ASSERT_ANY_THROW(ArithmeticExpression("a/b").Compute({ { "a", 5.0 }, {"b", 0.0} }));
}

TEST(ArithmeticExpression, cant_divide_by_zero_expression)
{
	ASSERT_ANY_THROW(ArithmeticExpression("a/(b-b)").Compute({ { "a", 5.0 }, {"b", 7.0} }));
}

TEST(ArithmeticExpression, can_compute_mixed_expression)
{
	EXPECT_DOUBLE_EQ(4.0,
		ArithmeticExpression("a*(b+c)/d").Compute({ {"a", 2.0}, {"b", 3.0}, {"c", 5.0}, {"d", 4.0} }));
}

TEST(ArithmeticExpression, can_create_expression_with_long_name)
{
	ASSERT_NO_THROW(ArithmeticExpression e("test_var*(b-c)/d"));
}

TEST(ArithmeticExpression, can_create_expression_with_name_with_digit)
{
	ASSERT_NO_THROW(ArithmeticExpression e("test_var1*(b-c)/d"));
}

TEST(ArithmeticExpression, can_create_expression_with_two_long_names)
{
	ASSERT_NO_THROW(ArithmeticExpression e("abc+ _def"));
}

TEST(ArithmeticExpression, can_create_expression_with_variable_and_number)
{
	ASSERT_NO_THROW(ArithmeticExpression e("a*2+3.4"));
}

TEST(ArithmeticExpression, postfix_of_long_names)
{
	ArithmeticExpression e("test_1*_test2");
	EXPECT_EQ("test_1 _test2 *", e.GetPostfixStr());
}

TEST(ArithmeticExpression, postfix_of_long_names_with_brackets)
{
	ArithmeticExpression e("(abc+d)*ef");
	EXPECT_EQ("abc d + ef *", e.GetPostfixStr());
}

TEST(ArithmeticExpression, postfix_of_integer_expression)
{
	ArithmeticExpression e("2+3*4");
	EXPECT_EQ("2 3 4 * +", e.GetPostfixStr());
}

TEST(ArithmeticExpression, postfix_of_fraction)
{
	ArithmeticExpression e("2.5+1");
	EXPECT_EQ("2.5 1 +", e.GetPostfixStr());
}

TEST(ArithmeticExpression, postfix_of_multi_digit_numbers)
{
	ArithmeticExpression e("10+20");
	EXPECT_EQ("10 20 +", e.GetPostfixStr());
}

TEST(ArithmeticExpression, postfix_of_variable_and_number)
{
	ArithmeticExpression e("a*2");
	EXPECT_EQ("a 2 *", e.GetPostfixStr());
}

TEST(ArithmeticExpression, compute_long_names)
{
	ArithmeticExpression e("test1*test2");
	EXPECT_DOUBLE_EQ(12.0, e.Compute({ {"test1", 3.0}, {"test2", 4.0} }));
}

TEST(ArithmeticExpression, compute_names_with_common_prefix_are_different)
{
	ArithmeticExpression e("ab+abc");
	EXPECT_DOUBLE_EQ(30.0, e.Compute({ {"ab", 10.0}, {"abc", 20.0} }));
}

TEST(ArithmeticExpression, compute_integer_expression)
{
	ArithmeticExpression e("2+3*4");
	EXPECT_DOUBLE_EQ(14.0, e.Compute({}));
}

TEST(ArithmeticExpression, compute_integer_expression_with_brackets)
{
	ArithmeticExpression e("(2+3)*4");
	EXPECT_DOUBLE_EQ(20.0, e.Compute({}));
}

TEST(ArithmeticExpression, compute_fractional_number)
{
	ArithmeticExpression e("2.5*2");
	EXPECT_DOUBLE_EQ(5.0, e.Compute({}));
}

TEST(ArithmeticExpression, compute_throws_on_division_by_zero_number)
{
	ArithmeticExpression e("5/0");
	ASSERT_THROW(e.Compute({}), std::invalid_argument);
}

TEST(ArithmeticExpression, postfix_of_long_expression_with_long_names_and_numbers)
{
	ArithmeticExpression e("test1*(test2+2.5)-(test3-10)/(test4+0.5)/2+test5");
	EXPECT_EQ("test1 test2 2.5 + * test3 10 - test4 0.5 + / 2 / - test5 +", e.GetPostfixStr());
}

TEST(ArithmeticExpression, compute_long_expression_with_long_names_and_numbers)
{
	// 4*(1.5+2.5) - (30-10)/(3.5+0.5)/2 + 0.25 = 16 - 2.5 + 0.25 = 13.75
	ArithmeticExpression e("speed*(time+2.5)-(dist-10)/(k+0.5)/2+base");
	EXPECT_DOUBLE_EQ(13.75, e.Compute({ {"speed", 4.0}, {"time", 1.5}, {"dist", 30.0},
		{"k", 3.5}, {"base", 0.25} }));
}

TEST(ArithmeticExpression, can_copy_expression)
{
	ArithmeticExpression a("a+b*c");
	ArithmeticExpression b(a);
	EXPECT_EQ("a b c * +", b.GetPostfixStr());
}

TEST(ArithmeticExpression, can_assign_expression)
{
	ArithmeticExpression a("a+b");
	ArithmeticExpression b("c*d");
	b = a;
	EXPECT_EQ("a b +", b.GetPostfixStr());
}

TEST(ArithmeticExpression, postfix_of_unary_minus_and_unary_plus)
{
	ArithmeticExpression e("-a+(+b)");
	EXPECT_EQ("a u- b u+ +", e.GetPostfixStr());
}

TEST(ArithmeticExpression, compute_binary_minus_before_unary_minus)
{
	ArithmeticExpression e("a--b");
	EXPECT_DOUBLE_EQ(8.0, e.Compute({ {"a", 5.0}, {"b", 3.0} }));
}

TEST(ArithmeticExpression, compute_unary_plus_and_minus_with_brackets)
{
	
	ArithmeticExpression e("+a*-(b+c)");
	EXPECT_DOUBLE_EQ(-6.0, e.Compute({ {"a", 2.0}, {"b", 1.0}, {"c", 2.0} }));
}