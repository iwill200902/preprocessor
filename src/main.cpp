#include <iostream>
#include <fstream>
#include <string>
#include <iterator>
#include <vector>
#include <cstring>
#include <cerrno>

constexpr const char* ERROR_COLOR = "\033[01;31m";
constexpr const char* WARNING_COLOR = "\033[01;35m";
constexpr const char* COLOR_RESET = "\033[m";

struct LiteralEnd{
    std::size_t end;
    bool closed;
};

std::string normalizeNewlines(const std::string& sourcecode);
void spliceLines(std::string& code, std::vector<std::size_t>& record);
LiteralEnd skipLiteral(const std::string& code, std::size_t start);

int main(int argc, char* argv[]){
    if(argc < 2){
        std::cerr << "usage: pp <file>" << std::endl;
        return 1;
    }

    std::vector<std::size_t> record;
    //一旦1個想定
    std::ifstream sourcefile(argv[1], std::ios::binary);
    if(!sourcefile){
        std::cerr << "pp: " << ERROR_COLOR << "error" << COLOR_RESET << ": cannot open file " << argv[1] << ": " << std::strerror(errno) << std::endl;
        return 1;
    }

    std::string sourcecode(
        (std::istreambuf_iterator<char>(sourcefile)),
        std::istreambuf_iterator<char>()
    );

    std::string converted_code = normalizeNewlines(sourcecode);
    spliceLines(converted_code, record);
    std::cout << converted_code;

    return 0;
}

std::string normalizeNewlines(const std::string& sourcecode){
    std::string converted_code;
    converted_code.reserve(sourcecode.size());    

    for(std::size_t i = 0; i < sourcecode.size(); i++){
        if(sourcecode[i] == '\r'){
            converted_code.push_back('\n');
            if((i + 1) < sourcecode.size() && sourcecode[i + 1] == '\n'){
                i++;
            }else{
                //Do Nothing
            }
        }else{
            converted_code.push_back(sourcecode[i]);
        }
    }

    return converted_code;
}

void spliceLines(std::string& code, std::vector<std::size_t>& record){
    std::size_t write_pointer = 0;

    if(code.size() != 0 && code[code.size() - 1] != '\n'){
        code.push_back('\n');
    }else{
        //Do Nothing
    }

    for(std::size_t read_pointer = 0; read_pointer < code.size(); read_pointer++){
        if(code[read_pointer] == '\\'){
            if((read_pointer + 1) < (code.size() - 1) && code[read_pointer + 1] == '\n'){
                record.push_back(write_pointer);
                read_pointer++;
                continue;
            }else if((read_pointer + 1) == (code.size() - 1) && code[read_pointer + 1] == '\n'){
                std::cerr << "pp: " << WARNING_COLOR << "warning" << COLOR_RESET << ": backslash-newline at end of file" << std::endl;
                read_pointer++;
            }else{
                //Do Nothing
            }
        }else{
            //Do Nothing
        }
        code[write_pointer] = code[read_pointer];
        write_pointer++;
    }

    code.resize(write_pointer);

    return;
}

LiteralEnd skipLiteral(const std::string& code, std::size_t start){
    char start_char = code[start];
    std::size_t read_pointer = start + 1;
    LiteralEnd return_value = {code.size(), false};

    while (read_pointer < code.size())
    {
        if(code[read_pointer] == start_char){
            return_value.end = read_pointer + 1;
            return_value.closed = true;

            break;
        }else if(code[read_pointer] == '\n'){
            return_value.end = read_pointer + 1;
            return_value.closed = false;

            break;
        }else if(code[read_pointer] == '\\'){
            read_pointer++;
        }else{
            //Do Nothing
        }

        read_pointer++;
    }
    
    return return_value;
}