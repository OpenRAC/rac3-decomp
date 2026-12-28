#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern f32 fast_atan2_us(f32, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern struct CollResult coll_result_mp_us;
extern s32 non_flat_gravity_mp_us;
#include "vu0.h"
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 timer_tick_us(void *);
extern s32 rand_int_mp_us(s32, s32);
#include "vu0.h"
#include "vu0.h"
extern void vec_set_length_us(void *, void *, f32);
extern f32 rand_range_mp_us(f32, f32);
extern s32 rand_below_mp_us(s32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/network_types.h"

/* localdecomp:start func_L39_005277E0 */

extern s32 damage_queue_get(void *, s32, s32);
extern void morph_creature_burst_us();
extern void blob_shadow_add(void *, f32);
extern f32 angle_add_us(f32, f32);
extern void moby_yaw_turn_towards(void *, f32, f32, void *, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 move_with_collision_mp(void *, void *, void *, f32, s32, f32, f32, f32);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void moby_gravity_up(void *, void *, s32);
extern s32 collision_hit_material_us(void);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
__asm__(".extern D_L39_00242B40, 16");
extern s32 D_L39_00242B40;

/* Update for the small creature a morphed moby becomes: it idles and wanders, reacts when the
   player who morphed it is within 2 units, and follows the ground. It bursts when damaged, when
   it starts on certain collision materials or when it leaves the 2 to 1021 world bounds. */
void morph_creature_update_us(struct Moby *obj) {
    vu0_v4 t0;
    vu0_v4 t1;
    vu0_v4 pos;
    vu0_v4 t30;
    vu0_v4 t40;
    MpIsValidTargetMorphCreatureVars *p;
    MorphCreatureOwner *q;
    void *w;
    f32 r2;
    s32 n;

    p = obj->pvar;
    if (damage_queue_get(obj, 0x8010000, 0)) {
        morph_creature_burst_us(obj);
        return;
    }
    q = p->morpher;
    fast_atan2_us(obj->position.x - q->posA0.x, obj->position.y - q->posA0.y);
    blob_shadow_add(obj, 0.5f);
    switch (obj->state) {
    case 0:
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        if (obj->anim_flags & 2) {
            r2 = rand_range_mp_us(0.0f, 100.0f);
            if (r2 >= 0.0f && r2 < 20.0f) {
                moby_anim_blend_us(obj, 0, 0, 10);
            }
            if (r2 >= 20.0f && r2 < 50.0f) {
                moby_anim_blend_us(obj, 4, 0, 10);
            }
            if (r2 >= 50.0f && r2 < 100.0f) {
                moby_anim_blend_us(obj, 1, 0, 10);
            }
        }
        if (vec_distance_xy_us(&obj->position, &q->posA0) < 2.0f && D_L39_00242B40 == 0 && non_flat_gravity_mp_us == 0) {
            moby_set_state(obj, 2, -1);
            moby_anim_blend_us(obj, 2, 0, 10);
            obj->anim_speed = 0.75f;
        }
        if (timer_tick_us(&p->timer)) {
            if (D_L39_00242B40 == 0 && non_flat_gravity_mp_us == 0) {
                if (rand_below_mp_us(2)) {
                    moby_set_state(obj, 5, -1);
                    p->timer = rand_int_mp_us(400, 600);
                    moby_anim_blend_us(obj, 2, 0, 10);
                    obj->anim_speed = 0.75f;
                } else {
                    moby_set_state(obj, 6, -1);
                    p->timer = rand_int_mp_us(180, 360);
                    moby_anim_blend_us(obj, 3, 0, 10);
                }
            }
        }
        break;
    case 6:
        if (obj->anim_flags & 2) {
            moby_anim_blend_us(obj, 3, 0, 10);
        }
        if (timer_tick_us(&p->timer)) {
            moby_set_state(obj, 1, -1);
            p->timer = rand_int_mp_us(120, 600);
            moby_anim_blend_us(obj, rand_below_mp_us(2), 0, 10);
        }
        break;
    case 5:
        if (obj->anim_flags & 2) {
            moby_anim_blend_us(obj, 2, 0, 10);
            obj->anim_speed = 0.75f;
        }
        if (vec_distance_xy_us(&obj->position, &q->posA0) < 2.0f) {
            moby_set_state(obj, 2, -1);
            obj->anim_speed = 0.1f;
            moby_anim_blend_us(obj, 2, 0, 10);
        }
        if (timer_tick_us(&p->timer)) {
            moby_set_state(obj, 1, -1);
            p->timer = rand_int_mp_us(400, 600);
        }
        w = p->unk_78;
        moby_yaw_turn_towards(obj, angle_add_us(obj->rotation.z, rand_range_mp_us(-30.0f, 30.0f) * DEG_TO_RAD(1.0f)), DEG_TO_RAD(0.5f) * NTSC_FRAME_TIME, w, DEG_TO_RAD(1.5f) * NTSC_FRAME_TIME, DEG_TO_RAD(45.0f) * NTSC_FRAME_TIME);
        vec_set_length_us(&t1, &obj->matrix[0], 0.004166667f);
        vec_add_ba(&t0, &obj->position, &t1);
        pos = obj->position;
        if (move_with_collision_mp(obj, &obj->position, &t0, 0.1f, 2, 0.7f, 0.25f, DEG_TO_RAD(30.0f))) {
            if (coll_sphere_push(&obj->position, 1, obj, 0.5f) && coll_result_mp_us.moby != 0) {
                obj->position = pos;
            }
        } else {
            moby_yaw_turn_towards(obj, angle_add_us(obj->rotation.z, rand_range_mp_us(20.0f, 135.0f) * DEG_TO_RAD(1.0f)), (DEG_TO_RAD(10.0f) * NTSC_FRAME_TIME_SQUARED), w, DEG_TO_RAD(1.5f) * NTSC_FRAME_TIME, DEG_TO_RAD(45.0f) * NTSC_FRAME_TIME);
        }
        break;
    case 2:
        if (vec_distance_xy_us(&obj->position, &q->posA0) < 2.0f) {
            w = p->unk_78;
            moby_yaw_turn_towards(obj, angle_add_us(obj->rotation.z, rand_range_mp_us(-30.0f, 30.0f) * DEG_TO_RAD(1.0f)), DEG_TO_RAD(0.5f) * NTSC_FRAME_TIME, w, DEG_TO_RAD(1.5f) * NTSC_FRAME_TIME, DEG_TO_RAD(45.0f) * NTSC_FRAME_TIME);
            vec_set_length_us(&t1, &obj->matrix[0], 0.004166667f);
            vec_add_ba(&t0, &obj->position, &t1);
            pos = obj->position;
            if (move_with_collision_mp(obj, &obj->position, &t0, 0.5f, 2, 0.7f, 0.25f, DEG_TO_RAD(30.0f))) {
                if (coll_sphere_push(&obj->position, 1, obj, 0.5f) && coll_result_mp_us.moby != 0) {
                    obj->position = pos;
                }
            } else {
                moby_yaw_turn_towards(obj, angle_add_us(obj->rotation.z, rand_range_mp_us(-90.0f, -10.0f) * DEG_TO_RAD(1.0f)), (DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME_SQUARED), w, DEG_TO_RAD(1.5f) * NTSC_FRAME_TIME, DEG_TO_RAD(45.0f) * NTSC_FRAME_TIME);
            }
        } else {
            obj->anim_speed = 1.0f;
            moby_set_state(obj, 1, -1);
        }
        break;
    case 4:
        moby_gravity_up(obj, &pos, 0);
        vec_set_length_us(&pos, &pos, 4.0f);
        vec_add_ba(&t30, &obj->position, &pos);
        vec_set_length_us(&pos, &pos, -1.0f);
        vec_add_ba(&t40, &obj->position, &pos);
        if (coll_line_us(&t40, &t30, 0, obj, 0)) {
            if (coll_result_mp_us.moby != q->unk_2524) {
                obj->position = coll_result_mp_us.pos;
            }
        }
        n = collision_hit_material_us();
        if (n > 0 && n != 10 && D_L39_00242B40 == 0) {
            morph_creature_burst_us(obj);
            return;
        }
        moby_set_state(obj, 0, -1);
        break;
    }
    if (D_L39_00242B40 == 0 && non_flat_gravity_mp_us == 0) {
        pos = obj->position;
        pos.z += 0.5f;
        obj->position.z = raycast_down_height_us(&pos, 0, 0, 0.5f);
    }
    if (obj->position.x < 2.0f || 1021.0f < obj->position.x || obj->position.y < 2.0f || 1021.0f < obj->position.y ||
        obj->position.z < 2.0f || 1021.0f < obj->position.z) {
        morph_creature_burst_us(obj);
    }
}
/* localdecomp:end func_L39_005277E0 */
