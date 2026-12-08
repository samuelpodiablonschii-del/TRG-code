#include "trg_runtime.h"

#include <string.h>

trg_value trg_value_nil(void) {
    trg_value value;
    memset(&value, 0, sizeof(value));
    value.type = TRG_VALUE_NIL;
    return value;
}

trg_value trg_value_boolean(bool input) {
    trg_value value = trg_value_nil();
    value.type = TRG_VALUE_BOOLEAN;
    value.as.boolean = input;
    return value;
}

trg_value trg_value_number(double input) {
    trg_value value = trg_value_nil();
    value.type = TRG_VALUE_NUMBER;
    value.as.number = input;
    return value;
}

trg_value trg_value_color(uint32_t rgba) {
    trg_value value = trg_value_nil();
    value.type = TRG_VALUE_COLOR;
    value.as.color = rgba;
    return value;
}

bool trg_value_make_string(trg_value *value, const char *text,
                           const trg_allocator *allocator) {
    if (value == NULL || text == NULL) return false;
    *value = trg_value_nil();
    if (!trg_string_from_cstr(&value->as.string, text, allocator)) return false;
    value->type = TRG_VALUE_STRING;
    return true;
}

bool trg_value_copy(trg_value *destination, const trg_value *source) {
    if (destination == NULL || source == NULL) return false;
    if (destination == source) return true;
    *destination = trg_value_nil();
    if (source->type == TRG_VALUE_STRING) {
        if (!trg_string_clone(&destination->as.string, &source->as.string))
            return false;
    } else {
        destination->as = source->as;
    }
    destination->type = source->type;
    return true;
}

void trg_value_destroy(trg_value *value) {
    if (value == NULL) return;
    if (value->type == TRG_VALUE_STRING)
        trg_string_destroy(&value->as.string);
    *value = trg_value_nil();
}

const char *trg_value_type_name(trg_value_type type) {
    switch (type) {
        case TRG_VALUE_NIL: return "nil";
        case TRG_VALUE_BOOLEAN: return "boolean";
        case TRG_VALUE_NUMBER: return "number";
        case TRG_VALUE_STRING: return "word";
        case TRG_VALUE_COLOR: return "color";
        default: return "invalid";
    }
}
