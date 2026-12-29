#pragma once
#include <iostream>
#include <vector>
#include <stdexcept>
#include <utility>

template<typename T>

class CircularBuffer
{
private:
	int capacity;
	std::vector<T> buffer;
	int front;
	int back;
public:
	CircularBuffer();
	explicit CircularBuffer(int capacity);
	void pushBack(T element);
	void popFront();
	void popBack();
	const T& getFront() const;
	const T& getBack() const;
	bool isEmpty() const;
	bool isFull() const;
	const T& operator[](int index) const;
	T& operator[](int index);
	int size() const;
	int getCapacity() const;
	void clear();
	CircularBuffer(const CircularBuffer&) = delete;
	CircularBuffer& operator=(const CircularBuffer&) = delete;
	class Iterator {
	private:
		CircularBuffer<T>* buffer;
		int index;
	public:
		Iterator(CircularBuffer<T>* buffer, int index);
		T& operator*() const;
		Iterator& operator++();
		Iterator operator++(int);
		bool operator==(const Iterator& it) const;
		bool operator!=(const Iterator& it) const;
	};
	Iterator begin();
	Iterator end();
};

#include "CircularBuffer.tpp"