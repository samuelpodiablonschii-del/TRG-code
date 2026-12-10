#include "TRG-VM.h"
#include "trg_vm.h"

#include <cstdio>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>

struct OutputCapture { std::string text; };

static void capture_output(void *context, const char *text, size_t length) {
    auto *capture = static_cast<OutputCapture *>(context);
    if (capture && text && length) capture->text.append(text, length);
}

static int fail(const char *message) {
    std::cerr << "TRG differential test failed: " << message << '\n';
    return 1;
}

int main(int argc, char **argv) {
    if (argc != 3) return fail("expected source path and temporary .trgb path");
    const char *source_path = argv[1];
    const char *bytecode_path = argv[2];

    std::ifstream input(source_path, std::ios::binary);
    if (!input) return fail("cannot open source fixture");
    const std::string source((std::istreambuf_iterator<char>(input)),
                             std::istreambuf_iterator<char>());
    if (!input.good() && !input.eof()) return fail("cannot read source fixture");

    char reference_error[2048] = {};
    char reference_output[16384] = {};
    if (trgvm_compile_file(source_path, bytecode_path,
                           reference_error, sizeof(reference_error)) != 0) {
        std::cerr << "Legacy C++ compile failed: " << reference_error << '\n';
        return 1;
    }
    if (trgvm_run_file(bytecode_path, reference_output, sizeof(reference_output),
                       reference_error, sizeof(reference_error)) != 0) {
        std::cerr << "Legacy C++ run failed: " << reference_error << '\n';
        std::remove(bytecode_path);
        return 1;
    }

    trg_diagnostic diagnostic = {};
    trg_vm_program *program = nullptr;
    if (!trg_vm_compile(source.data(), source.size(), source_path,
                        &program, &diagnostic)) {
        std::cerr << "C VM compile failed at " << diagnostic.source << ':'
                  << diagnostic.line << ':' << diagnostic.column << ": "
                  << diagnostic.message << '\n';
        std::remove(bytecode_path);
        return 1;
    }

    OutputCapture capture;
    trg_vm_io io = {};
    io.output = capture_output;
    io.context = &capture;
    const bool ran = trg_vm_run(program, &io, &diagnostic);
    trg_vm_program_destroy(program);
    std::remove(bytecode_path);
    if (!ran) {
        std::cerr << "C VM run failed at " << diagnostic.source << ':'
                  << diagnostic.line << ':' << diagnostic.column << ": "
                  << diagnostic.message << '\n';
        return 1;
    }

    const std::string reference(reference_output);
    if (capture.text != reference) {
        std::cerr << "Output mismatch for " << source_path << "\n"
                  << "C++ output: [" << reference << "]\n"
                  << "C output:   [" << capture.text << "]\n";
        return 1;
    }
    std::cout << "C and C++ outputs match: " << source_path << '\n';
    return 0;
}
