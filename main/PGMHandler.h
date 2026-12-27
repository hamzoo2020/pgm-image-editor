#pragma once
#include <string>
#include "Image.h"

class PGMHandler
{
private:
	std::string filename;
public:
	PGMHandler();
	Image load() const;
	void save(const Image& i) const;
	void setFileName(std::string filename);
};

