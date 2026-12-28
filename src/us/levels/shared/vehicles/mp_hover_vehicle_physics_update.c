#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
extern void vec_scale_us(void *, void *, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void vehicle_guber_event_new(void *, u32, s32, s32);
extern f32 approach_float_us(f32 *, f32, f32);
extern vu0_v4 world_up_mp_us __attribute__((section(".sdata")));
extern vu0_v4 D_L39_0024AC50_0052E8D8[] __attribute__((section(".sdata")));
#include "vu0.h"
#include "structs/moby.h"
#include "structs/mp_widgets.h"
#include "structs/shared_vehicles_records.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_network.h"
#include "structs/vehicles_types.h"
#include "structs/mp_match.h"
extern struct CollResult coll_result_mp_us;
extern vu0_v4 vehicle_type0_collision_corners_us[] __attribute__((section(".sdata")));
extern void damage_queue_add(void *, void *, s32, void *, void *, f32);
extern u8 *moby_get_guber(void *);
extern s32 moby_is_class_type_9_mp(void *);

/* localdecomp:start func_L39_0052E8D8 */
#include "vu0.h"

extern struct MpMatchSettings *mp_match_settings_ptr_us;
extern struct Moby *mp_moby_instances_us;
extern s32 current_level_mp_us;
extern u8 *coll_query_moby_list_us[];
extern struct MpNetworkState mp_network_state_us;
__asm__(".extern D_L39_0024AC90, 8");
__asm__(".extern D_L39_002440A0, 16");
__asm__(".extern D_L39_0024AC50_0052E8D8, 4");
__asm__(".extern D_L39_0024ACD0_0052E8D8, 8");
extern vu0_v4 D_L39_0024ACD0_0052E8D8 __attribute__((section(".sdata")));

extern void matrix_transpose_rotation_us(void *, void *);
extern f32 angle_sub_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern s32 timer_tick_short_us(void *);
extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);
extern f32 quad_ease_out(f32);
extern f32 lerp_us(f32, f32, f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern f32 angle_spring(void *, f32, void *, f32, f32, f32, s32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern s32 func_L01_0040C1F8(void *, void *, f32);
extern void clamp_vector_length(void *, void *, f32);
extern s32 ball_damage_us(void *, s32, f32, void *, s32);
extern f32 vec_distance_squared(void *, void *);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern s32 vehicle_type0_corner_collide(u8 *, vu0_v4 *, vu0_v4 *, vu0_v4 *, s32 *, s32, vu0_v4 *, f32, f32, f32);
extern void vehicle_remove_driver_us(void *, void *, s32);
extern void hero_die_mp_us(void *, s32);
extern void vehicle_remove_gunner_us(void *, void *, s32);
extern void vehicle_type0_suspension_us(MpHoverVehicleSuspensionUpdateView *);
extern void vec3_cross_us(void *, void *, void *);
extern void vehicle_check_fallen_us(void *, f32);


typedef void (*Fn_0052EE60)(void *, s32, s32, s32, s32);

static __inline__ void vzero_0052EE60(vu0_v4 *v) {
    qzero(v);
}

typedef s32 (*Probe_0052EE60)(u8 *, vu0_v4 *, vu0_v4 *, vu0_v4 *, f32, f32, s32 *, f32, s32, vu0_v4 *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
} VehicleType0DriveListUnk24;


/* Drives the vehicle for one frame: reads the driver's pad, springs speed and yaw by the handling
   table, applies boost and gravity, collides the four corners, wrecks the vehicle and ejects the
   occupants if a moved corner has level collision between it and the body, runs the suspension,
   tilts the body and moves the occupants and network state with it. */
void vehicle_type0_drive_us(struct Moby *a0) {
    vu0_v4 v0;
    vu0_v4 v10;
    vu0_v4 oldpos;
    vu0_v4 v30;
    vu0_v4 vel;
    u8 *list[12];
    vu0_v4 v80;
    vu0_v4 outv[4];
    f32 tmp;
    s32 out;
    struct Moby *o;
    MpHoverVehiclePhysicsUpdateVehicleType0Vars *g;
    VehicleType0Record *c;
    VehicleType0Handling *s;
    VehicleType0Rider *t;
    VehicleType0Pad *m;
    VehicleType0Rider *u = 0;
    struct Moby *e = 0;
    u8 *r = 0;
    u8 *base = 0;
    f32 *yawp;
    s32 neg;
    s32 cnt = 0;
    s32 x;
    s32 i = 0;
    s32 j = 0;
    s32 n = 0;
    s32 k = 0;
    s16 id = 0;
    f32 yaw0;
    f32 spd = 0.0f;
    f32 ratio = 0.0f;
    f32 accel = 0.0f;
    f32 a = 0.0f;
    f32 b = 0.0f;
    f32 turn = 0.0f;
    f32 lim = 0.0f;

    o = a0;
    neg = 0;
    m = 0;
    yawp = 0;
    g = o->pvar;
    yaw0 = o->rotation.z;
    c = g->c;
    x = 1;
    t = c->driver;
    out = 0;
    if (g->s == 0) {
        return;
    }
    s = g->s;
    if (o->class_byte == 0xB && (g->unk_710 & 8)) {
        return;
    }
    if (t != 0 && t->unk_1A14 == 0 && t->unk_2558 != 0 && !(t->unk_2558->unk_1AC & 4)) {
        t = 0;
    }
    if (mp_match_settings_ptr_us != 0 && mp_match_settings_ptr_us->options.nodes == 0) {
        x = 0;
    }
    if (x) {
        base = (u8 *)mp_moby_instances_us;
        for (i = 0; i < 7; i++) {
            if (g->unk_7B4[i] != -1) {
                e = base + (g->unk_7B4[i] << 8);
                e->collision = e->pclass->collision;
            }
        }
    }
    if (t != 0) {
        yawp = &t->yaw;
        m = t->m;
        if (t->unk_320 > 0) {
            vzero_0052EE60(&vel);
            a = 0.0f;
            t = 0;
        } else {
            vel = t->vel;
            a = t->unk_2468;
        }
    } else {
        a = 0.0f;
        vzero_0052EE60(&vel);
    }
    matrix_transpose_rotation_us(&c->unk_1B0, o->matrix);
    if (c->speed < 0.0f) {
        neg = 1;
    }
    oldpos = o->position;
    for (i = 0; i < 4; i++) {
        vzero_0052EE60(&g->unk_660[i]);
    }
    accel = s->top_speed;
    if (t != 0) {
        yaw0 = *yawp;
        tmp = vel.x * a * s->unk_18;
        if (c->unk_300) {
            tmp = tmp * 0.15f;
        }
        if (neg) {
            *yawp = angle_sub_us(o->rotation.z, tmp * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
        } else {
            *yawp = angle_add_us(o->rotation.z, tmp * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
        }
        if ((m->held & 0x40) && !(g->unk_710 & 8)) {
            g->unk_78C += 1;
            a = s->forward_gain;
            b = s->forward_damping;
            if (current_level_mp_us == 0x15CC || current_level_mp_us == 0xBC2 || current_level_mp_us == 0x18) {
                if ((m->held & 4) || (g->unk_710 & 2)) {
                    if (timer_tick_short_us(&g->timer) != 0) {
                        g->unk_710 &= ~2;
                    }
                    a = a + a;
                    accel = s->boost_top_speed;
                }
            }
            if (m->held & 4) {
                accel = accel * 0.8f;
            }
            if (g->unk_713) {
                a = 0.12f;
                b = 0.1f;
                accel = 23.5f;
            }
            game_spring(&c->speed, &g->speed_rate, accel * NTSC_FRAME_TIME, a, b, s->forward_cap * 0.00027777778f);
        } else {
            g->unk_78C -= 2;
        }
        if (!(g->unk_710 & 1) && (m->held & 4) && 0.05f < fabs_asm(vel.x)) {
            g->unk_710 |= 1;
            g->rotation_z = o->rotation.z;
            g->slide_frames = 0;
        }
        if ((((m->held & 0x80) && !(g->unk_710 & 8)) || ((g->unk_710 & 8) && 0.0f < c->speed)) && c->unk_300 == 0) {
            if (c->speed <= 0.0f) {
                game_spring(&c->speed, &g->speed_rate, s->reverse_top_speed * NTSC_FRAME_TIME, s->reverse_gain, s->reverse_damping, s->reverse_cap * 0.00027777778f);
            } else if ((m->held & 0x40) && !(g->unk_710 & 8)) {
                game_spring(&c->speed, &g->speed_rate, s->top_speed * 0.6f * NTSC_FRAME_TIME, s->forward_gain, s->forward_damping, s->forward_cap * 0.00027777778f);
            } else {
                game_spring(&c->speed, &g->speed_rate, 0.0f, s->brake_gain, s->brake_damping, s->brake_cap * 0.00027777778f);
            }
        }
        if (!(m->held & 0xC0)) {
            game_spring(&c->speed, &g->speed_rate, 0.0f, s->coast_gain, s->coast_damping, s->coast_cap * 0.00027777778f);
        }
    } else if (c->unk_300 == 0) {
        game_spring(&c->speed, &g->speed_rate, 0.0f, s->brake_gain, s->brake_damping, s->brake_cap * 0.00027777778f);
    }
    if (c->speed < 0.0f) {
        neg = 1;
        spd = -c->speed;
    } else {
        spd = c->speed;
    }
    if ((neg == 0 && c->speed < 0.0015f) || (t == 0 && fabs_asm(c->speed) < 0.0025f)) {
        spd = 0.0f;
        c->speed = spd;
    }
    ratio = spd / (accel * NTSC_FRAME_TIME);
    if (1.0f < ratio) {
        ratio = 1.0f;
    }
    if (t == 0) {
        a = s->grip;
    } else if (c->unk_300) {
        a = s->slide_grip;
    } else {
        tmp = quad_ease_out(fabs_asm(vel.x));
        if (g->unk_710 & 1) {
            g->slide_frames += 1;
            a = lerp_us(s->grip, s->slide_grip, tmp);
        } else if (g->air_frames < 0x14 && g->unk_700 < s->target) {
            a = s->unk_7C;
        } else if (0.5f < ratio) {
            a = lerp_us(s->grip, s->unk_78, tmp);
        } else {
            a = s->grip;
        }
    }
    tmp = angle_between_us(o->rotation.z, fast_atan2_us(c->vel.x, c->vel.y));
    if (a < g->grip) {
        approach_float_us(&g->grip, a, g->unk_700 * 5.0f);
    } else {
        approach_float_us(&g->grip, a, g->unk_700);
    }
    a = s->unk_1C;
    b = s->unk_20;
    if ((g->unk_710 & 1) && 20.0f < (f32)g->slide_frames) {
        if (c->counter >= 0x1A || ratio < 0.5f || s->grip * 0.15f <= g->grip) {
            tmp = angle_between_us(o->rotation.z, g->rotation_z);
            g->unk_710 &= ~1;
            if (g->slide_frames >= 0xB && DEG_TO_RAD(25.0f) < tmp) {
                g->unk_710 |= 2;
                g->timer = 0x1E;
            }
        }
    }
    turn = lerp_us(s->unk_04 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME, s->unk_00 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME, ratio);
    lim = (1.0f - ratio) + 1.0f;
    if (1.9f < lim) {
        lim = 1.9f;
    }
    a = a * lim;
    if (neg) {
        a = a * 0.5f;
        turn = turn * 0.5f;
    }
    if (spd < s->full_turn_speed * NTSC_FRAME_TIME) {
        tmp = spd / (s->full_turn_speed * NTSC_FRAME_TIME);

        if (g->unk_714) {
            if (tmp < 0.7f) {
                tmp = 0.7f;
            }
        } else {
            if (tmp < 0.25f) {
                tmp = 0.25f;
            }
        }
        tmp = tmp * tmp;
        turn = turn * tmp;
    }
    if (g->unk_710 & 1) {
        a = a * 1.15f;
        turn = turn * 1.15f;
    }
    if (turn < (DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME)) {
        turn = DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
    }
    approach_float_us(&g->damping, turn, DEG_TO_RAD(20.0f) * NTSC_FRAME_TIME);
    if (t != 0) {
        if (c->unk_300) {
            if (yaw0 == *yawp) {
                c->angle -= c->angle * NTSC_FRAME_TIME;
                if (fabs_asm(c->angle) < 0.001f) {
                    c->angle = 0.0f;
                }
                o->rotation.z = angle_add_us(o->rotation.z, c->angle);
            } else {
                tmp = c->angle;
                angle_spring(&o->rotation.z, *yawp, &tmp, a, b, g->damping, 0);
                if (tmp != 0.0f) {
                    c->angle = tmp;
                }
            }
        } else {
            angle_spring(&o->rotation.z, *yawp, &c->angle, a, b, g->damping, 0);
        }
    } else {
        c->angle -= c->angle * NTSC_FRAME_TIME;
        if (fabs_asm(c->angle) < 0.005f) {
            c->angle = 0.0f;
        }
        o->rotation.z = angle_add_us(o->rotation.z, c->angle);
    }
    vec_sub_ab(&c->vel, &c->vel, &g->push_x);
    tmp = 0.0f;
    if (c->unk_300) {
        a = fast_atan2_us(c->vel.x, c->vel.y);
    } else {
        tmp = -o->rotation.y;
        if (neg) {
            a = angle_add_us(o->rotation.z, 3.1415927f);
        } else {
            a = o->rotation.z;
        }
    }
    dir_from_angles_us(&v0, spd, a, tmp);
    vec_scale_us(&v0, &v0, g->grip);
    vec_add_ab(&c->vel, &c->vel, &v0);
    if (c->unk_300) {
        a = 9.0f;
        if (g->unk_713 == 0) {
            a = s->unk_24;
        }
        c->vel.z -= a * 0.00027777778f;
        func_L01_0040C1F8(&c->vel, &c->vel, spd);
    } else {
        c->vel.z -= s->gravity * 0.00027777778f;
        if (c->vel.z < s->gravity * -3.0f * NTSC_FRAME_TIME) {
            c->vel.z = s->gravity * -3.0f * NTSC_FRAME_TIME;
        }
        clamp_vector_length(&c->vel, &c->vel, spd);
    }
    g->vel = c->vel;
    g->push_x -= g->push_x * 0.058333337f;
    if (fabs_asm(g->push_x) < 0.001f) {
        g->push_x = 0.0f;
    }
    g->push_y -= g->push_y * 0.058333337f;
    if (fabs_asm(g->push_y) < 0.001f) {
        g->push_y = 0.0f;
    }
    g->push_z -= g->push_z * 0.058333337f;
    if (fabs_asm(g->push_z) < 0.001f) {
        g->push_z = 0.0f;
    }
    vec_add_ab(&c->vel, &c->vel, &g->push_x);
    n = ball_damage_us(&o->position, 0, 4.0f, a0, 0);
    cnt = 0;
    for (i = 0; i < n; i++) {
        if (moby_is_class_type_9_mp(coll_query_moby_list_us[i]) != 0) {
            if (vec_distance_squared(coll_query_moby_list_us[i] + 0x10, &o->position) < 4.0f) {
                v80.x = fast_cos_us(o->rotation.z) * 0.2f;
                v80.y = fast_sin_us(o->rotation.z) * 0.2f;
                v80.z = 0.0f;
                damage_queue_add(coll_query_moby_list_us[i], a0, 0x10000, &o->position, &v80, 1.0f);
            }
        } else {
            r = moby_get_guber(coll_query_moby_list_us[i]);
            if (r != 0) {
                id = ((struct Moby *)coll_query_moby_list_us[i])->oclass;
                k = r[3] & 0xF;
                if (id == 0x107E || k == 0 || (k == 2 && id != 0x109F && id != 0x109D)) {
                    ((struct Moby *)coll_query_moby_list_us[i])->collision = 0;
                    list[cnt++] = coll_query_moby_list_us[i];
                }
            }
        }
    }
    g->unk_714 = 0;
    g->unk_7AF = 0;
    g->unk_7AF |= ((Probe_0052EE60)vehicle_type0_corner_collide)(a0, &o->position, &c->vel, &v10, fabs_asm(c->speed), 0.2f, &out, 1.5f, 0, &outv[0]);
    g->unk_7AF |= ((Probe_0052EE60)vehicle_type0_corner_collide)(a0, &o->position, &c->vel, &v10, fabs_asm(c->speed), 0.2f, &out, 1.5f, 1, &outv[1]) << 1;
    g->unk_7AF |= ((Probe_0052EE60)vehicle_type0_corner_collide)(a0, &o->position, &c->vel, &v10, fabs_asm(c->speed), 0.2f, &out, 1.5f, 2, &outv[2]) << 2;
    g->unk_7AF |= ((Probe_0052EE60)vehicle_type0_corner_collide)(a0, &o->position, &c->vel, &v10, fabs_asm(c->speed), 0.2f, &out, 1.5f, 3, &outv[3]) << 3;
    vec_add_ab(&o->position, &o->position, &c->vel);
    for (j = 0; j < 4; j++) {
        vec_rotate_by_matrix_us(&v0, &vehicle_type0_collision_corners_us[j], o->matrix);
        vec_add_ab(&v0, &v0, &o->position);
        if (coll_line_us(&outv[j], &v0, 2, a0, 0) != 0) {
            if (coll_result_mp_us.moby == 0) {
                c->unk_308 = 0;
                vehicle_guber_event_new(c, 0xFFFFFFFF, 6, mp_network_state_us.host_client);
                if (t != 0) {
                    if (!(c->unk_2F8 & 0x4000000)) {
                        (*(Fn_0052EE60 *)&((struct MpWidgetMethods *)t->vt)->get_size)(t, 0x76, 0, 0, 0);
                        t->unk_1A0A = 1;
                    }
                    vehicle_remove_driver_us(c, t, 0);
                    if (!(c->unk_2F8 & 0x4000000)) {
                        hero_die_mp_us(t, 1);
                        t->unk_1A0A = 1;
                    }
                }
                if (c->u != 0) {
                    u = c->u;
                    if (!(c->unk_2F8 & 0x4000000)) {
                        (*(Fn_0052EE60 *)&((struct MpWidgetMethods *)u->vt)->get_size)(u, 0x76, 0, 0, 0);
                        u->unk_1A0A = 1;
                    }
                    vehicle_remove_gunner_us(c, u, 0);
                    if (!(c->unk_2F8 & 0x4000000)) {
                        hero_die_mp_us(u, 1);
                        u->unk_1A0A = 1;
                    }
                }
            }
            break;
        }
    }
    vehicle_type0_suspension_us((MpHoverVehicleSuspensionUpdateView *)g);
    for (i = 0; i < cnt; i++) {
        ((struct VehicleType0DriveList *)list[i])->unk_98 = ((VehicleType0DriveListUnk24 *)((struct VehicleType0DriveList *)list[i])->unk_24)->unk_10;
    }
    if (c->unk_300) {
        if (!neg) {
            vec_scale_us(&v0, &world_up_mp_us, -0.0015f);
            vec_add_ba(&g->unk_660[0], &g->unk_660[0], &v0);
            vec_add_ab(&g->unk_660[1], &g->unk_660[1], &v0);
        }
        c->counter += 1;
        if (c->counter >= 0x15) {
            g->air_frames = 0;
        }
    } else {
        g->air_frames += 1;
        if (g->air_frames > 1000) {
            g->air_frames = 1000;
        }
        if (c->counter >= 0x1F) {
            g->unk_700 = s->unk_84;
        }
        approach_float_us(&g->unk_700, s->target, s->unk_88 * NTSC_FRAME_TIME);
        c->counter = 0;
        g->position_z = o->position.z;
    }
    for (i = 0; i < 4; i++) {
        vec_sub_ba(&v0, &D_L39_0024AC50_0052E8D8[i], &D_L39_0024ACD0_0052E8D8);
        vec3_cross_us(&v30, &g->unk_660[i], &v0);
        g->tilt_x = angle_add_us(g->tilt_x, v30.x);
        g->tilt_y = angle_add_us(g->tilt_y, v30.y);
        g->tilt_z = angle_add_us(g->tilt_z, v30.z);
    }
    g->tilt_x -= g->tilt_x * 0.33333334f;
    if (fabs_asm(g->tilt_x) < 0.0005f) {
        g->tilt_x = 0.0f;
    }
    g->tilt_y -= g->tilt_y * 0.33333334f;
    if (fabs_asm(g->tilt_y) < 0.0005f) {
        g->tilt_y = 0.0f;
    }
    g->tilt_z -= g->tilt_z * 0.16666667f;
    if (fabs_asm(g->tilt_z) < 0.0005f) {
        g->tilt_z = 0.0f;
    }
    o->rotation.x = angle_add_us(o->rotation.x, g->tilt_x);
    if (0.9f < fabs_asm(o->rotation.x)) {
        if (o->rotation.x < -0.9f) {
            o->rotation.x = -0.9f;
            if (g->tilt_x < 0.0f) {
                g->tilt_x = 0.0f;
            }
        } else if (0.9f < o->rotation.x) {
            o->rotation.x = 0.9f;
            if (0.0f < g->tilt_x) {
                g->tilt_x = 0.0f;
            }
        }
    }
    o->rotation.y = angle_add_us(o->rotation.y, g->tilt_y);
    if (0.9f < fabs_asm(o->rotation.y)) {
        if (o->rotation.y < -0.9f) {
            o->rotation.y = -0.9f;
            if (g->tilt_y < 0.0f) {
                g->tilt_y = 0.0f;
            }
        } else if (0.9f < o->rotation.y) {
            o->rotation.y = 0.9f;
            if (0.0f < g->tilt_y) {
                g->tilt_y = 0.0f;
            }
        }
    }
    o->rotation.z = angle_add_us(o->rotation.z, g->tilt_z);
    if (t != 0) {
        ((VehicleType0RiderUnk2524 *)t->unk_2524)->unk_10 = *(vu0_q *)&o->position;
        ((VehicleType0RiderUnk2524 *)t->unk_2524)->unk_F0 = *(vu0_q *)&o->rotation;
    }
    if (c->u != 0) {
        ((VehicleType0RiderUnk2524 *)c->u->unk_2524)->unk_10 = *(vu0_q *)&o->position;
        ((VehicleType0RiderUnk2524 *)c->u->unk_2524)->unk_F0 = *(vu0_q *)&o->rotation;
    }
    vehicle_check_fallen_us(c, 50.0f);
    if (c->unk_2F8 & 4) {
        if (t != 0 && t->unk_1A14) {
            t->position_x = o->position.x;
            t->position_y = o->position.y;
            t->position_z = o->position.z;
        }
        if (c->u != 0 && c->u->unk_1A14) {
            c->u->position_x = o->position.x;
            c->u->position_y = o->position.y;
            c->u->position_z = o->position.z;
        }
        c->position = o->position;
        *(vu0_q *)&c->unk_240 = *(vu0_q *)&o->rotation;
    }
    c->position2 = o->position;
    *(vu0_q *)&c->unk_260 = *(vu0_q *)&o->rotation;
    if (x) {
        for (i = 0; i < 7; i++) {
            if (g->unk_7B4[i] != -1) {

                ((struct Moby *)((u8 *)mp_moby_instances_us + (g->unk_7B4[i] << 8)))->collision = 0;
            }
        }
    }
}
/* localdecomp:end func_L39_0052E8D8 */
