#pragma once

typedef enum {
    PLAYING, LIBRARY, QUEUE 
} Page;

void mn_init();
void mn_display();
void mn_loop();
void mn_uninit();

