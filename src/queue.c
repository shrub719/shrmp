#include "queue.h"
#include <stdio.h>
#include <dirent.h>

static Index index;
static Queue queue;

void qu_load(char* path) {
    printf("%s ", path);

    struct dirent *entry;

    DIR* dir = opendir(path);

    while ((entry = readdir(dir)) != NULL) {
        printf("%s ", entry->d_name);
    }

    closedir(dir);
}

