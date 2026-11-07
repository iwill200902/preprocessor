#include <iostream>
#include <fstream>
#include <string>
#include <iterator>
#include <cstring>
#include <cerrno>

std::string normalizeNewlines(const std::string& sourcecode);

int main(int argc, char* argv[]){
    if(argc < 2){
        std::cerr << "usage: pp <file>" << std::endl;
        return 1;
    }

    //一旦1個想定
    std::ifstream sourcefile(argv[1], std::ios::binary);
    if(!sourcefile){
        std::cerr << "pp: error: cannot open file " << argv[1] << ": " << std::strerror(errno) << std::endl;
        return 1;
    }

    std::string sourcecode(
        (std::istreambuf_iterator<char>(sourcefile)),
        std::istreambuf_iterator<char>()
    );

    std::cout << normalizeNewlines(sourcecode);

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