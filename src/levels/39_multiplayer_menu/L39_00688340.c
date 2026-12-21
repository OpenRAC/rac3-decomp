#include "common.h"

typedef struct { u8 pad0[0xF4]; u8 *p; } O_A;

/* declared by functions of L39_006876A0.c, which this file was cut from */
void *func_L39_0067EE00(void *);

/* localdecomp:start func_L39_00688340 */
/*
 * level_sound_play_now: Plays a menu sound now. Its arguments (sound index, flags and so on: 3 move, 4 select, 0x14
 * and 0x15 popup open and close, 0x17 back) are passed straight through to level_sound_play_mp,
 * and the level's sound update runs twice so the sound starts at once. Returns the sound handle
 * of level_sound_play_mp. The port calls it for the menu sounds.
 */
s32 func_L39_005F1718();
s32 func_L39_005F3548();

s32 func_L39_00688340(void) {
    s32 temp_s0;

    temp_s0 = func_L39_005F3548();
    func_L39_005F1718();
    func_L39_005F1718();
    return temp_s0;
}
/* localdecomp:end func_L39_00688340 */

LINKER_REMNANT("asm/levels", func_L39_00688378);

/* localdecomp:start func_L39_00688388 */
/*
 * mp_menu_init: Constructor of the menu screen base class (vtable D_L39_0047C2F8: up to 96 widgets at +0x110,
 * their count at +0x10C, the highlighted widget at +0x290, the widget arena at +0x2A4). Runs
 * the base constructor (func_L39_0067EE00), sets the vtable, clears the widget count, the 96
 * widget slots and sets the highlighted widget to -1 and the arena pointer (+0x2A4) to the end
 * of the object (+0x2A8).
 */
extern u8 D_L39_0047C2F8[];
void *func_L39_0067EE00(void *);

void *func_L39_00688388(void *self) {
    u8 *menu;
    s32 i;

    menu = self;
    ((void *(*)(void *))func_L39_0067EE00)(self);
    *(s32 *)(menu + 0x10C) = 0;
    *(u8 **)(menu + 0x60) = D_L39_0047C2F8;
    for (i = 0x5F; i >= 0; i--) {
        ((s32 *)(menu + 0x110))[i] = 0;
    }
    *(s32 *)(menu + 0x290) = -1;
    *(u8 **)(menu + 0x2A4) = menu + 0x2A8;
    return menu;
}
/* localdecomp:end func_L39_00688388 */
