#include "include/miniaudio.h"
#include <unistd.h>
#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char* SHRIMP = ">-;;E>";

int main(int argc, char** argv) {
    initscr();
    clear();
    cbreak();
    noecho();
    curs_set(0);

    mvaddstr(1, 3, SHRIMP);

    char* title = "I Want You To Know That I'm Awake / I Hope That You're Asleep";
    char* artist = "Car Seat Headrest";

    int artist_x = 19 + strlen(title) - strlen(artist);
    mvprintw(3, 5, "now playing:");
    mvaddstr(3, 19, title);
    mvaddstr(4, artist_x, artist);

    ma_engine engine;
    ma_result result = ma_engine_init(NULL, &engine);
    if (result != MA_SUCCESS) {
        return result;
    }

    ma_engine_play_sound(&engine, "./out/shrimp.flac", NULL);

    refresh();
    
    char command[50];
    int cont = 1;
    char ch;
    while (cont) {
        while ((ch = getch()) != ':') { }

        if (ch == ':') {
            mvaddch(1, 3 + strlen(SHRIMP) - 1, ':');
            echo();
            getstr(command);
            noecho();
            
            if (strcmp(command, "q") == 0) {
                cont = 0;
            }

            mvaddch(1, 3 + strlen(SHRIMP) - 1, '>');
            clrtoeol();
        }
    }

    endwin();

    return 0;
}

