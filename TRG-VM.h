#pragma once
#include <cstddef>
#ifdef __cplusplus
extern "C" {
#endif
int trgvm_compile_file(const char* source_path, const char* bytecode_path, char* error, std::size_t error_capacity);
int trgvm_run_file(const char* bytecode_path, char* output, std::size_t output_capacity, char* error, std::size_t error_capacity);
#ifdef __cplusplus
}
#endif
