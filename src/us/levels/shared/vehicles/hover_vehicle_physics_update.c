#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/vehicles_types.h"
#include "structs/pad.h"

/*
 * NTSC-U version of `hover_vehicle_physics_update` in
 * src/levels/shared/vehicles/hover_vehicle_gunner_anim_update.c: 60 Hz values (1/60 and 1/3600 for
 * 0.02 and 0.0004, no 1.44 velocity scales, frame counts 0x14/0x1A/11/0x1E/0x15/0x1F for
 * 0x11/0x16/9/0x19/0x12/0x1A, 20.0f, turn rates 5/6 of PAL's).
 */

/* localdecomp:start func_L09_003C78E0 */
extern s32 func_0038CB00_003C92E0(void *);
#include "vu0.h"

/* `hover_vehicle_physics_update_us`: the hover vehicle's per-frame physics (the player's vehicle). Same routine as
 * the multiplayer menu's `vehicle_type0_drive` (src/levels/shared/vehicles/mp_hover_vehicle_suspension_update.c), with the player
 * (hero globals) where that one has a rider pointer. */

extern u8 *moby_array_base_tyhrranosis_us;
extern u8 *hero_pad_us;
extern s32 level_current_us;
extern struct Hero hero_us;
extern u8 *coll_query_mobys_tyhrranosis_us[];
extern vu0_v4 world_up_axis_tyhrranosis_us __attribute__((section(".sdata")));
__asm__(".extern D_L09_001D9BA0, 16");
extern vu0_v4 hover_vehicle_probe_offsets_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE910, 4");
__asm__(".extern D_L09_001DE990, 8");
extern vu0_v4 hover_vehicle_tilt_pivot_us __attribute__((section(".sdata")));

extern void matrix_transpose_rotation_us(void *, void *);
extern f32 angle_sub_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);
extern f32 quad_ease_out(f32);
extern f32 lerp_us(f32, f32, f32);
extern f32 vec3_scale_in_place_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern f32 angle_spring(void *, f32, void *, f32, f32, f32, s32);
extern void func_00382760(void *, f32, f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_L01_0040C1F8(void *, void *, f32);
extern void clamp_vector_length(void *, void *, f32);
extern s32 ball_damage_us(void *, f32, s32, void *, s32);
extern s32 moby_is_class_500_to_540_us(void *);
extern f32 vec_distance_squared(void *, void *);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void damage_queue_add(void *, void *, s32, void *, void *, f32);
extern void hover_vehicle_suspension_update_us(u8 *);
extern void func_0038CE90(void *, void *, void *);
extern void func_003C7C38(void *);
extern f32 approach_float_us(f32 *, f32, f32);
extern s32 hover_vehicle_corner_collide_us(u8 *m, vu0_v4 *result, vu0_v4 *velocity, vu0_v4 *hit, s32 *unused, s32 side, vu0_v4 *origin,
                             f32 speed, f32 unusedf, f32 radius);

/* The pvars of the moby at HoverVehiclePhysicsVars.unk_7B0. */
struct HoverVehicleGunVars {
    /* 0x00 */ u8 unk_00[0x54];
    /* 0x54 */ struct Moby *gun;
};
typedef struct HoverVehicleLinkedMoby {
    u8 pad_00[0x10];
    vu0_v4 pos;
    u8 pad_20[0x4];
    u8 *pclass;
    u8 pad28[0x2C];
    struct HoverVehicleLinkedMoby *first_joint_layer;
    u8 pad58[0x10];
    struct HoverVehicleLinkedMoby *pvar;
    u8 pad6C[0x2C];
    s32 collision;
    s32 ray_coll;
    u8 pad_A0[0x50];
    vu0_v4 rotation;
} HoverVehicleLinkedMoby;

typedef s32 (*Probe_003C92E0)(u8 *, vu0_v4 *, vu0_v4 *, vu0_v4 *, f32, f32, s32 *, f32, s32, vu0_v4 *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x54];
    /* 0x54 */ u8 *unk_54;
    /* 0x58 */ u8 pad_58[0x40];
    /* 0x98 */ s32 unk_98;
} HoverVehiclePhysicsUpdateData;


typedef struct {
    /* 0x00 */ u8 pad_00[0x98];
    /* 0x98 */ s32 unk_98;
} HoverVehiclePhysicsUpdateDataUnk54;


static __inline__ void vzero_003C92E0(vu0_v4 *v) {
    qzero(v);
}

