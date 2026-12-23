#include "common.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L30_003A2C68 (src/levels/shared/L30_003A2C68.c) */
typedef struct { u8 pad[0x30]; u8 x30[0x20]; s32 x50; u8 pad54[0x6C - 0x54]; f32 x6C; u8 pad70[8]; f32 x78; } VidcomicEnemyVars;
typedef struct { u8 pad[0x68]; VidcomicEnemyVars *x68; u8 pad6C[0xF0 - 0x6C]; f32 xF0; } VidcomicEnemyMoby;

/* localdecomp:start func_L30_003A1210 */
extern s32 vidcomic_enemy_explode_glow_color;
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);

/* Switches the moby to state a1, then starts the matching animation blend (moby_anim_blend) for
 * that state if it is not already playing, resetting the scale at obj+0x48 to 1.0 for states 66, 4,
 * 5 and 7. */
void func_L30_003A1210(VidcomicEnemyMoby *a0, s32 a1) {
    u8 *o = (u8 *)a0;

    moby_set_state(a0, a1, -1);
    switch (o[0x20]) {
    case 1:
        if (o[0x43] == 1) {
            return;
        }
        func_003BE4F0(a0, 1, 0, vidcomic_enemy_explode_glow_color);
        return;
    case 66:
        if (o[0x43] != 5) {
            func_003BE4F0(a0, 5, 0, vidcomic_enemy_explode_glow_color);
        }
        *(f32 *)(o + 0x48) = 1.0f;
        return;
    case 2:
    case 3:
        if (o[0x43] == 3) {
            return;
        }
        func_003BE4F0(a0, 3, 0, vidcomic_enemy_explode_glow_color);
        return;
    case 4:
        if (o[0x43] != 0) {
            func_003BE4F0(a0, 0, 0, 0);
        }
        *(f32 *)(o + 0x48) = 1.0f;
        return;
    case 5:
        if (o[0x43] != 4) {
            func_003BE4F0(a0, 4, 0, vidcomic_enemy_explode_glow_color);
        }
        *(f32 *)(o + 0x48) = 1.0f;
        return;
    case 6:
        if (o[0x43] == 5) {
            return;
        }
        func_003BE4F0(a0, 5, 0, 2);
        return;
    case 7:
        if (o[0x43] != 2) {
            func_003BE4F0(a0, 2, 0, vidcomic_enemy_explode_glow_color);
        }
        *(f32 *)(o + 0x48) = 1.0f;
        return;
    case 0:
        break;
    }
}
/* localdecomp:end func_L30_003A1210 */
