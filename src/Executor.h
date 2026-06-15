#pragma once

#include "AST.h"
#include "Command.h"

class CommandFactory{
public:
    static std::unique_ptr<Command>
        create(const std::string& name) {
        if (name == "echo")
            return std::make_unique<EchoCommand>();
        if(name =="time")
            return std::make_unique<TimeCommand>();
        if (name == "date")
            return std::make_unique<DateCommand>();
        if (name == "prompt")
            return std::make_unique<PromptCommand>();
        if (name == "touch")
            return std::make_unique<TouchCommand>();
        if (name == "truncate")
            return std::make_unique<TruncateCommand>();
        if (name == "rm")
            return std::make_unique<RmCommand>();
        if (name == "wc")
            return std::make_unique<WcCommand>();
        if (name == "head")
            return std::make_unique<HeadCommand>();
        if (name == "batch")
            return std::make_unique<BatchCommand>();

        return nullptr;
    }
};

class Executor {
public:
    void execute(const PipelineNode& pipeline);
};