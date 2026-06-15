#pragma once

#include <string>
#include <utility>
#include <iostream>
#include <fstream>
#include <iterator>

// base abstraction for all command input sources
class InputStream {
public:
	virtual ~InputStream() = default;
	virtual std::string readAll() = 0;
};

class StringInputStream : public InputStream{
public:
    explicit StringInputStream(std::string s): data(std::move(s)) {}

    std::string readAll() override;

private:
    std::string data;
};

class FileInputStream : public InputStream{
public:
    explicit FileInputStream(std::string f): filename(std::move(f)) {}

    std::string readAll() override;
private:
    std::string filename;
};

class ConsoleInputStream : public InputStream {
public:
    std::string readAll() override;
};

class PipeInputStream : public InputStream {
public:
    explicit PipeInputStream(std::string data): buffer(std::move(data)) {}

    std::string readAll() override {
        return buffer;
    }
private:
    std::string buffer;
};