#include "common.h"

/* localdecomp:start func_L30_00359418 */
typedef struct { s32 gate_moby; s32 watched_moby; char p8[0x3C]; s32 help_cuboid; s32 weapon_cuboid; char p4C[0x54]; s32 delay_frames; char pA4[0x18]; s32 sound_slot; } S_00359418;
extern u8 *D_L30_001DF71C;
extern s32 D_L30_001DF2C0;
extern u8 D_001A4C60[];
extern u8 D_001A30B0[];
extern void func_L01_00456230(void *, s32);
extern s32 func_00382380(void *, s32, s32);
extern void func_L30_003582E0(int, int);
extern s32 func_L01_004AADE8(s32, s32, void *, s32);
extern void func_003A4F28(s32);
/* Level 32 events: triggers one moby after another has been gone for 100 frames, shows a help
   message in a cuboid, plays a sound while the hero is in state 0xAD, and hands him weapon 3
   with 20 ammo if he is in a second cuboid during the first frames. */
void func_L30_00359418(u8 *controller) {
    S_00359418 *vars = *(S_00359418 **)(controller + 0x68);
    u8 *hero;
    s32 sound_slot;
    if (vars->gate_moby != 0) {
        if (vars->watched_moby != 0 && D_L30_001DF71C[(vars->watched_moby << 8) + 0x20] >= 0xFD) {
            if (vars->delay_frames < 0x65) {
                vars->delay_frames++;
            }
        }
        if (vars->delay_frames >= 0x65) {
            func_L01_00456230(D_L30_001DF71C + (vars->gate_moby << 8), 1);
        } else {
            func_L01_00456230(D_L30_001DF71C + (vars->gate_moby << 8), 0);
        }
    }
    if (func_00382380(D_001A4C60, vars->help_cuboid, 0)) {
        func_L30_003582E0(0xCA3, 0x66);
    }
    hero = D_001A4C60 - 0x80;
    if (*(s32 *)(hero + 0x25C4) == 0xAD) {
        if (vars->sound_slot == -1 || D_001A30B0[vars->sound_slot * 0x80 + 0xD0] == 0) {
            vars->sound_slot = func_L01_004AADE8(0x11, 4, *(void **)(hero + 0x25C0), 0);
        }
    } else {
        sound_slot = vars->sound_slot;
        if (sound_slot != -1 && D_001A30B0[sound_slot * 0x80 + 0xD0] != 0) {
            func_003A4F28(sound_slot);
            vars->sound_slot = -1;
        }
    }
    if (func_00382380(D_001A4C60, vars->weapon_cuboid, 0) && D_L30_001DF2C0 < 0x1E) {
        u8 *hero_data = D_001A4C60 - 0x80;
        *(s32 *)(hero_data + 0x1B04) = 3;
        *(s32 *)(hero_data + 0x1B08) = 0x14;
    }
}
/* localdecomp:end func_L30_00359418 */
