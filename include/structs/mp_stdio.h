#ifndef STRUCTS_MP_STDIO_H
#define STRUCTS_MP_STDIO_H

#include "common.h"

typedef struct StdioState StdioState;
typedef struct {
    u8 *current;
    s32 available;
    s32 writeSpace;
    s16 flags;
    s16 file;
    u8 *buffer;
    s32 size;
    s32 lineSize;
    void *cookie;
    s32 (*read)(void *, void *, s32);
    s32 (*write)(void *, char *, s32);
    long (*seek)(void *, s32, s32);
    s32 (*close)(void *);
    u8 *ungetBuffer;
    s32 ungetSize;
    u8 *savedCursor;
    s32 savedUnread;
    u8 ungetStorage[4];
    u8 *lineBuffer;
    s32 lineCapacity;
    u8 pad4c[4];
    s32 offset;
    StdioState *context;
} StdioFile;

typedef struct FileList {
    struct FileList *next;
    s32 capacity;
    StdioFile *entries;
} FileList;

struct StdioState {
    s32 error;
    u8 pad04[0x34];
    s32 initialized;
    void (*cleanup)(void *);
    u8 pad40[0x198];
    FileList glue;
    StdioFile files[3];
};

#endif
