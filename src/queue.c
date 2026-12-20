#include "queue.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <unistd.h>
#include <sys/stat.h>

IndexNode* create_node(char* path, int is_track) {
    IndexNode* node = calloc(1, sizeof(IndexNode));
    
    node->is_track = is_track;
    node->path = strdup(path);
    node->name = strrchr(node->path, '/') + 1;
    node->ch_count = 0;
    node->ch_max = 0;

    return node;
}

void add_child(IndexNode* parent, IndexNode* child) {
    if (parent->ch_count == parent->ch_max) {
        size_t new_max = parent->ch_max * 2;
        if (new_max == 0) new_max = 8;

        parent->children = realloc(parent->children, new_max*sizeof(IndexNode*));
        parent->ch_max = new_max;
    }

    parent->children[parent->ch_count] = child;
    parent->ch_count++;
}

int is_track(char* path) {
    const char* extensions[] = {"mp3", "flac", "wav"};
    char* extension = strrchr(path, '.') + 1;

    for (size_t i = 0; i < sizeof(extensions) / sizeof(extensions[0]); i++) {
        if (strcmp(extension, extensions[i]) == 0) {
            return 1;
        }
    }

    return 0;
}

IndexNode* scan_dir(char* path) {
    DIR* dir = opendir(path);
    struct dirent *entry;
    IndexNode* root = create_node(path, 1);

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
            IndexNode* node = scan_dir(next_path);
            if (node) add_child(root, node);
        } else if (S_ISREG(st.st_mode)) {
            if (is_track(next_path)) {
                printf("%s ", next_path);
                IndexNode* node = create_node(next_path, 0);
                if (node) add_child(root, node);
            }
        }
    }

    closedir(dir);

    return root;
}

void del_node(IndexNode* node) {
    if (!node) return;
    
    for (size_t i = 0; i < node->ch_count; i++) {
        del_node(node->children[i]);
    }

    free(node->children);
    free(node->path);
    free(node);
}

void qu_unload(IndexNode* index) {
    del_node(index);
}

// IndexNode* qu_load?
void qu_load(char* path) {
    if (path[0] == '~') {
        char expanded_path[256];
        char* home;
        home = getenv("HOME");
        snprintf(expanded_path, 256, "%s/%s", home, path + 1);
        path = expanded_path;
    }

    IndexNode* index = scan_dir(path);
    qu_unload(index);
}

