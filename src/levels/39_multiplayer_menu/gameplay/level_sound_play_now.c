#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

typedef struct { u8 pad0[0xF4]; u8 *p; } O_A;

/* declared by functions of L39_006876A0.c, which this file was cut from */
void *mp_widget_default_init(void *);

/* localdecomp:start func_L39_00688340 */
/*
 * level_sound_play_now: Plays a menu sound now. Its arguments (sound index, flags and so on: 3 move, 4 select, 0x14
 * and 0x15 popup open and close, 0x17 back) are passed straight through to level_sound_play_mp,
 * and the level's sound update runs twice so the sound starts at once. Returns the sound handle
 * of level_sound_play_mp. The port calls it for the menu sounds.
 */
s32 sound_update_mp();
s32 level_sound_play_mp();

s32 level_sound_play_now(void) {
    s32 handle;

    handle = level_sound_play_mp();
    sound_update_mp();
    sound_update_mp();
    return handle;
}
/* localdecomp:end func_L39_00688340 */

LINKER_REMNANT("asm/levels", func_L39_00688378);

/* localdecomp:start func_L39_00688388 */
/*
 * mp_menu_init: Constructor of the menu screen base class (vtable `mp_menu_vtable`: up to 96 widgets at +0x110,
 * their count at +0x10C, the highlighted widget at +0x290, the widget arena at +0x2A4). Runs
 * the base constructor (`mp_widget_default_init`), sets the vtable, clears the widget count, the 96
 * widget slots and sets the highlighted widget to -1 and the arena pointer (+0x2A4) to the end
 * of the object (+0x2A8).
 */
extern u8 mp_menu_vtable[];
void *mp_widget_default_init(void *);

void *mp_menu_init(void *self) {
    u8 *menu;
    s32 i;

    menu = self;
    ((void *(*)(void *))mp_widget_default_init)(self);
    *(s32 *)(menu + 0x10C) = 0;
    *(u8 **)(menu + 0x60) = mp_menu_vtable;
    for (i = 0x5F; i >= 0; i--) {
        ((s32 *)(menu + 0x110))[i] = 0;
    }
    *(s32 *)(menu + 0x290) = -1;
    *(u8 **)(menu + 0x2A4) = menu + 0x2A8;
    return menu;
}
/* localdecomp:end func_L39_00688388 */
