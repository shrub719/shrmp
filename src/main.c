#include "audio.h"
#include "menu.h"

int main(int argc, char** argv) {
    mn_init();
    mn_display();

    au_init();
    au_test("./test/shrimp.flac");

    mn_loop(); 

    mn_uninit();

    return 0;
}

