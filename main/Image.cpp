#include "Image.h"
#include <stdexcept>

using namespace std;

Image::Image(int height, int width) {
	if (height <= 0 || height > 512) throw out_of_range("Visina ne pripada opsegu od 0 do 512.");
	if (width <= 0 || width > 512) throw out_of_range("Sirina ne pripada opsegu od 0 do 512.");
	this->height = height;
	this->width = width;
	this->pixels = vector<int>(height * width);
}
int& Image::operator()(int h, int w) {
	if (h >= this->height || h < 0) throw out_of_range("Indeks h je van granica.");
	else if (w >= this->width || w < 0) throw out_of_range("Indeks w je van granica.");
	return this->pixels[this->width * h + w];
}
int Image::operator()(int h, int w) const {
	if (h >= this->height || h < 0) throw out_of_range("Indeks h je van granica.");
	else if (w >= this->width || w < 0) throw out_of_range("Indeks w je van granica.");
	return this->pixels[this->width * h + w];
}
Image& Image::operator=(const Image& i) {
	this->height = i.height;
	this->width = i.width;
	this->pixels = i.pixels;
	return *this;
}
int Image::getHeight() const {
	return this->height;
}
int Image::getWidth() const {
	return this->width;
}
