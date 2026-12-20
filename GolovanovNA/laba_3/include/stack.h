#pragma once

#include <cstddef>
#include <stdexcept>
#include <utility>
#include <iostream>

constexpr size_t MAX_STACK_LENGTH = 1000000000;


template <typename T>
class Stack {
private:
	size_t cap, top_index;
	T* box;

	void resize() {
		cap *= 2;
		cap++;
		if (cap >= MAX_STACK_LENGTH) cap = MAX_STACK_LENGTH;

		T* tmp = new T[cap];
		for (size_t i = 0; i < top_index; i++) {
			tmp[i] = box[i];
		}
		delete[]box;
		box = tmp;
	}
public:
	Stack(size_t size = 10) : cap(size), top_index(0) {
		if (cap < 1 || cap > MAX_STACK_LENGTH) throw std::length_error("bad stack size");
		box = new T[cap];
	}

	Stack(const Stack<T>& st) : cap(st.cap), top_index(st.top_index) {
		box = new T[cap];
		for (size_t i = 0; i < top_index; i++) {
			box[i] = st.box[i];
		}
	}

	Stack(Stack<T>&& st) : cap(st.cap), top_index(st.top_index) {
		box = st.box;
		st.box = nullptr;
		st.cap = 0;
		st.top_index = 0;
	}

	~Stack() {
		delete[]box;
	}

	Stack<T>& operator = (const Stack<T>& st) {
		if (this == &st) return *this;
		if (cap != st.cap) {
			delete[]box;
			cap = st.cap;
			box = new T[st.cap];
		}
		top_index = st.top_index;

		for (size_t i = 0; i < top_index; i++) {
			box[i] = st.box[i];
		}
		return *this;
	}

	Stack<T>& operator = (Stack<T>&& st) {
		if (this == &st) return *this;
		delete[]box;

		cap = st.cap;
		st.cap = 0;
		top_index = st.top_index;
		st.top_index = 0;

		box = st.box;
		st.box = NULL;
		return *this;
	}

	bool isEmpty() {
		if (top_index == 0) return true;
		return false;
	}

	bool isFull() {
		if (top_index == cap) return true;
		return false;
	}

	T take() {
		if (isEmpty()) throw std::logic_error("take from empty stack");
		top_index--;
		return box[top_index];
	}

	void add(T val) {
		if (isFull()) resize();
		box[top_index] = val;
		top_index++;
	}

	bool operator==(const Stack<T>& a, const Stack<T>& b) {
		if (a.top_index != b.top_index) return false;
		for (size_t i = 0; i < a.top_index; i++) {
			if (!(a.box[i] == b.box[i])) return false;
		}
		return true;
	}

	bool operator!=(const Stack<T>& a, const Stack<T>& b) {
		return !(a == b);
	}

	std::ostream& operator<<(std::ostream& os, const Stack<T>& st) {
		os << "[";
		for (size_t i = 0; i < st.top_index; i++) {
			if (i > 0) os << ", ";
			os << st.box[i];
		}
		os << "]";
		return os;
	}
};