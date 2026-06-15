#include "Lexer.h"

// input is passed by reference (no copy at call site), but stored as an
// internal copy to ensure safe lifetime during lexing.
// not implicit conversion
Lexer::Lexer(const std::string& input, ErrorHandler& e) : 
    _input(input), _position(0), errorHandler(e) {}

//converts the entire _input (string) into a token sequence
std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;

    while (current() != '\0') {
        if (std::isspace(static_cast<unsigned char>(current()))) {
            next();
            continue;
        }

        Token t = readToken();
        tokens.push_back(t);
    }
    tokens.emplace_back(InputTokenType::END, "", static_cast<int>(_input.size()));

    return tokens;
}


// character currently being analyzed
char Lexer::current() const {
    if (_position < _input.size()) 
        return _input[_position];
    return '\0';
}

// look-ahead character without consuming it
char Lexer::peek() const {
    if (_position + 1 < _input.size()) 
        return _input[_position + 1];
    return '\0';
}

//move to next character
void Lexer::next(){
    ++_position;
}


// dispatches token reading based on current character
Token Lexer::readToken() {
    char c = current();

    if (c == '"')
        return readString();
    if (c == '|')
        return readPipe();
    if (c == '<' || c == '>')
        return readRedirect();

    if (std::isalnum(static_cast<unsigned char>(c)) || c == '.' || c == '/' || c == '-' || c == '_')
        return readWord();

    errorHandler.add(_position, "Unexpected character");
    next();

    return Token(InputTokenType::WORD, "", _position);
}

// reads a quoted string: "text"
Token Lexer::readString() {
    size_t start = _position;
    next(); 

    std::string value;

    while (current() != '"' && current() != '\0') {
        value += current();
        next();
    }

    if (current() == '"')
        next();
    else 
        errorHandler.add(start + value.size(), "Missing closing quote ");

    return Token(InputTokenType::STRING, value, start);
}

// reads the pipe operator '|'
Token Lexer::readPipe() {
    size_t pos = _position;
    next();
    return Token(InputTokenType::PIPE, "|", pos);
}

//reads redirection operators
Token Lexer::readRedirect() {
    size_t pos = _position;

    if (current() == '<') {
        next();
        return { InputTokenType::REDIRECT_IN, "<", pos };
    }
    if (current() == '>' && peek() == '>') {
        next();
        next();
        return { InputTokenType::REDIRECT_APPEND, ">>", pos };
    }

    next();
    return { InputTokenType::REDIRECT_OUT, ">", pos };
}

// reads a command, option, filename...
Token Lexer::readWord(){
    size_t start = _position;

    while (current() != '\0' && !isspace(current()) && current() != '|' &&
        current() != '<' && current() != '>' && current() != '"'
    ){
        next();
    }
    return Token( InputTokenType::WORD, _input.substr(start, _position - start), start);
}