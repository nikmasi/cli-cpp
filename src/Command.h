#pragma once

#include "InputStream.h"
#include "OutputStream.h"
#include "AST.h"
#include <iostream>
#include <chrono>

// base interface for all commands
class Command{
public:
    virtual ~Command() = default;

    virtual void execute(
        const CommandNode& node,
        InputStream& input,
        OutputStream& output
    ) = 0;
};

// copies input stream to output stream unchanged
class EchoCommand : public Command{
public:
    void execute(
        const CommandNode& node,
        InputStream& input,
        OutputStream& output
    ) override;
};

// changes interpreter prompt string
class PromptCommand : public Command {
public:
    void execute(
        const CommandNode& node,
        InputStream& input,
        OutputStream& output
    ) override;
};

// prints current time
class TimeCommand : public Command {
public:
    void execute(
        const CommandNode& node,
        InputStream& input,
        OutputStream& output
    ) override;
};

// prints current date
class DateCommand : public Command {
public:
    void execute(
        const CommandNode& node,
        InputStream& input,
        OutputStream& output
    ) override;
};

// creates an empty file
class TouchCommand : public Command {
public:
    void execute(
        const CommandNode& node,
        InputStream& input,
        OutputStream& output
    ) override;
};

// removes all content from existing file
class TruncateCommand : public Command {
public:
    void execute(
        const CommandNode& node,
        InputStream& input,
        OutputStream& output
    ) override;
};

// deletes a file from the file system
class RmCommand : public Command {
public:
    void execute(
        const CommandNode& node,
        InputStream& input,
        OutputStream& output
    ) override;
};

// counts words or characters from input stream
class WcCommand : public Command {
public:
    void execute(
        const CommandNode& node,
        InputStream& input,
        OutputStream& output
    ) override;
private:
    size_t countWords(const std::string&);
};

// outputs first N lines from input stream
class HeadCommand : public Command {
public:
    void execute(
        const CommandNode& node,
        InputStream& input,
        OutputStream& output
    ) override;
};

// executes commands from input stream line by line
class BatchCommand : public Command {
public:
    void execute(
        const CommandNode& node,
        InputStream& input,
        OutputStream& output
    ) override;
};