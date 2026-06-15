#pragma once

#include <iostream>
#include <string>
#include <fstream>

// base abstraction for all output targets
class OutputStream {
public:
    virtual ~OutputStream() = default;

    // writes text to the output target
    virtual void write(const std::string& text) = 0; 
};

class ConsoleOutputStream : public OutputStream {
public:
    void write(const std::string& text) override;
};

class FileOutputStream : public OutputStream {
public:
    FileOutputStream(const std::string& filename, bool append);
    void write(const std::string& text) override;
private:
    std::string _filename;
    bool _append;

    // keeps file open between writes, file close in destructor
    std::ofstream _file;
};

class PipeOutputStream : public OutputStream {
public:
    std::string buffer;

    void write(const std::string& text) override {
        buffer += text;
    }
};