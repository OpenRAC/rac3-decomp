#include "common.h"

/* localdecomp:start func_L34_003B2A38 */
typedef struct { f32 x, y, z, w; } V_003B2A38 __attribute__((aligned(16)));

typedef struct {
    f32 f[2];
    u8 pad08[8];
    f32 tbl[2][3];
    u8 pad28[0x18];
    u8 *e[2];
    u8 pad48[0x18];
    s32 supply;
    u8 pad64[4];
    s32 spline_index;
    s32 f6C;
    s32 cuboid;
    s32 spawn_timer;
    s32 drop_timer;
} Vars_003B2A38;

typedef struct {
    u8 pad0[0x80];
    V_003B2A38 pos;
    u8 pad90[0x1B08 - 0x90];
    s32 f1B08;
} Player_003B2A38;

extern Player_003B2A38 D_1A4BE0;
__asm__(".extern D_001DF7A8, 4");
__asm__(".extern D_001DF79C, 4");
extern u8 *D_001DF7A8;
extern u8 *D_001DF79C;

extern s32 func_00382380(void *, s32, s32);
extern s32 func_0038CAD0(void *);
extern f32 func_003824E0(f32, f32);
extern void func_L31_0034E0F0(void *, s32, s32, s32, s32);
extern s32 func_L34_00351C18(s32);
extern s32 func_00382498(s32, s32);
extern s32 func_00382468(s32);
extern void func_003C7C38(void *);
extern void func_L34_00352018(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00456230(u8 *, s32);

/* Update of a spawner of flying craft: once the hero is in its cuboid it keeps up to two of them
   in the air until its supply runs out, then triggers a linked moby when the last is gone. While
   fighting it may also drop a class 0x1677 moby from above, probably a health pickup, when the
   hero is low. */
void func_L34_003B2A38(u8 *moby) {
    Vars_003B2A38 *pvars = *(Vars_003B2A38 **)(moby + 0x68);
    s32 i;
    s32 free_slot;
    s32 position_count;
    s32 choice;
    u8 *craft;
    u8 *craft_pvars;
    V_003B2A38 drop_pos;

    switch (moby[0x20]) {
    case 0:
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (func_00382380(&D_1A4BE0.pos, pvars->cuboid, 0)) {
            if (__builtin_fabsf(*(f32 *)(moby + 0x10) - D_1A4BE0.pos.x) > 2.5f) {
                func_L01_004450F0(moby, 2, -1);
            }
        }
        break;
    case 2:
        free_slot = -1;
        for (i = 0; i < 2 && pvars->f[i] != 0.0f; i++) {
            u8 *o = pvars->e[i];
            if (o == 0 || o[0x20] == 0xFE || o[0x20] == 0xFD || *(s16 *)(o + 0xAA) != 0x16F5) {
                free_slot = i;
                break;
            }
        }
        if (func_0038CAD0(&pvars->drop_timer) && D_1A4BE0.f1B08 < 5) {
            s32 already_dropped = 0;
            u8 *q;
            for (q = D_001DF7A8; q != 0; q = *(u8 **)(q + 0x28)) {
                if (*(s16 *)(q + 0xAA) == 0x15D5 || *(s16 *)(q + 0xAA) == 0x1677) {
                    already_dropped = 1;
                    break;
                }
            }
            if (!already_dropped) {
                pvars->drop_timer = 0x21;
                drop_pos = *(V_003B2A38 *)(moby + 0x10);
                drop_pos.y = D_1A4BE0.pos.y;
                drop_pos.z = 132.5f;
                drop_pos.x = func_003824E0(290.0f, 303.0f);
                func_L31_0034E0F0(&drop_pos, 1, 0x14, 1, -1);
            }
        }
        if (free_slot != -1 && func_0038CAD0(&pvars->spawn_timer)) {
            craft = (u8 *)func_L34_00351C18((s32)moby);
            if (craft != 0) {
                pvars->e[free_slot] = craft;
                pvars->spawn_timer = (func_00382498(0x32, 0x78) * 5 + 2) / 6;
                position_count = 0;
                for (i = 0; pvars->tbl[free_slot][i] != 0.0f && i < 3; i++) {
                    position_count++;
                }
                if (position_count != 0) {
                    choice = 1;
                    if (position_count != 1) {
                        choice = func_00382468(position_count);
                    }
                    *(V_003B2A38 *)(craft + 0x10) = *(V_003B2A38 *)(moby + 0x10);
                    *(f32 *)(craft + 0x10) = pvars->tbl[free_slot][choice];
                    func_003C7C38(craft);
                }
                craft_pvars = *(u8 **)(craft + 0x68);
                *(s32 *)(craft_pvars + 0x140) = pvars->spline_index;
                func_L34_00352018(craft);
                craft[0x20] = 1;
                *(f32 *)(craft_pvars + 0x16C) = pvars->f[free_slot];
                if (--pvars->supply <= 0) {
                    func_L01_004450F0(moby, 3, -1);
                }
            }
        }
        break;
    case 3: {
        s32 j;
        s32 done = 1;
        for (j = 0; j < 2 && pvars->f[j] != 0.0f; j++) {
            u8 *o = pvars->e[j];
            if (o != 0 && o[0x20] != 0xFE && o[0x20] != 0xFD && *(s16 *)(o + 0xAA) == 0x16F5) {
                done = 0;
            }
        }
        if (done && pvars->f6C != -1) {
            func_L01_00456230(D_001DF79C + (pvars->f6C << 8), 1);
        }
        break;
    }
    }
}
/* localdecomp:end func_L34_003B2A38 */
