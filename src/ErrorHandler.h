#pragma once

#include <iostream>
#include <string>
#include <vector>

struct Error {
    size_t position;
    std::string message;
};

class ErrorHandler {
public:
    void add(size_t position, const std::string& message);

    bool hasError() const;

    void print(const std::string& input) const;

    void clear();

private:
    std::vector<Error> _errors;
};