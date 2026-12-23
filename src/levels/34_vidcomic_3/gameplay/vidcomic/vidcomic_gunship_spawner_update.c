#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_34.h"
#include "names/levels/shared.h"
#include "names/variants/levels/34_vidcomic_3/gameplay/vidcomic/vidcomic_gunship_spawner_update.h"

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
} VidcomicGunshipSpawnerVars;

typedef struct {
    u8 pad0[0x80];
    V_003B2A38 pos;
    u8 pad90[0x1B08 - 0x90];
    s32 f1B08;
} VidcomicGunshipSpawnerHeroView;

extern VidcomicGunshipSpawnerHeroView hero;
__asm__(".extern D_001DF7A8, 4");
__asm__(".extern D_001DF79C, 4");
extern u8 *vidcomic_moby_list_first_l34;
extern u8 *vidcomic_moby_array_l34;

extern s32 point_in_cuboid(void *, s32, s32);
extern s32 timer_tick(void *);
extern f32 rand_range(f32, f32);
extern void vidcomic_weapon_pickup_spawn(void *, s32, s32, s32, s32);
extern s32 vidcomic_gunship_spawn(s32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern void moby_update_bounds(void *);
extern void vidcomic_gunship_strafe_init(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_set_triggered(u8 *, s32);

/* Update of a spawner of flying craft: once the hero is in its cuboid it keeps up to two of them
   in the air until its supply runs out, then triggers a linked moby when the last is gone. While
   fighting it may also drop a class 0x1677 moby from above, probably a health pickup, when the
   hero is low. */
void vidcomic_gunship_spawner_update(u8 *moby) {
    VidcomicGunshipSpawnerVars *pvars = *(VidcomicGunshipSpawnerVars **)(moby + 0x68);
    s32 i;
    s32 free_slot;
    s32 position_count;
    s32 choice;
    u8 *craft;
    u8 *craft_pvars;
    V_003B2A38 drop_pos;

    switch (moby[0x20]) {
    case 0:
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (point_in_cuboid(&hero.pos, pvars->cuboid, 0)) {
            if (__builtin_fabsf(*(f32 *)(moby + 0x10) - hero.pos.x) > 2.5f) {
                moby_set_state(moby, 2, -1);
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
        if (timer_tick(&pvars->drop_timer) && hero.f1B08 < 5) {
            s32 already_dropped = 0;
            u8 *q;
            for (q = vidcomic_moby_list_first_l34; q != 0; q = *(u8 **)(q + 0x28)) {
                if (*(s16 *)(q + 0xAA) == 0x15D5 || *(s16 *)(q + 0xAA) == 0x1677) {
                    already_dropped = 1;
                    break;
                }
            }
            if (!already_dropped) {
                pvars->drop_timer = 0x21;
                drop_pos = *(V_003B2A38 *)(moby + 0x10);
                drop_pos.y = hero.pos.y;
                drop_pos.z = 132.5f;
                drop_pos.x = rand_range(290.0f, 303.0f);
                vidcomic_weapon_pickup_spawn(&drop_pos, 1, 0x14, 1, -1);
            }
        }
        if (free_slot != -1 && timer_tick(&pvars->spawn_timer)) {
            craft = (u8 *)vidcomic_gunship_spawn((s32)moby);
            if (craft != 0) {
                pvars->e[free_slot] = craft;
                pvars->spawn_timer = (rand_int(0x32, 0x78) * 5 + 2) / 6;
                position_count = 0;
                for (i = 0; pvars->tbl[free_slot][i] != 0.0f && i < 3; i++) {
                    position_count++;
                }
                if (position_count != 0) {
                    choice = 1;
                    if (position_count != 1) {
                        choice = rand_below(position_count);
                    }
                    *(V_003B2A38 *)(craft + 0x10) = *(V_003B2A38 *)(moby + 0x10);
                    *(f32 *)(craft + 0x10) = pvars->tbl[free_slot][choice];
                    moby_update_bounds(craft);
                }
                craft_pvars = *(u8 **)(craft + 0x68);
                *(s32 *)(craft_pvars + 0x140) = pvars->spline_index;
                vidcomic_gunship_strafe_init(craft);
                craft[0x20] = 1;
                *(f32 *)(craft_pvars + 0x16C) = pvars->f[free_slot];
                if (--pvars->supply <= 0) {
                    moby_set_state(moby, 3, -1);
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
            moby_set_triggered(vidcomic_moby_array_l34 + (pvars->f6C << 8), 1);
        }
        break;
    }
    }
}
/* localdecomp:end func_L34_003B2A38 */
