#pragma once

#include <iostream>
#include <iostream>
#include <string>
#include <vector>
#include "Token.h"
#include "ErrorHandler.h"

class Lexer {
public:
	explicit Lexer(const std::string&, ErrorHandler&);

	std::vector<Token> tokenize();
private:
	std::string _input;
	size_t _position;

	char current() const;
	char peek() const;
	void next(); 


	Token readToken();

	Token readString(); 
	Token readPipe(); 
	Token readRedirect(); 
	Token readWord(); 

	ErrorHandler& errorHandler;
};