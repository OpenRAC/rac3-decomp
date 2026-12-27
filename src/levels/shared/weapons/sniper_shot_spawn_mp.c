#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/globals_weapons.h"

/* declared by functions of L39_00550638.c, which this file was cut from */
extern s32 *D_001D5A10_sda;
extern f32 vec_distance_squared(void *, void *);

/* localdecomp:start func_L39_00550700 */
#include "vu0.h"


typedef struct {
    vu0_q unk_00;
    vu0_q start_copy;
    vu0_q unk_20;
    s16 unk_30;
    s16 unk_32;
    f32 unk_34;
    u8 mode;
    u8 deals_damage;
    u8 unk_3A;
    u8 pad3B;
    struct MpHero *g;
    s16 unk_40;
    s16 lifetime;
    f32 unk_44;
    u8 pad48[4];
    s32 target;
    f32 distance;
} SniperShotVars;


extern struct MpWeaponTable mp_weapon_table[];
extern s32 sniper_shot_next_trail_slot __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B150, 4");
extern u8 *moby_spawn(s32, s32);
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
struct Moby *sniper_shot_spawn_mp(vu0_q *start, vu0_q *velocity, struct MpHero *ratchet, s32 target, s32 mode, s32 deals_damage, vu0_q *end_point) {
    struct Moby *moby;
    SniperShotVars *shot;
    struct MpWeaponTable *weapon;
    s32 steps;
    s32 lifetime;
    s32 i;
    vu0_q *start_copy;
    vu0_v4 up;
    vu0_v4 previous_pos;
    vu0_v4 trail_point;

    moby = (struct Moby *)moby_spawn(0x1097, 0x60);
    if (moby != 0) {
        shot = *(SniperShotVars **)&moby->pvar;
        start_copy = &shot->start_copy;
        shot->g = ratchet;
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        *(vu0_q *)&moby->position = *start;
        moby->state = 0;
        shot->unk_00 = *velocity;
        *start_copy = *start;
        if (end_point != 0) {
            shot->unk_40 = 1;
            shot->unk_20 = *end_point;
            shot->distance = vec_distance_squared(start_copy, &shot->unk_20);
        }
        if (hero_weapon_upgraded_mp((u8 *)ratchet, 3)) {
            struct MpWeaponTable *tbl = mp_weapon_table;
            weapon = &tbl[tbl[3].mp_weapon_index2];
        } else {
            struct MpWeaponTable *tbl = mp_weapon_table;
            weapon = &tbl[3];
        }
        /* Ticks needed to travel 190 units at the weapon's speed. */
        lifetime = 190.0f / (weapon->unk_24 * 0.0200000014156103134155273437f) + 0.5f;
        shot->unk_32 = 0x21;
        shot->unk_34 = 0.030303031f;
        shot->deals_damage = deals_damage;
        shot->target = target;
        shot->unk_30 = 0;
        shot->mode = mode;
        shot->lifetime = lifetime;
        shot->unk_44 = 1.0f / shot->lifetime;
        *(s32 *)&moby->guber = *(s32 *)ratchet;
        moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
        moby->collision = 0;
        moby_sounds_stop_mp(moby, 1);
        gravity_up_at_mp(&*(vu0_q *)&moby->position, &up, 1);
        vec_scale(&up, &up, -1.0f);
        flux_shot_orient(moby, &up);
        if ((u32)sniper_shot_next_trail_slot >= 10)
            sniper_shot_next_trail_slot = 0;
        shot->unk_3A = sniper_shot_next_trail_slot;
        steps = 10;
        sniper_shot_next_trail_slot = (sniper_shot_next_trail_slot + 1) % steps;
        sniper_beam_init_mp(moby);
        if (mode == 1 || (ratchet != 0 && ratchet->is_local == 0)) {
            previous_pos = *(vu0_v4 *)start;
            vec_add_ab(&*(vu0_q *)&moby->position, start, velocity);
            if (sniper_shot_collide_mp(moby, &previous_pos))
                moby->state = 2;
            if (shot->mode != 1 && *D_001D5A10_sda == 1) {
                for (i = 0; i < 10; i++) {
                    vec3_lerp(&trail_point, &previous_pos, &*(vu0_q *)&moby->position, (f32)i / steps);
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
extern s32 timer_tick_short(void *);

/* from rac2-decomp's func_L00_003F4EC8 */
/* Update of the shot: moves it by its velocity, collides the step, lays ten trail points along
   it and ends it on a hit, when its timer runs out or at the world's edges. Once ended (state 2)
   it reports a miss if a local hero's damaging shot has sent nothing, and keeps the trail going
   until it fades. */
void sniper_shot_update_mp(struct Moby *moby) {
    vu0_v4 previous_pos;
    vu0_v4 trail_point;
    struct SniperVars *shot;
    s32 i;

    shot = moby->pvar;
    if (moby->state == 2) {
        struct MpHero *ratchet = shot->ratchet;
        if (ratchet != 0 && ratchet->is_local != 0 && shot->unk_39 != 0 && shot->unk_3B == 0) {
            sniper_shot_send_hit_mp(moby, 0);
        }
        sniper_shot_effects_update_mp(moby);
        return;
    }
    previous_pos = moby->position;
    vec_add_ab(&moby->position, &moby->position, shot);
    if (moby->position.x < 2.0f || 1021.0f < moby->position.x
        || moby->position.y < 2.0f || 1021.0f < moby->position.y
        || moby->position.z < 2.0f || 1021.0f < moby->position.z) {
        if (moby->position.x < 5.0f) moby->position.x = 5.0f;
        if (moby->position.y < 5.0f) moby->position.y = 5.0f;
        if (moby->position.z < 5.0f) moby->position.z = 5.0f;
        {
            f32 max_coord = 1016.0f;
            if (moby->position.x > max_coord) moby->position.x = max_coord;
            if (moby->position.y > max_coord) moby->position.y = max_coord;
            if (moby->position.z > max_coord) moby->position.z = max_coord;
        }
        moby->state = 2;
        return;
    }
    if (moby->state == 0) {
        moby->state = 1;
    }
    if (sniper_shot_collide_mp(moby, &previous_pos) != 0) {
        moby->state = 2;
    }
    if (shot->unk_38 != 1 && *mp_local_player_count == 1) {
        for (i = 0; i < 10; i++) {
            vec3_lerp(&trail_point, &previous_pos, &moby->position, (f32)i / 10.0f);
            sniper_trail_add_point_mp(moby, &trail_point);
        }
    }
    sniper_shot_effects_update_mp(moby);
    if (timer_tick_short(shot->unk_42) != 0) {
        moby->state = 2;
    }
}
/* localdecomp:end func_L39_00550A28 */
