#pragma once
#include "Transformation.h"
#include <vector>

class Brightness : public Transformation
{
private:
	int d;
	std::vector<int> original;
public:
	Brightness(int d);
	int getD() const;
	void apply(Image& i) override;
	void undo(Image& i) override;
	void redo(Image& i) override;
	std::string getDescription() override;
};

