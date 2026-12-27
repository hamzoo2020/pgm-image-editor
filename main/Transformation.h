#pragma once
#include "Image.h"
class Transformation
{
public:
	virtual void apply(Image&) = 0;
	virtual void undo(Image&) = 0;
	virtual void redo(Image&) = 0;
	virtual ~Transformation() = default;
};

