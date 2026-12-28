#pragma once
#include "Transformation.h"
class Invert: public Transformation
{
public:
	void apply(Image& i) override;
	void undo(Image& i) override;
	void redo(Image& i) override;
	~Invert() = default;
	std::string getDescription() override;
};

