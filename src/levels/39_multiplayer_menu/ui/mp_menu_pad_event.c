#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_ui.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);


typedef void (*Fn_00686768)(void *);

/* localdecomp:start func_L39_00686138 */

extern struct MpControllers mp_controllers[];
extern s32 D_001DC210_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001DC210_sda, 8");
extern s32 D_001DC230_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001DC230_sda, 8");
extern s32 D_001DC250_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001DC250_sda, 8");
extern s32 D_001DC270_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001DC270_sda, 8");

/*
 * Turns the buttons of the pad into a menu event, with repeats while one is held. Reads one pad
 * (self is the screen manager) and returns the menu event code it presses, or 0. Codes: 1 Up, 2
 * Down, 3 Left, 4 Right, 5 Triangle, 6 Circle, 7 Cross, 8 Square, 9 Select, 10 Start, 11 L1, 12
 * L2, 13 L3, 14 R1, 15 R2, 16 R3, taken in that priority order from the pad's pressed bits.
 */
s32 mp_menu_pad_event(struct MpMenuPadEventSelf *self, struct MpControllers *pad) {
    s32 event = 0;
    s32 pad_index = pad - mp_controllers;

    if (self->unk_270 >= 0 || self->unk_274 >= 0) {
        if (pad->pressed & 0x40) {
            event = 7;
        } else if (pad->pressed & 0x10) {
            event = 5;
        } else if (pad->unk_1C0 & 0x1000) {
            event = 1;
        } else if (pad->unk_1C0 & 0x4000) {
            event = 2;
        } else if (pad->unk_1C0 & 0x8000) {
            event = 3;
        } else if (pad->unk_1C0 & 0x2000) {
            event = 4;
        } else if (pad->pressed & 0x80) {
            event = 8;
        } else if (pad->pressed & 0x20) {
            event = 6;
        } else if (pad->pressed & 0x100) {
            event = 9;
        } else if (pad->pressed & 0x800) {
            event = 10;
        } else if (pad->pressed & 0x4) {
            event = 11;
        } else if (pad->pressed & 0x1) {
            event = 12;
        } else if (pad->pressed & 0x200) {
            event = 13;
        } else if (pad->pressed & 0x8) {
            event = 14;
        } else if (pad->pressed & 0x2) {
            event = 15;
        } else if (pad->pressed & 0x400) {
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
