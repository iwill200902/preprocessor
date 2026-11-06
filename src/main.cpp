#include <iostream>
#include <fstream>
#include <string>
#include <iterator>

int main(int argc, char* argv[]){
    if(argc < 2){
        //エラー出力
        return 1;
    }

    //一旦1個想定
    std::ifstream sourcefile(argv[1], std::ios::binary);
    if(!sourcefile){
        std::cerr << "ファイルを開けませんでした" << std::endl;
        return 1;
    }

    std::string sourcecode(
        (std::istreambuf_iterator<char>(sourcefile)),
        std::istreambuf_iterator<char>()
    );

    std::cout << sourcecode;

    return 0;
}
