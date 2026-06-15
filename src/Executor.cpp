#include "Executor.h"

#include <format>
#include "InputStream.h"
#include "OutputStream.h"

void Executor::execute(const PipelineNode& pipeline)
{
    std::unique_ptr<InputStream> input = std::make_unique<ConsoleInputStream>();
    std::unique_ptr<OutputStream> output;

    for (size_t i = 0; i < pipeline.commands.size(); i++){
        const auto& node = pipeline.commands[i];

        auto cmd = CommandFactory::create(node.name);
        if (!cmd) return;

        // input
        if (node.input.has_value()) {
            input = std::make_unique<FileInputStream>(node.input->file);
        }
        else if (!node.args.empty() && i == 0) {
            const auto& arg = node.args[0];

            if (arg.isQuoted)
                input = std::make_unique<StringInputStream>(arg.value);
            else
                input = std::make_unique<FileInputStream>(arg.value);
        }

        // output
        if (node.output.has_value()) {
            bool append = node.output->type == Redirection::Type::Append;
            output = std::make_unique<FileOutputStream>(node.output->file, append);
        }
        else if (i < pipeline.commands.size() - 1) 
            output = std::make_unique<PipeOutputStream>();
        else 
            output = std::make_unique<ConsoleOutputStream>();
        

        // execute
        cmd->execute(node, *input, *output);

        // pipe
        if (!node.output.has_value() && i < pipeline.commands.size() - 1) {
            auto pipeOut = static_cast<PipeOutputStream*>(output.get());
            input = std::make_unique<PipeInputStream>(pipeOut->buffer);
        }
    }
}
