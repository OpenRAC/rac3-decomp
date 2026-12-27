#ifndef STRUCTS_GUI_HANDLERS_H
#define STRUCTS_GUI_HANDLERS_H

#include "common.h"

/* The GUI keeps its handler functions in small hash tables of 8 slots. */
typedef struct {
    /* 0x00 */ u32 key;
    /* 0x04 */ void *handler;
} GuiHandler;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 count;
    /* 0x08 */ GuiHandler slots[8];
} GuiHandlerTable;

/* The same with 3 slots; the handler is kept as an address. */
typedef struct {
    /* 0x00 */ s32 key;
    /* 0x04 */ s32 handler;
} GuiSmallHandler;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 count;
    /* 0x08 */ GuiSmallHandler slots[3];
} GuiSmallHandlerAddresses;

#endif /* STRUCTS_GUI_HANDLERS_H */