/* Moves a hover vehicle: thrust, turning, gravity, and the push of the ground and of walls. */
void hover_vehicle_physics_update_us(u8 *a0) {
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
    /* FAKEMATCH: g declared after s and only o's dead initialiser kept (c/yaw0's dropped): the gcse hash order of the
     * hoisted addresses &g->f6D8, &g->f6F8, &outv[2], &out (their spill-slot order) comes out as on NTSC-U. */
    struct Moby *o = 0;
    HoverVehiclePhysicsUpdateHoverVehicleMotion *c;
    VehicleType0Handling *s = 0;
    HoverVehiclePhysicsVars *g;
    struct Pad *m;
    struct HoverVehicleGunVars *u = 0;
    struct Moby *e = 0;
    HoverVehiclePhysicsUpdateData *r = 0;
    u8 *base = 0;
    f32 *yawp;
    s32 neg;
    s32 i;
    s32 j = 0;
    s32 n = 0;
    f32 yaw0;
    f32 spd = 0.0f;
    f32 ratio = 0.0f;
    f32 accel = 0.0f;
    f32 a = 0.0f;
    f32 b = 0.0f;
    f32 turn = 0.0f;
    f32 lim = 0.0f;

    o = (struct Moby *)a0;
    neg = 0;
    m = 0;
    yawp = 0;
    g = o->pvar;
    yaw0 = o->rotation.z;
    c = g->c;
    out = 0;
    if (g->s == 0) {
        return;
    }
    s = g->s;
    if (o->class_byte == 0xB && (g->unk_710 & 8)) {
        return;
    }
    base = moby_array_base_tyhrranosis_us;
    for (i = 0; i < 7; i++) {
        if (g->unk_7B4[i] != -1) {
            e = base + (g->unk_7B4[i] << 8);
            e->collision = e->pclass->collision;
        }
    }
    if (g->moby_index != -1) {
        u = ((struct Moby *)(moby_array_base_tyhrranosis_us + (g->moby_index << 8)))->pvar;
        if (u->gun != 0) {
            u->gun->collision = u->gun->pclass->collision;
            func_003C7C38(u->gun);
        }
    }
    if (o->state == 3) {
        ((struct HoverVehicleLinkedMoby *)hero_us.body_moby)->ray_coll = -1;
        func_003C7C38(hero_us.body_moby);
    }
    /* FAKEMATCH: c/o->matrix pinned to $4/$5 and the vel copy through a $3 temp, with a volatile barrier before the
     * store, so retail's order (move a0; lq; addiu fp; lwc1 f20; lui/lw s2; jal; sq in the delay slot) comes out. */
    {
        register void *r4 __asm__("$4") = c;
        register void *r5 __asm__("$5") = o->matrix;
        register vu0_q t __asm__("$3") = *(vu0_q *)&hero_us.stick_x;
    a = hero_us.stick_mag;
    yawp = &hero_us.move_angle;
    m = (struct Pad *)hero_pad_us;
        __asm__ volatile(""); /* FAKEMATCH: barrier, sq after the m load */
        *(vu0_q *)&vel = t;
        matrix_transpose_rotation_us(r4, r5);
    }
    if (c->speed < 0.0f) {
        neg = 1;
    }
    oldpos = o->position;
    for (j = 0; j < 4; j++) {
        vzero_003C92E0(&g->unk_660[j]);
    }
    accel = s->top_speed;
    if (o->state == 2) {
        yaw0 = *yawp;
        tmp = vel.x * a * s->unk_18;
        if (c->unk_128) {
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
            if (level_current_us == 0x15CC || level_current_us == 0xBC2 || level_current_us == 0x18) {
                if ((m->held & 4) || (g->unk_710 & 2)) {
                    if (func_0038CB00_003C92E0(&g->unk_71E) != 0) { /* per-caller name: the file declares timer_tick_short_us void, retail tests its return */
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
            g->unk_70C = o->rotation.z;
            g->slide_frames = 0;
        }
        if ((((m->held & 0x80) && !(g->unk_710 & 8)) || ((g->unk_710 & 8) && 0.0f < c->speed)) && c->unk_128 == 0) {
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
    } else if (c->unk_128 == 0) {
        game_spring(&c->speed, &g->speed_rate, 0.0f, s->brake_gain, s->brake_damping, s->brake_cap * 0.00027777778f);
    }
    if (c->speed < 0.0f) {
        neg = 1;
        spd = -c->speed;
    } else {
        spd = c->speed;
    }
    if ((neg == 0 && c->speed < 0.0015f) || (o->state != 2 && fabs_asm(c->speed) < 0.0025f)) {
        spd = 0.0f;
        c->speed = spd;
    }
    ratio = spd / (accel * NTSC_FRAME_TIME);
    if (1.0f < ratio) {
        ratio = 1.0f;
    }
    if (o->state != 2) {
        a = s->grip;
    } else if (c->unk_128) {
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
    tmp = angle_between_us(o->rotation.z, vec3_scale_in_place_us(c->vel.x, c->vel.y));
    if (a < g->grip) {
        approach_float_us(&g->grip, a, g->unk_700 * 5.0f);
    } else {
        approach_float_us(&g->grip, a, g->unk_700);
    }
    a = s->unk_1C;
    b = s->unk_20;
    if ((g->unk_710 & 1) && 20.0f < (f32)g->slide_frames) {
        if (c->counter >= 0x1A || ratio < 0.5f || s->grip * 0.15f <= g->grip) {
            tmp = angle_between_us(o->rotation.z, g->unk_70C);
            g->unk_710 &= ~1;
            if (g->slide_frames >= 11 && DEG_TO_RAD(25.0f) < tmp) {
                g->unk_710 |= 2;
                g->unk_71E = 0x1E;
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
    if (o->state == 2) {
        if (c->unk_128) {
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
    if (c->unk_128) {
        a = vec3_scale_in_place_us(c->vel.x, c->vel.y);
    } else {
        tmp = -o->rotation.y;
        if (neg) {
            a = angle_add_us(o->rotation.z, 3.1415927f);
        } else {
            a = o->rotation.z;
        }
    }
    func_00382760(&v0, spd, a, tmp);
    func_0038CE20(&v0, &v0, g->grip);
    vec_add_ab(&c->vel, &c->vel, &v0);
    if (c->unk_128) {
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
    g->unk_620 = c->vel;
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
    n = ball_damage_us(&o->position, 4.0f, 0, a0, 0);
    for (i = 0; i < n; i++) {
        if (moby_is_class_500_to_540_us(coll_query_mobys_tyhrranosis_us[i]) != 0) {
            if (vec_distance_squared(coll_query_mobys_tyhrranosis_us[i] + 0x10, &o->position) < 4.0f) {
                v80.x = fast_cos_us(o->rotation.z) * 0.2f;
                v80.y = fast_sin_us(o->rotation.z) * 0.2f;
                v80.z = 0.0f;
                damage_queue_add(coll_query_mobys_tyhrranosis_us[i], a0, 0x10000, &o->position, &v80, 1.0f);
            }
        }
    }
    g->unk_714 = 0;
    g->unk_7AF = 0;
    g->unk_7AF |= ((Probe_003C92E0)hover_vehicle_corner_collide_us)(a0, &o->position, &c->vel, &v10, fabs_asm(c->speed), 0.2f, &out, 1.5f, 0, &outv[0]);
    g->unk_7AF |= ((Probe_003C92E0)hover_vehicle_corner_collide_us)(a0, &o->position, &c->vel, &v10, fabs_asm(c->speed), 0.2f, &out, 1.5f, 1, &outv[1]) << 1;
    g->unk_7AF |= ((Probe_003C92E0)hover_vehicle_corner_collide_us)(a0, &o->position, &c->vel, &v10, fabs_asm(c->speed), 0.2f, &out, 1.5f, 2, &outv[2]) << 2;
    /* FAKEMATCH: a0, &v10 and the raw c->f138 pinned to $4/$7/$f12 and tied in one empty asm, so the fourth
     * probe call sets up lw a3; move a0; ...; lwc1 f12; addiu t1; lw t0; abs.s; jal; lw t2 as in retail. */
    {
        register u8 *r4 __asm__("$4") = a0;
        register vu0_v4 *r7 __asm__("$7") = &v10;
        register f32 f12 __asm__("$f12") = c->speed;
        __asm__("" : "+r"(r4), "+r"(r7), "+f"(f12));
        g->unk_7AF |= ((Probe_003C92E0)hover_vehicle_corner_collide_us)(r4, &o->position, &c->vel, r7, __builtin_fabsf(f12), 0.2f, &out, 1.5f, 3, &outv[3]) << 3;
    }
    vec_add_ab(&o->position, &o->position, &c->vel);
    hover_vehicle_suspension_update_us((u8 *)g);
    if (c->unk_128) {
        if (!neg) {
            func_0038CE20(&v0, &world_up_axis_tyhrranosis_us, -0.0015f);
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
        g->pos_z = o->position.z;
    }
    for (j = 0; j < 4; j++) {
        vec_sub_ba(&v0, &hover_vehicle_probe_offsets_us[j], &hover_vehicle_tilt_pivot_us);
        func_0038CE90(&v30, &g->unk_660[j], &v0);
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
    if (o->state == 2) {
        *(vu0_q *)&hero_us.pos = *(vu0_q *)&o->position;
        *(vu0_q *)&hero_us.rot = *(vu0_q *)&o->rotation.x;
        ((struct HoverVehicleLinkedMoby *)hero_us.body_moby)->pos = o->position;
        *(vu0_q *)&((struct HoverVehicleLinkedMoby *)hero_us.body_moby)->rotation = *(vu0_q *)&o->rotation.x;
        hero_us.body_center = o->position;
        hero_us.body_center.z += 0.5f;
    }
    if (g->moby_index != -1) {
        r = *(u8 **)&((struct Moby *)(moby_array_base_tyhrranosis_us + (g->moby_index << 8)))->pvar;
        if (r->unk_54 != 0) {
            ((HoverVehiclePhysicsUpdateDataUnk54 *)r->unk_54)->unk_98 = 0;
        }
    }
    if (o->state == 3) {
        ((struct HoverVehicleLinkedMoby *)hero_us.body_moby)->ray_coll = 0;
        func_003C7C38(hero_us.body_moby);
    }
    for (i = 0; i < 7; i++) {
        if (g->unk_7B4[i] != -1) {
            ((struct Moby *)(moby_array_base_tyhrranosis_us + (g->unk_7B4[i] << 8)))->collision = 0;
        }
    }
}
/* localdecomp:end func_L09_003C78E0 */
