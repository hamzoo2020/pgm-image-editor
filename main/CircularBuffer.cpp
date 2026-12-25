#include "CircularBuffer.h"
#include <iostream>
#include <vector>
#include <stdexcept>
#include <utility>

using namespace std;
template<typename T>

CircularBuffer<T>::CircularBuffer() {
	this->capacity = 51;
	this->buffer.resize(this->capacity);
	this->front = 0;
	this->back = 0;
}
template <typename T>
CircularBuffer<T>::CircularBuffer(int capacity) {
	if (capacity <= 0) throw out_of_range("Kapacitet buffera mora da je veci od 0.");
	this->capacity = capacity + 1;
	this->buffer.resize(this->capacity);
	this->front = 0;
	this->back = 0;
}
template<typename T>
void CircularBuffer<T>::pushBack(T element) {
	if (this->isFull()) this->popFront();
	this->buffer[this->back] = move(element);
	this->back = (this->back + 1) % this->capacity;
}
template <typename T>
void CircularBuffer<T>::popFront() {
	if (this->isEmpty()) throw underflow_error("Buffer je prazan.");
	this->buffer[this->front] = T{};
	this->front = (this->front + 1) % this->capacity;
}
template <typename T>
void CircularBuffer<T>::popBack() {
	if (this->isEmpty()) throw underflow_error("Buffer je prazan.");
	this->back = (this->back + this->capacity - 1) % this->capacity;
	this->buffer[this->back] = T{};
}
template <typename T>
const T& CircularBuffer<T>::getFront() const {
	if (this->isEmpty()) throw out_of_range("Buffer je prazan.");
	return this->buffer[this->front];
}
template <typename T>
const T& CircularBuffer<T>::getBack() const {
	if (this->isEmpty()) throw out_of_range("Buffer je prazan.");
	return this->buffer[(this->back + this->capacity - 1) % this->capacity];
}
template <typename T>
bool CircularBuffer<T>::isEmpty() const {
	if (this->front == this->back) return true;
	else return false;
}
template <typename T>
bool CircularBuffer<T>::isFull() const {
	if ((this->back + 1) % this->capacity == front) return true;
	else return false;
}
template <typename T>
const T& CircularBuffer<T>::operator[](int index) const {
	if (index < 0 || index >= this->size()) throw out_of_range("Indeks je van opsega.");
	return this->buffer[(this->front + index) % this->capacity];
}
template<typename T>
T& CircularBuffer<T>::operator[](int index) {
	if (index < 0 || index >= this->size()) throw out_of_range("Indeks je van opsega.");
	return this->buffer[(this->front + index) % this->capacity];
}
template <typename T>
int CircularBuffer<T>::size() const {
	return (this->back - this->front + this->capacity) % this->capacity;
}
template <typename T>
int CircularBuffer<T>::getCapacity() const {
	return this->capacity - 1;
}
template <typename T>
void CircularBuffer<T>::clear() {
	while (!this->isEmpty()) this->popBack();
	this->front = 0;
	this->back = 0;
}

