#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_ui.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/aquatos_records.h"
#include "structs/globals_gameplay.h"

/*
 * NTSC-U version of `straight_shot_update` in src/levels/shared/ui/death_list_update.c:
 * `particle_spawn_ember_us` gets 4 in place of 3 and the velocity scale is 1/15 in place of 0.08
 * (60 Hz).
 */
/* localdecomp:start func_L01_0031B3B8 */
#include "vu0.h"
extern u8 D_L01_001D66B0_0031B3B8[] __attribute__((section(".sdata")));
extern u8 *coll_hit_moby_us[];
extern struct CollResult coll_result_us;
extern f32 rand_angle_us(void);
extern void particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void vec_set_length_us(f32 *, f32 *, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line_us(void *, void *, s32, void *, void *);
extern void straight_shot_trail_callback(u8 *);
extern void func_L01_004026A0_0031B3B8(void (*)(u8 *), struct Moby *);
extern s32 moby_is_triggered(void *);
extern void straight_shot_explode(void *, s32);
extern void moby_set_triggered(void *, s32);
extern void moby_remove_us(struct Moby *);
/* Update of a straight-flying projectile: it moves along its direction from a start point for 50
   frames, then keeps going with the start point advancing until 180 frames, leaving embers and a
   beam trail. On hitting anything other than its shooter it explodes once and is removed. */
void straight_shot_update_us(struct Moby *obj) {
    vu0_v4 old, velocity;
    u8 info[0x30];
    vu0_v4 back, acceleration;
    struct StraightShotVars *state = obj->pvar;
    f32 power = state->damage;
    vu0_v4 *point;
    s32 hit;
    s32 rotation;
    struct LaserRecord *owner;
    state->unk_38 += 1.0f;
    if (state->unk_38 > 2.0f) old = state->position;
    else old = state->pvar;
    rotation = (s32)rand_angle_us();
    particle_spawn_ember_us(&state->position, D_L01_001D66B0_0031B3B8, 4, 96, 0x406080, rotation, 168000.0f, 200.0f, 0.95f, 0.0f, 0.0f);
    if (state->unk_38 < 50.0f) {
        state->unk_34 += state->unk_44;
        vec_set_length_us(&state->position.x, &state->unk_20.x, state->unk_34);
        vec_set_length_us((f32 *)&velocity, &state->unk_20.x, 0.06666667f);
        damage_info_fill(info, obj, 0x10001, power, &velocity);
        ((struct FireballDamage *)info)->oclass = obj->oclass;
        vec_add_ba(&state->position, state, &state->position);
        vec_set_length_us((f32 *)&back, &state->unk_20.x, -state->unk_44);
        vec_add_ab(&back, &back, &state->position);
        owner = (struct LaserRecord *)obj->parent;
        moby_list_coll_on();
        hit = coll_line_us(&state->position, &old, 16, owner, info);
        if (hit) {
            struct Moby *contact = coll_hit_moby_us[0];
            if (contact && contact->oclass == 0x186D && contact->state != 2 && contact->state != 5) contact->state = 4;
        }
        moby_list_coll_off();
        if (hit) {
            struct CollResult *collision = &coll_result_us;
            if (collision->moby == obj->parent) goto first_continue;
            {
                point = &collision->pos;
                state->position = *point;
                if (!moby_is_triggered(obj)) {
                    straight_shot_explode(point, 20);
                    moby_set_triggered(obj, 1);
                }
                moby_remove_us(obj);
                return;
            }
        }
    first_continue:
        func_L01_004026A0_0031B3B8(straight_shot_trail_callback, obj);
    } else if (state->unk_38 >= 50.0f && state->unk_38 < 180.0f) {
        if (state->unk_44 < vec_distance_xy_us(state, &state->position)) {
            state->unk_34 += state->unk_44;
            vec_set_length_us(&state->position.x, &state->unk_20.x, state->unk_34);
            vec_set_length_us((f32 *)&velocity, &state->unk_20.x, 0.06666667f);
            damage_info_fill(info, obj, 0x10001, power, &velocity);
            ((struct FireballDamage *)info)->oclass = (u16)obj->oclass;
            vec_add_ba(&state->position, state, &state->position);
            vec_set_length_us((f32 *)&back, &state->unk_20.x, -state->unk_44);
            vec_add_ab(&back, &back, &state->position);
            moby_list_coll_on();
            hit = coll_line_us(&state->position, &old, 16, obj, info);
            if (hit) {
                struct Moby *contact = coll_hit_moby_us[0];
                if (contact && contact->oclass == 0x186D && contact->state != 2 && contact->state != 5) contact->state = 4;
            }
            moby_list_coll_off();
            {
                struct Moby *other;
                if (hit) {
                    struct CollResult *collision = &coll_result_us;
                    other = (u8 *)collision->moby;
                    if (other != (u8 *)obj->parent && (other == 0 || other->oclass != 0x1625)) {
                        point = &collision->pos;
                        state->position = *point;
                        {
                            if (!moby_is_triggered(obj)) {
                                straight_shot_explode(point, 20);
                                moby_set_triggered(obj, 1);
                            }
                            moby_remove_us(obj);
                            return;
                        }
                    }
                }
            }
            vec_set_length_us((f32 *)&acceleration, &state->unk_20.x, state->unk_44);
            vec_add_ab(state, state, &acceleration);
            func_L01_004026A0_0031B3B8(straight_shot_trail_callback, obj);
        }
    } else {
        straight_shot_explode(&state->position, 20);
        moby_remove_us(obj);
    }
    return;
}
/* localdecomp:end func_L01_0031B3B8 */
