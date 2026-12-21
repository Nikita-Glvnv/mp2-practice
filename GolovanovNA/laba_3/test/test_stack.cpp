#include "stack.h"

#include <gtest/gtest.h>
#include <utility>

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
	ASSERT_NO_THROW(Stack<int> k(m));
}

TEST(Stack, can_move_stack)
{
	Stack<int> m(5);
	ASSERT_NO_THROW(Stack<int> k(std::move(m)));
}

TEST(Stack, can_assign_stacks_with_equal_capacity)
{
    Stack<int> a(5);
    Stack<int> b(5);

    ASSERT_NO_THROW(a = b);
}

TEST(Stack, can_assign_stacks_with_different_capacity)
{
    Stack<int> a(5);
    Stack<int> b(10);

    ASSERT_NO_THROW(a = b);
}

TEST(Stack, can_assign_stack_to_itself)
{
    Stack<int> a(5);

    ASSERT_NO_THROW(a = a);
}

TEST(Stack, can_chain_assignment)
{
    Stack<int> a(5);
    Stack<int> b(10);
    Stack<int> c(15);

    ASSERT_NO_THROW(a = b = c);
}

TEST(Stack, can_move_assign)
{
    Stack<int> a(5);
    Stack<int> b(10);

    ASSERT_NO_THROW(a = std::move(b));
}

TEST(Stack, can_move_assign_to_itself)
{
    Stack<int> a(5);

    ASSERT_NO_THROW(a = std::move(a));
}

TEST(Stack, can_add_element)
{
    Stack<int> m(5);
    ASSERT_NO_THROW(m.add(10));
    ASSERT_FALSE(m.isEmpty());
}

TEST(Stack, can_take_element)
{
    Stack<int> m(5);
    m.add(10);
    ASSERT_EQ(10, m.take());
    ASSERT_TRUE(m.isEmpty());
}

TEST(Stack, cant_take_from_empty_stack)
{
    Stack<int> m(5);
    ASSERT_ANY_THROW(m.take());
}

TEST(Stack, cant_add_to_full_stack)
{
    Stack<int> m(1);
    m.add(3);
    ASSERT_ANY_THROW(m.add(5));
}

TEST(Stack, can_compare_stack)
{
    Stack<int> m(1);
    m.add(3);
    Stack<int> n(1);
    n.add(3);
    EXPECT_TRUE(m == n);
}
