#include "stack.h"

#include <gtest.h>

TEST(Stack, can_create_stack_with_positive_length)
{
	ASSERT_NO_THROW(Stack<int>(5));
}

TEST(Stack, cant_create_stack_with_negative_length)
{
	ASSERT_ANY_THROW(Stack<int>(-5));
}

TEST(Stack, can_create_copy)
{
	Stack<int> m(5);
	ASSERT_ANY_THROW(Stack<int> k(m));
}