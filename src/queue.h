#pragma once

typedef struct {
    char* title;
    char* artist;
    char* album;
} TrackData;

typedef struct {
    char* path;
    TrackData data;
} Track;

typedef struct {
    char* path;
    char* name;

    
} IndexNode;

typedef IndexNode Index;
typedef Track** Queue;

void qu_load(char* path);

