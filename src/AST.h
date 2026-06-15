#pragma once

#include <iostream>
#include <vector>
#include <optional>

// represents input/output redirection in a command
struct Redirection {
    enum class Type { In, Out, Append };
    Type type;
    std::string file;
};

// isQuoted tells whetjer it came from "quoted string"
struct Argument {
    std::string value;
    bool isQuoted;
    bool isOption;
};

// single command
struct CommandNode {
    std::string name;
    std::vector<Argument> args;

    std::optional<Redirection> input;
    std::optional<Redirection> output;
};

// pipeline of commands connected with '|'
struct PipelineNode {
    std::vector<CommandNode> commands;
};