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

        char nextPath[256];
        snprintf(nextPath, 256, "%s/%s", path, name);

        struct stat st;
        lstat(nextPath, &st);
        
        if (S_ISDIR(st.st_mode)) {
            scan_dir(nextPath);
        } else if (S_ISREG(st.st_mode)) {
            printf("%s ", nextPath);
        }

    }

    closedir(dir);
}

void qu_load(char* path) {
    scan_dir(path);
}

