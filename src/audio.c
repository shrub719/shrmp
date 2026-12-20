#include "include/miniaudio.h"
#include "audio.h"

static ma_engine engine;
static PlayingTracks playing;

void au_init() {
    ma_engine_init(NULL, &engine);
}

void au_test(char* path) {
    ma_engine_play_sound(&engine, path, NULL);
}

