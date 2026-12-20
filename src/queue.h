#pragma once

#include <stdlib.h>

struct IndexNode;

typedef struct {
    int is_track;    
    char* path;
    char* name;     // pointer to a char in path
    struct IndexNode** children;
    size_t ch_count;
    size_t ch_max;
} IndexNode;

void qu_unload(IndexNode* node);
IndexNode* qu_load(char* path);

