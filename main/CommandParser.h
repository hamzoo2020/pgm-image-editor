#pragma once
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
class CommandParser
{
private:
	std::string filename;
	bool isNumber(const std::string& str) const;
	bool isBlank(const std::string& str) const;
public:
	CommandParser(std::string filename);
	std::vector<std::string> read() const;
};

