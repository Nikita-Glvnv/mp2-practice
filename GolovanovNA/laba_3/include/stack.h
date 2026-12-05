#pragma once

#include <cstddef>
#include <stdexcept>

constexpr size_t MAX_STACK_LENGTH = 1000000000;


template <typename T>
class Stack {
	private:
		size_t cap, top_index;
		T* box;
	public:
		Stack(size_t size) : cap(size), top_index(0){
			if (cap < 1 || cap > MAX_STACK_LENGTH) throw std::length_error("bad stack size");
			box = new T[cap];
		}

		Stack(const Stack<T>& st) : cap(st.cap), top_index(st.top_index) noexcept {
			box = new T[cap];
			for (size_t i = 0; i < top_index; i++) {
				box[i] = st.box[i];
			}
		}

		Stack(Stack<T>&& st) : cap(st.cap), top_index(st.top_index) noexcept {
			box = st.box;
			st.box = nullptr;
			st.cap = 0;
			st.top_index = 0;
		}

		const Stack<T>& operator = (const Stack<T>& st) {
			if (st == NULL) throw std::invalid_argument("Null argument");
			if (cap != st.cap) {
				delete[]box;
				cap = st.cap;
				box = new T[st.cap];
				if (box == NULL) throw std::bad_alloc("Box allocation error");
			}
			top_index = st.top_index;

			for (size_t i = 0; i < top_index; i++) {
				box[i] = st.box[i];
			}
			return this;
		}

};