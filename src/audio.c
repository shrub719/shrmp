#include "include/miniaudio.h"
#include "audio.h"

void au_init(AuEngine* engine) {
    ma_engine_init(NULL, engine);
}

void au_test(AuEngine* engine) {
    ma_engine_play_sound(engine, "./out/shrimp.flac", NULL);
}

