#include "queue.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <unistd.h>
#include <sys/stat.h>

void scan_dir(char* path) {
    struct dirent *entry;

    DIR* dir = opendir(path);

    while ((entry = readdir(dir)) != NULL) {
        char* name = entry->d_name;
        if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0) {
            continue;
        }

        char next_path[256];
        snprintf(next_path, 256, "%s/%s", path, name);

        struct stat st;
        lstat(next_path, &st);
        
        if (S_ISDIR(st.st_mode)) {
            scan_dir(next_path);
        } else if (S_ISREG(st.st_mode)) {
            printf("%s ", next_path);
        }

    }

    closedir(dir);
}

void qu_load(char* path) {
    scan_dir(path);
}

