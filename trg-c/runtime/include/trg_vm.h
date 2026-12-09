#ifndef TRG_VM_H
#define TRG_VM_H
#include "trg_frontend.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef struct trg_vm_program trg_vm_program;
typedef void (*trg_vm_output_fn)(void *context, const char *text, size_t length);
typedef bool (*trg_vm_input_fn)(void *context, const char *prompt, size_t prompt_length,
                                char *buffer, size_t buffer_capacity, size_t *written);
typedef struct trg_vm_io {
    trg_vm_output_fn output;
    trg_vm_input_fn input;
    void *context;
} trg_vm_io;

/* Compiles the portable core subset of TRG to architecture-neutral bytecode.
   Unsupported statements fail explicitly; they are never silently ignored. */
bool trg_vm_compile(const char *source, size_t source_length, const char *source_name,
                    trg_vm_program **program, trg_diagnostic *diagnostic);
void trg_vm_program_destroy(trg_vm_program *program);
bool trg_vm_run(const trg_vm_program *program, const trg_vm_io *io,
                trg_diagnostic *diagnostic);
size_t trg_vm_instruction_count(const trg_vm_program *program);
#ifdef __cplusplus
}
#endif
#endif
