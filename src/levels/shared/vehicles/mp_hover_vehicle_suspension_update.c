#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"
#include "names/variants/levels/shared/vehicles/mp_hover_vehicle_suspension_update.h"

/* localdecomp:start func_L39_0052DF20 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x660];
    vu0_v4 v660[4];
    vu0_v4 v6A0;
    f32 f6B0[4];
    u8 pad6C0[0x10];
    u8 *f6D0;
    u8 pad6D4[0x3C];
    u16 f710;
    u8 pad712;
    u8 f713;
    u8 pad714;
    u8 f715;
    u8 pad716[4];
    s16 f71A;
    u8 pad71C[0x38];
    s16 f754;
    u8 pad756[0x4E];
    f32 f7A4;
    s32 f7A8;
} A_0052DF20;

typedef struct {
    u8 pad0[0x18];
    u8 *f18;
    u8 pad1C[4];
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
} S_0052DF20;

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
extern S_0052DF20 coll_result_0052DF20;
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
void vehicle_type0_suspension(A_0052DF20 *pvars) {
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 normal;
    vu0_v4 tmp;
    vu0_v4 gravity;
    vu0_v4 push;
    u8 *vehicle;
    u8 *moby;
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

    was_boosting = pvars->f713;
    can_flag = 1;
    vehicle = pvars->f6D0;
    total_compression = 0.0f;
    moby = *(u8 **)(vehicle + 0x2D0);
    local = (*(s32 *)(vehicle + 0x2F8) >> 2) & 1;
    vec_scale(&gravity, &world_up_mp, -0.002f);
    qzero(&normal);
    if (pvars->f7A8 != 0) {
        *(f32 *)(moby + 0x18) += pvars->f7A4;
        pvars->f7A8 = 0;
    }
    pvars->f713 = 0;
    vehicle[0x300] = 1;
    if (local != 0) can_flag = 1;
    airborne_corners = 4;
    for (i = 0; i < 4; i++) {
        tmp = *wheel_offset_0052DF20(i);
        vec_rotate_by_matrix(&from, &tmp, moby + 0xC0);
        vec_add_ab(&from, &from, moby + 0x10);
        to = from;
        from.z += 1.5f;
        to.z -= vehicle_type0_suspension_lengths[i];
        if (coll_line(&from, &to, 0xC24, moby, 0) != 0) {
            surface = collision_hit_material();
            airborne_corners--;
            if (coll_result_0052DF20.f18 != 0) {
                class_id = *(s16 *)(coll_result_0052DF20.f18 + 0xAA);
            } else {
                class_id = -1;
            }
            if (class_id >= 0 && local != 0) {
                if (class_id == 0x1B23 || class_id == 0x19AF || class_id == 0x19B2 || class_id == 0x1A29) {
                    can_flag = 0;
                }
            }
            if (coll_result_0052DF20.f18 == 0 || class_id != 0x10C4) {
                if (surface == 0xD || surface == 3 || surface == 0xB) {
                    if (0.0f < *(f32 *)(vehicle + 0x308)) {
                        pvars->f710 |= 8;
                        if (moby[0xBC] != 9 && moby[0xBC] != 10) {
                            if (*(u8 **)(vehicle + 0x2D8) != 0) {
                                hero_clear_attacker_mp(*(u8 **)(vehicle + 0x2D8));
                            }
                            if (*(u8 **)(vehicle + 0x2DC) != 0) {
                                hero_clear_attacker_mp(*(u8 **)(vehicle + 0x2DC));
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
            if (pvars->f715 == 1 && pvars->f71A >= 0x26 && surface == 5) {
                pvars->f713 = 1;
            }
            vehicle[0x300] = 0;
            vec_sub_ba(&tmp, &coll_result_0052DF20.v20, &from);
            compression = vec_length(&tmp) - 1.5f;
            if (compression < 0.0f) {
                *(f32 *)(moby + 0x18) -= compression;
                compression = 0.0f;
            }
            probe_value = vehicle_type0_suspension_ground_offsets[i] - compression;
            vec4_transform(&push, &normal, vehicle + 0x1B0);
            compression = vehicle_type0_suspension_lengths[i] - compression;
            compression_ratio = compression / vehicle_type0_suspension_lengths[i];
            k = compression * 0.025f;
            if (pvars->f713 != 0 && i >= 2 && pvars->f71A >= 0x26) {
                k *= 0.5f;
            }
            vec_scale(&tmp, &push, k);
            vec_add_ba(&pvars->v660[i], &pvars->v660[i], &tmp);
            vec_scale(&tmp, &world_up_mp, k * (compression_ratio * 0.275f * compression_ratio));
            vec_add_ab(&pvars->v6A0, &pvars->v6A0, &tmp);
            pvars->f6B0[i] = probe_value;
        } else {
            if (was_boosting == 0 || *(s16 *)(vehicle + 0x302) >= 9) {
                vec_add_ab(&pvars->v660[i], &pvars->v660[i], &gravity);
            }
            approach_float(&pvars->f6B0[i], vehicle_type0_suspension_air_offsets[i], 0.040000003f);
        }
        total_compression += vehicle_type0_suspension_lengths[i] - pvars->f6B0[i];
    }
    if (airborne_corners >= 2 && local != 0) {
        *(u32 *)(vehicle + 0x2F8) &= ~0x800;
    }
    if (was_boosting != 0 && vehicle[0x300] != 0 && *(s16 *)(vehicle + 0x302) < 0x25) {
        pvars->f713 = 1;
    }
    if (pvars->f754 == 0) {
        pvars->f7A8 = 1;
        approach_float(&pvars->f7A4, (1.0f - total_compression * 0.25f / vehicle_type0_suspension_lengths[0]) * -0.8f, 0.040000003f);
        *(f32 *)(moby + 0x18) -= pvars->f7A4;
    }
    if (local != 0 && can_flag != 0) {
        *(u32 *)(vehicle + 0x2F8) |= 0x800;
    } else {
        *(u32 *)(vehicle + 0x2F8) &= ~0x800;
    }
}
/* localdecomp:end func_L39_0052DF20 */

