#define TRGVM_EMBEDDED 1
#include "../../TRG-VM.cpp"

#include <iostream>
#include <string>

int main(int argc, char** argv) {
    if (argc != 3) {
        std::cerr << "usage: trgvm-embed-test source.trg output.trgb\n";
        return 2;
    }
    char error[2048] = {};
    if (trgvm_compile_file(argv[1], argv[2], error, sizeof(error)) != 0) {
        std::cerr << error << '\n';
        return 1;
    }
    std::string output(65536, '\0');
    if (trgvm_run_file(argv[2], output.data(), output.size(), error, sizeof(error)) != 0) {
        std::cerr << error << '\n';
        return 1;
    }
    output.resize(std::char_traits<char>::length(output.c_str()));
    std::cout << output;
    return 0;
}
