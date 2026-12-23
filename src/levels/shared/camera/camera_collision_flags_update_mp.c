#include "common.h"

/* localdecomp:start func_L39_0057AC28 */
typedef struct { u8 p0[8]; f32 f8; u8 pC[0x460 - 0xC]; } E_00380600;
typedef struct { u8 p0[0x40]; f32 f40, f44; u8 p48[0x100 - 0x48]; s32 hero_state, hero_state_type; u8 p108[0x118 - 0x108]; f32 f118; u8 p11C[0x12E - 0x11C]; u8 b12E, b12F, b130, b131, b132; } R_00380600;
typedef struct { u8 p0[0xC0]; s32 fC0; } Q_00380600;
extern E_00380600 D_L39_0024DE80[];
extern s32 D_L39_002412DC;
extern s32 D_L39_0024B858[2];
extern s32 D_L39_0024B868[2];
extern s32 D_L39_0024B878[2];
/* Builds the player camera's collision flag words for this frame (probably masks for the
   collision queries), adding bits for certain hero states, a region in level 6 and five hero
   flags. */
void func_L39_0057AC28(s32 player) {
    E_00380600 *camera = (E_00380600 *)(player * 0x460 + (s32)D_L39_0024DE80);
    R_00380600 *hero_copy = (R_00380600 *)((u8 *)camera + 0x150);
    Q_00380600 *q = (Q_00380600 *)((u8 *)camera + 0x60);
    s32 mask;
    s32 *mask_ptr = &D_L39_0024B868[player];

    *mask_ptr = 0x14;
    if ((u32)(hero_copy->hero_state_type - 0x11) < 2 || hero_copy->hero_state == 0x72) {
        *mask_ptr = 0x34;
    }
    if (hero_copy->hero_state_type != 0x11 && hero_copy->f118 < camera->f8) {
        D_L39_0024B868[player] = 0x14;
    }
    if (D_L39_002412DC == 6) {
        if (hero_copy->f40 > 485.7f && hero_copy->f40 < 570.7f) {
            if (hero_copy->f44 > 250.0f && hero_copy->f44 < 334.5f) {
                D_L39_0024B868[player] = 0x34;
            }
        }
    }
    mask = D_L39_0024B868[player];
    D_L39_0024B868[player] = mask | 0x80;
    D_L39_0024B878[player] = mask;
    D_L39_0024B858[player] = 0xB4;
    if (hero_copy->b12E != 0) {
        q->fC0 = 0x100;
        D_L39_0024B858[player] = 0x100 | 0xB4;
    } else if (hero_copy->b12F != 0) {
        q->fC0 = 0xB00;
        D_L39_0024B858[player] = 0xB00 | 0xB4;
    } else if (hero_copy->b130 != 0) {
        q->fC0 = 0x300;
        D_L39_0024B858[player] = 0x300 | 0xB4;
    } else if (hero_copy->b131 != 0) {
        q->fC0 = 0xD00;
        D_L39_0024B858[player] = 0xD00 | 0xB4;
    } else if (hero_copy->b132 != 0) {
        D_L39_0024B858[player] = 0xB4;
        q->fC0 = 0;
    } else {
        D_L39_0024B858[player] = q->fC0 | 0xB4;
    }
}
/* localdecomp:end func_L39_0057AC28 */
