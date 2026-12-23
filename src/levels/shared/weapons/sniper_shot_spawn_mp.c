#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* declared by functions of L39_00550638.c, which this file was cut from */
typedef int u128_t __attribute__((mode(TI)));
extern s32 *D_001D5A10_sda;
extern f32 vec_distance_squared(void *, void *);

/* localdecomp:start func_L39_00550700 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x21];
    s8 b21;
    u8 pad22[2];
    f32 f24;
    u8 pad28[0x80 - 0x28];
} MpWeaponRow;

typedef struct {
    u8 pad0[0x1A14];
    u8 b1A14;
} SniperShotHero;

typedef struct {
    u128_t v0;
    u128_t v10;
    u128_t v20;
    s16 h30;
    s16 h32;
    f32 f34;
    u8 b38;
    u8 b39;
    u8 b3A;
    u8 pad3B;
    SniperShotHero *g;
    s16 h40;
    s16 h42;
    f32 f44;
    u8 pad48[4];
    s32 w4C;
    f32 f50;
} SniperShotVars;

typedef struct {
    u8 pad0[0x10];
    u128_t pos;
    u8 b20;
    u8 pad21[0x30 - 0x21];
    u8 b30;
    u8 b31;
    s16 h32;
    u16 h34;
    u8 pad36[0x68 - 0x36];
    SniperShotVars *p;
    u8 pad6C[0x90 - 0x6C];
    s32 w90;
    u8 pad94[4];
    s32 w98;
} SniperShotMoby;

extern MpWeaponRow mp_weapon_table[];
extern s32 sniper_shot_next_trail_slot __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B150, 4");
extern u8 *moby_spawn(s32, s32);
extern f32 vec_distance_squared(void *, void *);
extern s32 hero_weapon_upgraded_mp(u8 *, s32);
extern void moby_sounds_stop_mp(void *, s32);
extern void gravity_up_at_mp(void *, void *, s32);
extern void vec_scale(void *, void *, f32);
extern void flux_shot_orient(void *, void *);
extern void sniper_beam_init_mp(void *);
extern s32 sniper_shot_collide_mp(void *, void *);
extern void vec3_lerp(void *, void *, void *, f32);
extern void sniper_trail_add_point_mp(void *, void *);
extern void sniper_shot_effects_update_mp(void *);

/* Spawns a shot (class 0x1097, probably the sniper rifle's) at a start point with a velocity,
   for a hero and an optional locked target, with an optional end point it may not pass. Takes
   one of ten trail slots, and for a remote hero or mode 1 also advances and collides the first
   step at once. Returns the moby or 0. */
SniperShotMoby *sniper_shot_spawn_mp(u128_t *start, u128_t *velocity, SniperShotHero *ratchet, s32 target, s32 mode, s32 deals_damage, u128_t *end_point) {
    SniperShotMoby *moby;
    SniperShotVars *shot;
    MpWeaponRow *weapon;
    s32 steps;
    s32 lifetime;
    s32 i;
    u128_t *start_copy;
    vu0_v4 up;
    vu0_v4 previous_pos;
    vu0_v4 trail_point;

    moby = (SniperShotMoby *)moby_spawn(0x1097, 0x60);
    if (moby != 0) {
        shot = moby->p;
        start_copy = &shot->v10;
        shot->g = ratchet;
        moby->b30 = 0xFF;
        moby->h32 = 0xFF;
        moby->b31 = 1;
        moby->pos = *start;
        moby->b20 = 0;
        shot->v0 = *velocity;
        *start_copy = *start;
        if (end_point != 0) {
            shot->h40 = 1;
            shot->v20 = *end_point;
            shot->f50 = vec_distance_squared(start_copy, &shot->v20);
        }
        if (hero_weapon_upgraded_mp((u8 *)ratchet, 3)) {
            MpWeaponRow *tbl = mp_weapon_table;
            weapon = &tbl[tbl[3].b21];
        } else {
            MpWeaponRow *tbl = mp_weapon_table;
            weapon = &tbl[3];
        }
        /* Ticks needed to travel 190 units at the weapon's speed. */
        lifetime = 190.0f / (weapon->f24 * 0.0200000014156103134155273437f) + 0.5f;
        shot->h32 = 0x21;
        shot->f34 = 0.030303031f;
        shot->b39 = deals_damage;
        shot->w4C = target;
        shot->h30 = 0;
        shot->b38 = mode;
        shot->h42 = lifetime;
        shot->f44 = 1.0f / shot->h42;
        moby->w90 = *(s32 *)ratchet;
        moby->h34 = (moby->h34 | 0x41) & ~0x1000;
        moby->w98 = 0;
        moby_sounds_stop_mp(moby, 1);
        gravity_up_at_mp(&moby->pos, &up, 1);
        vec_scale(&up, &up, -1.0f);
        flux_shot_orient(moby, &up);
        if ((u32)sniper_shot_next_trail_slot >= 10)
            sniper_shot_next_trail_slot = 0;
        shot->b3A = sniper_shot_next_trail_slot;
        steps = 10;
        sniper_shot_next_trail_slot = (sniper_shot_next_trail_slot + 1) % steps;
        sniper_beam_init_mp(moby);
        if (mode == 1 || (ratchet != 0 && ratchet->b1A14 == 0)) {
            previous_pos = *(vu0_v4 *)start;
            vec_add_ab(&moby->pos, start, velocity);
            if (sniper_shot_collide_mp(moby, &previous_pos))
                moby->b20 = 2;
            if (shot->b38 != 1 && *D_001D5A10_sda == 1) {
                for (i = 0; i < 10; i++) {
                    vec3_lerp(&trail_point, &previous_pos, &moby->pos, (f32)i / steps);
                    sniper_trail_add_point_mp(moby, &trail_point);
                }
            }
            sniper_shot_effects_update_mp(moby);
        }
    }
    return moby;
}
/* localdecomp:end func_L39_00550700 */

