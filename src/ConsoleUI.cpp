#include "ConsoleUI.h"

void ConsoleUI::printPrompt(const std::string& prompt) const {
	std::cout << prompt;
}

bool ConsoleUI::readLine(std::string& line) {
	return static_cast<bool>(
		std::getline(std::cin, line)
	);
}