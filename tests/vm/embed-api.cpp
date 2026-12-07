#define TRGVM_EMBEDDED 1
#include "../../TRG-VM.cpp"

#include <cstring>
#include <iostream>
#include <string>

static std::string callbackOutput;

static void captureTestOutput(const char* text, std::size_t length, void*) {
    callbackOutput.append(text, length);
}

static int provideTestInput(const char*, char* answer, std::size_t capacity, void*) {
    static const char value[] = "Ada";
    if (!answer || capacity < sizeof(value)) return 1;
    std::memcpy(answer, value, sizeof(value));
    return 0;
}

int main(int argc, char** argv) {
    if (argc != 3 && argc != 4) {
        std::cerr << "usage: trgvm-embed-test source.trg output.trgb\n";
        return 2;
    }
    char error[2048] = {};
    if (trgvm_compile_file(argv[1], argv[2], error, sizeof(error)) != 0) {
        std::cerr << error << '\n';
        return 1;
    }
    if (argc == 4 && std::string(argv[3]) == "--input")
        trgvm_set_input_callback(provideTestInput, nullptr);
    if (argc == 4 && std::string(argv[3]) == "--output")
        trgvm_set_output_callback(captureTestOutput, nullptr);
    std::string output(65536, '\0');
    if (trgvm_run_file(argv[2], output.data(), output.size(), error, sizeof(error)) != 0) {
        std::cerr << error << '\n';
        return 1;
    }
    if (argc == 4 && std::string(argv[3]) == "--output") {
        std::cout << callbackOutput;
    } else {
        output.resize(std::char_traits<char>::length(output.c_str()));
        std::cout << output;
    }
    return 0;
}
