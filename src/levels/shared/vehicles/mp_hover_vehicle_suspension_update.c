#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"
#include "names/variants/levels/shared/vehicles/mp_hover_vehicle_suspension_update.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"
#include "structs/mp_widgets.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_network.h"
#include "structs/vehicles_types.h"
#include "structs/mp_match.h"
#include "structs/enemy.h"

/* localdecomp:start func_L39_0052DF20 */
#include "vu0.h"


extern void vec_scale(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 collision_hit_material(void);
extern void hero_clear_attacker_mp(u8 *);
extern void vehicle_guber_event_new(void *, u32, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern f32 vec_length(void *);
extern void vec4_transform(void *, void *, void *);
extern f32 approach_float(f32 *, f32, f32);

__asm__(".extern D_L39_00243F20, 16");
extern vu0_v4 world_up_mp __attribute__((section(".sdata")));
extern struct CollResult coll_result_0052DF20;
extern vu0_v4 coll_hit_normal;
extern f32 vehicle_type0_suspension_lengths[] __attribute__((section(".sdata")));
extern const f32 vehicle_type0_suspension_ground_offsets[] __attribute__((section(".sdata")));
extern const f32 vehicle_type0_suspension_air_offsets[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AB40, 4");
extern vu0_v4 vehicle_type0_suspension_points[] __attribute__((section(".sdata")));

/* Returns the body-space offset of suspension corner idx. */
static __inline__ vu0_v4 *wheel_offset_0052DF20(s32 corner) {
    return &vehicle_type0_suspension_points[corner];
}

/* Hover suspension: casts a ray down from each of the four corners and pushes and tilts the
   vehicle by how compressed each is. Water-like or deadly surface types eject the occupants, and
   certain moby classes underneath clear the record flag 0x800. */
void vehicle_type0_suspension(MpHoverVehicleSuspensionUpdateView *pvars) {
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 normal;
    vu0_v4 tmp;
    vu0_v4 gravity;
    vu0_v4 push;
    struct VehicleType0SuspensionRecord *vehicle;
    struct Moby *moby;
    s32 i;
    s32 was_boosting;
    s32 can_flag;
    s32 local;
    s32 airborne_corners;
    s32 surface;
    s32 class_id;
    f32 total_compression;
    f32 compression;
    f32 probe_value;
    f32 k;
    f32 compression_ratio;

    was_boosting = pvars->unk_713;
    can_flag = 1;
    vehicle = pvars->unk_6D0;
    total_compression = 0.0f;
    moby = vehicle->moby;
    local = ((s32)vehicle->unk_2F8 >> 2) & 1;
    vec_scale(&gravity, &world_up_mp, -0.002f);
    qzero(&normal);
    if (pvars->unk_7A8 != 0) {
        moby->position.z += pvars->unk_7A4;
        pvars->unk_7A8 = 0;
    }
    pvars->unk_713 = 0;
    vehicle->unk_300 = 1;
    if (local != 0) can_flag = 1;
    airborne_corners = 4;
    for (i = 0; i < 4; i++) {
        tmp = *wheel_offset_0052DF20(i);
        vec_rotate_by_matrix(&from, &tmp, moby->matrix);
        vec_add_ab(&from, &from, &moby->position);
        to = from;
        from.z += 1.5f;
        to.z -= vehicle_type0_suspension_lengths[i];
        if (coll_line(&from, &to, 0xC24, moby, 0) != 0) {
            surface = collision_hit_material();
            airborne_corners--;
            if (coll_result_0052DF20.moby != 0) {
                class_id = coll_result_0052DF20.moby->oclass;
            } else {
                class_id = -1;
            }
            if (class_id >= 0 && local != 0) {
                if (class_id == 0x1B23 || class_id == 0x19AF || class_id == 0x19B2 || class_id == 0x1A29) {
                    can_flag = 0;
                }
            }
            if (coll_result_0052DF20.moby == 0 || class_id != 0x10C4) {
                if (surface == 0xD || surface == 3 || surface == 0xB) {
                    if (0.0f < vehicle->unk_308) {
                        pvars->unk_710 |= 8;
                        if (moby->class_byte != 9 && moby->class_byte != 10) {
                            if (vehicle->ratchet_2D8 != 0) {
                                hero_clear_attacker_mp(vehicle->ratchet_2D8);
                            }
                            if (vehicle->ratchet_2DC != 0) {
                                hero_clear_attacker_mp(vehicle->ratchet_2DC);
                            }
                        }
                        if (local != 0) {
                            vehicle_guber_event_new(vehicle, -1, 0xE, -1);
                        }
                    }
                }
            }
            tmp = coll_hit_normal;
            vec_set_length(&normal, &tmp, 1.0f);
            if (normal.z < 0.707f) {
                continue;
            }
            if (pvars->unk_715 == 1 && pvars->unk_71A >= 0x26 && surface == 5) {
                pvars->unk_713 = 1;
            }
            vehicle->unk_300 = 0;
            vec_sub_ba(&tmp, &coll_result_0052DF20.pos, &from);
            compression = vec_length(&tmp) - 1.5f;
            if (compression < 0.0f) {
                moby->position.z -= compression;
                compression = 0.0f;
            }
            probe_value = vehicle_type0_suspension_ground_offsets[i] - compression;
            vec4_transform(&push, &normal, vehicle->unk_1B0);
            compression = vehicle_type0_suspension_lengths[i] - compression;
            compression_ratio = compression / vehicle_type0_suspension_lengths[i];
            k = compression * 0.025f;
            if (pvars->unk_713 != 0 && i >= 2 && pvars->unk_71A >= 0x26) {
                k *= 0.5f;
            }
            vec_scale(&tmp, &push, k);
            vec_add_ba(&pvars->unk_660[i], &pvars->unk_660[i], &tmp);
            vec_scale(&tmp, &world_up_mp, k * (compression_ratio * 0.275f * compression_ratio));
            vec_add_ab(&pvars->unk_6A0, &pvars->unk_6A0, &tmp);
            pvars->unk_6B0[i] = probe_value;
        } else {
            if (was_boosting == 0 || vehicle->unk_302 >= 9) {
                vec_add_ab(&pvars->unk_660[i], &pvars->unk_660[i], &gravity);
            }
            approach_float(&pvars->unk_6B0[i], vehicle_type0_suspension_air_offsets[i], 0.040000003f);
        }
        total_compression += vehicle_type0_suspension_lengths[i] - pvars->unk_6B0[i];
    }
    if (airborne_corners >= 2 && local != 0) {
        vehicle->unk_2F8 &= ~0x800;
    }
    if (was_boosting != 0 && vehicle->unk_300 != 0 && vehicle->unk_302 < 0x25) {
        pvars->unk_713 = 1;
    }
    if (pvars->unk_754 == 0) {
        pvars->unk_7A8 = 1;
        approach_float(&pvars->unk_7A4, (1.0f - total_compression * 0.25f / vehicle_type0_suspension_lengths[0]) * -0.8f, 0.040000003f);
        moby->position.z -= pvars->unk_7A4;
    }
    if (local != 0 && can_flag != 0) {
        vehicle->unk_2F8 |= 0x800;
    } else {
        vehicle->unk_2F8 &= ~0x800;
    }
}
/* localdecomp:end func_L39_0052DF20 */

/* localdecomp:start func_L39_0052E550 */
#include "vu0.h"


extern struct CollResult coll_result;
__asm__(".extern D_L39_0024AB90, 16");
extern vu0_v4 vehicle_type0_collision_corner_1 __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024ABA0, 16");
extern vu0_v4 vehicle_type0_collision_corner_2 __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024ABB0, 16");
extern vu0_v4 vehicle_type0_collision_corner_3 __attribute__((section(".sdata")));
__asm__(".extern D_L39_00242930, 16");
extern vu0_v4 zero_vector __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AB80, 8");
extern vu0_v4 vehicle_type0_collision_corners[] __attribute__((section(".sdata")));

extern f32 vec3_dot(void *, void *);
extern f32 coll_sphere_cast(void *, void *, f32, s32, void *);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void damage_queue_add(void *, void *, s32, void *, void *, f32);
extern u8 *moby_get_guber(void *);
extern s32 moby_is_class_type_9_mp(void *);
extern struct DamageRecord *moby_damage_record(void *);



/* Collides one corner of the vehicle with the world: sweeps a sphere along its velocity, damages
   or notifies what it hits, slides the velocity off the surface and adds the impact to that
   corner's push. Returns 1 if it touched something. */
s32 vehicle_type0_corner_collide(struct Moby *moby, vu0_v4 *pos, vu0_v4 *velocity, vu0_v4 *hit_point, s32 *hit_flag, s32 corner, vu0_v4 *corner_pos, f32 max_speed, f32 unused, f32 radius) {
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 sweep_end;
    vu0_v4 d;
    vu0_v4 normal;
    vu0_v4 v50;
    vu0_v4 v60;
    struct VehicleType0Vars *pvars;
    struct VehicleType0Record2 *vehicle;
    u8 *guber;
    struct DamageRecord *record;
    s32 touched;
    s32 second_pass;
    s32 pushed_other;
    f32 t;
    f32 side_dot;
    f32 forward_dot;
    f32 up_dot;
    f32 into_surface;
    f32 speed;
    s32 kind;

    pvars = moby->pvar;
    vehicle = pvars->vehicle;
    vec_rotate_by_matrix(&d, &vehicle_type0_collision_corners[corner], moby->matrix);
    vec_add_ba(&b, &d, &moby->position);
    *corner_pos = b;
    vec_add_ab(&d, &b, velocity);
    *hit_flag = 0;
    a = *velocity;
    touched = 0;
    second_pass = 0;
    kind = 0;
    pushed_other = 0;
    vec_add_ab(&sweep_end, &b, &a);
    t = coll_sphere_cast(&b, &sweep_end, 1.0f, 0x84, moby);
    if (t <= 0.0f) {
        if (coll_sphere_push(&b, 4, moby, 1.0f) != 0) {
            vec_sub_ab(&d, &coll_result.corrected, &b);
            vec_add_ab(pos, pos, &d);
        }
    } else if (t < 1.0f) {
/* Sweep again once with the deflected velocity. */
retry_hit:
        {
            touched = 1;
            *(vu0_q *)hit_point = *(vu0_q *)&coll_result.pos;
            pvars->unk_714 = 1;
            if ((u8 *)coll_result.moby != 0) {
                guber = moby_get_guber((u8 *)coll_result.moby);
                if (guber != 0 && (guber[3] & 0xF) == 2) {
                    if (((struct Moby *)coll_result.moby)->oclass == 0x109F || ((struct Moby *)coll_result.moby)->oclass == 0x109D) {
                        record = moby_damage_record((u8 *)coll_result.moby);
                        if (record != 0) {
                            damage_queue_add((u8 *)coll_result.moby, 0, 0x10000, &moby->position, vehicle->push, record->max_health);
                            pushed_other = 1;
                        }
                    }
                } else if (moby_is_class_type_9_mp((u8 *)coll_result.moby) != 0) {
                    damage_queue_add((u8 *)coll_result.moby, moby, 0x10000, &coll_result.pos, &zero_vector, 5.0f);
                    pushed_other = 1;
                }
                coll_result.normal.z = 0.0f;
            }
            if (0.0f < coll_result.normal.z) {
                coll_result.normal.z = 0.0f;
            }
            vec_set_length(&normal, &coll_result.normal, 1.0f);
            side_dot = vec3_dot(&normal, moby->matrix);
            forward_dot = vec3_dot(&normal, &moby->matrix[1]);
            up_dot = vec3_dot(&normal, &moby->matrix[2]);
            if (corner == 0) {
                if (side_dot < 0.0f && 0.0f < forward_dot && moby->matrix[2].z < 0.707f) {
                    vec_scale(&normal, moby->matrix, -1.0f);
                } else if (0.0f < side_dot && forward_dot < 0.0f) {
                    vec_scale(&normal, &moby->matrix[1], -1.0f);
                } else if (0.5f < up_dot && 0.0f < forward_dot) {
                    normal = moby->matrix[2];
                }
            } else if (corner == 2) {
                if (0.0f < side_dot && 0.0f < forward_dot) {
                    vec_scale(&normal, moby->matrix, 1.0f);
                } else if (side_dot < 0.0f && forward_dot < 0.0f) {
                    vec_scale(&normal, &moby->matrix[1], -1.0f);
                } else if (0.5f < up_dot && 0.0f < forward_dot) {
                    normal = moby->matrix[2];
                }
            } else if (corner == 1) {
                if (side_dot < 0.0f && forward_dot < 0.0f && moby->matrix[2].z < 0.707f) {
                    vec_scale(&normal, moby->matrix, -1.0f);
                } else if (0.0f < side_dot && 0.0f < forward_dot) {
                    vec_scale(&normal, &moby->matrix[1], 1.0f);
                } else if (0.5f < up_dot && forward_dot < 0.0f) {
                    normal = moby->matrix[2];
                }
            } else if (corner == 3) {
                if (0.0f < side_dot && forward_dot < 0.0f) {
                    vec_scale(&normal, moby->matrix, 1.0f);
                } else if (side_dot < 0.0f && 0.0f < forward_dot) {
                    vec_scale(&normal, &moby->matrix[1], 1.0f);
                } else if (0.5f < up_dot && forward_dot < 0.0f) {
                    normal = moby->matrix[2];
                }
            }
            into_surface = vec3_dot(&a, &normal) * -1.01f;
            vec_scale(&sweep_end, &a, t);
            vec_add_ba(&b, &b, &sweep_end);
            vec_scale(&d, &normal, into_surface * (1.0f - t));
            vec_add_ba(pos, pos, &d);
            vec_scale(&d, &normal, into_surface);
            if (pushed_other == 0) {
                vec_add_ab(velocity, velocity, &d);
            }
            if (kind == 12) {
                if (0.0f < velocity->z) {
                    velocity->z = 0.0f;
                }
            }
            speed = vec_length(velocity);
            if (max_speed < speed) {
                vec_scale(velocity, velocity, max_speed / speed);
                speed = max_speed;
            } else if (speed < max_speed) {
                max_speed = speed;
            }
            if (0.0f < vehicle->speed) {
                vehicle->speed = speed;
            } else if (speed < max_speed) {
                vehicle->speed = -speed;
            }
            vec4_transform(&d, &normal, vehicle->unk_1B0);
            vec_scale(&d, &d, speed * 0.01f);
            vec_add_ba((u8 *)&pvars->unk_658[8] + corner * 16, (u8 *)&pvars->unk_658[8] + corner * 16, &d);
            if (second_pass == 0) {
                vec_scale(&a, velocity, 1.0f - t);
                vec_add_ab(&sweep_end, &b, &a);
                t = coll_sphere_cast(&b, &sweep_end, radius, 0x84, moby);
                if (t < 1.0f && 0.0f <= t) {
                    second_pass = 1;
                    goto retry_hit;
                }
            }
        }
    }
    v60 = b;
    switch (corner) {
    case 0:
        vec_rotate_by_matrix(&d, &vehicle_type0_collision_corner_3, moby->matrix);
        break;
    case 1:
        vec_rotate_by_matrix(&d, &vehicle_type0_collision_corner_2, moby->matrix);
        break;
    case 2:
        vec_rotate_by_matrix(&d, &vehicle_type0_collision_corner_1, moby->matrix);
        break;
    case 3:
        vec_rotate_by_matrix(&d, vehicle_type0_collision_corners, moby->matrix);
        break;
    }
    vec_add_ab(&v50, &d, &moby->position);
    t = coll_sphere_cast(&v50, &v60, 1.0f, 0x84, moby);
    if (0.0f < t) {
        vec_sub_ba(&d, &v50, &v60);
        vec_scale(&d, &d, 1.0f - t);
        vec_add_ba(pos, pos, &d);
    }
    return touched;
}
/* localdecomp:end func_L39_0052E550 */

/* localdecomp:start func_L39_0052EE60 */
#include "vu0.h"

extern struct MpMatchSettings *mp_match_settings_ptr;
extern struct Moby *mp_moby_instances;
extern s32 current_level_mp;
extern u8 *coll_query_moby_list[];
extern struct MpNetworkState mp_network_state;
__asm__(".extern D_L39_0024AB80, 8");
__asm__(".extern D_L39_00243F20, 16");
__asm__(".extern D_L39_0024AB40, 4");
__asm__(".extern D_L39_0024ABC0, 8");
extern vu0_v4 vehicle_type0_center_of_mass __attribute__((section(".sdata")));

extern void matrix_transpose_rotation(void *, void *);
extern f32 angle_sub(f32, f32);
extern f32 angle_add(f32, f32);
extern s32 timer_tick_short(void *);
extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);
extern f32 quad_ease_out(f32);
extern f32 lerp(f32, f32, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 angle_spring(void *, f32, void *, f32, f32, f32, s32);
extern void dir_from_angles(void *, f32, f32, f32);
extern s32 func_L01_0040E728(void *, void *, f32);
extern void clamp_vector_length(void *, void *, f32);
extern s32 ball_damage(void *, s32, f32, void *, s32);
extern f32 vec_distance_squared(void *, void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 vehicle_type0_corner_collide(struct Moby *, vu0_v4 *, vu0_v4 *, vu0_v4 *, s32 *, s32, vu0_v4 *, f32, f32, f32);
extern void vehicle_remove_driver(void *, void *, s32);
extern void hero_die_mp(void *, s32);
extern void vehicle_remove_gunner(void *, void *, s32);
extern void vehicle_type0_suspension(MpHoverVehicleSuspensionUpdateView *);
extern void vec3_cross(void *, void *, void *);
extern void vehicle_check_fallen(void *, f32);


typedef void (*Fn_0052EE60)(void *, s32, s32, s32, s32);

/* Clears a vector. */
static __inline__ void vzero_0052EE60(vu0_v4 *vec) {
    qzero(vec);
}

typedef s32 (*Probe_0052EE60)(u8 *, vu0_v4 *, vu0_v4 *, vu0_v4 *, f32, f32, s32 *, f32, s32, vu0_v4 *);


/* Drives the vehicle for one frame: reads the driver's pad, springs speed and yaw by the
   handling table, applies boost and gravity, collides the four corners, wrecks the vehicle and
   ejects the occupants if a moved corner has level collision between it and the body, runs the
   suspension, tilts the body and moves the occupants and network state with it. */
void vehicle_type0_drive(struct Moby *moby) {
    vu0_v4 v0;
    vu0_v4 v10;
    vu0_v4 oldpos;
    vu0_v4 v30;
    vu0_v4 steer_input;
    u8 *touched_mobys[12];
    vu0_v4 push_velocity;
    vu0_v4 corner_pos[4];
    f32 tmp;
    s32 out;
    struct Moby *body;
    MpHoverVehiclePhysicsUpdateVehicleType0Vars *pvars;
    VehicleType0Record *vehicle;
    VehicleType0Handling *handling;
    VehicleType0Rider *driver;
    VehicleType0Pad *pad;
    VehicleType0Rider *passenger = 0;
    struct Moby *e = 0;
    u8 *r = 0;
    u8 *moby_base = 0;
    f32 *driver_yaw;
    s32 reversing;
    s32 touched_count = 0;
    s32 attached_active;
    s32 i = 0;
    s32 j = 0;
    s32 nearby_count = 0;
    s32 k = 0;
    s16 id = 0;
    f32 old_yaw;
    f32 speed = 0.0f;
    f32 speed_ratio = 0.0f;
    f32 top_speed = 0.0f;
    f32 a = 0.0f;
    f32 b = 0.0f;
    f32 turn_rate = 0.0f;
    f32 turn_scale = 0.0f;

    body = (struct Moby *)moby;
    reversing = 0;
    pad = 0;
    driver_yaw = 0;
    pvars = body->pvar;
    old_yaw = body->rotation.z;
    vehicle = pvars->c;
    attached_active = 1;
    driver = vehicle->driver;
    out = 0;
    if (pvars->s == 0) {
        return;
    }
    handling = pvars->s;
    if (body->class_byte == 0xB && (pvars->unk_710 & 8)) {
        return;
    }
    if (driver != 0 && driver->unk_1A14 == 0 && driver->unk_2558 != 0 && !(driver->unk_2558->unk_1AC & 4)) {
        driver = 0;
    }
    if (mp_match_settings_ptr != 0 && mp_match_settings_ptr->options.nodes == 0) {
        attached_active = 0;
    }
    if (attached_active) {
        moby_base = (u8 *)mp_moby_instances;
        for (i = 0; i < 7; i++) {
            if (pvars->unk_7B4[i] != -1) {
                e = moby_base + (pvars->unk_7B4[i] << 8);
                e->collision = e->pclass->collision;
            }
        }
    }
    if (driver != 0) {
        driver_yaw = &driver->yaw;
        pad = driver->m;
        if (driver->unk_320 > 0) {
            vzero_0052EE60(&steer_input);
            a = 0.0f;
            driver = 0;
        } else {
            steer_input = driver->vel;
            a = driver->unk_2468;
        }
    } else {
        a = 0.0f;
        vzero_0052EE60(&steer_input);
    }
    matrix_transpose_rotation(&vehicle->unk_1B0, body->matrix);
    if (vehicle->speed < 0.0f) {
        reversing = 1;
    }
    oldpos = body->position;
    for (i = 0; i < 4; i++) {
        vzero_0052EE60(&pvars->unk_660[i]);
    }
    top_speed = handling->top_speed;
    if (driver != 0) {
        old_yaw = *driver_yaw;
        tmp = steer_input.x * a * handling->unk_18;
        if (vehicle->unk_300) {
            tmp = tmp * 0.15f;
        }
        if (reversing) {
            *driver_yaw = angle_sub(body->rotation.z, tmp * 0.017453292f * 0.020000001f);
        } else {
            *driver_yaw = angle_add(body->rotation.z, tmp * 0.017453292f * 0.020000001f);
        }
        if ((pad->held & 0x40) && !(pvars->unk_710 & 8)) {
            pvars->unk_78C += 1;
            a = handling->forward_gain;
            b = handling->forward_damping;
            if (current_level_mp == 0x15CC || current_level_mp == 0xBC2 || current_level_mp == 0x18) {
                if ((pad->held & 4) || (pvars->unk_710 & 2)) {
                    if (timer_tick_short(&pvars->timer) != 0) {
                        pvars->unk_710 &= ~2;
                    }
                    a = a + a;
                    top_speed = handling->boost_top_speed;
                }
            }
            if (pad->held & 4) {
                top_speed = top_speed * 0.8f;
            }
            if (pvars->unk_713) {
                a = 0.12f;
                b = 0.1f;
                top_speed = 23.5f;
            }
            game_spring(&vehicle->speed, &pvars->speed_rate, top_speed * 0.020000001f, a * 1.44f, b * 1.44f, handling->forward_cap * 0.00040000002f);
        } else {
            pvars->unk_78C -= 2;
        }
        if (!(pvars->unk_710 & 1) && (pad->held & 4) && 0.05f < fabs_asm(steer_input.x)) {
            pvars->unk_710 |= 1;
            pvars->rotation_z = body->rotation.z;
            pvars->slide_frames = 0;
        }
        if ((((pad->held & 0x80) && !(pvars->unk_710 & 8)) || ((pvars->unk_710 & 8) && 0.0f < vehicle->speed)) && vehicle->unk_300 == 0) {
            if (vehicle->speed <= 0.0f) {
                game_spring(&vehicle->speed, &pvars->speed_rate, handling->reverse_top_speed * 0.020000001f, handling->reverse_gain * 1.44f, handling->reverse_damping * 1.44f, handling->reverse_cap * 0.00040000002f);
            } else if ((pad->held & 0x40) && !(pvars->unk_710 & 8)) {
                game_spring(&vehicle->speed, &pvars->speed_rate, handling->top_speed * 0.6f * 0.020000001f, handling->forward_gain * 1.44f, handling->forward_damping * 1.44f, handling->forward_cap * 0.00040000002f);
            } else {
                game_spring(&vehicle->speed, &pvars->speed_rate, 0.0f, handling->brake_gain * 1.44f, handling->brake_damping * 1.44f, handling->brake_cap * 0.00040000002f);
            }
        }
        if (!(pad->held & 0xC0)) {
            game_spring(&vehicle->speed, &pvars->speed_rate, 0.0f, handling->coast_gain * 1.44f, handling->coast_damping * 1.44f, handling->coast_cap * 0.00040000002f);
        }
    } else if (vehicle->unk_300 == 0) {
        game_spring(&vehicle->speed, &pvars->speed_rate, 0.0f, handling->brake_gain * 1.44f, handling->brake_damping * 1.44f, handling->brake_cap * 0.00040000002f);
    }
    if (vehicle->speed < 0.0f) {
        reversing = 1;
        speed = -vehicle->speed;
    } else {
        speed = vehicle->speed;
    }
    if ((reversing == 0 && vehicle->speed < 0.0015f) || (driver == 0 && fabs_asm(vehicle->speed) < 0.0025f)) {
        speed = 0.0f;
        vehicle->speed = speed;
    }
    speed_ratio = speed / (top_speed * 0.020000001f);
    if (1.0f < speed_ratio) {
        speed_ratio = 1.0f;
    }
    if (driver == 0) {
        a = handling->grip;
    } else if (vehicle->unk_300) {
        a = handling->slide_grip;
    } else {
        tmp = quad_ease_out(fabs_asm(steer_input.x));
        if (pvars->unk_710 & 1) {
            pvars->slide_frames += 1;
            a = lerp(handling->grip, handling->slide_grip, tmp);
        } else if (pvars->air_frames < 0x11 && pvars->unk_700 < handling->target) {
            a = handling->unk_7C;
        } else if (0.5f < speed_ratio) {
            a = lerp(handling->grip, handling->unk_78, tmp);
        } else {
            a = handling->grip;
        }
    }
    tmp = angle_between(body->rotation.z, fast_atan2(vehicle->vel.x, vehicle->vel.y));
    if (a < pvars->grip) {
        approach_float(&pvars->grip, a, pvars->unk_700 * 5.0f * 1.44f);
    } else {
        approach_float(&pvars->grip, a, pvars->unk_700 * 1.44f);
    }
    a = handling->unk_1C * 1.44f;
    b = handling->unk_20 * 1.44f;
    if ((pvars->unk_710 & 1) && 17.0f < (f32)pvars->slide_frames) {
        if (vehicle->counter >= 0x16 || speed_ratio < 0.5f || handling->grip * 0.15f <= pvars->grip) {
            tmp = angle_between(body->rotation.z, pvars->rotation_z);
            pvars->unk_710 &= ~1;
            if (pvars->slide_frames >= 9 && 0.43633232f < tmp) {
                pvars->unk_710 |= 2;
                pvars->timer = 0x19;
            }
        }
    }
    turn_rate = lerp(handling->unk_04 * 0.017453292f * 0.020000001f, handling->unk_00 * 0.017453292f * 0.020000001f, speed_ratio);
    turn_scale = (1.0f - speed_ratio) + 1.0f;
    if (1.9f < turn_scale) {
        turn_scale = 1.9f;
    }
    a = a * turn_scale;
    if (reversing) {
        a = a * 0.5f;
        turn_rate = turn_rate * 0.5f;
    }
    if (speed < handling->full_turn_speed * 0.020000001f) {
        tmp = speed / (handling->full_turn_speed * 0.020000001f);

        if (pvars->unk_714) {
            if (tmp < 0.7f) {
                tmp = 0.7f;
            }
        } else {
            if (tmp < 0.25f) {
                tmp = 0.25f;
            }
        }
        tmp = tmp * tmp;
        turn_rate = turn_rate * tmp;
    }
    if (pvars->unk_710 & 1) {
        a = a * 1.15f;
        turn_rate = turn_rate * 1.15f;
    }
    if (turn_rate < 0.00034906587f) {
        turn_rate = 0.00034906587f;
    }
    approach_float(&pvars->damping, turn_rate, 0.0069813174f);
    if (driver != 0) {
        if (vehicle->unk_300) {
            if (old_yaw == *driver_yaw) {
                vehicle->angle -= vehicle->angle * 0.020000001f;
                if (fabs_asm(vehicle->angle) < 0.001f) {
                    vehicle->angle = 0.0f;
                }
                body->rotation.z = angle_add(body->rotation.z, vehicle->angle);
            } else {
                tmp = vehicle->angle;
                angle_spring(&body->rotation.z, *driver_yaw, &tmp, a, b, pvars->damping, 0);
                if (tmp != 0.0f) {
                    vehicle->angle = tmp;
                }
            }
        } else {
            angle_spring(&body->rotation.z, *driver_yaw, &vehicle->angle, a, b, pvars->damping, 0);
        }
    } else {
        vehicle->angle -= vehicle->angle * 0.020000001f;
        if (fabs_asm(vehicle->angle) < 0.005f) {
            vehicle->angle = 0.0f;
        }
        body->rotation.z = angle_add(body->rotation.z, vehicle->angle);
    }
    vec_sub_ab(&vehicle->vel, &vehicle->vel, &pvars->push_x);
    tmp = 0.0f;
    if (vehicle->unk_300) {
        a = fast_atan2(vehicle->vel.x, vehicle->vel.y);
    } else {
        tmp = -body->rotation.y;
        if (reversing) {
            a = angle_add(body->rotation.z, 3.1415927f);
        } else {
            a = body->rotation.z;
        }
    }
    dir_from_angles(&v0, speed, a, tmp);
    vec_scale(&v0, &v0, pvars->grip);
    vec_add_ab(&vehicle->vel, &vehicle->vel, &v0);
    if (vehicle->unk_300) {
        a = 9.0f;
        if (pvars->unk_713 == 0) {
            a = handling->unk_24;
        }
        vehicle->vel.z -= a * 0.00040000002f;
        func_L01_0040E728(&vehicle->vel, &vehicle->vel, speed);
    } else {
        vehicle->vel.z -= handling->gravity * 0.00040000002f;
        if (vehicle->vel.z < handling->gravity * -3.0f * 0.020000001f) {
            vehicle->vel.z = handling->gravity * -3.0f * 0.020000001f;
        }
        clamp_vector_length(&vehicle->vel, &vehicle->vel, speed);
    }
    pvars->vel = vehicle->vel;
    pvars->push_x -= pvars->push_x * 0.07000001f;
    if (fabs_asm(pvars->push_x) < 0.001f) {
        pvars->push_x = 0.0f;
    }
    pvars->push_y -= pvars->push_y * 0.07000001f;
    if (fabs_asm(pvars->push_y) < 0.001f) {
        pvars->push_y = 0.0f;
    }
    pvars->push_z -= pvars->push_z * 0.07000001f;
    if (fabs_asm(pvars->push_z) < 0.001f) {
        pvars->push_z = 0.0f;
    }
    vec_add_ab(&vehicle->vel, &vehicle->vel, &pvars->push_x);
    nearby_count = ball_damage(&body->position, 0, 4.0f, moby, 0);
    touched_count = 0;
    for (i = 0; i < nearby_count; i++) {
        if (moby_is_class_type_9_mp(coll_query_moby_list[i]) != 0) {
            if (vec_distance_squared(coll_query_moby_list[i] + 0x10, &body->position) < 4.0f) {
                push_velocity.x = fast_cos(body->rotation.z) * 0.2f;
                push_velocity.y = fast_sin(body->rotation.z) * 0.2f;
                push_velocity.z = 0.0f;
                damage_queue_add(coll_query_moby_list[i], moby, 0x10000, &body->position, &push_velocity, 1.0f);
            }
        } else {
            r = moby_get_guber(coll_query_moby_list[i]);
            if (r != 0) {
                id = ((struct Moby *)coll_query_moby_list[i])->oclass;
                k = r[3] & 0xF;
                if (id == 0x107E || k == 0 || (k == 2 && id != 0x109F && id != 0x109D)) {
                    ((struct Moby *)coll_query_moby_list[i])->collision = 0;
                    touched_mobys[touched_count++] = coll_query_moby_list[i];
                }
            }
        }
    }
    pvars->unk_714 = 0;
    pvars->unk_7AF = 0;
    pvars->unk_7AF |= ((Probe_0052EE60)vehicle_type0_corner_collide)(moby, &body->position, &vehicle->vel, &v10, fabs_asm(vehicle->speed), 0.2f, &out, 1.5f, 0, &corner_pos[0]);
    pvars->unk_7AF |= ((Probe_0052EE60)vehicle_type0_corner_collide)(moby, &body->position, &vehicle->vel, &v10, fabs_asm(vehicle->speed), 0.2f, &out, 1.5f, 1, &corner_pos[1]) << 1;
    pvars->unk_7AF |= ((Probe_0052EE60)vehicle_type0_corner_collide)(moby, &body->position, &vehicle->vel, &v10, fabs_asm(vehicle->speed), 0.2f, &out, 1.5f, 2, &corner_pos[2]) << 2;
    pvars->unk_7AF |= ((Probe_0052EE60)vehicle_type0_corner_collide)(moby, &body->position, &vehicle->vel, &v10, fabs_asm(vehicle->speed), 0.2f, &out, 1.5f, 3, &corner_pos[3]) << 3;
    vec_add_ab(&body->position, &body->position, &vehicle->vel);
    for (j = 0; j < 4; j++) {
        vec_rotate_by_matrix(&v0, &vehicle_type0_collision_corners[j], body->matrix);
        vec_add_ab(&v0, &v0, &body->position);
        if (coll_line(&corner_pos[j], &v0, 2, moby, 0) != 0) {
            if ((u8 *)coll_result.moby == 0) {
                vehicle->unk_308 = 0;
                vehicle_guber_event_new(vehicle, 0xFFFFFFFF, 6, mp_network_state.host_client);
                if (driver != 0) {
                    if (!(vehicle->unk_2F8 & 0x4000000)) {
                        (*(Fn_0052EE60 *)&((struct MpWidgetMethods *)driver->vt)->get_size)(driver, 0x76, 0, 0, 0);
                        driver->unk_1A0A = 1;
                    }
                    vehicle_remove_driver(vehicle, driver, 0);
                    if (!(vehicle->unk_2F8 & 0x4000000)) {
                        hero_die_mp(driver, 1);
                        driver->unk_1A0A = 1;
                    }
                }
                if (vehicle->u != 0) {
                    passenger = vehicle->u;
                    if (!(vehicle->unk_2F8 & 0x4000000)) {
                        (*(Fn_0052EE60 *)&((struct MpWidgetMethods *)passenger->vt)->get_size)(passenger, 0x76, 0, 0, 0);
                        passenger->unk_1A0A = 1;
                    }
                    vehicle_remove_gunner(vehicle, passenger, 0);
                    if (!(vehicle->unk_2F8 & 0x4000000)) {
                        hero_die_mp(passenger, 1);
                        passenger->unk_1A0A = 1;
                    }
                }
            }
            break;
        }
    }
    vehicle_type0_suspension((MpHoverVehicleSuspensionUpdateView *)pvars);
    for (i = 0; i < touched_count; i++) {
        ((struct Moby *)touched_mobys[i])->collision = ((struct MobyClass *)((struct Moby *)touched_mobys[i])->pclass)->collision;
    }
    if (vehicle->unk_300) {
        if (!reversing) {
            vec_scale(&v0, &world_up_mp, -0.0015f);
            vec_add_ba(&pvars->unk_660[0], &pvars->unk_660[0], &v0);
            vec_add_ab(&pvars->unk_660[1], &pvars->unk_660[1], &v0);
        }
        vehicle->counter += 1;
        if (vehicle->counter >= 0x12) {
            pvars->air_frames = 0;
        }
    } else {
        pvars->air_frames += 1;
        if (pvars->air_frames > 1000) {
            pvars->air_frames = 1000;
        }
        if (vehicle->counter >= 0x1A) {
            pvars->unk_700 = handling->unk_84;
        }
        approach_float(&pvars->unk_700, handling->target, handling->unk_88 * 0.020000001f);
        vehicle->counter = 0;
        pvars->position_z = body->position.z;
    }
    for (i = 0; i < 4; i++) {
        vec_sub_ba(&v0, &vehicle_type0_suspension_points[i], &vehicle_type0_center_of_mass);
        vec3_cross(&v30, &pvars->unk_660[i], &v0);
        pvars->tilt_x = angle_add(pvars->tilt_x, v30.x);
        pvars->tilt_y = angle_add(pvars->tilt_y, v30.y);
        pvars->tilt_z = angle_add(pvars->tilt_z, v30.z);
    }
    pvars->tilt_x -= pvars->tilt_x * 0.40000004f;
    if (fabs_asm(pvars->tilt_x) < 0.0005f) {
        pvars->tilt_x = 0.0f;
    }
    pvars->tilt_y -= pvars->tilt_y * 0.40000004f;
    if (fabs_asm(pvars->tilt_y) < 0.0005f) {
        pvars->tilt_y = 0.0f;
    }
    pvars->tilt_z -= pvars->tilt_z * 0.20000002f;
    if (fabs_asm(pvars->tilt_z) < 0.0005f) {
        pvars->tilt_z = 0.0f;
    }
    body->rotation.x = angle_add(body->rotation.x, pvars->tilt_x);
    if (0.9f < fabs_asm(body->rotation.x)) {
        if (body->rotation.x < -0.9f) {
            body->rotation.x = -0.9f;
            if (pvars->tilt_x < 0.0f) {
                pvars->tilt_x = 0.0f;
            }
        } else if (0.9f < body->rotation.x) {
            body->rotation.x = 0.9f;
            if (0.0f < pvars->tilt_x) {
                pvars->tilt_x = 0.0f;
            }
        }
    }
    body->rotation.y = angle_add(body->rotation.y, pvars->tilt_y);
    if (0.9f < fabs_asm(body->rotation.y)) {
        if (body->rotation.y < -0.9f) {
            body->rotation.y = -0.9f;
            if (pvars->tilt_y < 0.0f) {
                pvars->tilt_y = 0.0f;
            }
        } else if (0.9f < body->rotation.y) {
            body->rotation.y = 0.9f;
            if (0.0f < pvars->tilt_y) {
                pvars->tilt_y = 0.0f;
            }
        }
    }
    body->rotation.z = angle_add(body->rotation.z, pvars->tilt_z);
    if (driver != 0) {
        ((VehicleType0RiderUnk2524 *)driver->unk_2524)->unk_10 = *(vu0_q *)&body->position;
        ((VehicleType0RiderUnk2524 *)driver->unk_2524)->unk_F0 = *(vu0_q *)&body->rotation;
    }
    if (vehicle->u != 0) {
        ((VehicleType0RiderUnk2524 *)vehicle->u->unk_2524)->unk_10 = *(vu0_q *)&body->position;
        ((VehicleType0RiderUnk2524 *)vehicle->u->unk_2524)->unk_F0 = *(vu0_q *)&body->rotation;
    }
    vehicle_check_fallen(vehicle, 50.0f);
    if (vehicle->unk_2F8 & 4) {
        if (driver != 0 && driver->unk_1A14) {
            driver->position_x = body->position.x;
            driver->position_y = body->position.y;
            driver->position_z = body->position.z;
        }
        if (vehicle->u != 0 && vehicle->u->unk_1A14) {
            vehicle->u->position_x = body->position.x;
            vehicle->u->position_y = body->position.y;
            vehicle->u->position_z = body->position.z;
        }
        *(vu0_q *)&vehicle->position = *(vu0_q *)&body->position;
        *(vu0_q *)&vehicle->unk_240 = *(vu0_q *)&body->rotation;
    }
    *(vu0_q *)&vehicle->position2 = *(vu0_q *)&body->position;
    *(vu0_q *)&vehicle->unk_260 = *(vu0_q *)&body->rotation;
    if (attached_active) {
        for (i = 0; i < 7; i++) {
            if (pvars->unk_7B4[i] != -1) {

                ((struct Moby *)((u8 *)mp_moby_instances + (pvars->unk_7B4[i] << 8)))->collision = 0;
            }
        }
    }
}
/* localdecomp:end func_L39_0052EE60 */

/* localdecomp:start func_L39_00530490 */
#include "vu0.h"


extern void StepAngleTowardTarget(void *, s32, f32, f32);
extern void vehicle_type0_drive(struct Moby *);

/* Moves a vehicle that is not being simulated from local input: eases it towards the driver's or
   the received position and yaw, snapping to the received state when record flag 2 is set and
   running the normal drive otherwise. */
void vehicle_type0_drive_remote(struct Moby *moby) {
    vu0_v4 offset;
    struct VehicleType0Vars *pvars;
    struct VehicleType0DriveHandling *handling;
    struct VehicleType0Record2 *vehicle;
    struct VehicleRecord *driver;
    f32 distance;
    f32 pull;
    f32 turn_speed;
    f32 yaw_diff;

    pvars = moby->pvar;
    handling = pvars->unk_720;
    vehicle = pvars->vehicle;
    if (handling == 0) {
        return;
    }
    if (moby->class_byte == 0xB && (pvars->unk_710 & 8)) {
        return;
    }
    if (!(vehicle->unk_2F8 & 2)) {
        driver = vehicle->driver;
        if (driver != 0 && driver->unk_1A14 == 0 && (((struct VehicleType0DriveRemoteRecord *)driver->unk_2558)->unk_1AC & 4)) {
            vec_sub_ab(&offset, &driver->unk_4D30, &moby->position);
            distance = vec_length(&offset);
            pull = 0.0f;
            if (distance < 1.5f) {
                pull = 1.0f;
            } else if (distance < 3.0f) {
                pull = 1.75f;
            } else if (distance < 5.0f) {
                pull = 2.5f;
            }
            if (0.0f < pull) {
                vec_scale(&offset, &offset, pull / 10.0f);
            }
            vec_add_ab(&moby->position, &moby->position, &offset);
            yaw_diff = angle_between(moby->rotation.z, vehicle->target);
            turn_speed = 10.0f;
            if (0.7853982f < yaw_diff) {
                turn_speed = 120.0f;
            }
            StepAngleTowardTarget(&moby->rotation.z, 0, driver->target, turn_speed * 0.017453292f * 0.020000001f);
        } else {
            vec_sub_ba(&offset, &vehicle->unk_1F0, &moby->position);
            vec_scale(&offset, &offset, 0.1f);
            vec_add_ab(&moby->position, &moby->position, &offset);
            yaw_diff = angle_between(moby->rotation.z, vehicle->target);
            turn_speed = 10.0f;
            if (0.7853982f < yaw_diff) {
                turn_speed = 120.0f;
            }
            StepAngleTowardTarget(&moby->rotation.z, 0, vehicle->target, turn_speed * 0.017453292f * 0.020000001f);
        }
    }
    if (vehicle->unk_2F8 & 2) {
        *(vu0_q *)&moby->position = *(vu0_q *)&vehicle->position;
        angle_spring(&moby->rotation, vehicle->rate_200, pvars->unk_650, handling->target * 1.44f, handling->unk_20 * 1.44f, handling->unk_04 * 0.020000001f, 0);
        angle_spring(&moby->rotation.y, vehicle->rate_204, pvars->unk_654, handling->target * 1.44f, handling->unk_20 * 1.44f, handling->unk_04 * 0.020000001f, 0);
        angle_spring(&moby->rotation.z, vehicle->target, pvars->unk_658, handling->target * 1.44f, handling->unk_20 * 1.44f, handling->unk_04 * 0.020000001f, 0);
    } else {
        vehicle_type0_drive(moby);
    }
}
/* localdecomp:end func_L39_00530490 */
