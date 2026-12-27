#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/multiplayer_menu_records.h"


/* declared by functions of L39_006876A0.c, which this file was cut from */
void *mp_widget_default_init(void *);

/* localdecomp:start func_L39_00688340 */
s32 sound_update_mp();
s32 level_sound_play_mp();

/*
 * Plays a level sound and updates the sound twice, so that it starts in this frame. Its arguments
 * (sound index, flags and so on: 3 move, 4 select, 0x14 and 0x15 popup open and close, 0x17 back)
 * are passed straight through to level_sound_play_mp, and the level's sound update runs twice so
 * the sound starts at once.
 */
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
extern u8 mp_menu_vtable[];
void *mp_widget_default_init(void *);

/* Initializes a menu without widgets. */
struct MpMenuRecord *mp_menu_init(void *self) {
    struct MpMenuRecord *menu;
    s32 i;

    menu = self;
    ((void *(*)(void *))mp_widget_default_init)(self);
    menu->unk_10C = 0;
    menu->unk_60 = mp_menu_vtable;
    for (i = 0x5F; i >= 0; i--) {
        ((s32 *)menu->unk_110)[i] = 0;
    }
    menu->unk_290 = -1;
    menu->unk_2A4 = (u8 *)menu + 0x2A8;
    return menu;
}
/* localdecomp:end func_L39_00688388 */
