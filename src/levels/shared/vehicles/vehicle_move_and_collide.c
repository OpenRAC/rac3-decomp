#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_18.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/vehicle_move_and_collide.h"
#include "pvars/shared_vehicles.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_particles_records.h"
#include "vu0.h"
#include "structs/globals_vehicles.h"
#include "structs/vehicles_types.h"


/* declared by functions of L18_003514B8.c, which this file was cut from */
extern void vec_set_length(void *, void *, f32);

/* localdecomp:start func_L18_00351548 */

extern s32 challenge_mode_active(void);
extern void joint_layer_hook(void *, s32, void *);
extern void mat3_identity(void *);
extern void *class_vtable_get_kind0(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void vehicle_align_to_up(struct Moby *);
extern s32 level_current;
extern s32 level_current_00351548;
__asm__(".extern D_001D545C_00351548, 16");
extern u8 annihilation_alt_scale_flag[];
extern f32 vehicle_health_scale_annihilation_alt;
extern f32 vehicle_health_scale_by_level[];
extern vu0_q vehicle_default_up __attribute__((section(".sdata")));
extern s32 level_custom_gravity_vehicle;
extern VehicleMoveAndCollideView vehicle_gravity_center __attribute__((section(".sdata")));

/* Initializes the vehicle: clears its motion, sets health by level (scaled in challenge mode),
   sets up its joints and, on round worlds, its up direction from the planet's center. */
void vehicle_state_init(void *moby_ptr) {
    struct Moby *moby = moby_ptr;
    struct VehicleVars *pvars = moby->pvar;
    f32 health_scale;
    s32 level_id;
    s32 level_id2;
    s32 i;
    VehicleMoveAndCollideView up;

    health_scale = 1.0f;
    moby->pclass->kind = 13;
    *(s32 *)&pvars->unk_350 = 0;
    qzero(&pvars->drift_offset);
    pvars->unk_354 = 0;
    qzero(&pvars->unk_2A0);
    qzero(&pvars->unk_2B0);
    qzero(&pvars->unk_3F0);
    if (challenge_mode_active() != 0) {
        level_id = level_current;
        health_scale = level_id == 7 && annihilation_alt_scale_flag[0] ? vehicle_health_scale_annihilation_alt : vehicle_health_scale_by_level[level_id];
    }
    level_id2 = level_current_00351548;
    if (level_id2 == 0x12) {
        s32 n = health_scale * 400.0f;
        pvars->damage.max_health = n;
        pvars->damage.health = n;
    } else if (level_id2 == 0x14) {
        pvars->damage.max_health = 400;
        pvars->damage.health = 400.0f;
    } else if (level_id2 == 0x1A) {
        s32 n = health_scale * 300.0f;
        pvars->damage.max_health = n;
        pvars->damage.health = n;
    } else if (level_id2 == 0x1D) {
        s32 n = health_scale * 100.0f;
        pvars->damage.max_health = n;
        pvars->damage.health = n;
    } else {
        s32 n = health_scale * 150.0f;
        pvars->damage.max_health = n;
        pvars->damage.health = n;
    }
    pvars->damage.life_state = 3;
    pvars->damage.team = 1;
    pvars->damage.look_distance = 30;
    pvars->damage.look_height = 32;
    moby->scale = moby->pclass->scale * 0.8f;
    pvars->position_z = moby->position.z;
    qzero(&pvars->angles);
    pvars->rotor_speed = 0.05235988f;
    pvars->unk_3AC = -1;
    pvars->count = 8;
    pvars->timer_3D8 = 21;
    pvars->unk_3DC = 5;
    pvars->unk_3E0 = 50;
    pvars->rotor_angle = 0.0f;
    pvars->rotor_angle2 = 0.0f;
    pvars->unk_394 = 0.0f;
    pvars->unk_39C = 0.0f;
    pvars->unk_398 = 0.0f;
    pvars->unk_3A0 = 0.0f;
    pvars->unk_360 = 0.0f;
    pvars->unk_364 = 0.0f;
    pvars->direction_3A4 = 0.0f;
    pvars->direction_3A8 = 0.0f;
    pvars->joint = 0;
    pvars->unk_381 = 0;
    pvars->unk_3B8 = 0;
    pvars->timer_37E = 0;
    pvars->unk_374 = 0;
    pvars->unk_378 = 0;
    pvars->unk_37C = 0;
    pvars->unk_3E4 = 0;
    pvars->unk_3E8 = 0;
    for (i = 0; i < 2; i++) {
        if (((u8 *)pvars)[0x91 + i * 0x40] == 0) {
            joint_layer_hook(moby, i + 4, (u8 *)pvars->unk_90 + i * 0x40);
        }
        if (((u8 *)pvars)[0x111 + i * 0x40] == 0) {
            joint_layer_hook(moby, i + 2, (u8 *)&pvars->unk_E0[48] + i * 0x40);
        }
        if (((u8 *)pvars)[0x191 + i * 0x40] == 0) {
            joint_layer_hook(moby, i + 9, (u8 *)&pvars->unk_160[48] + i * 0x40);
        }
    }
    mat3_identity(&pvars->unk_2D0);
    *(vu0_q *)&pvars->unk_3C0 = vehicle_default_up;
    pvars->reversing = level_custom_gravity_vehicle == 0;
    if (pvars->reversing == 0) {
        vec_sub_ab(&up, &moby->position, &vehicle_gravity_center);
        vec_set_length(&up, &up, 1.0f);
        *(vu0_q *)&pvars->unk_3C0 = *(vu0_q *)&up;
        vehicle_align_to_up(moby);
    }
    if (pvars->unk_444 <= 0.0f) {
        pvars->unk_444 = 3.0f;
    }
    if (pvars->unk_80 > 0) {
        void *vtable = class_vtable_get_kind0(0x19E1, 0x6C);
        pvars->unk_80 = -1;
        pvars->unk_8E = 1;
        pvars->unk_8F = 9;
        ((void (*)(void *))(*(void **)vtable))(moby);
    } else {
        moby_set_state(moby, 0, 1);
    }
    pvars->start_position = moby->position;
    pvars->unk_2D0 = moby->matrix[0];
    pvars->unk_2E0 = moby->matrix[1];
    pvars->unk_2F0 = moby->matrix[2];
}
/* localdecomp:end func_L18_00351548 */

/* localdecomp:start func_L18_00351908 */
#include "vu0.h"


extern u8 *hero_moby[];
extern struct Moby *vehicle_moby_instances;
__asm__(".extern D_L18_001E009C, 16");
extern u8 *vehicle_level_cuboids;
__asm__(".extern D_L18_001E0180, 16");
extern struct VehicleLevelPaths *vehicle_level_paths;
__asm__(".extern D_L18_001DFD4C, 16");
extern vu0_v4 coll_resolved_position_vehicle;
extern vu0_v4 coll_hit_normal_vehicle;
extern struct Hero hero;

extern VehicleCollideHooks *class_vtable_get(s32, s32, s32);
extern void vehicle_restore_position(struct Moby *);
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 point_in_shape_group(void *, s32);
extern f32 dist2_xy(void *, void *);
extern void segment_closest_point_xy(void *, void *, void *, void *);
extern f32 vec_length(void *);
extern void vec_scale(void *, void *, f32);
extern void raycast_to_gravity_center_front(void *, void *, s32, void *, f32);
extern f32 coll_sphere_cast(void *, void *, s32, f32, void *);
extern f32 vec3_dot(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 coll_sphere_push(void *, s32, struct Moby *, f32);
extern s32 func_L01_003FDCA0(void *, s32, f32);

/* Moves the vehicle by its velocity: applies wind or boundary pushes, limits height (or distance
   from the planet's center), sweeps a sphere for collisions and slides along what it hits, then
   clamps it inside the world. Returns 1 if it struck something. */
s32 vehicle_move_and_collide(void *moby_ptr) {
    struct Moby *moby = moby_ptr;
    struct VehicleMoveAndCollideVars *pvars = moby->pvar;
    vu0_v4 destination;
    vu0_v4 t10;
    vu0_v4 tmp;
    vu0_v4 hit_normal;
    vu0_v4 movement;
    vu0_v4 prev_normal;
    vu0_v4 t60;
    vu0_v4 radial;
    vu0_v4 t80;
    vu0_v4 t90;
    s32 ret = 0;
    s32 second_pass = 0;
    s32 bounce_count = 0;
    s32 rider_blocked = 0;
    VehicleCollideHooks *hooks;
    vu0_q start;
    s32 *part_ids;
    s32 i = 0;
    s32 k = 0;
    f32 distance = 0.0f;
    f32 hit_fraction = 0.0f;
    f32 into_wall = 0.0f;
    s32 j = 0;

    if (moby->state != 5) {
        struct HeroMobyRecord *p = hero_moby[0];
        if (p->unk_9C != 0 || *(s32 *)&p->unk_98 != 0) {
            rider_blocked = 1;
            p->unk_9C = -1;
        }
    }
    hooks = class_vtable_get(0x1E6F, 0, 12);
    if (hooks != 0) {
        hooks->begin();
    }
    part_ids = (s32 *)pvars->unk_308;
    vehicle_restore_position(moby);
    for (k = 0; k < 18; k++) {
        if (part_ids[k] != -1) {
            struct Moby *m = &vehicle_moby_instances[part_ids[k]];
            m->collision = m->pclass->collision;
        }
    }
    if (pvars->unk_3BC != 0) {
        if (pvars->cuboid_index != -1 && point_in_cuboid(&moby->position, pvars->cuboid_index, 0) == 0) {
            vec_sub_ba(&tmp, vehicle_level_cuboids + ((pvars->cuboid_index << 7) + 0x30), &moby->position);
            tmp.z = 0.0f;
            vec_set_length(&tmp, &tmp, 0.0003f);
            vec_add_ab(&pvars->drift_velocity, &pvars->drift_velocity, &tmp);
        } else if (pvars->zone != -1 && point_in_shape_group(&moby->position, pvars->zone) == 0) {
            struct VehicleLevelPathsPaths *e = &vehicle_level_paths->paths[pvars->zone];
            s32 best = -1;
            s32 second = -1;
            f32 d1 = 999999.0f;
            f32 d2 = 999999.0f;
            for (i = 0; i < e->count; i++) {
                f32 dist = dist2_xy(vehicle_level_cuboids + (e->list[i] << 7) + 0x30, &moby->position);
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
            segment_closest_point_xy(&t90, vehicle_level_cuboids + (best << 7) + 0x30, vehicle_level_cuboids + (second << 7) + 0x30, &moby->position);
            vec_sub_ba(&tmp, &t90, &moby->position);
            tmp.z = 0.0f;
            vec_set_length(&tmp, &tmp, 0.0003f);
            vec_add_ab(&pvars->drift_velocity, &pvars->drift_velocity, &tmp);
        } else {
            pvars->drift_velocity.x = pvars->drift_velocity.x - pvars->drift_velocity.x * 0.09f;
            if (fabs_asm(pvars->drift_velocity.x) < 0.01f) {
                pvars->drift_velocity.x = 0.0f;
            }
            pvars->drift_velocity.y = pvars->drift_velocity.y - pvars->drift_velocity.y * 0.09f;
            if (fabs_asm(pvars->drift_velocity.y) < 0.01f) {
                pvars->drift_velocity.y = 0.0f;
            }
            pvars->drift_velocity.z = pvars->drift_velocity.z - pvars->drift_velocity.z * 0.09f;
            if (fabs_asm(pvars->drift_velocity.z) < 0.01f) {
                pvars->drift_velocity.z = 0.0f;
            }
        }
        vec_add_ab(&pvars->drift_offset, &pvars->drift_offset, &pvars->drift_velocity);
        if (moby->position.z > pvars->position_z) {
            moby->position.z = pvars->position_z;
            if (0.0f < pvars->drift_offset.z) {
                pvars->drift_offset.z = 0.0f;
            }
        } else if (moby->position.z < pvars->scale) {
            if (hero.state == 0x31 && hero.vehicle_moby == moby) {
                pvars->drift_offset.z += 0.024f;
            }
        }
    } else {
        vec_sub_ab(&tmp, &moby->position, &vehicle_gravity_center);
        distance = vec_length(&tmp);
        vec_scale(&radial, &tmp, 1.0f / distance);
        if (distance < pvars->scale) {
            vec_scale(&t60, &radial, pvars->scale);
            vec_add_ab(&moby->position, &vehicle_gravity_center, &t60);
        } else if (pvars->position_z < distance) {
            vec_scale(&t60, &radial, pvars->position_z);
            vec_add_ab(&moby->position, &vehicle_gravity_center, &t60);
        }
        raycast_to_gravity_center_front(&t60, &moby->position, 0, moby, 3.0f);
        vec_scale(&tmp, &radial, 1.9f);
        vec_add_ab(&t60, &t60, &tmp);
        *(vu0_v4 *)&pvars->radial = radial;
        vehicle_align_to_up(moby);
        *(VehicleCollideBasis *)moby->matrix = *(VehicleCollideBasis *)&pvars->unk_2D0;
    }
    if (pvars->unk_3BC != 0) {
        tmp = *(vu0_v4 *)&pvars->drift_offset;
    } else {
        vec_rotate_by_matrix(&tmp, &pvars->drift_offset, &pvars->unk_2D0);
    }
    if (pvars->unk_3BC != 0) {
        moby->position.z += 0.5f;
    } else {
        vec_scale(&t80, &radial, 0.5f);
        vec_add_ab(&moby->position, &moby->position, &t80);
    }
    {
        vu0_q qv, qp, qt, qa, qr;
        __asm__("lqc2 %0, %1" : "=j"(qv) : "m"(tmp));
        __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(moby->position));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qt) : "j"(qp), "j"(qv));
        __asm__("lqc2 %0, %1" : "=j"(start) : "m"(moby->position));
        __asm__("sqc2 %1, %0" : "=m"(destination) : "j"(qt));
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(destination));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(start));
        __asm__("sqc2 %1, %0" : "=m"(movement) : "j"(qr));
    }
