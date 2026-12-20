#include "menu.h"
#include "audio.h"
#include "queue.h"
#include <ncurses.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

const char* SHRIMP = ">-;;E>";
const int BUFFER_SIZE = 64;

void shrimp() {
    attron(COLOR_PAIR(1) | A_BOLD);
    mvaddstr(1, 3, SHRIMP);
    attroff(COLOR_PAIR(1) | A_BOLD);
}

int shr_input(char* input, char code) {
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
        } else {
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

void mn_init() {
    initscr();
    clear();
    cbreak();
    noecho();
    curs_set(0);

    start_color();
    init_color(COLOR_RED, 1000, 200, 100);
    init_color(COLOR_BLACK, 100, 100, 100);
    init_pair(1, COLOR_RED, COLOR_BLACK);

    shrimp();
}

void mn_display() {
    char* title = "ebichahan shrimp (quaver edit)";
    char* artist = "jamie paige";
    char* album = "peak divide - UNBEATABLE OST";

    int artist_x = 19 + strlen(title) - strlen(artist);
    if (artist_x < 0) artist_x = 0;
    int album_x = 19 + strlen(title) - strlen(album);
    if (album_x < 0) album_x = 0;

    mvprintw(3, 5, "now playing:");
    attron(A_BOLD); mvaddstr(3, 19, title); attroff(A_BOLD);
    mvaddstr(4, artist_x, artist);
    attron(A_DIM); mvaddstr(6, 19, album); attroff(A_DIM);

    refresh();
    // ?!??!
}

void mn_loop() {
    IndexNode* index = NULL;

    int cont = 1;
    char ch;
    while (cont) {
        ch = getch();

        if (ch == '/') {
            char search[BUFFER_SIZE];
            int process_search = shr_input((char*)&search, '/');

            if (process_search) {
                if (!index) continue;
                IndexNode* child = index->children[0];
                printf("%s ", child->name);
            }
        } else if (ch == ':') {
            char command[BUFFER_SIZE];
            int process_command = shr_input((char*)&command, ':');

            if (process_command) {
                if (strcmp(command, "q") == 0 || strcmp(command, "quit") == 0) {
                    cont = 0;
                } else if (strcmp(command, "replay") == 0) {
                    au_test("./test/shrimp.flac");
                } else if (command[0] == 'l' && command[1] == ' ') {
                    char path[256];
                    strcpy(path, command + 2);  // why? // wait why why what
                    index = qu_load(path);
                } else if (strncmp("load ", command, 5) == 0) {
                    char path[256];
                    strcpy(path, command + 5);
                    index = qu_load(path);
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
        } else if (ch == 'l') {
            mvaddch(1, 1, 'l');
            while (getch() != 'l');
            mvaddch(1, 1, ' '); 
        }
    }

    qu_unload(index);
}

void mn_uninit() {
    endwin();
}

