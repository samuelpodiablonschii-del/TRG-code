#include "trg_vm.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
    fprintf(stderr, "Usage: %s run <program.trg>\n", program);
    fprintf(stderr, "       %s <program.trg>\n", program);
    fprintf(stderr, "       %s --version\n", program);
}

int main(int argc, char **argv) {
    const char *path = NULL;
    if (argc == 2 && strcmp(argv[1], "--version") == 0) {
        puts("TRG-C 0.1.0 (C11 bytecode core)");
        return 0;
    }
    if (argc == 2) path = argv[1];
    else if (argc == 3 && strcmp(argv[1], "run") == 0) path = argv[2];
    else {
        usage(argc > 0 ? argv[0] : "trg-c");
        return 2;
    }

    trg_diagnostic diagnostic;
    trg_string source;
    if (!trg_platform_read_file(path, &source, NULL, &diagnostic))
        return report(&diagnostic);

    trg_vm_program *program = NULL;
    if (!trg_vm_compile(source.data, source.length, path, &program, &diagnostic)) {
        trg_string_destroy(&source);
        return report(&diagnostic);
    }
    trg_string_destroy(&source);

    trg_vm_io io = {cli_output, cli_input, NULL};
    bool ok = trg_vm_run(program, &io, &diagnostic);
    trg_vm_program_destroy(program);
    return ok ? 0 : report(&diagnostic);
}
