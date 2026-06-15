# cli-cpp

cli-cpp is a simple command-line interpreter written in C++. It behaves like a very small shell, supporting basic command execution, pipelines, and input/output redirection.

### How it works

The interpreter processes input in several stages. First, the lexer converts raw text into tokens. Then the parser builds an AST that represents commands and pipelines. Finally, the executor runs the commands step by step using a stream-based system for input and output.

The project supports multiple built-in commands such as echo, wc, head, date, time, touch, rm, truncate, prompt, and batch.

It also supports piping between commands using |, allowing the output of one command to become the input of the next one. In addition, input and output redirection using <, > and >> is implemented.

### Design
The project is structured into four main components: the lexer, parser, executor, and stream system. 
The lexer handles tokenization, the parser builds structure, the executor runs commands, and streams manage input/output abstraction.

### Note
This is not a full shell implementation. 