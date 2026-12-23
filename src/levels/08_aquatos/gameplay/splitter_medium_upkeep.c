#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* types of `splitter_medium_init`, from upstream's L08_0039D188.c */
typedef int u128_0039CB58 __attribute__((mode(TI)));

/* localdecomp:start func_L08_0039E430 */
typedef int q_0039E430 __attribute__((mode(TI)));
extern s32 splitter_medium_init(u8 *self);
extern void splitter_medium_split(u8 *);
extern u8 *damage_queue_get(void *, s32, s32);
extern s32 timer_tick_short(void *);
extern u8 moby_weapon_item(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_group_alert(void *);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Per-frame upkeep of the medium splitting enemy: initialization, taking hits (which also alerts
   its group), infection and target search. Returns 1 when it has died and split. */
s32 splitter_medium_upkeep(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hit;

    if (moby[0x20] == 0) {
        if (splitter_medium_init(moby) != 0) return 1;
    }
    if (pvars[0x3E] == 2) {
        splitter_medium_split(moby);
        return 1;
    }
    hit = damage_queue_get(moby, 0x10000, 0);
    if (timer_tick_short(pvars + 0x36) == 0) hit = 0;
    if (hit != 0) {
        *(q_0039E430 *)(pvars + 0x1E0) = *(q_0039E430 *)(hit + 0x10);
        pvars[0x47] = moby_weapon_item(*(u8 **)(hit + 0x20));
        *(f32 *)(pvars + 0x30) -= *(f32 *)(hit + 0x2C);
        moby_set_state(moby, 0xC, 3);
        moby_group_alert(moby);
    }
    moby[0xA8] = 0xFF;
    enemy_infection_update(moby, pvars + 0x30, 0);
    if (pvars[0x5E] != 0) {
        splitter_medium_split(moby);
        return 1;
    }
    if (pvars[0x5F] != 0) {
        enemy_roster_add(moby, 5);
        if (moby[0x95] == 0) {
            enemy_find_target(moby, *(s32 *)(pvars + 0x180), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x184), 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, *(s32 *)(pvars + 0x188), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x18C), 10.0f, 1.0f);
        }
    } else {
        if (moby[0x95] == 2) enemy_roster_add(moby, 3);
        if (moby[0x95] == 0) {
            enemy_find_target(moby, *(s32 *)(pvars + 0x180), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x184), 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, *(s32 *)(pvars + 0x188), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x18C), 10.0f, 1.0f);
        }
    }
    return 0;
}
/* localdecomp:end func_L08_0039E430 */

/* declarations `splitter_medium_init`'s C had before it in L08_0039D188.c */
extern void moby_sounds_stop(u8 *, s32);
extern void moby_anim_blend(u8 *, s32, s32, s32);
extern void walker_set_params(f32, f32, f32, f32, u8 *);
/* localdecomp:start func_L08_0039E658 */
/* PAL port of the NTSC-U match src/us/levels/func_L08_0039CB58.c */
#include "vu0.h"

extern void mat3_from_euler_vu0(void *, void *);
extern f32 rand_angle(void);
extern f32 raycast_down_height_front(void *, f32, s32, s32);

/* Initializes a splitting enemy's pvars for the medium size; also run on newly spawned children.
   It starts hidden when it waits for another moby, or sunk into the ground to emerge. Always
   returns 0. */
s32 splitter_medium_init(u8 *moby) {
    u8 *pvars;
    f32 random_angle;
    f32 ground_z;
    f32 moby_z;
    u8 *pos;

    pvars = *(u8 **)(moby + 0x68);
    pos = moby + 0x10;
    *(u128_0039CB58 *)(pvars + 0x1A0) = *(u128_0039CB58 *)pos;
    if (*(s16 *)(moby + 0xB2) == 0) {
        *(s32 *)(pvars + 0x1C0) = -1;
        *(s32 *)(pvars + 0x1C8) = -1;
    }
    *(s32 *)(moby + 0xF0) = 0;
    *(s32 *)(moby + 0xF4) = 0;
    mat3_from_euler_vu0(moby + 0xC0, moby + 0xF0);
    random_angle = rand_angle();
    *(f32 *)(pvars + 0x70) = 0.5f;
    *(f32 *)(pvars + 0x1D0) = random_angle;
    *(f32 *)(pvars + 0x74) = 0.25f;
    *(f32 *)(pvars + 0x78) = 1.25f;
    *(f32 *)(pvars + 0x7C) = 1.5f;
    *(f32 *)(pvars + 0x80) = 1.57079637f;
    *(f32 *)(pvars + 0xA0) = 0.34906584f;
    *(f32 *)(pvars + 0x9C) = 0.00392f;
    walker_set_params(0.0064000003f, 0.080000006f, 0.010053097f, 0.25132743f, moby);
    pvars[0x58] = 0x14;
    pvars[0x5A] = 0xE;
    if (*(s16 *)(pvars + 0x34) == 0) {
        *(s16 *)(pvars + 0x34) = 1;
        *(f32 *)(pvars + 0x30) = 1.0f;
    }
    if (pvars[0x44] == 0) {
        pvars[0x44] = 5;
        pvars[0x45] = 5;
        pvars[0x46] = 5;
    }
    *(f32 *)(pvars + 0x40) = 0.5f;
    pvars[0x3F] = 0;
    pvars[0x39] = 1;
    pvars[0x64] = 1;
    pvars[0x3E] = 1;
    moby_set_state(moby, 3, 0);
    if (moby[0x43] != 1) {
        moby_anim_blend(moby, 1, 0, 0);
    }
    if (*(s32 *)(pvars + 0x1C0) != -1 || *(s32 *)(pvars + 0x1C8) != -1) {
        moby_set_state(moby, 0xA, 4);
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        *(s32 *)(moby + 0x98) = 0;
        moby_sounds_stop(moby, 1);
    } else if (*(s32 *)(pvars + 0x1C4) == 1) {
        ground_z = raycast_down_height_front(pos, 0.5f, 0, 0);
        moby_z = *(f32 *)(moby + 0x18);
        if (3.0f < moby_z - ground_z) {
            ground_z = moby_z;
        }
        *(f32 *)(moby + 0x18) = ground_z - 1.0f;
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
    }
    return 0;
}
/* localdecomp:end func_L08_0039E658 */
