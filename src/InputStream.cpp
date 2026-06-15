#include "InputStream.h"

// returns the stored string
std::string StringInputStream::readAll(){
	return this->data;
}

// reads the entire file into memory
std::string FileInputStream::readAll() {
    std::ifstream file(filename);

    if (!file)
        return "";

    return {
        std::istreambuf_iterator<char>(file),
        std::istreambuf_iterator<char>()
    };
}

// reads all text from standard input until EOF
std::string ConsoleInputStream::readAll() {
    std::string result;
    std::string line;

    while (std::getline(std::cin, line)){
        result += line;
        result += '\n';
    }
    return result;
}