/* localdecomp:start func_L39_0052E550 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x18];
    u8 *f18;
    u8 pad1C[4];
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
} VehicleCornerCollResult;

extern VehicleCornerCollResult coll_result;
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

extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec4_transform(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern void vec_scale(void *, void *, f32);
extern f32 coll_sphere_cast(void *, void *, f32, s32, void *);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void damage_queue_add(void *, void *, s32, void *, void *, f32);
extern u8 *moby_get_guber(void *);
extern s32 moby_is_class_type_9_mp(void *);
extern u8 *moby_damage_record(void *);

/* Collides one corner of the vehicle with the world: sweeps a sphere along its velocity, damages
   or notifies what it hits, slides the velocity off the surface and adds the impact to that
   corner's push. Returns 1 if it touched something. */
s32 vehicle_type0_corner_collide(u8 *moby, vu0_v4 *pos, vu0_v4 *velocity, vu0_v4 *hit_point, s32 *hit_flag, s32 corner, vu0_v4 *corner_pos, f32 max_speed, f32 unused, f32 radius) {
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 sweep_end;
    vu0_v4 d;
    vu0_v4 normal;
    vu0_v4 v50;
    vu0_v4 v60;
    u8 *pvars;
    u8 *vehicle;
    u8 *guber;
    u8 *record;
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

    pvars = *(u8 **)(moby + 0x68);
    vehicle = *(u8 **)(pvars + 0x6D0);
    vec_rotate_by_matrix(&d, &vehicle_type0_collision_corners[corner], moby + 0xC0);
    vec_add_ba(&b, &d, moby + 0x10);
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
            vec_sub_ab(&d, &coll_result.v30, &b);
            vec_add_ab(pos, pos, &d);
        }
    } else if (t < 1.0f) {
/* Sweep again once with the deflected velocity. */
retry_hit:
        {
            touched = 1;
            *(vu0_q *)hit_point = *(vu0_q *)&coll_result.v20;
            pvars[0x714] = 1;
            if (coll_result.f18 != 0) {
                guber = moby_get_guber(coll_result.f18);
                if (guber != 0 && (guber[3] & 0xF) == 2) {
                    if (*(s16 *)(coll_result.f18 + 0xAA) == 0x109F || *(s16 *)(coll_result.f18 + 0xAA) == 0x109D) {
                        record = moby_damage_record(coll_result.f18);
                        if (record != 0) {
                            damage_queue_add(coll_result.f18, 0, 0x10000, moby + 0x10, vehicle + 0x270, *(s16 *)(record + 4));
                            pushed_other = 1;
                        }
                    }
                } else if (moby_is_class_type_9_mp(coll_result.f18) != 0) {
                    damage_queue_add(coll_result.f18, moby, 0x10000, &coll_result.v20, &zero_vector, 5.0f);
                    pushed_other = 1;
                }
                coll_result.v40.z = 0.0f;
            }
            if (0.0f < coll_result.v40.z) {
                coll_result.v40.z = 0.0f;
            }
            vec_set_length(&normal, &coll_result.v40, 1.0f);
            side_dot = vec3_dot(&normal, moby + 0xC0);
            forward_dot = vec3_dot(&normal, moby + 0xD0);
            up_dot = vec3_dot(&normal, moby + 0xE0);
            if (corner == 0) {
                if (side_dot < 0.0f && 0.0f < forward_dot && *(f32 *)(moby + 0xE8) < 0.707f) {
                    vec_scale(&normal, moby + 0xC0, -1.0f);
                } else if (0.0f < side_dot && forward_dot < 0.0f) {
                    vec_scale(&normal, moby + 0xD0, -1.0f);
                } else if (0.5f < up_dot && 0.0f < forward_dot) {
                    normal = *(vu0_v4 *)(moby + 0xE0);
                }
            } else if (corner == 2) {
                if (0.0f < side_dot && 0.0f < forward_dot) {
                    vec_scale(&normal, moby + 0xC0, 1.0f);
                } else if (side_dot < 0.0f && forward_dot < 0.0f) {
                    vec_scale(&normal, moby + 0xD0, -1.0f);
                } else if (0.5f < up_dot && 0.0f < forward_dot) {
                    normal = *(vu0_v4 *)(moby + 0xE0);
                }
            } else if (corner == 1) {
                if (side_dot < 0.0f && forward_dot < 0.0f && *(f32 *)(moby + 0xE8) < 0.707f) {
                    vec_scale(&normal, moby + 0xC0, -1.0f);
                } else if (0.0f < side_dot && 0.0f < forward_dot) {
                    vec_scale(&normal, moby + 0xD0, 1.0f);
                } else if (0.5f < up_dot && forward_dot < 0.0f) {
                    normal = *(vu0_v4 *)(moby + 0xE0);
                }
            } else if (corner == 3) {
                if (0.0f < side_dot && forward_dot < 0.0f) {
                    vec_scale(&normal, moby + 0xC0, 1.0f);
                } else if (side_dot < 0.0f && 0.0f < forward_dot) {
                    vec_scale(&normal, moby + 0xD0, 1.0f);
                } else if (0.5f < up_dot && forward_dot < 0.0f) {
                    normal = *(vu0_v4 *)(moby + 0xE0);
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
            if (0.0f < *(f32 *)(vehicle + 0x310)) {
                *(f32 *)(vehicle + 0x310) = speed;
            } else if (speed < max_speed) {
                *(f32 *)(vehicle + 0x310) = -speed;
            }
            vec4_transform(&d, &normal, vehicle + 0x1B0);
            vec_scale(&d, &d, speed * 0.01f);
            vec_add_ba(pvars + 0x660 + corner * 16, pvars + 0x660 + corner * 16, &d);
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
        vec_rotate_by_matrix(&d, &vehicle_type0_collision_corner_3, moby + 0xC0);
        break;
    case 1:
        vec_rotate_by_matrix(&d, &vehicle_type0_collision_corner_2, moby + 0xC0);
        break;
    case 2:
        vec_rotate_by_matrix(&d, &vehicle_type0_collision_corner_1, moby + 0xC0);
        break;
    case 3:
        vec_rotate_by_matrix(&d, vehicle_type0_collision_corners, moby + 0xC0);
        break;
    }
    vec_add_ab(&v50, &d, moby + 0x10);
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

extern u8 *mp_match_settings_ptr;
typedef struct { u8 pad0[0x24]; u8 *f24; u8 pad28[0x70]; s32 f98; u8 pad9C[0x64]; } VehicleType0AttachedMoby;
extern VehicleType0AttachedMoby *mp_moby_instances;
extern s32 current_level_mp;
extern u8 *coll_query_moby_list[];
typedef struct { u8 pad[0x16C]; s32 w16C; } VehicleDriveNetState;
extern VehicleDriveNetState mp_network_state;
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
extern void vec_scale(void *, void *, f32);
extern s32 func_L01_0040E728(void *, void *, f32);
extern void clamp_vector_length(void *, void *, f32);
extern s32 ball_damage(void *, s32, f32, void *, s32);
extern s32 moby_is_class_type_9_mp(void *);
extern f32 vec_distance_squared(void *, void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void damage_queue_add(void *, void *, s32, void *, void *, f32);
extern u8 *moby_get_guber(void *);
extern s32 vehicle_type0_corner_collide(u8 *, vu0_v4 *, vu0_v4 *, vu0_v4 *, s32 *, s32, vu0_v4 *, f32, f32, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void vehicle_guber_event_new(void *, u32, s32, s32);
extern void vehicle_remove_driver(void *, void *, s32);
extern void hero_die_mp(void *, s32);
extern void vehicle_remove_gunner(void *, void *, s32);
extern void vehicle_type0_suspension(A_0052DF20 *);
extern void vec3_cross(void *, void *, void *);
extern void vehicle_check_fallen(void *, f32);

typedef struct VehicleType0Pad {
    u8 pad0[0x1A0];
    s32 f1A0;
    u8 pad1A4[0x8];
    s32 f1AC;
} VehicleType0Pad;
typedef struct VehicleType0Rider {
    u8 pad0[0x14];
    u8 * vt;
    u8 pad18[0xF8];
    vu0_v4 vel;
    u8 pad120[0x200];
    s16 f320;
    u8 pad322[0xCAE];
    f32 yaw;
    u8 padFD4[0xA36];
    u8 f1A0A;
    u8 pad1A0B[0x9];
    u8 f1A14;
    u8 pad1A15[0xA53];
    f32 f2468;
    u8 pad246C[0xB8];
    u8 * f2524;
    u8 pad2528[0xC];
    VehicleType0Pad * m;
    f32 f2538;
    f32 f253C;
    f32 f2540;
    u8 pad2544[0x14];
    VehicleType0Pad * f2558;
} VehicleType0Rider;
typedef struct VehicleType0Record {
    u8 pad0[0x1B0];
    vu0_v4 m1B0;
    u8 pad1C0[0x70];
    vu0_v4 v230;
    vu0_v4 v240;
    vu0_v4 v250;
    vu0_v4 v260;
    vu0_v4 vel;
    u8 pad280[0x8];
    f32 f288;
    u8 pad28C[0x4C];
    VehicleType0Rider * t;
    VehicleType0Rider * u;
    u8 pad2E0[0x18];
    s32 f2F8;
    u8 pad2FC[0x4];
    u8 f300;
    u8 pad301[0x1];
    s16 f302;
    u8 pad304[0x4];
    s32 f308;
    u8 pad30C[0x4];
    f32 f310;
} VehicleType0Record;
typedef struct VehicleType0Handling {
    f32 f00;
    f32 f04;
    f32 f08;
    f32 f0C;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    f32 f30;
    f32 f34;
    f32 f38;
    f32 f3C;
    f32 f40;
    f32 f44;
    f32 f48;
    f32 f4C;
    f32 f50;
    f32 f54;
    f32 f58;
    f32 f5C;
    f32 f60;
    f32 f64;
    f32 f68;
    f32 f6C;
    f32 f70;
    f32 f74;
    f32 f78;
    f32 f7C;
    f32 f80;
    f32 f84;
    f32 f88;
} VehicleType0Handling;
typedef struct VehicleType0Vars {
    u8 pad0[0x620];
    vu0_v4 v620;
    u8 pad630[0x20];
    f32 f650;
    f32 f654;
    f32 f658;
    u8 pad65C[0x4];
    vu0_v4 v660[4];
    f32 f6A0;
    f32 f6A4;
    f32 f6A8;
    u8 pad6AC[0x24];
    VehicleType0Record * c;
    f32 f6D4;
    f32 f6D8;
    f32 f6DC;
    u8 pad6E0[0x18];
    f32 f6F8;
    u8 pad6FC[0x4];
    f32 f700;
    u8 pad704[0x8];
    f32 f70C;
    u16 f710;
    u8 pad712[0x1];
    u8 f713;
    u8 f714;
    u8 pad715[0x5];
    s16 f71A;
    s16 f71C;
    s16 f71E;
    VehicleType0Handling * s;
    u8 pad724[0x68];
    u16 f78C;
    u8 pad78E[0x21];
    u8 f7AF;
    u8 pad7B0[0x4];
    s32 f7B4[7];
} VehicleType0Vars;
typedef struct VehicleType0Moby {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 pad20[0x48];
    VehicleType0Vars * g;
    u8 pad6C[0x50];
    u8 fBC;
    u8 padBD[0x3];
    vu0_v4 mtx[3];
    f32 fF0;
    f32 fF4;
    f32 fF8;
} VehicleType0Moby;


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
void vehicle_type0_drive(u8 *moby) {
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
    VehicleType0Moby *body;
    VehicleType0Vars *pvars;
    VehicleType0Record *vehicle;
    VehicleType0Handling *handling;
    VehicleType0Rider *driver;
    VehicleType0Pad *pad;
    VehicleType0Rider *passenger = 0;
    u8 *e = 0;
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

    body = (VehicleType0Moby *)moby;
    reversing = 0;
    pad = 0;
    driver_yaw = 0;
    pvars = body->g;
    old_yaw = body->fF8;
    vehicle = pvars->c;
    attached_active = 1;
    driver = vehicle->t;
    out = 0;
    if (pvars->s == 0) {
        return;
    }
    handling = pvars->s;
    if (body->fBC == 0xB && (pvars->f710 & 8)) {
        return;
    }
    if (driver != 0 && driver->f1A14 == 0 && driver->f2558 != 0 && !(driver->f2558->f1AC & 4)) {
        driver = 0;
    }
    if (mp_match_settings_ptr != 0 && ((s8 *)mp_match_settings_ptr)[0x18F] == 0) {
        attached_active = 0;
    }
    if (attached_active) {
        moby_base = (u8 *)mp_moby_instances;
        for (i = 0; i < 7; i++) {
            if (pvars->f7B4[i] != -1) {
                e = moby_base + (pvars->f7B4[i] << 8);
                *(s32 *)(e + 0x98) = *(s32 *)(*(u8 **)(e + 0x24) + 0x10);
            }
        }
    }
    if (driver != 0) {
        driver_yaw = &driver->yaw;
        pad = driver->m;
        if (driver->f320 > 0) {
            vzero_0052EE60(&steer_input);
            a = 0.0f;
            driver = 0;
        } else {
            *(vu0_q *)&steer_input = *(vu0_q *)&driver->vel;
            a = driver->f2468;
        }
    } else {
        a = 0.0f;
        vzero_0052EE60(&steer_input);
    }
    matrix_transpose_rotation(&vehicle->m1B0, body->mtx);
    if (vehicle->f310 < 0.0f) {
        reversing = 1;
    }
    *(vu0_q *)&oldpos = *(vu0_q *)&body->pos;
    for (i = 0; i < 4; i++) {
        vzero_0052EE60(&pvars->v660[i]);
    }
    top_speed = handling->f0C;
    if (driver != 0) {
        old_yaw = *driver_yaw;
        tmp = steer_input.x * a * handling->f18;
        if (vehicle->f300) {
            tmp = tmp * 0.15f;
        }
        if (reversing) {
            *driver_yaw = angle_sub(body->fF8, tmp * 0.017453292f * 0.020000001f);
        } else {
            *driver_yaw = angle_add(body->fF8, tmp * 0.017453292f * 0.020000001f);
        }
        if ((pad->f1A0 & 0x40) && !(pvars->f710 & 8)) {
            pvars->f78C += 1;
            a = handling->f30;
            b = handling->f34;
            if (current_level_mp == 0x15CC || current_level_mp == 0xBC2 || current_level_mp == 0x18) {
                if ((pad->f1A0 & 4) || (pvars->f710 & 2)) {
                    if (timer_tick_short(&pvars->f71E) != 0) {
                        pvars->f710 &= ~2;
                    }
                    a = a + a;
                    top_speed = handling->f10;
                }
            }
            if (pad->f1A0 & 4) {
                top_speed = top_speed * 0.8f;
            }
            if (pvars->f713) {
                a = 0.12f;
                b = 0.1f;
                top_speed = 23.5f;
            }
            game_spring(&vehicle->f310, &pvars->f6D4, top_speed * 0.020000001f, a * 1.44f, b * 1.44f, handling->f2C * 0.00040000002f);
        } else {
            pvars->f78C -= 2;
        }
        if (!(pvars->f710 & 1) && (pad->f1A0 & 4) && 0.05f < fabs_asm(steer_input.x)) {
            pvars->f710 |= 1;
            pvars->f70C = body->fF8;
            pvars->f71C = 0;
        }
        if ((((pad->f1A0 & 0x80) && !(pvars->f710 & 8)) || ((pvars->f710 & 8) && 0.0f < vehicle->f310)) && vehicle->f300 == 0) {
            if (vehicle->f310 <= 0.0f) {
                game_spring(&vehicle->f310, &pvars->f6D4, handling->f14 * 0.020000001f, handling->f3C * 1.44f, handling->f40 * 1.44f, handling->f38 * 0.00040000002f);
            } else if ((pad->f1A0 & 0x40) && !(pvars->f710 & 8)) {
                game_spring(&vehicle->f310, &pvars->f6D4, handling->f0C * 0.6f * 0.020000001f, handling->f30 * 1.44f, handling->f34 * 1.44f, handling->f2C * 0.00040000002f);
            } else {
                game_spring(&vehicle->f310, &pvars->f6D4, 0.0f, handling->f54 * 1.44f, handling->f58 * 1.44f, handling->f50 * 0.00040000002f);
            }
        }
        if (!(pad->f1A0 & 0xC0)) {
            game_spring(&vehicle->f310, &pvars->f6D4, 0.0f, handling->f48 * 1.44f, handling->f4C * 1.44f, handling->f44 * 0.00040000002f);
        }
    } else if (vehicle->f300 == 0) {
        game_spring(&vehicle->f310, &pvars->f6D4, 0.0f, handling->f54 * 1.44f, handling->f58 * 1.44f, handling->f50 * 0.00040000002f);
    }
    if (vehicle->f310 < 0.0f) {
        reversing = 1;
        speed = -vehicle->f310;
    } else {
        speed = vehicle->f310;
    }
    if ((reversing == 0 && vehicle->f310 < 0.0015f) || (driver == 0 && fabs_asm(vehicle->f310) < 0.0025f)) {
        speed = 0.0f;
        vehicle->f310 = speed;
    }
    speed_ratio = speed / (top_speed * 0.020000001f);
    if (1.0f < speed_ratio) {
        speed_ratio = 1.0f;
    }
    if (driver == 0) {
        a = handling->f70;
    } else if (vehicle->f300) {
        a = handling->f74;
    } else {
        tmp = quad_ease_out(fabs_asm(steer_input.x));
        if (pvars->f710 & 1) {
            pvars->f71C += 1;
            a = lerp(handling->f70, handling->f74, tmp);
        } else if (pvars->f71A < 0x11 && pvars->f700 < handling->f80) {
            a = handling->f7C;
        } else if (0.5f < speed_ratio) {
            a = lerp(handling->f70, handling->f78, tmp);
        } else {
            a = handling->f70;
        }
    }
    tmp = angle_between(body->fF8, fast_atan2(vehicle->vel.x, vehicle->vel.y));
    if (a < pvars->f6D8) {
        approach_float(&pvars->f6D8, a, pvars->f700 * 5.0f * 1.44f);
    } else {
        approach_float(&pvars->f6D8, a, pvars->f700 * 1.44f);
    }
    a = handling->f1C * 1.44f;
    b = handling->f20 * 1.44f;
    if ((pvars->f710 & 1) && 17.0f < (f32)pvars->f71C) {
        if (vehicle->f302 >= 0x16 || speed_ratio < 0.5f || handling->f70 * 0.15f <= pvars->f6D8) {
            tmp = angle_between(body->fF8, pvars->f70C);
            pvars->f710 &= ~1;
            if (pvars->f71C >= 9 && 0.43633232f < tmp) {
                pvars->f710 |= 2;
                pvars->f71E = 0x19;
            }
        }
    }
    turn_rate = lerp(handling->f04 * 0.017453292f * 0.020000001f, handling->f00 * 0.017453292f * 0.020000001f, speed_ratio);
    turn_scale = (1.0f - speed_ratio) + 1.0f;
    if (1.9f < turn_scale) {
        turn_scale = 1.9f;
    }
    a = a * turn_scale;
    if (reversing) {
        a = a * 0.5f;
        turn_rate = turn_rate * 0.5f;
    }
    if (speed < handling->f08 * 0.020000001f) {
        tmp = speed / (handling->f08 * 0.020000001f);

        if (pvars->f714) {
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
    if (pvars->f710 & 1) {
        a = a * 1.15f;
        turn_rate = turn_rate * 1.15f;
    }
    if (turn_rate < 0.00034906587f) {
        turn_rate = 0.00034906587f;
    }
    approach_float(&pvars->f6F8, turn_rate, 0.0069813174f);
    if (driver != 0) {
        if (vehicle->f300) {
            if (old_yaw == *driver_yaw) {
                vehicle->f288 -= vehicle->f288 * 0.020000001f;
                if (fabs_asm(vehicle->f288) < 0.001f) {
                    vehicle->f288 = 0.0f;
                }
                body->fF8 = angle_add(body->fF8, vehicle->f288);
            } else {
                tmp = vehicle->f288;
                angle_spring(&body->fF8, *driver_yaw, &tmp, a, b, pvars->f6F8, 0);
                if (tmp != 0.0f) {
                    vehicle->f288 = tmp;
                }
            }
        } else {
            angle_spring(&body->fF8, *driver_yaw, &vehicle->f288, a, b, pvars->f6F8, 0);
        }
    } else {
        vehicle->f288 -= vehicle->f288 * 0.020000001f;
        if (fabs_asm(vehicle->f288) < 0.005f) {
            vehicle->f288 = 0.0f;
        }
        body->fF8 = angle_add(body->fF8, vehicle->f288);
    }
    vec_sub_ab(&vehicle->vel, &vehicle->vel, &pvars->f6A0);
    tmp = 0.0f;
    if (vehicle->f300) {
        a = fast_atan2(vehicle->vel.x, vehicle->vel.y);
    } else {
        tmp = -body->fF4;
        if (reversing) {
            a = angle_add(body->fF8, 3.1415927f);
        } else {
            a = body->fF8;
        }
    }
    dir_from_angles(&v0, speed, a, tmp);
    vec_scale(&v0, &v0, pvars->f6D8);
    vec_add_ab(&vehicle->vel, &vehicle->vel, &v0);
    if (vehicle->f300) {
        a = 9.0f;
        if (pvars->f713 == 0) {
            a = handling->f24;
        }
        vehicle->vel.z -= a * 0.00040000002f;
        func_L01_0040E728(&vehicle->vel, &vehicle->vel, speed);
    } else {
        vehicle->vel.z -= handling->f28 * 0.00040000002f;
        if (vehicle->vel.z < handling->f28 * -3.0f * 0.020000001f) {
            vehicle->vel.z = handling->f28 * -3.0f * 0.020000001f;
        }
        clamp_vector_length(&vehicle->vel, &vehicle->vel, speed);
    }
    *(vu0_q *)&pvars->v620 = *(vu0_q *)&vehicle->vel;
    pvars->f6A0 -= pvars->f6A0 * 0.07000001f;
    if (fabs_asm(pvars->f6A0) < 0.001f) {
        pvars->f6A0 = 0.0f;
    }
    pvars->f6A4 -= pvars->f6A4 * 0.07000001f;
    if (fabs_asm(pvars->f6A4) < 0.001f) {
        pvars->f6A4 = 0.0f;
    }
    pvars->f6A8 -= pvars->f6A8 * 0.07000001f;
    if (fabs_asm(pvars->f6A8) < 0.001f) {
        pvars->f6A8 = 0.0f;
    }
    vec_add_ab(&vehicle->vel, &vehicle->vel, &pvars->f6A0);
    nearby_count = ball_damage(&body->pos, 0, 4.0f, moby, 0);
    touched_count = 0;
    for (i = 0; i < nearby_count; i++) {
        if (moby_is_class_type_9_mp(coll_query_moby_list[i]) != 0) {
            if (vec_distance_squared(coll_query_moby_list[i] + 0x10, &body->pos) < 4.0f) {
                push_velocity.x = fast_cos(body->fF8) * 0.2f;
                push_velocity.y = fast_sin(body->fF8) * 0.2f;
                push_velocity.z = 0.0f;
                damage_queue_add(coll_query_moby_list[i], moby, 0x10000, &body->pos, &push_velocity, 1.0f);
            }
        } else {
            r = moby_get_guber(coll_query_moby_list[i]);
            if (r != 0) {
                id = *(s16 *)(coll_query_moby_list[i] + 0xAA);
                k = r[3] & 0xF;
                if (id == 0x107E || k == 0 || (k == 2 && id != 0x109F && id != 0x109D)) {
                    *(s32 *)(coll_query_moby_list[i] + 0x98) = 0;
                    touched_mobys[touched_count++] = coll_query_moby_list[i];
                }
            }
        }
    }
    pvars->f714 = 0;
    pvars->f7AF = 0;
    pvars->f7AF |= ((Probe_0052EE60)vehicle_type0_corner_collide)(moby, &body->pos, &vehicle->vel, &v10, fabs_asm(vehicle->f310), 0.2f, &out, 1.5f, 0, &corner_pos[0]);
    pvars->f7AF |= ((Probe_0052EE60)vehicle_type0_corner_collide)(moby, &body->pos, &vehicle->vel, &v10, fabs_asm(vehicle->f310), 0.2f, &out, 1.5f, 1, &corner_pos[1]) << 1;
    pvars->f7AF |= ((Probe_0052EE60)vehicle_type0_corner_collide)(moby, &body->pos, &vehicle->vel, &v10, fabs_asm(vehicle->f310), 0.2f, &out, 1.5f, 2, &corner_pos[2]) << 2;
    pvars->f7AF |= ((Probe_0052EE60)vehicle_type0_corner_collide)(moby, &body->pos, &vehicle->vel, &v10, fabs_asm(vehicle->f310), 0.2f, &out, 1.5f, 3, &corner_pos[3]) << 3;
    vec_add_ab(&body->pos, &body->pos, &vehicle->vel);
    for (j = 0; j < 4; j++) {
        vec_rotate_by_matrix(&v0, &vehicle_type0_collision_corners[j], body->mtx);
        vec_add_ab(&v0, &v0, &body->pos);
        if (coll_line(&corner_pos[j], &v0, 2, moby, 0) != 0) {
            if (coll_result.f18 == 0) {
                vehicle->f308 = 0;
                vehicle_guber_event_new(vehicle, 0xFFFFFFFF, 6, mp_network_state.w16C);
                if (driver != 0) {
                    if (!(vehicle->f2F8 & 0x4000000)) {
                        (*(Fn_0052EE60 *)(driver->vt + 0x34))(driver, 0x76, 0, 0, 0);
                        driver->f1A0A = 1;
                    }
                    vehicle_remove_driver(vehicle, driver, 0);
                    if (!(vehicle->f2F8 & 0x4000000)) {
                        hero_die_mp(driver, 1);
                        driver->f1A0A = 1;
                    }
                }
                if (vehicle->u != 0) {
                    passenger = vehicle->u;
                    if (!(vehicle->f2F8 & 0x4000000)) {
                        (*(Fn_0052EE60 *)(passenger->vt + 0x34))(passenger, 0x76, 0, 0, 0);
                        passenger->f1A0A = 1;
                    }
                    vehicle_remove_gunner(vehicle, passenger, 0);
                    if (!(vehicle->f2F8 & 0x4000000)) {
                        hero_die_mp(passenger, 1);
                        passenger->f1A0A = 1;
                    }
                }
            }
            break;
        }
    }
    vehicle_type0_suspension((A_0052DF20 *)pvars);
    for (i = 0; i < touched_count; i++) {
        *(s32 *)(touched_mobys[i] + 0x98) = *(s32 *)(*(u8 **)(touched_mobys[i] + 0x24) + 0x10);
    }
    if (vehicle->f300) {
        if (!reversing) {
            vec_scale(&v0, &world_up_mp, -0.0015f);
            vec_add_ba(&pvars->v660[0], &pvars->v660[0], &v0);
            vec_add_ab(&pvars->v660[1], &pvars->v660[1], &v0);
        }
        vehicle->f302 += 1;
        if (vehicle->f302 >= 0x12) {
            pvars->f71A = 0;
        }
    } else {
        pvars->f71A += 1;
        if (pvars->f71A > 1000) {
            pvars->f71A = 1000;
        }
        if (vehicle->f302 >= 0x1A) {
            pvars->f700 = handling->f84;
        }
        approach_float(&pvars->f700, handling->f80, handling->f88 * 0.020000001f);
        vehicle->f302 = 0;
        pvars->f6DC = body->pos.z;
    }
    for (i = 0; i < 4; i++) {
        vec_sub_ba(&v0, &vehicle_type0_suspension_points[i], &vehicle_type0_center_of_mass);
        vec3_cross(&v30, &pvars->v660[i], &v0);
        pvars->f650 = angle_add(pvars->f650, v30.x);
        pvars->f654 = angle_add(pvars->f654, v30.y);
        pvars->f658 = angle_add(pvars->f658, v30.z);
    }
    pvars->f650 -= pvars->f650 * 0.40000004f;
    if (fabs_asm(pvars->f650) < 0.0005f) {
        pvars->f650 = 0.0f;
    }
    pvars->f654 -= pvars->f654 * 0.40000004f;
    if (fabs_asm(pvars->f654) < 0.0005f) {
        pvars->f654 = 0.0f;
    }
    pvars->f658 -= pvars->f658 * 0.20000002f;
    if (fabs_asm(pvars->f658) < 0.0005f) {
        pvars->f658 = 0.0f;
    }
    body->fF0 = angle_add(body->fF0, pvars->f650);
    if (0.9f < fabs_asm(body->fF0)) {
        if (body->fF0 < -0.9f) {
            body->fF0 = -0.9f;
            if (pvars->f650 < 0.0f) {
                pvars->f650 = 0.0f;
            }
        } else if (0.9f < body->fF0) {
            body->fF0 = 0.9f;
            if (0.0f < pvars->f650) {
                pvars->f650 = 0.0f;
            }
        }
    }
    body->fF4 = angle_add(body->fF4, pvars->f654);
    if (0.9f < fabs_asm(body->fF4)) {
        if (body->fF4 < -0.9f) {
            body->fF4 = -0.9f;
            if (pvars->f654 < 0.0f) {
                pvars->f654 = 0.0f;
            }
        } else if (0.9f < body->fF4) {
            body->fF4 = 0.9f;
            if (0.0f < pvars->f654) {
                pvars->f654 = 0.0f;
            }
        }
    }
    body->fF8 = angle_add(body->fF8, pvars->f658);
    if (driver != 0) {
        *(vu0_q *)(driver->f2524 + 0x10) = *(vu0_q *)&body->pos;
        *(vu0_q *)(driver->f2524 + 0xF0) = *(vu0_q *)&body->fF0;
    }
    if (vehicle->u != 0) {
        *(vu0_q *)(vehicle->u->f2524 + 0x10) = *(vu0_q *)&body->pos;
        *(vu0_q *)(vehicle->u->f2524 + 0xF0) = *(vu0_q *)&body->fF0;
    }
    vehicle_check_fallen(vehicle, 50.0f);
    if (vehicle->f2F8 & 4) {
        if (driver != 0 && driver->f1A14) {
            driver->f2538 = body->pos.x;
            driver->f253C = body->pos.y;
            driver->f2540 = body->pos.z;
        }
        if (vehicle->u != 0 && vehicle->u->f1A14) {
            vehicle->u->f2538 = body->pos.x;
            vehicle->u->f253C = body->pos.y;
            vehicle->u->f2540 = body->pos.z;
        }
        *(vu0_q *)&vehicle->v230 = *(vu0_q *)&body->pos;
        *(vu0_q *)&vehicle->v240 = *(vu0_q *)&body->fF0;
    }
    *(vu0_q *)&vehicle->v250 = *(vu0_q *)&body->pos;
    *(vu0_q *)&vehicle->v260 = *(vu0_q *)&body->fF0;
    if (attached_active) {
        for (i = 0; i < 7; i++) {
            if (pvars->f7B4[i] != -1) {

                ((VehicleType0AttachedMoby *)((u8 *)mp_moby_instances + (pvars->f7B4[i] << 8)))->f98 = 0;
            }
        }
    }
}
/* localdecomp:end func_L39_0052EE60 */

/* localdecomp:start func_L39_00530490 */
#include "vu0.h"

typedef int Q_00530490 __attribute__((mode(TI)));

extern f32 vec_length(void *);
extern void vec_scale(void *, void *, f32);
extern f32 angle_between(f32, f32);
extern void StepAngleTowardTarget(void *, s32, f32, f32);
extern f32 angle_spring(void *, f32, void *, f32, f32, f32, s32);
extern void vehicle_type0_drive(u8 *);

/* Moves a vehicle that is not being simulated from local input: eases it towards the driver's or
   the received position and yaw, snapping to the received state when record flag 2 is set and
   running the normal drive otherwise. */
void vehicle_type0_drive_remote(u8 *moby) {
    vu0_v4 offset;
    u8 *pvars;
    u8 *handling;
    u8 *vehicle;
    u8 *driver;
    f32 distance;
    f32 pull;
    f32 turn_speed;
    f32 yaw_diff;

    pvars = *(u8 **)(moby + 0x68);
    handling = *(u8 **)(pvars + 0x720);
    vehicle = *(u8 **)(pvars + 0x6D0);
    if (handling == 0) {
        return;
    }
    if (moby[0xBC] == 0xB && (*(u16 *)(pvars + 0x710) & 8)) {
        return;
    }
    if (!(*(s32 *)(vehicle + 0x2F8) & 2)) {
        driver = *(u8 **)(vehicle + 0x2D8);
        if (driver != 0 && driver[0x1A14] == 0 && (*(s32 *)(*(u8 **)(driver + 0x2558) + 0x1AC) & 4)) {
            vec_sub_ab(&offset, driver + 0x4D30, moby + 0x10);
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
            vec_add_ab(moby + 0x10, moby + 0x10, &offset);
            yaw_diff = angle_between(*(f32 *)(moby + 0xF8), *(f32 *)(vehicle + 0x208));
            turn_speed = 10.0f;
            if (0.7853982f < yaw_diff) {
                turn_speed = 120.0f;
            }
            StepAngleTowardTarget(moby + 0xF8, 0, *(f32 *)(driver + 0x4D68), turn_speed * 0.017453292f * 0.020000001f);
        } else {
            vec_sub_ba(&offset, vehicle + 0x1F0, moby + 0x10);
            vec_scale(&offset, &offset, 0.1f);
            vec_add_ab(moby + 0x10, moby + 0x10, &offset);
            yaw_diff = angle_between(*(f32 *)(moby + 0xF8), *(f32 *)(vehicle + 0x208));
            turn_speed = 10.0f;
            if (0.7853982f < yaw_diff) {
                turn_speed = 120.0f;
            }
            StepAngleTowardTarget(moby + 0xF8, 0, *(f32 *)(vehicle + 0x208), turn_speed * 0.017453292f * 0.020000001f);
        }
    }
    if (*(s32 *)(vehicle + 0x2F8) & 2) {
        *(Q_00530490 *)(moby + 0x10) = *(Q_00530490 *)(vehicle + 0xB0);
        angle_spring(moby + 0xF0, *(f32 *)(vehicle + 0x200), pvars + 0x650, *(f32 *)(handling + 0x1C) * 1.44f, *(f32 *)(handling + 0x20) * 1.44f, *(f32 *)(handling + 0x4) * 0.020000001f, 0);
        angle_spring(moby + 0xF4, *(f32 *)(vehicle + 0x204), pvars + 0x654, *(f32 *)(handling + 0x1C) * 1.44f, *(f32 *)(handling + 0x20) * 1.44f, *(f32 *)(handling + 0x4) * 0.020000001f, 0);
        angle_spring(moby + 0xF8, *(f32 *)(vehicle + 0x208), pvars + 0x658, *(f32 *)(handling + 0x1C) * 1.44f, *(f32 *)(handling + 0x20) * 1.44f, *(f32 *)(handling + 0x4) * 0.020000001f, 0);
    } else {
        vehicle_type0_drive(moby);
    }
}
/* localdecomp:end func_L39_00530490 */
