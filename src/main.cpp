#include <iostream>
#include <fstream>
#include <string>
#include <iterator>
#include <cstring>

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

    std::cout << sourcecode;

    return 0;
}
