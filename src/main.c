#include "include/miniaudio.h"
#include <unistd.h>
#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char** argv) {
    initscr();
    raw();
    noecho();

    ma_engine engine;
    ma_result result = ma_engine_init(NULL, &engine);
    if (result != MA_SUCCESS) {
        return result;
    }

    ma_engine_play_sound(&engine, "./out/shrimp.flac", NULL);

    refresh();
    getch();
    endwin();

    return 0;
}

