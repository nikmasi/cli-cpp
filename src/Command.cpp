#include "Command.h"
#include "Interpreter.h"
#include <filesystem>

void EchoCommand::execute(
    const CommandNode& node,
    InputStream& input,
    OutputStream& output
) {
    output.write(input.readAll());
}

void PromptCommand::execute(
    const CommandNode& node,
    InputStream& input,
    OutputStream& output
) {
    if (!node.args.empty()) 
        Interpreter::getInstance().setPrompt(node.args[0].value);
}

void TimeCommand::execute(
    const CommandNode& node,
    InputStream& input,
    OutputStream& output
) {
    std::string result;

    const auto utc_now = std::chrono::system_clock::now();
    const std::chrono::zoned_time local_time{ std::chrono::current_zone(), utc_now };

    result += std::format("The current time is: {:%H:%M:%S}\n", local_time);

    output.write(result);
}

void DateCommand::execute(
    const CommandNode& node,
    InputStream& input,
    OutputStream& output
) {
    std::string result;

    auto now = std::chrono::system_clock::now();
    auto local_time = std::chrono::current_zone()->to_local(now);
    auto day_point = std::chrono::floor<std::chrono::days>(local_time);
    std::chrono::year_month_day ymd{ day_point };
    std::chrono::weekday wd{ day_point };

    result += std::format("The current date is: {} {}/{}/{}\n", wd, ymd.month(), ymd.day(), ymd.year());

    output.write(result);
}

void TouchCommand::execute(
    const CommandNode& node,
    InputStream& input,
    OutputStream& output
) {
    std::string result;
    if (node.args.empty()) {
        output.write("Missing filename.\n");
        return;
    }
    std::string filename = node.args[0].value;

    if (!std::filesystem::exists(filename)) {
        std::ofstream outFile(filename);
        if (outFile.is_open()) 
            outFile.close();
    }
    else {
        result += "Error! " + filename + " already exists!\n";
    }
    output.write(result);
}

void TruncateCommand::execute(
    const CommandNode& node,
    InputStream& input,
    OutputStream& output
) {
    std::string result;
    if (node.args.empty()) {
        output.write("Missing filename.\n");
        return;
    }
    std::string filename = node.args[0].value;

    if (std::filesystem::exists(filename)) {
        std::ofstream ofs(filename, std::ofstream::out | std::ofstream::trunc);
        if (ofs.is_open()) 
            ofs.close();
    }
    else {
        result +="File does not exist.\n";
    }
    output.write(result);
}

void RmCommand::execute(
    const CommandNode& node,
    InputStream& input,
    OutputStream& output
) {
    std::string result;
    std::string filePath = node.args[0].value;

    try {
        if (std::filesystem::remove(filePath)) 
            result+= "File deleted successfully.\n";
    }
    catch (const std::filesystem::filesystem_error& e) {
        result += "Error: ";
        result +=e.what() + '\n';
    }
    output.write(result);
}

void WcCommand::execute(
    const CommandNode& node,
    InputStream& input,
    OutputStream& output
) {
    std::string text = input.readAll();
    size_t count = 0;

    if (!node.args.empty() && node.args[0].value == "-w") {
        bool inWord = false;

        for (char c : text) {
            if (std::isspace(static_cast<unsigned char>(c))) {
                inWord = false;
            }
            else if (!inWord) {
                inWord = true;
                count++;
            }
        }
    }
    else if (!node.args.empty() && node.args[0].value == "-c")
        count = text.size();
    else
        count = countWords(text);

    output.write(std::to_string(count));
}

size_t WcCommand::countWords(const std::string& text){
    size_t count = 0;
    bool inWord = false;

    for (char c : text) {
        if (std::isspace(static_cast<unsigned char>(c))) 
            inWord = false;
        else if (!inWord) {
            inWord = true;
            ++count;
        }
    }
    return count;
}


void HeadCommand::execute(
    const CommandNode& node,
    InputStream& input,
    OutputStream& output
) {
    std::string text = input.readAll();

    // default
    int n = 10;

    if (!node.args.empty()) {
        const std::string& opt = node.args[0].value;

        if (opt.rfind("-n", 0) == 0) {
            std::string num = opt.substr(2);

            if (!num.empty()) {
                n = std::stoi(num);
            }
        }
    }

    int lines = 0;
    std::string current;

    for (char c : text) {
        current += c;

        if (c == '\n') {
            lines++;
            output.write(current);

            current.clear();

            if (lines >= n)
                break;
        }
    }

    // ako poslednja linija nema '\n'
    if (lines < n && !current.empty()) {
        output.write(current);
    }
}

void BatchCommand::execute(
    const CommandNode& node,
    InputStream& input,
    OutputStream& output
) {
    std::string text = input.readAll();

    std::istringstream stream(text);
    std::string line;

    while (std::getline(stream, line)) {

        if (line.empty())
            continue;

        try {
            Interpreter::getInstance().processLine(line);
        }
        catch (const std::exception& e) {
            output.write(
                std::string("Error: ") + e.what() + "\n"
            );
            continue;
        }
    }
}