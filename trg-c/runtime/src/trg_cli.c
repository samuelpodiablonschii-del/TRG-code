#include "trg_vm.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <direct.h>
#else
#include <unistd.h>
#endif

static void cli_output(void *context, const char *text, size_t length) {
    (void)context;
    if (length) (void)fwrite(text, 1, length, stdout);
}

static bool cli_input(void *context, const char *prompt, size_t prompt_length,
                      char *buffer, size_t capacity, size_t *written) {
    (void)context;
    if (!buffer || !written || capacity == 0) return false;
    if (prompt && prompt_length) (void)fwrite(prompt, 1, prompt_length, stdout);
    (void)fflush(stdout);

    size_t count = 0;
    int ch;
    while ((ch = fgetc(stdin)) != EOF && ch != '\n') {
        if (ch == '\r') continue;
        if (count >= capacity) {
            while (ch != EOF && ch != '\n') ch = fgetc(stdin);
            return false;
        }
        buffer[count++] = (char)ch;
    }
    if (ch == EOF && count == 0) return false;
    if (count && buffer[count - 1] == '\r') count--;
    buffer[count] = '\0';
    *written = count;
    return true;
}

static void cli_set_project_directory(const char *program_path) {
    if (!program_path) return;
    const char *slash = strrchr(program_path, '/');
#ifdef _WIN32
    const char *backslash = strrchr(program_path, '\\');
    if (!slash || (backslash && backslash > slash)) slash = backslash;
#endif
    if (!slash) return;
    size_t length = (size_t)(slash - program_path);
    if (length == 0) length = 1;
#ifdef _WIN32
    if (length == 2 && program_path[1] == ':') length = 3;
#endif
    char *directory = (char *)malloc(length + 1);
    if (!directory) return;
    memcpy(directory, program_path, length);
    directory[length] = '\0';
#ifdef _WIN32
    (void)_chdir(directory);
#else
    (void)chdir(directory);
#endif
    free(directory);
}

static int report(const trg_diagnostic *diagnostic) {
    fprintf(stderr, "%s:%zu:%zu: %s: %s\n",
            diagnostic->source[0] ? diagnostic->source : "TRG",
            diagnostic->line, diagnostic->column,
            trg_error_code_name(diagnostic->code),
            diagnostic->message[0] ? diagnostic->message : "operation failed");
    return 1;
}

static void usage(const char *program) {
    fprintf(stderr, "TRG C runtime (experimental core)\n");
    fprintf(stderr, "Usage: %s run <program.trg|program.trgc>\n", program);
    fprintf(stderr, "       %s compile <program.trg> -o <program.trgc>\n", program);
    fprintf(stderr, "       %s <program.trg>\n", program);
    fprintf(stderr, "       %s --version\n", program);
}

int main(int argc, char **argv) {
    if (argc == 2 && strcmp(argv[1], "--version") == 0) {
        puts("TRG-C 0.3.0 (C11 compiler, bytecode VM and CPU AI)");
        return 0;
    }
    trg_diagnostic diagnostic;
    trg_vm_program *program = NULL;
    if (argc == 5 && strcmp(argv[1], "compile") == 0 && strcmp(argv[3], "-o") == 0) {
        trg_string source;
        if (!trg_platform_read_file(argv[2], &source, NULL, &diagnostic)) return report(&diagnostic);
        bool compiled = trg_vm_compile(source.data, source.length, argv[2], &program, &diagnostic);
        trg_string_destroy(&source);
        if (!compiled) return report(&diagnostic);
        bool written = trg_vm_program_write(program, argv[4], &diagnostic);
        trg_vm_program_destroy(program);
        if (!written) return report(&diagnostic);
        printf("Compiled %s -> %s\n", argv[2], argv[4]);
        return 0;
    }
    const char *path = NULL;
    if (argc == 2) path = argv[1];
    else if (argc == 3 && strcmp(argv[1], "run") == 0) path = argv[2];
    else { usage(argc > 0 ? argv[0] : "trg-c"); return 2; }

    size_t path_length = strlen(path);
    bool bytecode = path_length >= 5 && strcmp(path + path_length - 5, ".trgc") == 0;
    if (bytecode) {
        if (!trg_vm_program_read(path, &program, &diagnostic)) return report(&diagnostic);
    } else {
        trg_string source;
        if (!trg_platform_read_file(path, &source, NULL, &diagnostic)) return report(&diagnostic);
        bool compiled = trg_vm_compile(source.data, source.length, path, &program, &diagnostic);
        trg_string_destroy(&source);
        if (!compiled) return report(&diagnostic);
    }
    cli_set_project_directory(path);
    trg_vm_io io = {cli_output, cli_input, NULL, NULL, NULL, NULL};
    bool ok = trg_vm_run(program, &io, &diagnostic);
    trg_vm_program_destroy(program);
    return ok ? 0 : report(&diagnostic);
}
