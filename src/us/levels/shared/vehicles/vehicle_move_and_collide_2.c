#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_18.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"
#include "structs/shared_particles_records.h"
#include "vu0.h"
#include "structs/globals_vehicles.h"
#include "structs/hero.h"
#include "structs/vehicles_types.h"

/*
 * NTSC-U version of `vehicle_move_and_collide` in
 * src/levels/shared/vehicles/vehicle_move_and_collide.c: 60 Hz step constants (0.00025f, 0.075f,
 * 1/60.0f).
 */
/* localdecomp:start func_L18_00350D08 */


extern u8 *hero_moby[];
extern vu0_v4 vehicle_gravity_center_us __attribute__((section(".sdata")));
extern struct Moby *vehicle_moby_instances_us;
__asm__(".extern D_L18_001E011C, 16");
extern u8 *vehicle_level_cuboids_us;
__asm__(".extern D_L18_001E0200, 16");
extern struct VehicleLevelPaths *vehicle_level_paths_us;
__asm__(".extern D_L18_001DFDCC, 16");
extern vu0_v4 coll_resolved_position_vehicle_us;
extern vu0_v4 coll_hit_normal_vehicle_us;
extern struct Hero D_001A4BE0_00350D08;

extern VehicleCollideHooks *class_vtable_get(s32, s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void vehicle_align_to_up(struct Moby *);
extern void vehicle_restore_position(struct Moby *);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern s32 point_in_shape_group(void *, s32);
extern f32 dist2_xy(void *, void *);
extern void segment_closest_point_xy(void *, void *, void *, void *);
extern f32 vec_length_us(void *);
extern void vec_scale_us(void *, void *, f32);
extern void raycast_to_gravity_center_us(void *, void *, s32, void *, f32);
extern f32 coll_sphere_cast(void *, void *, s32, f32, void *);
extern f32 vec3_dot_us(void *, void *);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern s32 coll_sphere_push(void *, s32, struct Moby *, f32);
extern s32 func_L01_003FBAF8(void *, s32, f32);

/* Moves the vehicle by its velocity: applies wind or boundary pushes, limits height (or distance
   from the planet's center), sweeps a sphere for collisions and slides along what it hits, then
   clamps it inside the world. Returns 1 if it struck something. */
s32 vehicle_move_and_collide_us(void *arg) {
    struct Moby *a0 = arg;
    struct VehicleMoveAndCollideVars *s = a0->pvar;
    vu0_v4 target;
    vu0_v4 t10;
    vu0_v4 v;
    vu0_v4 normal;
    vu0_v4 delta;
    vu0_v4 prev;
    vu0_v4 t60;
    vu0_v4 dir;
    vu0_v4 t80;
    vu0_v4 t90;
    s32 ret = 0;
    s32 again = 0;
    s32 tries = 0;
    s32 locked = 0;
    VehicleCollideHooks *timer;
    vu0_q start;
    s32 *ids;
    s32 i = 0;
    s32 k = 0;
    f32 len = 0.0f;
    f32 frac = 0.0f;
    f32 d = 0.0f;
    s32 j = 0;

    if (a0->state != 5) {
        struct HeroMobyRecord *p = hero_moby[0];
        if (p->unk_9C != 0 || *(s32 *)&p->unk_98 != 0) {
            locked = 1;
            p->unk_9C = -1;
        }
    }
    timer = class_vtable_get(0x1E6F, 0, 12);
    if (timer != 0) {
        timer->begin();
    }
    ids = (s32 *)s->unk_308;
    vehicle_restore_position(a0);
    for (k = 0; k < 18; k++) {
        if (ids[k] != -1) {
            struct Moby *m = &vehicle_moby_instances_us[ids[k]];
            m->collision = m->pclass->collision;
        }
    }
    if (s->unk_3BC != 0) {
        if (s->cuboid_index != -1 && point_in_cuboid_us(&a0->position, s->cuboid_index, 0) == 0) {
            vec_sub_ba(&v, vehicle_level_cuboids_us + ((s->cuboid_index << 7) + 0x30), &a0->position);
            v.z = 0.0f;
            vec_set_length_us(&v, &v, 0.00025f);
            vec_add_ab(&s->drift_velocity, &s->drift_velocity, &v);
        } else if (s->zone != -1 && point_in_shape_group(&a0->position, s->zone) == 0) {
            struct VehicleLevelPathsPaths *e = &vehicle_level_paths_us->paths[s->zone];
            s32 best = -1;
            s32 second = -1;
            f32 d1 = 999999.0f;
            f32 d2 = 999999.0f;
            for (i = 0; i < e->count; i++) {
                f32 dist = dist2_xy(vehicle_level_cuboids_us + (e->list[i] << 7) + 0x30, &a0->position);
                if (dist < d1) {
                    second = best;
                    d2 = d1;
                    d1 = dist;
                    best = i;
                } else if (dist < d2) {
                    d2 = dist;
                    second = i;
                }
            }
            segment_closest_point_xy(&t90, vehicle_level_cuboids_us + (best << 7) + 0x30, vehicle_level_cuboids_us + (second << 7) + 0x30, &a0->position);
            vec_sub_ba(&v, &t90, &a0->position);
            v.z = 0.0f;
            vec_set_length_us(&v, &v, 0.00025f);
            vec_add_ab(&s->drift_velocity, &s->drift_velocity, &v);
        } else {
            s->drift_velocity.x = s->drift_velocity.x - s->drift_velocity.x * 0.075f;
            if (fabs_asm(s->drift_velocity.x) < 0.01f) {
                s->drift_velocity.x = 0.0f;
            }
            s->drift_velocity.y = s->drift_velocity.y - s->drift_velocity.y * 0.075f;
            if (fabs_asm(s->drift_velocity.y) < 0.01f) {
                s->drift_velocity.y = 0.0f;
            }
            s->drift_velocity.z = s->drift_velocity.z - s->drift_velocity.z * 0.075f;
            if (fabs_asm(s->drift_velocity.z) < 0.01f) {
                s->drift_velocity.z = 0.0f;
            }
        }
        vec_add_ab(&s->drift_offset, &s->drift_offset, &s->drift_velocity);
        if (a0->position.z > s->position_z) {
            a0->position.z = s->position_z;
            if (0.0f < s->drift_offset.z) {
                s->drift_offset.z = 0.0f;
            }
        } else if (a0->position.z < s->scale) {
            if (D_001A4BE0_00350D08.state == 0x31 && D_001A4BE0_00350D08.vehicle_moby == a0) {
                s->drift_offset.z += (1.0f / 60.0f);
            }
        }
    } else {
        vec_sub_ab(&v, &a0->position, &vehicle_gravity_center_us);
        len = vec_length_us(&v);
        vec_scale_us(&dir, &v, 1.0f / len);
        if (len < s->scale) {
            vec_scale_us(&t60, &dir, s->scale);
            vec_add_ab(&a0->position, &vehicle_gravity_center_us, &t60);
        } else if (s->position_z < len) {
            vec_scale_us(&t60, &dir, s->position_z);
            vec_add_ab(&a0->position, &vehicle_gravity_center_us, &t60);
        }
        raycast_to_gravity_center_us(&t60, &a0->position, 0, a0, 3.0f);
        vec_scale_us(&v, &dir, 1.9f);
        vec_add_ab(&t60, &t60, &v);
        *(vu0_v4 *)&s->radial = dir;
        vehicle_align_to_up(a0);
        *(VehicleCollideBasis *)a0->matrix = *(VehicleCollideBasis *)&s->unk_2D0;
    }
    if (s->unk_3BC != 0) {
        v = *(vu0_v4 *)&s->drift_offset;
    } else {
        vec_rotate_by_matrix_us(&v, &s->drift_offset, &s->unk_2D0);
    }
    if (s->unk_3BC != 0) {
        a0->position.z += 0.5f;
    } else {
        vec_scale_us(&t80, &dir, 0.5f);
        vec_add_ab(&a0->position, &a0->position, &t80);
    }
    {
        vu0_q qv, qp, qt, qa, qr;
        __asm__("lqc2 %0, %1" : "=j"(qv) : "m"(v));
        __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(a0->position));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qt) : "j"(qp), "j"(qv));
        __asm__("lqc2 %0, %1" : "=j"(start) : "m"(a0->position));
        __asm__("sqc2 %1, %0" : "=m"(target) : "j"(qt));
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(target));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(start));
        __asm__("sqc2 %1, %0" : "=m"(delta) : "j"(qr));
    }