/* Sweep the sphere towards the destination; on a hit, remove the velocity into the surface. */
retry:
    hit_fraction = coll_sphere_cast(&moby->position, &destination, 0x84, 2.5f, moby);
    if (0.0f <= hit_fraction && hit_fraction < 1.0f) {
    collide:
        vec_set_length(&hit_normal, &coll_hit_normal_vehicle, 1.0f);
        vec_scale(&t90, &hit_normal, 0.008f);
        vec_add_ab(&moby->position, &moby->position, &t90);
        if (hit_fraction == 0.0f) {
            if (bounce_count == 0 || (bounce_count < 3 && 0.0f < vec3_dot(&prev_normal, &hit_normal))) {
                bounce_count++;
                second_pass = 0;
                prev_normal = hit_normal;
                goto retry;
            }
        }
        into_wall = vec3_dot(&movement, &hit_normal);
        vec_scale(&tmp, &hit_normal, into_wall * -1.01f);
        vec_add_ba(&pvars->drift_offset, &pvars->drift_offset, &tmp);
        vec_scale(&t10, &movement, hit_fraction);
        vec_add_ab(&moby->position, &moby->position, &t10);
        ret = 1;
        if (pvars->drift_offset.z < 0.0f) {
            pvars->drift_offset.z = 0.0f;
        }
        if (second_pass == 0) {
            vec_scale(&movement, &pvars->drift_offset, 1.0f - hit_fraction);
            vec_add_ba(&t90, &moby->position, &movement);
            hit_fraction = coll_sphere_cast(&moby->position, &t90, 0x84, 2.5f, moby);
            if (hit_fraction < 1.0f) {
                if (0.0f <= hit_fraction) {
                    second_pass = 1;
                    goto collide;
                }
            } else {
                vec_add_ab(&moby->position, &moby->position, &movement);
            }
        }
    } else {
        vec_add_ab(&moby->position, &moby->position, &movement);
    }
    for (j = 0; j < 4; j++) {
        s32 hit = 0;
        if (coll_sphere_push(&moby->position, 4, moby, 2.5f)) {
            *(vu0_v4 *)&moby->position = coll_resolved_position_vehicle;
            hit = 1;
        }
        if (func_L01_003FDCA0(&moby->position, 0, 2.5f)) {
            *(vu0_v4 *)&moby->position = coll_resolved_position_vehicle;
            hit = 1;
        }
        if (!hit) {
            break;
        }
    }
    if (pvars->unk_3BC != 0) {
        moby->position.z -= 0.5f;
    } else {
        vec_sub_ab(&moby->position, &moby->position, &t80);
    }
    if (moby->position.x < 10.0f) {
        moby->position.x = 10.0f;
    }
    if (1013.0f < moby->position.x) {
        moby->position.x = 1013.0f;
    }
    if (moby->position.y < 10.0f) {
        moby->position.y = 10.0f;
    }
    if (1013.0f < moby->position.y) {
        moby->position.y = 1013.0f;
    }
    if (moby->position.z < 10.0f) {
        moby->position.z = 10.0f;
    }
    if (1013.0f < moby->position.z) {
        moby->position.z = 1013.0f;
    }
    for (k = 0; k < 18; k++) {
        if (part_ids[k] != -1) {
            struct Moby *m = &vehicle_moby_instances[part_ids[k]];
            m->collision = 0;
        }
    }
    if (rider_blocked != 0 && moby->state != 5) {
        ((struct Moby *)hero_moby[0])->ray_coll = 0;
    }
    if (hooks != 0) {
        hooks->end();
    }
    pvars->position2_z = moby->position.z;
    *(vu0_v4 *)&pvars->start_position = *(vu0_v4 *)&moby->position;
    return ret;
}
/* localdecomp:end func_L18_00351908 */
