#pragma once
#include "CircularBuffer.h"
#include <vector>

class Image
{
private:
	int width;
	int height;
	std::vector<int> pixels; //vrednosti pgm fajla su pikseli od po bajt memorije
public:
	Image(int height, int width);
	int& operator()(int h, int w);
	int operator()(int h, int w) const;
	Image& operator=(const Image& i);
	Image(const Image&)=default;
	int getWidth() const;
	int getHeight() const;
};

