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
};

