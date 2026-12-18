#include "include/miniaudio.h"
#include <unistd.h>
#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

const char* SHRIMP = ">-;;E>";
const int BUFFER_SIZE = 50;

void sound_test(ma_engine* engine) {
    ma_engine_play_sound(engine, "./out/shrimp.flac", NULL);
}

void shrimp() {
    attron(COLOR_PAIR(1) | A_BOLD);
    mvaddstr(1, 3, SHRIMP);
    attroff(COLOR_PAIR(1) | A_BOLD);
}

int shr_input(char* input, char code, int any_ch) {
    mvaddch(1, 3 + strlen(SHRIMP) - 1, code);
    curs_set(1);

    int process_input = 0;
    int i = 0;
    char ch;
    while (i < BUFFER_SIZE - 1) {
        ch = getch();
        if (ch == '\n') {
            process_input = 1;
            break;
        }  else if (ch == '\e') {
            break;
        } else if (ch == KEY_BACKSPACE || ch == KEY_DC || ch == 127) {
            input[i] = 0;
            if (i > 0) i--;
            input[i] = 0;
            mvaddstr(1, 3 + strlen(SHRIMP), input);
            clrtoeol();
        } else if (any_ch || isalpha(ch)) {
            addch(ch);
            input[i] = ch;
            i++;
        }
    }
    input[i] = 0;

    // mvaddch(1, 3 + strlen(SHRIMP) - 1, '>');
    curs_set(0);
    shrimp();
    clrtoeol();

    return process_input;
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

        if (ch == '/') {
            char search[BUFFER_SIZE];
            int process_search = shr_input((char*)&search, '/', 1);
        } else if (ch == ':') {
            char command[BUFFER_SIZE];
            int process_command = shr_input((char*)&command, ':', 0);

            if (process_command) {
                if (strcmp(command, "q") == 0 || strcmp(command, "quit") == 0) {
                    cont = 0;
                } else if (strcmp(command, "replay") == 0) {
                    sound_test(&engine);    
                } else {
                    mvaddch(1, 1, '?');
                    getch();
                    mvaddch(1, 1, ' '); 
                }
            }
        } else if (ch == 'q') {
            mvaddch(1, 1, 'q');
            while (getch() != 'q');
            mvaddch(1, 1, ' '); 
        }
    }

    endwin();

    return 0;
}

