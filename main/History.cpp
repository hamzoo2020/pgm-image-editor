#include "History.h"
#include "Invert.h"
#include "Rotate.h"
#include "Brightness.h"
#include <iostream>
History::History(int capacity) : buffer(capacity) {
	this->current = 0;
}
void History::execute(std::unique_ptr<Transformation> t, Image& i) {
    t->apply(i);
    while (this->buffer.size() > this->current) this->buffer.popBack();
    this->buffer.pushBack(std::move(t));
    this->current = this->buffer.size();
}
bool History::canUndo() const {
    if (this->current != 0) return true;
    else return false;
}
bool History::canRedo() const {
    if (this->buffer.size() > this->current) return true;
    else return false;
}
void History::undo(Image& i) {
    if (this->canUndo()) {
        this->buffer[current - 1]->undo(i);
        current--;
    }
}
void History::redo(Image& i) {
    if (this->canRedo()) {
        this->buffer[current]->redo(i);
        current++;
    }
}
void History::printHistory() {
    if (this->buffer.isEmpty()) {
        std::cout << "HISTORY EMPTY" << "\n";
    }
    else {
        std::cout << "HISTORY:" << "\n";
        int i = 0;
        for (auto& it : this->buffer) {
            if (i < this->current) std::cout << i + 1 << ". " << it->getDescription() << "\n";
            else std::cout << i + 1 << ". " << it->getDescription() << " (UNDONE)" << "\n";
            i++;
        }
    }
}
