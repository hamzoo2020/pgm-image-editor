#include "Rotate.h"
#include <vector>

using namespace std;

Rotate::Rotate(bool clockwise) {
	this->clockwise = clockwise;
}
void Rotate::rotateCCW(Image& i) {
	Image temp(i.getWidth(), i.getHeight());
	for (int j = 0; j < i.getWidth(); j++) {
		for (int k = 0; k < i.getHeight(); k++) {
			temp(j, k) = i(k, i.getWidth() - 1 - j);
		}
	}
	i = temp;
}
void Rotate::rotateCW(Image& i) {
	Image temp(i.getWidth(), i.getHeight());
	for (int j = 0; j < i.getWidth(); j++) {
		for (int k = 0; k < i.getHeight(); k++) {
			temp(j, k) = i(i.getHeight() - 1 - k, j);
		}
	}
	i = temp;
}
void Rotate::apply(Image& i) {
	if (this->clockwise) rotateCW(i);
	else rotateCCW(i);
}
void Rotate::undo(Image& i) {
	if (this->clockwise) rotateCCW(i);
	else rotateCW(i);
}
void Rotate::redo(Image& i) {
	apply(i);
}
std::string Rotate::getDescription() {
	if (clockwise) return "ROTATE_CW";
	else return "ROTATE_CCW";
}
