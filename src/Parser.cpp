#include "Parser.h"

// parser stores reference to token stream
Parser::Parser(const std::vector<Token>& tokens): _tokens(tokens){}


// returns current token at cursor position
const Token& Parser::current() {
	return _tokens[_pos];
}

// move cursor forward
void Parser::advance() {
    if (_pos < _tokens.size())
        ++_pos;
}


// parses full pipeline:
PipelineNode Parser::parse() {
    _pos = 0;

	PipelineNode pipeline;

	while (current().type != InputTokenType::END) {
		CommandNode cmd = parseCommand();
		pipeline.commands.push_back(cmd);

		if (current().type == InputTokenType::PIPE) {
			advance(); // skip '|'
			continue;
		}
		break;
	}
	return pipeline;
}

// parses a single command
CommandNode Parser::parseCommand() {
    CommandNode cmd;

    // command name
    if (current().type == InputTokenType::WORD || current().type == InputTokenType::STRING) {
        cmd.name = current().value;
        advance();
    }

    // args + redirection
    while (_pos < _tokens.size()) {
        const Token& t = current();

        if (t.type == InputTokenType::WORD || t.type == InputTokenType::STRING) {
            Argument arg;
            arg.value = t.value;
            if (t.value.starts_with("-"))
                arg.isOption = true;
            else
                arg.isOption = false;
                arg.isQuoted = (t.type == InputTokenType::STRING);

            cmd.args.push_back(arg);
            advance();
        }
        else if (t.type == InputTokenType::REDIRECT_IN) {
            advance();
            cmd.input = Redirection{ Redirection::Type::In, current().value };
            advance();
        }
        else if (t.type == InputTokenType::REDIRECT_OUT) {
            advance();
            cmd.output = Redirection{Redirection::Type::Out, current().value};

            advance();
        }
        else if (t.type == InputTokenType::REDIRECT_APPEND){
            advance();
            cmd.output = Redirection{ Redirection::Type::Append, current().value };
            advance();
        }
        else {
            break;
        }
    }

    return cmd;
}