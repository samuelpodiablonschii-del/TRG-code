#ifndef TRG_VM_H
#define TRG_VM_H
#include "trg_frontend.h"
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct trg_vm_program trg_vm_program;
typedef struct trg_vm_database trg_vm_database;
typedef struct trg_vm_network_state trg_vm_network_state;
typedef void (*trg_vm_output_fn)(void *context, const char *text, size_t length);
typedef bool (*trg_vm_input_fn)(void *context, const char *prompt, size_t prompt_length,
                                char *buffer, size_t buffer_capacity, size_t *written);
typedef bool (*trg_vm_module_fn)(void *context, const char *module_name, size_t name_length);
typedef enum trg_vm_host_value_kind { TRG_VM_HOST_NIL, TRG_VM_HOST_NUMBER, TRG_VM_HOST_WORD, TRG_VM_HOST_BOOL } trg_vm_host_value_kind;
/* A WORD value's text pointer is borrowed from the VM and valid only during the callback. */
typedef struct trg_vm_host_value { trg_vm_host_value_kind kind; double number; const char *text; size_t text_length; bool boolean; } trg_vm_host_value;
typedef bool (*trg_vm_host_get_fn)(void *context, const char *name, size_t name_length, trg_vm_host_value *value);
typedef bool (*trg_vm_host_set_fn)(void *context, const char *name, size_t name_length, const trg_vm_host_value *value);
/* Host variable access is synchronous and scoped to the currently executing function plus globals. */
typedef struct trg_vm_host_api { void *context; trg_vm_host_get_fn get; trg_vm_host_set_fn set; } trg_vm_host_api;
typedef bool (*trg_vm_command_fn)(void *context, const char *source, size_t source_length, const trg_vm_host_api *host);
/* Optional renderer callback for the portable pixel-buffer UI core. Pixel memory is borrowed for the callback only. */
typedef void (*trg_vm_pixel_present_fn)(void *context, const char *name, size_t width, size_t height, const uint32_t *pixels, bool visible);
typedef struct trg_vm_io {
    trg_vm_output_fn output;
    trg_vm_input_fn input;
    void *context;
    /* Optional host integration for add(...) imports and extension commands. */
    trg_vm_module_fn load_module;
    trg_vm_command_fn execute_command;
    trg_vm_pixel_present_fn present_pixel_buffer;
    /* Zero keeps the safe 10-million-instruction default; UINT64_MAX disables the cap for host-managed game loops. */
    uint64_t instruction_budget;
    bool (*should_stop)(void *context);
} trg_vm_io;

/* Compiles the portable core subset of TRG to architecture-neutral bytecode.
   Unsupported statements fail explicitly; they are never silently ignored. */
bool trg_vm_compile(const char *source, size_t source_length, const char *source_name,
                    trg_vm_program **program, trg_diagnostic *diagnostic);
void trg_vm_program_destroy(trg_vm_program *program);
bool trg_vm_program_write(const trg_vm_program *program, const char *path, trg_diagnostic *diagnostic);
bool trg_vm_program_read(const char *path, trg_vm_program **program, trg_diagnostic *diagnostic);
bool trg_vm_run(const trg_vm_program *program, const trg_vm_io *io,
                trg_diagnostic *diagnostic);
size_t trg_vm_instruction_count(const trg_vm_program *program);
/* Built-in portable regular-expression command handler used by the VM. */
bool trg_vm_regex_command(const char *source, const trg_vm_host_api *host);
char *trg_vm_resolve_project_path(const char *path);
bool trg_vm_database_command(trg_vm_database **state, const char *source, const trg_vm_host_api *host);
void trg_vm_database_destroy(trg_vm_database **state);
int trg_vm_network_command(trg_vm_network_state **state, const char *source, const trg_vm_host_api *host);
void trg_vm_network_destroy(trg_vm_network_state **state);
#ifdef __cplusplus
}
#endif
#endif
