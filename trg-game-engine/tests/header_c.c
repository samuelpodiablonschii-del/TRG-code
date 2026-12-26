#include "trg_game_engine.h"

int trg_game_engine_header_c11_smoke(void) {
    trg_vec3 value = {1.0f, 2.0f, 3.0f};
    trg_quat rotation = trg_quat_identity();
    return value.x == 1.0f && rotation.w == 1.0f ? 0 : 1;
}
