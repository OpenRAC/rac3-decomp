#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_00556370 */

extern s32 damage_queue_get(void *, s32, s32);
extern void morphed_critter_burst_mp_us(void *);
extern f32 fast_atan2_us(f32, f32);
extern void blob_shadow_add(void *, f32);
extern f32 rand_range_mp_us(f32, f32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern f32 angle_add_us(f32, f32);
extern void moby_yaw_turn_towards(void *, f32, f32, void *, f32, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern s32 timer_tick_us(void *);
extern s32 rand_below_mp_us(s32);
extern s32 rand_int_mp_us(s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 walker_step(void *, void *, f32);
extern void moby_gravity_up(void *, void *, s32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 collision_hit_material_us(void);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern f32 angle_between_us(f32, f32);
extern s32 D_001D72B0_sda_00556370; __asm__(".extern D_001D72B0_sda_00556370, 4");
extern s32 D_001D72AC_sda_00556370; __asm__(".extern D_001D72AC_sda_00556370, 4");
extern s32 D_L39_00242B40;
__asm__(".extern D_L39_00242B40, 16");
extern s32 non_flat_gravity_mp_us;
__asm__(".extern D_L39_00242B3C, 16");
extern struct CollResult coll_result_mp_us;

/* Update of the animal (class 0x10AE) that a non-player object was turned into: it idles,
   wanders, runs from the player who changed it and settles onto the ground, and bursts when
   damaged or on some surfaces. */
void morphed_critter_update_mp_us(struct Moby *obj) {
    vu0_v4 t0;
    vu0_v4 t1;
    vu0_v4 pos;
    vu0_v4 t30;
    vu0_v4 t40;
    vu0_v4 unused; /* never referenced: retail's frame has this 16-byte slot at 0x50 */
    vu0_q x, y, r;
    MorphedCritterUpdateMorphedCritterVars *p;
    MorphedCritterOwner *q;
    f32 f22;
    f32 r2;
    f32 d;
    f32 ang;
    s32 n;
    void *w;

    p = obj->pvar;
    if (damage_queue_get(obj, 0x8010000, 0)) {
        morphed_critter_burst_mp_us(obj);
    }
    q = p->owner;
    f22 = fast_atan2_us(obj->position.x - q->posA0.x, obj->position.y - q->posA0.y);
    blob_shadow_add(obj, 0.4f);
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
            if (r2 >= 20.0f && r2 < 40.0f) {
                moby_anim_blend_us(obj, 1, 0, 10);
            }
            if (r2 >= 40.0f && r2 < 100.0f) {
                moby_anim_blend_us(obj, 2, 0, 10);
            }
        }
        if (obj->prev_seq == 2) {
            ang = angle_add_us(obj->rotation.z, DEG_TO_RAD(180.0f));
            moby_yaw_turn_towards(obj, ang, (DEG_TO_RAD(70.0f) * NTSC_FRAME_TIME_SQUARED), p->unk_168, DEG_TO_RAD(1.5f) * NTSC_FRAME_TIME, DEG_TO_RAD(90.0f) * NTSC_FRAME_TIME);
        }
        d = vec_distance_xy_us(&obj->position, &q->posA0);
        if (d < 2.0f && D_001D72B0_sda_00556370 == 0 && D_001D72AC_sda_00556370 == 0) {
            moby_set_state(obj, 2, -1);
            moby_anim_blend_us(obj, 3, 0, 10);
            obj->anim_speed = 0.75f;
        }
        if (timer_tick_us(&p->timer)) {
            if (D_L39_00242B40 == 0 && non_flat_gravity_mp_us == 0) {
                if (rand_below_mp_us(2)) {
                    moby_set_state(obj, 5, -1);
                    p->timer = rand_int_mp_us(400, 600);
                    moby_anim_blend_us(obj, 3, 0, 10);
                    obj->anim_speed = 0.75f;
                } else {
                    moby_set_state(obj, 6, -1);
                    p->timer = rand_int_mp_us(180, 360);
                    moby_anim_blend_us(obj, 4, 0, 10);
                }
            }
        }
        break;
    case 6:
        if (obj->anim_flags & 2) {
            moby_anim_blend_us(obj, 4, 0, 10);
        }
        if (timer_tick_us(&p->timer)) {
            moby_set_state(obj, 1, -1);
            p->timer = rand_int_mp_us(120, 600);
            moby_anim_blend_us(obj, rand_below_mp_us(2), 0, 10);
        }
        break;
    case 5:
        if (obj->anim_flags & 2) {
            moby_anim_blend_us(obj, 3, 0, 10);
            obj->anim_speed = 0.75f;
        }
        d = vec_distance_xy_us(&obj->position, &q->posA0);
        if (d < 2.0f) {
            moby_set_state(obj, 2, -1);
            obj->anim_speed = 0.1f;
            moby_anim_blend_us(obj, 3, 0, 10);
        }
        if (timer_tick_us(&p->timer)) {
            moby_set_state(obj, 1, -1);
            p->timer = rand_int_mp_us(400, 600);
        }
        w = p->unk_168;
        moby_yaw_turn_towards(obj, angle_add_us(obj->rotation.z, rand_range_mp_us(-45.0f, 45.0f) * DEG_TO_RAD(1.0f)), DEG_TO_RAD(0.5f) * NTSC_FRAME_TIME, w, DEG_TO_RAD(1.5f) * NTSC_FRAME_TIME, DEG_TO_RAD(45.0f) * NTSC_FRAME_TIME);
        vec_set_length_us(&t1, &obj->matrix[0], 10.0f);
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(t1));
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(obj->position));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(t0) : "j"(r));
        pos = obj->position;
        walker_step(obj, &t0, obj->rotation.z);
        if (p->unk_B0 >= 10) {
            moby_yaw_turn_towards(obj, angle_add_us(obj->rotation.z, DEG_TO_RAD(180.0f)), (DEG_TO_RAD(80.0f) * NTSC_FRAME_TIME_SQUARED), w, DEG_TO_RAD(1.5f) * NTSC_FRAME_TIME, DEG_TO_RAD(45.0f) * NTSC_FRAME_TIME);
        }
        break;
    case 2:
        d = vec_distance_xy_us(&obj->position, &q->posA0);
        if (d < 2.0f) {
            w = p->unk_168;
            moby_yaw_turn_towards(obj, angle_add_us(obj->rotation.z, rand_range_mp_us(-30.0f, 30.0f) * DEG_TO_RAD(1.0f)), DEG_TO_RAD(0.5f) * NTSC_FRAME_TIME, w, DEG_TO_RAD(1.5f) * NTSC_FRAME_TIME, DEG_TO_RAD(45.0f) * NTSC_FRAME_TIME);
            vec_set_length_us(&t1, &obj->matrix[0], 10.0f);
            __asm__("lqc2 %0, %1" : "=j"(y) : "m"(t1));
            __asm__("lqc2 %0, %1" : "=j"(x) : "m"(obj->position));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(x), "j"(y));
            __asm__("sqc2 %1, %0" : "=m"(t0) : "j"(r));
            pos = obj->position;
            walker_step(obj, &t0, obj->rotation.z);
            if (p->unk_B0 >= 10) {
                moby_yaw_turn_towards(obj, angle_add_us(obj->rotation.z, DEG_TO_RAD(180.0f)), (DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME_SQUARED), w, DEG_TO_RAD(1.5f) * NTSC_FRAME_TIME, DEG_TO_RAD(45.0f) * NTSC_FRAME_TIME);
            } else if (angle_between_us(f22, obj->rotation.z) > DEG_TO_RAD(30.0f)) {
                moby_yaw_turn_towards(obj, f22, (DEG_TO_RAD(80.0f) * NTSC_FRAME_TIME_SQUARED), w, DEG_TO_RAD(1.5f) * NTSC_FRAME_TIME, DEG_TO_RAD(45.0f) * NTSC_FRAME_TIME);
            }
        } else {
            obj->anim_speed = 1.0f;
            moby_set_state(obj, 1, -1);
        }
        break;
    case 4:
        moby_gravity_up(obj, &pos, 0);
        vec_set_length_us(&pos, &pos, 4.0f);
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(pos));
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(obj->position));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(t30) : "j"(r));
        vec_set_length_us(&pos, &pos, -1.0f);
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(pos));
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(obj->position));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(t40) : "j"(r));
        if (coll_line_us(&t40, &t30, 0, obj, 0)) {
            if ((s32)coll_result_mp_us.moby != q->unk_2524) {
                obj->position = coll_result_mp_us.pos;
            }
        }
        n = collision_hit_material_us();
        if (n > 0 && n != 10 && D_001D72B0_sda_00556370 == 0) {
            morphed_critter_burst_mp_us(obj);
            return;
        }
        moby_set_state(obj, 0, -1);
        break;
    }
    pos = obj->position;
    pos.z += 0.5f;
    obj->position.z = raycast_down_height_us(&pos, 0, 0, 0.5f);
}
/* localdecomp:end func_L39_00556370 */
