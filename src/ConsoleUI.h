#pragma once

#include <iostream>
#include <string>

//for comunication with user
class ConsoleUI {
public:

    void printPrompt(const std::string& prompt) const;

    bool readLine(std::string&);
};