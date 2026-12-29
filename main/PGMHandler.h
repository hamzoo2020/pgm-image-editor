#pragma once
#include <string>
#include "Image.h"

class PGMHandler
{
private:
	std::string filename;
public:
	PGMHandler(std::string);
	Image load() const;
	void save(const Image& i) const;
};

