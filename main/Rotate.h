#pragma once
#include "Transformation.h"
class Rotate : public Transformation
{
private:
	bool clockwise;
public:
	Rotate(bool clockwise);
	void rotateCW(Image& i);
	void rotateCCW(Image& i);
	void apply(Image& i) override;
	void undo(Image& i) override;
	void redo(Image& i) override;
	std::string getDescription() override;
};

