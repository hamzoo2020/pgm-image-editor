#include "CommandParser.h"
#include <fstream>
#include <stdexcept>

CommandParser::CommandParser(std::string filename) {
	this->filename = filename;
}
bool CommandParser::isNumber(const std::string& str) const {
	for (int i = 0; i < str.size(); i++) {
		if (str[i] < '0' || str[i] > '9') {
			if (i == 0 && (str[i] == '-' || str[i] == '+') && i != str.size() - 1) continue;
			else return false;
		}
	
	}
	if (str.size() > 0) return true;
	else return false;
}
bool CommandParser::isBlank(const std::string& str) const {
	return std::all_of(str.begin(), str.end(), [](unsigned char c) {
		return std::isspace(c);
		});
}


std::vector<std::string> CommandParser::read() const {
	std::ifstream file(this->filename);
	if (!file.is_open()) throw std::runtime_error("Fajl sa ovim nazivom ne postoji.");
	std::string line = "";
	std::vector<std::string> sol;
	int i = 0;
	while (getline(file, line)) {
		if (line == "INVERT" || line == "ROTATE_CW" || line == "ROTATE_CCW" || line == "UNDO" || line == "REDO" || line == "HISTORY") sol.push_back(line);
		else if (line.size() > 11 && line.substr(0, 10) == "BRIGHTNESS" && line[10] == ' ' && this->isNumber(line.substr(11)) && std::stoi(line.substr(11)) <= 255 && std::stoi(line.substr(11)) >= -255) sol.push_back(line);
		else if (this->isBlank(line)) {
			i++;
			continue;
		}
		else {
			throw std::runtime_error("Neispavna komanda u fajlu u redu" + std::to_string(i + 1) + ".");
		}
		i++;
	}
	file.close();
	return sol;
}
