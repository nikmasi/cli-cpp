#include "ErrorHandler.h"

void ErrorHandler::add(size_t position, const std::string& message){
    _errors.push_back({ position, message });
}

bool ErrorHandler::hasError() const{
    return !_errors.empty();
}

void ErrorHandler::clear(){
    _errors.clear();
}

void ErrorHandler::print(const std::string& input) const{
    if (_errors.empty())
        return;

    std::cout << "Error - unexpected characters:\n";
    std::cout << input << "\n";

    std::string marker(input.size(), ' ');

    for (const auto& err : _errors){
        if (err.position < marker.size())
            marker[err.position] = '^';
    }
    std::cout << marker << "\n";
}