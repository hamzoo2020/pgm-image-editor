#include "Brightness.h"
#include <algorithm>
#include <stdexcept>

Brightness::Brightness(int d) {
	this->d = d;
	if (d < -255 || d > 255) throw std::out_of_range("Parametar d je izvan opsega.");
}
int Brightness::getD() const {
	return this->d;
}
void Brightness::apply(Image& i) {
	this->original.clear();
	for (int j = 0; j < i.getHeight(); j++) {
		for (int k = 0; k < i.getWidth(); k++) this->original.push_back(i(j, k));
	}
	for (int j = 0; j < i.getHeight(); j++) {
		for (int k = 0; k < i.getWidth(); k++) {
			if (d >= 0) i(j, k) = std::min(i(j, k) + d, 255);
			else i(j, k) = std::max(i(j, k) + d, 0);
		}
	}
}
void Brightness::undo(Image& i) {
	if (this->original.empty()) throw std::logic_error("Mora se prvo izvrsiti transormacija");
	for (int j = 0; j < i.getHeight(); j++) {
		for (int k = 0; k < i.getWidth(); k++) i(j, k) = this->original[j * i.getWidth() + k];
	}
}
void Brightness::redo(Image& i) {
	apply(i);
}
std::string Brightness::getDescription() {
	return "BRIGHTNESS " + std::to_string(this->d);
}
