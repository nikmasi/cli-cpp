#include "Interpreter.h"

#include <iostream>
#include <string>
#include "Parser.h"
#include "Lexer.h"
#include "Executor.h"

Interpreter Interpreter::_instance;

void Interpreter::run() {
	while (true) {
		_console.printPrompt(_prompt);

		std::string line;
		line.reserve(512);

		if (!_console.readLine(line))
			break;
		if (line.size() > 512) {
			line.resize(512);
		}

		processLine(line);
	}
}

void Interpreter::processLine(const std::string& line) {
	//this is stack allocation, CPU just move stack pointer
	//we don't use heap allocation because of performanse.
	Lexer lexer = Lexer(line, errorHandler);

	auto tokens = lexer.tokenize();
	if (errorHandler.hasError()) {
		errorHandler.print(line);
		errorHandler.clear();
		return;
	}

	Parser parser = Parser(tokens);
	auto commands = parser.parse();
	
	Executor executor = Executor();
	executor.execute(commands);
}