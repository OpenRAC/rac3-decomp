#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L08_0039C028 */
typedef int q_0039C028 __attribute__((mode(TI)));
extern s32 splitter_large_init(void *);
extern void splitter_large_split(void *);
extern s32 damage_queue_get(void *, s32, s32);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern void moby_group_flag_pvar_2d8(void *);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Per-frame upkeep of the large splitting enemy: initialization, hits, infection and target
   search. Returns 1 when it has died and split and the update should remove it. */
s32 splitter_large_upkeep(void *moby_ptr) {
    u8 *moby = moby_ptr;
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hit;

    if (moby[0x20] == 0 && splitter_large_init(moby)) {
        return 1;
    }
    if (pvars[0x3E] == 2) {
        splitter_large_split(moby);
        return 1;
    }
    hit = (u8 *)damage_queue_get(moby, 0x10000, 0);
    if (hit != 0) {
        *(q_0039C028 *)(pvars + 0x330) = *(q_0039C028 *)(hit + 0x10);
    }
    if (func_L01_00452FB0(moby, pvars + 0x160, 0, 0, 0)) {
        moby_group_flag_pvar_2d8(moby);
    }
    enemy_infection_update(moby, pvars + 0x30, 0);
    if (pvars[0x5E] != 0) {
        splitter_large_split(moby);
        return 1;
    }
    if (pvars[0x5F] != 0) {
        enemy_roster_add(moby, 5);
        if (moby[0x95] == 0) {
            enemy_find_target(moby, *(s32 *)(pvars + 0x2C0), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x2C4), 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, *(s32 *)(pvars + 0x2C8), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x2CC), 10.0f, 1.0f);
        }
    } else {
        if (moby[0x95] == 2) {
            enemy_roster_add(moby, 3);
        }
        if (moby[0x95] == 0) {
            enemy_find_target(moby, *(s32 *)(pvars + 0x2C0), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x2C4), 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, *(s32 *)(pvars + 0x2C8), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x2CC), 10.0f, 1.0f);
        }
    }
    return 0;
}
/* localdecomp:end func_L08_0039C028 */

/* localdecomp:start func_L08_0039C220 */
#include "vu0.h"
typedef struct {
    u8 p0[0x10]; vu0_v4 pos; u8 p20[0x14]; u16 h34; u8 p36[0xD]; u8 b43; u8 p44[0x24]; u8 *p68;
    u8 p6C[0x2C]; s32 w98;
} SplitterInitMoby;
typedef struct {
    u8 p0[0x30]; f32 f30; s16 h34; u8 p36[3]; u8 b39; u8 p3A[4]; u8 b3E; u8 b3F; f32 f40;
    u8 p44[0x14]; u8 b58; u8 p59; u8 b5A; u8 p5B[0x15]; f32 f70; f32 f74; f32 f78; f32 f7C; f32 f80;
    u8 p84[0x18]; f32 f9C; f32 fA0; u8 pA4[0xCC]; u8 b170; u8 p171[0x1F];
    f32 f190; f32 f194; u8 p198[4]; f32 f19C; u8 p1A0[8]; u8 b1A8;
    u8 p1A9[0x2E]; u8 b1D7; u8 b1D8; u8 b1D9; u8 b1DA; u8 b1DB; u8 p1DC[0x34]; f32 f210;
    u8 p214[0xCC]; vu0_v4 v2E0; u8 p2F0[0x10]; s32 w300; u8 p304[4]; s32 w308; u8 p30C[8];
    s32 w314; u8 p318[4]; f32 f31C;
} SplitterLargeVars;
extern s32 level_current;
extern f32 rand_angle(void);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_sounds_stop(void *, s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);

/* Initializes the large splitting enemy's pvars. It starts hidden when it waits for another
   moby, or sunk into the ground when flagged to emerge (pvars +0x314). Always returns 0. */
s32 splitter_large_init(void *moby_ptr) {
    SplitterInitMoby *moby = moby_ptr;
    SplitterLargeVars *pvars = (SplitterLargeVars *)moby->p68;
    f32 ground_z;
    f32 z;

    pvars->v2E0 = moby->pos;
    pvars->f31C = rand_angle();
    pvars->b170 = 8;
    pvars->b1A8 = 3;
    pvars->f19C = 0.15f;
    pvars->f190 = 0.5f;
    pvars->b1DB = 0xFF;
    pvars->f194 = 0.5f;
    pvars->b1D7 = 1;
    pvars->b1D8 = 0;
    pvars->b1D9 = 0;
    pvars->b1DA = 0;
    pvars->f210 = 1.0f;
    pvars->f70 = 0.5f;
    pvars->f74 = 0.25f;
    pvars->f78 = 1.0f;
    pvars->f7C = 1.25f;
    pvars->f80 = 1.6580628f;
    pvars->fA0 = 0.34906584f;
    pvars->f9C = 0.00392f;
    walker_set_params(moby, 0.0064000003f, 0.080000006f, 0.010053097f, 0.25132743f);
    pvars->b58 = 0x14;
    pvars->b5A = 0xE;
    if (pvars->h34 == 0) {
        pvars->h34 = 1;
        pvars->f30 = 1.0f;
    }
    pvars->f40 = 1.0f;
    pvars->b39 = 1;
    pvars->b3E = 1;
    pvars->b3F = 0;
    moby_set_state(moby, 1, 0);
    if (moby->b43 != 3) moby_anim_blend(moby, 3, 0, 0);
    if ((pvars->w300 != -1 || pvars->w308 != -1) && level_current != 8) {
        moby_set_state(moby, 9, 4);
        moby->w98 = 0;
        moby->h34 = (moby->h34 | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
    }
    if (pvars->w314 != 0) {
        ground_z = raycast_down_height_front(&moby->pos, 0, 0, 0.5f);
        z = moby->pos.z;
        if (z - ground_z > 3.0f) ground_z = z;
        moby->pos.z = ground_z - 1.0f;
        moby->w98 = 0;
        moby->h34 = (moby->h34 | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
    }
    return 0;
}
/* localdecomp:end func_L08_0039C220 */
