#pragma once

#include <iostream>

enum class InputTokenType {
	WORD,
	STRING,
	PIPE,
	REDIRECT_IN,
	REDIRECT_OUT,
	REDIRECT_APPEND,
	END
};

// lexical token produced by Lexer.
struct Token {
	InputTokenType type;
	std::string value;
	size_t position;
};