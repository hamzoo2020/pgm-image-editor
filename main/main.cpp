#include <iostream>
#include "Brightness.h"
#include "CircularBuffer.h"
#include "CommandParser.h"
#include "History.h"
#include "Image.h"
#include "Invert.h"
#include "PGMHandler.h"
#include "Rotate.h"

using namespace std;

int main(int argc, char *argv[])
{
    try {
        if (argc != 5) {
            cerr << "Neispravan broj argumenata." << endl;
            return 1;
        }
        CommandParser cp(argv[2]);
        PGMHandler handler(argv[1]);
        vector<string> command = cp.read();
        Image img = handler.load();
        std::string capacityArg = argv[4];
        std::size_t pos;
        int capacity = stoi(capacityArg, &pos);
        if (pos != capacityArg.size() || capacity < 1 || capacity > 50) throw invalid_argument("Kapacitet mora biti ceo broj od 1 do 50.");
        History history(capacity);
        for (int i = 0; i < command.size(); i++) {
            if (command[i] == "UNDO") {
                history.undo(img);
            }
            else if (command[i] == "REDO") {
                history.redo(img);
            }
            else if (command[i] == "INVERT") {
                history.execute(make_unique<Invert>(), img);
            }
            else if (command[i] == "ROTATE_CW") {
                history.execute(make_unique<Rotate>(true), img);
            }
            else if (command[i] == "ROTATE_CCW") {
                history.execute(make_unique<Rotate>(false), img);
            }
            else if (command[i] == "HISTORY") {
                history.printHistory();
            }
            else {
                history.execute(make_unique<Brightness>(stoi(command[i].substr(11))), img);
            }
        }
        PGMHandler output(argv[3]);
        output.save(img);
    }
    catch (const exception& e) {
        cerr << e.what() << endl;
        return 1;
    }
}

