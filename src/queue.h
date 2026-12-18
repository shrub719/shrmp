#pragma once

typedef char Path[256];

typedef struct {
    char title[64];
    char artist[64];
} TrackData;

typedef struct {
    Path path;
    TrackData data;
} Track;

// shouldn't be stack
typedef Track Index[256];
typedef Track* Queue[256];

void qu_load(char* path);

