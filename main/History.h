#pragma once
#include "CircularBuffer.h"
#include "Transformation.h"
#include <memory>
class History
{
private:
	CircularBuffer<std::unique_ptr<Transformation>> buffer;
	int current;
public:
	History(int capacity);
	void printHistory();
	void execute(std::unique_ptr<Transformation> t, Image& i);
	void undo(Image& i);
	void redo(Image& i);
	bool canUndo() const;
	bool canRedo() const;
};

