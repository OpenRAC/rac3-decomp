#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "common.h"
#include "structs/aquatos_records.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L01_003AFB88 */
#include "vu0.h"
extern u8 zero_vector_us_l01[] __attribute__((section(".sdata")));
void galactic_ranger_shot_draw(char *);
extern struct CollResult coll_result_us;
/* Update of a beam bolt: each frame the tail advances along the bolt's direction and the head is
   placed a growing distance ahead of it, with the tail moving faster after 15 frames. On hitting
   something it spawns an explosion and removes itself; its damage fades after 84 frames and it
   ends at 90. */
void galactic_ranger_shot_update_us(struct Moby *obj) {
    extern f32 rand_angle_us(void);
    extern u8 *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern void vec_set_length_us(void *, void *, f32);
    extern f32 vec_distance_xy_us(void *, void *);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern s32 coll_line_us(void *, void *, s32, void *, void *);
    extern void draw_callback_add(void (*)(char *), struct Moby *);
    extern s32 moby_is_triggered(void *);
    extern void galactic_ranger_shot_explode(s32, s32, s32);
    extern void moby_set_triggered(void *, s32);
    extern void moby_remove_us(struct Moby *);
    extern void galactic_ranger_shot_expire(void *);
    vu0_v4 old, velocity;
    u8 info[0x30];
    vu0_v4 back, acceleration;
    struct GalacticRangerShotVars *state = obj->pvar;
    f32 power = state->damage;
    vu0_v4 *point;
    s32 hit;
    s32 rotation;
    state->unk_38 += 1.0f;
    if (state->unk_38 > 84.0f) power *= 1.0f - (state->unk_38 - 84.0f) / 6.0f;
    if (state->unk_38 > 2.0f) old = state->previous_head;
    else old = state->pvar;
    rotation = (s32)rand_angle_us();
    particle_spawn_ember_us(&state->previous_head, zero_vector_us_l01, 4, 96, state->rgb, rotation, 210000.0f, 200.0f, 0.95f, 0.0f, 0.0f);
    if (state->unk_38 < 15.0f) {
        state->unk_34 += 0.333333343f;
        vec_set_length_us(&state->previous_head.x, &state->unk_20.x, state->unk_34);
        vec_set_length_us(&velocity, &state->unk_20.x, 0.0666666701f);
        damage_info_fill(info, obj, 0x10000, power, &velocity);
        ((struct FireballDamage *)info)->oclass = obj->oclass;
        vec_add_ba(&state->previous_head, state, &state->previous_head);
        vec_set_length_us(&back, &state->unk_20.x, -0.333333343f);
        vec_add_ab(&back, &back, &state->previous_head);
        hit = coll_line_us(&state->previous_head, &old, 16, obj->parent, info);
        if (hit) {
            struct CollResult *collision = &coll_result_us;
            struct Moby *other = collision->moby;
            if (other != obj->parent && (other == 0 || other->oclass != 0x1C7F)) {
                point = &collision->pos;
                state->previous_head = *point;
                if (!moby_is_triggered(obj)) {
                    galactic_ranger_shot_explode(point, 20, state->color);
                    moby_set_triggered(obj, 1);
                }
                moby_remove_us(obj);
                return;
            }
        }
        vec_set_length_us(&acceleration, &state->unk_20.x, 0.333333343f);
        vec_add_ab(state, state, &acceleration);
        draw_callback_add(galactic_ranger_shot_draw, obj);
    } else if (state->unk_38 < 90.0f) {
        if (0.333333343f < vec_distance_xy_us(state, &state->previous_head)) {
            state->unk_34 += 0.333333343f;
            vec_set_length_us(&state->previous_head.x, &state->unk_20.x, state->unk_34);
            vec_set_length_us(&velocity, &state->unk_20.x, 0.0666666701f);
            damage_info_fill(info, obj, 0x10000, power, &velocity);
            ((struct FireballDamage *)info)->oclass = obj->oclass;
            vec_add_ba(&state->previous_head, state, &state->previous_head);
            vec_set_length_us(&back, &state->unk_20.x, -0.333333343f);
            vec_add_ab(&back, &back, &state->previous_head);
            hit = coll_line_us(&state->previous_head, &old, 16, obj, info);
            {
                struct Moby *other;
                if (hit) {
                    struct CollResult *collision = &coll_result_us;
                    other = collision->moby;
                    if (other != obj->parent && (other == 0 || other->oclass != 0x1625)) {
                        point = &collision->pos;
                        state->previous_head = *point;
                        if (!moby_is_triggered(obj)) {
                            galactic_ranger_shot_explode(point, 20, state->color);
                            moby_set_triggered(obj, 1);
                        }
                        moby_remove_us(obj);
                        return;
                    }
                }
            }
            vec_set_length_us(&acceleration, &state->unk_20.x, 0.833333373f);
            vec_add_ab(state, state, &acceleration);
            draw_callback_add(galactic_ranger_shot_draw, obj);
        }
    } else {
        galactic_ranger_shot_expire(&state->previous_head);
        moby_remove_us(obj);
    }
}
/* localdecomp:end func_L01_003AFB88 */