/* localdecomp:start func_L39_00550A28 */
#include "vu0.h"

__asm__(".extern D_L39_00241120, 16");
extern s32 *mp_local_player_count;
extern void sniper_shot_send_hit_mp(void *, s32);
extern void sniper_shot_effects_update_mp(void *);
extern s32 sniper_shot_collide_mp(void *, void *);
extern void vec3_lerp(void *, void *, void *, f32);
extern void sniper_trail_add_point_mp(void *, void *);
extern s32 timer_tick_short(void *);

/* from rac2-decomp's func_L00_003F4EC8 */
/* Update of the shot: moves it by its velocity, collides the step, lays ten trail points along
   it and ends it on a hit, when its timer runs out or at the world's edges. Once ended (state 2)
   it reports a miss if a local hero's damaging shot has sent nothing, and keeps the trail going
   until it fades. */
void sniper_shot_update_mp(u8 *moby) {
    vu0_v4 previous_pos;
    vu0_v4 trail_point;
    u8 *shot;
    s32 i;

    shot = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 2) {
        u8 *ratchet = *(u8 **)(shot + 0x3C);
        if (ratchet != 0 && ratchet[0x1A14] != 0 && shot[0x39] != 0 && shot[0x3B] == 0) {
            sniper_shot_send_hit_mp(moby, 0);
        }
        sniper_shot_effects_update_mp(moby);
        return;
    }
    previous_pos = *(vu0_v4 *)(moby + 0x10);
    vec_add_ab(moby + 0x10, moby + 0x10, shot);
    if (*(f32 *)(moby + 0x10) < 2.0f || 1021.0f < *(f32 *)(moby + 0x10)
        || *(f32 *)(moby + 0x14) < 2.0f || 1021.0f < *(f32 *)(moby + 0x14)
        || *(f32 *)(moby + 0x18) < 2.0f || 1021.0f < *(f32 *)(moby + 0x18)) {
        if (*(f32 *)(moby + 0x10) < 5.0f) *(f32 *)(moby + 0x10) = 5.0f;
        if (*(f32 *)(moby + 0x14) < 5.0f) *(f32 *)(moby + 0x14) = 5.0f;
        if (*(f32 *)(moby + 0x18) < 5.0f) *(f32 *)(moby + 0x18) = 5.0f;
        {
            f32 max_coord = 1016.0f;
            if (*(f32 *)(moby + 0x10) > max_coord) *(f32 *)(moby + 0x10) = max_coord;
            if (*(f32 *)(moby + 0x14) > max_coord) *(f32 *)(moby + 0x14) = max_coord;
            if (*(f32 *)(moby + 0x18) > max_coord) *(f32 *)(moby + 0x18) = max_coord;
        }
        moby[0x20] = 2;
        return;
    }
    if (moby[0x20] == 0) {
        moby[0x20] = 1;
    }
    if (sniper_shot_collide_mp(moby, &previous_pos) != 0) {
        moby[0x20] = 2;
    }
    if (shot[0x38] != 1 && *mp_local_player_count == 1) {
        for (i = 0; i < 10; i++) {
            vec3_lerp(&trail_point, &previous_pos, moby + 0x10, (f32)i / 10.0f);
            sniper_trail_add_point_mp(moby, &trail_point);
        }
    }
    sniper_shot_effects_update_mp(moby);
    if (timer_tick_short(shot + 0x42) != 0) {
        moby[0x20] = 2;
    }
}
/* localdecomp:end func_L39_00550A28 */
