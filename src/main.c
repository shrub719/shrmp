#include "include/miniaudio.h"
#include <unistd.h>
#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

const char* SHRIMP = ">-;;E>";
const int CMD_BUFFER_SIZE = 50;

void sound_test(ma_engine* engine) {
    ma_engine_play_sound(engine, "./out/shrimp.flac", NULL);
}

void shrimp() {
    attron(COLOR_PAIR(1) | A_BOLD);
    mvaddstr(1, 3, SHRIMP);
    attroff(COLOR_PAIR(1) | A_BOLD);
}

int main(int argc, char** argv) {
    initscr();
    clear();
    cbreak();
    noecho();
    curs_set(0);

    start_color();
    init_color(COLOR_RED, 1000, 1000, 0);
    init_color(COLOR_BLACK, 0, 0, 0);
    init_pair(1, COLOR_RED, COLOR_BLACK);

    shrimp();

    char* title = "ebichahan shrimp (quaver edit)";
    char* artist = "jamie paige ft. Holly Earl, Rachel Lake";

    int artist_x = 19 + strlen(title) - strlen(artist);
    if (artist_x < 0) artist_x = 0;
    mvprintw(3, 5, "now playing:");
    attron(A_BOLD);
    mvaddstr(3, 19, title);
    attroff(A_BOLD);
    mvaddstr(4, artist_x, artist);

    ma_engine engine;
    ma_result result = ma_engine_init(NULL, &engine);
    if (result != MA_SUCCESS) {
        return result;
    }

    sound_test(&engine);

    refresh();
    // ?!??!
    
    int cont = 1;
    char ch;
    while (cont) {
        ch = getch();

        if (ch == ':') {
            mvaddch(1, 3 + strlen(SHRIMP) - 1, ':');

            char command[CMD_BUFFER_SIZE];
            int process_command = 0;
            int i = 0;
            while (i < CMD_BUFFER_SIZE - 1) {
                ch = getch();
                if (ch == '\n') {
                    process_command = 1;
                    break;
                }  else if (ch == '\e') {
                    break;
                } else if (ch == KEY_BACKSPACE || ch == KEY_DC || ch == 127) {
                    command[i] = 0;
                    if (i > 0) i--;
                    command[i] = 0;
                    mvaddstr(1, 3 + strlen(SHRIMP), command);
                    clrtoeol();
                } else if (isalpha(ch)) {
                    addch(ch);
                    command[i] = ch;
                    i++;
                }
            }
            command[i] = 0;

            if (process_command) {
                if (strcmp(command, "q") == 0 || strcmp(command, "quit") == 0) {
                    cont = 0;
                }
                if (strcmp(command, "replay") == 0) {
                    sound_test(&engine);    
                }
            }

            // mvaddch(1, 3 + strlen(SHRIMP) - 1, '>');
            shrimp();
            clrtoeol();
        }
    }

    endwin();

    return 0;
}

