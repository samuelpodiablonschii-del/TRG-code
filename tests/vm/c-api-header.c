#include "../../TRG-VM.h"

static void output_callback(const char* text, size_t length, void* context) {
    (void)text;
    (void)length;
    (void)context;
}

static int input_callback(const char* prompt, char* answer, size_t capacity, void* context) {
    (void)prompt;
    (void)answer;
    (void)capacity;
    (void)context;
    return 0;
}

int main(void) {
    trgvm_input_callback callback = input_callback;
    trgvm_set_input_callback(callback, 0);
    trgvm_output_callback output = output_callback;
    trgvm_set_output_callback(output, 0);
    return 0;
}