retry:
    frac = coll_sphere_cast(&a0->position, &target, 0x84, 2.5f, a0);
    if (0.0f <= frac && frac < 1.0f) {
    collide:
        vec_set_length_us(&normal, &coll_hit_normal_vehicle_us, 1.0f);
        vec_scale_us(&t90, &normal, 0.008f);
        vec_add_ab(&a0->position, &a0->position, &t90);
        if (frac == 0.0f) {
            if (tries == 0 || (tries < 3 && 0.0f < vec3_dot_us(&prev, &normal))) {
                tries++;
                again = 0;
                prev = normal;
                goto retry;
            }
        }
        d = vec3_dot_us(&delta, &normal);
        vec_scale_us(&v, &normal, d * -1.01f);
        vec_add_ba(&s->drift_offset, &s->drift_offset, &v);
        vec_scale_us(&t10, &delta, frac);
        vec_add_ab(&a0->position, &a0->position, &t10);
        ret = 1;
        if (s->drift_offset.z < 0.0f) {
            s->drift_offset.z = 0.0f;
        }
        if (again == 0) {
            vec_scale_us(&delta, &s->drift_offset, 1.0f - frac);
            vec_add_ba(&t90, &a0->position, &delta);
            frac = coll_sphere_cast(&a0->position, &t90, 0x84, 2.5f, a0);
            if (frac < 1.0f) {
                if (0.0f <= frac) {
                    again = 1;
                    goto collide;
                }
            } else {
                vec_add_ab(&a0->position, &a0->position, &delta);
            }
        }
    } else {
        vec_add_ab(&a0->position, &a0->position, &delta);
    }
    for (j = 0; j < 4; j++) {
        s32 hit = 0;
        if (coll_sphere_push(&a0->position, 4, a0, 2.5f)) {
            *(vu0_v4 *)&a0->position = coll_resolved_position_vehicle_us;
            hit = 1;
        }
        if (func_L01_003FBAF8(&a0->position, 0, 2.5f)) {
            *(vu0_v4 *)&a0->position = coll_resolved_position_vehicle_us;
            hit = 1;
        }
        if (!hit) {
            break;
        }
    }
    if (s->unk_3BC != 0) {
        a0->position.z -= 0.5f;
    } else {
        vec_sub_ab(&a0->position, &a0->position, &t80);
    }
    if (a0->position.x < 10.0f) {
        a0->position.x = 10.0f;
    }
    if (1013.0f < a0->position.x) {
        a0->position.x = 1013.0f;
    }
    if (a0->position.y < 10.0f) {
        a0->position.y = 10.0f;
    }
    if (1013.0f < a0->position.y) {
        a0->position.y = 1013.0f;
    }
    if (a0->position.z < 10.0f) {
        a0->position.z = 10.0f;
    }
    if (1013.0f < a0->position.z) {
        a0->position.z = 1013.0f;
    }
    for (k = 0; k < 18; k++) {
        if (ids[k] != -1) {
            struct Moby *m = &vehicle_moby_instances_us[ids[k]];
            m->collision = 0;
        }
    }
    if (locked != 0 && a0->state != 5) {
        ((struct Moby *)hero_moby[0])->ray_coll = 0;
    }
    if (timer != 0) {
        timer->end();
    }
    s->position2_z = a0->position.z;
    *(vu0_v4 *)&s->start_position = *(vu0_v4 *)&a0->position;
    return ret;
}
/* localdecomp:end func_L18_00350D08 */
