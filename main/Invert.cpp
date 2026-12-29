#include "Invert.h"

void Invert::apply(Image& i) {
	for (int j = 0; j < i.getHeight(); j++) {
		for (int k = 0; k < i.getWidth(); k++) i(j, k) = 255 - i(j, k);
	}
}
void Invert::undo(Image& i) {
	apply(i);
}
void Invert::redo(Image& i) {
	apply(i);
}
std::string Invert::getDescription() {
	return "INVERT";
}



