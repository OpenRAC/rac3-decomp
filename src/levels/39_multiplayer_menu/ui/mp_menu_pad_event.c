#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);

typedef struct {
    u8 pad0[0x60];
    void *f60;
    s32 f64;
    s32 f68;
    s32 f6C;
    s32 f70;
    s32 f74;
} MpButtonWidget;
typedef struct {
    u8 pad0[0x48];
    s32 f48;
} MpButtonItem;

typedef struct MpWidgetVtable {
    u8 pad_00[0x30];
    s32 (*f30)(void *, void *, void *);
    s32 (*f34)(void *, void *, void *);
} MpWidgetVtable;

typedef void (*Fn_00686768)(void *);
typedef struct MpMenuManager {
    u8 pad[0x110];
    u8 *arr[1];
} MpMenuManager;

/* localdecomp:start func_L39_00686138 */
/*
 * mp_menu_pad_event: Reads one pad (self is the screen manager) and returns the menu event code
 * it presses, or 0. Codes: 1 Up, 2 Down, 3 Left, 4 Right, 5 Triangle, 6 Circle, 7 Cross, 8
 * Square, 9 Select, 10 Start, 11 L1, 12 L2, 13 L3, 14 R1, 15 R2, 16 R3, taken in that priority
 * order from the pad's pressed bits (+0x1C0 and +0x1C4). Nothing is read before a screen is
 * open (+0x270 and +0x274 both negative). A held button repeats: the first repeat waits the
 * first delay of the table D_001DC270_sda, later ones the next, and the stage stops at 6.
 * Between repeats it returns 0. The port hooks this function to inject its own events.
 */
typedef struct {
    u8 pad0[0x1C0];
    u32 f1C0;
    u32 f1C4;
    u8 pad1C8[0x5C0 - 0x1C8];
} MpMenuPad;

extern MpMenuPad mp_controllers[];
extern s32 D_001DC210_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001DC210_sda, 8");
extern s32 D_001DC230_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001DC230_sda, 8");
extern s32 D_001DC250_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001DC250_sda, 8");
extern s32 D_001DC270_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001DC270_sda, 8");

s32 mp_menu_pad_event(u8 *self, MpMenuPad *pad) {
    s32 event = 0;
    s32 pad_index = pad - mp_controllers;

    if (*(s32 *)(self + 0x270) >= 0 || *(s32 *)(self + 0x274) >= 0) {
        if (pad->f1C4 & 0x40) {
            event = 7;
        } else if (pad->f1C4 & 0x10) {
            event = 5;
        } else if (pad->f1C0 & 0x1000) {
            event = 1;
        } else if (pad->f1C0 & 0x4000) {
            event = 2;
        } else if (pad->f1C0 & 0x8000) {
            event = 3;
        } else if (pad->f1C0 & 0x2000) {
            event = 4;
        } else if (pad->f1C4 & 0x80) {
            event = 8;
        } else if (pad->f1C4 & 0x20) {
            event = 6;
        } else if (pad->f1C4 & 0x100) {
            event = 9;
        } else if (pad->f1C4 & 0x800) {
            event = 10;
        } else if (pad->f1C4 & 0x4) {
            event = 11;
        } else if (pad->f1C4 & 0x1) {
            event = 12;
        } else if (pad->f1C4 & 0x200) {
            event = 13;
        } else if (pad->f1C4 & 0x8) {
            event = 14;
        } else if (pad->f1C4 & 0x2) {
            event = 15;
        } else if (pad->f1C4 & 0x400) {
            event = 16;
        }
        if (event == D_001DC210_sda[pad_index]) {
            if (D_001DC230_sda[pad_index] <= 0 || --D_001DC230_sda[pad_index] <= 0) {
                if (D_001DC250_sda[pad_index] < 6) {
                    D_001DC250_sda[pad_index]++;
                }
                D_001DC230_sda[pad_index] = D_001DC270_sda[D_001DC250_sda[pad_index]];
            } else {
                event = 0;
            }
        } else {
            D_001DC210_sda[pad_index] = event;
            D_001DC250_sda[pad_index] = 0;
            D_001DC230_sda[pad_index] = D_001DC270_sda[0];
        }
    }
    return event;
}
/* localdecomp:end func_L39_00686138 */
