#include "include/miniaudio.h"
#include "audio.h"

static ma_engine engine;

void au_init() {
    ma_engine_init(NULL, &engine);
}

void au_test() {
    ma_engine_play_sound(&engine, "./out/shrimp.flac", NULL);
}

