#ifndef TRG_SAFETY_H
#define TRG_SAFETY_H
#include "trg_frontend.h"
#ifdef __cplusplus
extern "C" {
#endif
/* Opt-in strict-profile primitive type analysis. Does not claim ownership/borrow safety. */
bool trg_safety_check(const char *source, const trg_token *tokens, size_t token_count,
                      const char *source_name, trg_diagnostic *diagnostic);
#ifdef __cplusplus
}
#endif
#endif
