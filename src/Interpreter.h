#pragma once

#include <iostream>
#include <string>
#include "Parser.h"
#include "Lexer.h"
#include "Executor.h"
#include "ErrorHandler.h"
#include "ConsoleUI.h"
#include "Command.h"

//Interpreter is singleton
class Interpreter {
public:
	static Interpreter& getInstance() { return _instance; };
	void run();

	Interpreter(const Interpreter&) = delete;
	Interpreter& operator=(const Interpreter&) = delete;

private:
	Interpreter() {};
	
	static Interpreter _instance;

	void processLine(const std::string&);

	std::string _prompt = "$";

	ConsoleUI _console;
	ErrorHandler errorHandler;

	void setPrompt(std::string prompt) { _prompt = prompt; }
	friend class PromptCommand;
	friend class BatchCommand;
};