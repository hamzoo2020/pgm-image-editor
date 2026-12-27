#include "PGMHandler.h"
#include <string>
#include <stdexcept>
#include <fstream>
#include <sstream>

using namespace std;

PGMHandler::PGMHandler() {
	this->filename = "";
}
void PGMHandler::setFileName(string filename) {
	this->filename = filename;
}
Image PGMHandler::load() const {
	if (this->filename == "") throw invalid_argument("Morate da podesite ime fajla.");
	int numrows = 0, numcols = 0;
	ifstream file(this->filename, ios::binary);
	string inLine = "";
	if (!file.is_open()) throw runtime_error("Nije moguce otvoriti fajl.");
	if (!getline(file, inLine) || inLine != "P5") throw runtime_error("Neispravan PGM format.");
	if (!getline(file, inLine)) throw runtime_error("Nedostaju dimenzije slike.");
	istringstream ss(inLine);
	if (!(ss >> numcols >> numrows)) throw runtime_error("Neispravne dimenzije slike.");
	if (inLine != to_string(numcols) + " " + to_string(numrows)) throw runtime_error("Neispravan format dimenzija.");
	if (!getline(file, inLine) || inLine != "255") throw runtime_error("Neispravna maksimalna vrednost piksela.");

	Image image(numrows, numcols);
	for (int h = 0; h < numrows; h++) {
		for (int w = 0; w < numcols; w++) {
			int pixel = file.get();
			if (pixel == EOF) throw runtime_error("Nedovoljan broj piksela.");
			image(h, w) = pixel;
		}
	}
	if (file.peek() != EOF) throw runtime_error("Visak podataka u fajlu.");
	file.close();
	return image;
}
void PGMHandler::save(const Image& i) const {
	if (this->filename == "") throw invalid_argument("Morate da podesite ime fajla.");
	ofstream file(this->filename, ios::binary);
	if (!file.is_open()) throw runtime_error("Nije moguce otvoriti fajl.");
	file << "P5\n" << i.getWidth() << " " << i.getHeight() << "\n" << "255" << "\n";
	for (int j = 0; j < i.getHeight(); j++) {
		for (int k = 0; k < i.getWidth(); k++) {
			file.put(static_cast<char>(i(j, k)));
		}
	}
	file.close();
	if (!file) throw runtime_error("Greska prilikom upisa slike.");
}
