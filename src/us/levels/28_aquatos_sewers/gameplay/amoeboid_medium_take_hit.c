#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/level_28.h"
#include "names/us/levels/shared.h"
#include "pvars/aquatos_sewers.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `amoeboid_medium_take_hit` in
 * src/levels/28_aquatos_sewers/gameplay/amoeboid_medium_update.c. Constants changed from PAL to
 * NTSC-U: 17 -> 20.
 */
#include "vu0.h"
#include "structs/aquatos_sewers_records.h"

/* localdecomp:start func_L28_0039C960 */
extern s32 amoeboid_medium_init_us(void *);
extern void moby_remove_us(void *);
extern u8 *damage_queue_get(void *, s32, s32);
extern s32 timer_tick_short_us(void *);
extern void moby_set_state(void *, s32, s32);
extern u8 moby_weapon_item(void *);
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec3_dot_us(void *, void *);
extern void vec3_cross_us(void *, void *, void *);
extern void moby_group_flag_same_class(void *);
extern s32 enemy_infection_update_us(void *, void *, s32);
extern void amoeboid_medium_split(struct Moby *);
extern void moby_colour_pulse_update_us(void *, void *);
extern void func_003BF4F8(void *, void *);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Per-frame update of an enemy: removes it when it falls too far below its start height, handles
 * being hit (damage, knockback and state 8 or 9), registers it in the enemy roster via
 * enemy_roster_add and enemy_find_target, and returns 1 when it died or was removed. */
s32 amoeboid_medium_take_hit_us(struct Moby *a0) {
    struct AmoeboidMediumVars *st = a0->pvar;
    struct AmoeboidMediumTakeHitAttack *p;
    s32 t;
    vu0_v4 v;
    if (a0->state == 0) {
        if (amoeboid_medium_init_us(a0) != 0) return 1;
    }
    if (a0->position.z < st->position.z - 200.0f) {
        moby_remove_us(a0);
        return 1;
    }
    moby_colour_pulse_update_us(a0, &st->pulse);
    p = damage_queue_get(a0, 0x10000, 0);
    if (timer_tick_short_us(&st->damage.hit_delay) == 0) p = 0;
    if (p != 0) {
        st->damage.health -= p->unk_2C;
        if (p->moby != a0) goto chase;
    } else {
        if (!(st->damage.health <= 0.0f)) goto done;
        if (a0->state == 8) goto done;
        if (a0->state == 9) goto done;
    }
    moby_set_state(a0, 9, -1);
    goto hit;
chase:
            st->damage.weapon = moby_weapon_item(p->moby);
            vec_set_length_us(&v, &p->unk_00[16], -1.0f);
            if (abs_asm(vec3_dot_us(&v, &a0->matrix[2]) < 0.9f)) a0->matrix[0] = v;
            vec3_cross_us(&a0->matrix[1], &a0->matrix[2], a0->matrix);
            vec_set_length_us(&a0->matrix[1], &a0->matrix[1], 1.0f);
            vec3_cross_us(a0->matrix, &a0->matrix[1], &a0->matrix[2]);
            vec_set_length_us(a0->matrix, a0->matrix, 1.0f);
            st->damage.hit_delay = 0x14;
            func_003BF4F8(a0, &st->pulse);
            moby_set_state(a0, 8, -1);
hit:
    moby_group_flag_same_class(a0);
done:
    a0->hit = 0xFF;
    enemy_infection_update_us(a0, &st->damage, 0);
    if (st->damage.swallowed != 0) {
        amoeboid_medium_split(a0);
        return 1;
    }
    if (st->damage.life_state == 2) return 1;
    if (st->damage.infected != 0) {
        enemy_roster_add(a0, 5);
        t = a0->state;
        if ((u32)(t - 3) < 2 || t == 1) {
            enemy_find_target(a0, st->zone_190, 0, 0, 0, 0, 3, 0, 0, 0, st->scale_194, 10.0f, 1.0f);
        } else {
            enemy_find_target(a0, st->zone_198, 0, 0, 0, 0, 3, 0, 0, 0, st->scale_19C, 10.0f, 1.0f);
        }
    } else {
        enemy_roster_add(a0, 3);
        t = a0->state;
        if ((u32)(t - 3) < 2 || t == 1) {
            enemy_find_target(a0, st->zone_190, 0, 0, 0, 0, 1, 0, 0, 0, st->scale_194, 10.0f, 1.0f);
        } else {
            enemy_find_target(a0, st->zone_198, 0, 0, 0, 0, 1, 0, 0, 0, st->scale_19C, 10.0f, 1.0f);
        }
    }
    return 0;
}
/* localdecomp:end func_L28_0039C960 */
