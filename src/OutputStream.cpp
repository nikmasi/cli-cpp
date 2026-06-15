#include "OutputStream.h"
#include <fstream>

// sends text to standard output (std::cout)
void ConsoleOutputStream::write(const std::string& text){
    std::cout << text;
}

// Open file once and keep it open
FileOutputStream::FileOutputStream(const std::string& filename, bool append)
: _filename(filename), _append(append), _file(filename, append ? std::ios::app : std::ios::trunc) {}

// Write directly to already-open stream
void FileOutputStream::write(const std::string& text){
    if (_file.is_open())
        _file << text;
}