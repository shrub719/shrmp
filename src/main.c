#include "include/miniaudio.h"
#include <unistd.h>
#include <stdio.h>

int main() {
    printf("\033[?25l");
    printf("\033[?1049h");
    printf("\n  // shrmp\n\n");

    ma_engine engine;
    ma_result result = ma_engine_init(NULL, &engine);
    if (result != MA_SUCCESS) {
        return result;
    }

    ma_engine_play_sound(&engine, "~/Documents/fever/music/AFTER.wav", NULL);
    sleep(5);

    printf("\033[?1049l");
    printf("\033[?25h");

    return 0;
}

