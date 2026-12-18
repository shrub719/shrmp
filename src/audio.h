#pragma once
#include "include/miniaudio.h"

typedef struct {
    ma_sound current;
    ma_sound next;
} PlayingTracks;

void au_init();
void au_test();

