#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00598780 (src/levels/shared/L39_00598780.c) */
/* localdecomp:start func_L39_005974B0 */
typedef struct MpDialogOverlay {
    /* 0x00 */ char pad0[0x40];
    /* 0x40 */ s32 f40;
    /* 0x44 */ char pad44[0x10];
    /* 0x54 */ s32 f54;
    /* 0x58 */ s32 f58;
    /* 0x5C */ s32 a5C[4];
    /* 0x6C */ s32 a6C[4];
    /* 0x7C */ s16 f7C;
    /* 0x7E */ s16 f7E;
    /* 0x80 */ s32 f80;
    /* 0x84 */ char pad84[4];
    /* 0x88 */ s32 f88;
} MpDialogOverlay;
extern MpDialogOverlay mp_dialog_overlay_us;
extern s32 D_001D718C_sda_005974B0;
extern s32 mp_first_level_save_enabled_us[];
extern s32 D_L39_002412A8;
__asm__(".extern D_L39_002412A8, 16");
extern s32 game_mode_stacked(void);
extern void func_00193F10(s32);
extern s32 func_003DE8A0(void);
extern void music_Pause(s32);
extern void level_sound_play_mp(s32, s32, s32);

/* Starts a screen or menu mode: stores the mode and parameter in the global record, clears its
 * counters and arrays, starts a sound when not in state 3, pauses music in most modes, and for mode
 * 10 calls `level_sound_play_mp`(18, 0, 0). */
void overlay_open_mp(s32 a0, s32 a1) {
    s32 i;
    s32 v;
    MpDialogOverlay *p;
    D_001D718C_sda_005974B0 = a0;
    if (a0 == 5) {
        mp_dialog_overlay_us.f80 = mp_first_level_save_enabled_us[0];
    } else {
        mp_dialog_overlay_us.f80 = 0;
    }
    p = &mp_dialog_overlay_us;
    p->f54 = a1;
    p->f7E = (a0 == 12);
    p->f40 = a0;
    p->f7C = 0;
    p->f58 = 0;
    if (game_mode_stacked() != 3 && game_mode_stacked() != 18) {
        v = 1;
    } else {
        v = 0;
    }
    p->f88 = v;
    if (D_L39_002412A8 != 3) {
        func_00193F10(0x4D);
        if (func_003DE8A0() == 0 && a0 != 12) {
            music_Pause(0);
        }
    }
    for (i = 3; i >= 0; i--) {
        mp_dialog_overlay_us.a5C[3 - i] = 0;
        mp_dialog_overlay_us.a6C[3 - i] = 0;
    }
    if (a0 == 10) {
        level_sound_play_mp(18, 0, 0);
    }
}
/* localdecomp:end func_L39_005974B0 */
