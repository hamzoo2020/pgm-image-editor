#pragma once
#include <string>
#include <vector>
class CommandParser
{
private:
	std::string filename;
public:
	CommandParser(std::string filename);
	std::vector<std::string> read() const;
};

