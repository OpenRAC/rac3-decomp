#include "common.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L09_003C92E0: 60 Hz values (1/60 and 1/3600 for 0.02 and 0.0004, no 1.44 velocity
 * scales, frame counts 0x14/0x1A/11/0x1E/0x15/0x1F for 0x11/0x16/9/0x19/0x12/0x1A, 20.0f, turn rates 5/6 of PAL's). */

/* localdecomp:start func_L09_003C78E0 */
extern s32 func_0038CB00_003C92E0(void *);
#include "vu0.h"

/* `hover_vehicle_physics_update_us`: the hover vehicle's per-frame physics (the player's vehicle). Same routine as
 * the multiplayer menu's func_L39_0052EE60 (src/levels/shared/L39_0052DF20.c), with the player
 * (hero globals) where that one has a rider pointer. */

extern u8 *moby_array_base_tyhrranosis_us;
extern u8 *hero_pad_us;
extern s32 level_current_us;
extern u8 hero_us[];
extern u8 *coll_query_mobys_tyhrranosis_us[];
extern vu0_v4 world_up_axis_tyhrranosis_us __attribute__((section(".sdata")));
__asm__(".extern D_L09_001D9BA0, 16");
extern vu0_v4 hover_vehicle_probe_offsets_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE910, 4");
__asm__(".extern D_L09_001DE990, 8");
extern vu0_v4 hover_vehicle_tilt_pivot_us __attribute__((section(".sdata")));

extern void func_0038D5B0(void *, void *);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);
extern f32 quad_ease_out(f32);
extern f32 func_003C4088(f32, f32, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern f32 angle_spring(void *, f32, void *, f32, f32, f32, s32);
extern void func_00382760(void *, f32, f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_L01_0040C1F8(void *, void *, f32);
extern void clamp_vector_length(void *, void *, f32);
extern s32 func_003D4D00(void *, f32, s32, void *, s32);
extern s32 func_003C4B50(void *);
extern f32 vec_distance_squared(void *, void *);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void damage_queue_add(void *, void *, s32, void *, void *, f32);
extern void hover_vehicle_suspension_update_us(u8 *);
extern void func_0038CE90(void *, void *, void *);
extern void func_003C7C38(void *);
extern f32 func_003C4138(f32 *, f32, f32);
extern s32 hover_vehicle_corner_collide_us(u8 *m, vu0_v4 *result, vu0_v4 *velocity, vu0_v4 *hit, s32 *unused, s32 side, vu0_v4 *origin,
                             f32 speed, f32 unusedf, f32 radius);

typedef struct HoverVehicleLinkedMoby {
    u8 pad0[0x24];
    u8 *f24;
    u8 pad28[0x2C];
    struct HoverVehicleLinkedMoby *f54;
    u8 pad58[0x10];
    struct HoverVehicleLinkedMoby *f68;
    u8 pad6C[0x2C];
    s32 f98;
    s32 f9C;
    u8 padA0[0x60];
} HoverVehicleLinkedMoby;
typedef struct HoverVehiclePad {
    u8 pad0[0x1A0];
    s32 f1A0;
} HoverVehiclePad;
typedef struct HoverVehicleHero {
    u8 pad0[0x80];
    vu0_v4 pos;
    vu0_v4 rot;
    u8 padA0[0x30];
    vu0_v4 campos;
    u8 padE0[0xC0];
    f32 yaw;
    u8 pad1A4[0x20BC];
    vu0_v4 vel;
    u8 pad2270[0x350];
    HoverVehicleLinkedMoby *f25C0;
    u8 pad25C4[0x274];
    f32 f2838;
} HoverVehicleHero;
typedef struct HoverVehicleMotion {
    u8 pad0[0xC0];
    vu0_v4 vel;
    u8 padD0[0x8];
    f32 fD8;
    u8 padDC[0x4C];
    s16 f128;
    s16 f12A;
    u8 pad12C[0xC];
    f32 f138;
} HoverVehicleMotion;
typedef struct HoverVehicleHandling {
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
} HoverVehicleHandling;
typedef struct HoverVehiclePhysicsVars {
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
    HoverVehicleMotion *c;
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
    HoverVehicleHandling *s;
    u8 pad724[0x68];
    u16 f78C;
    u8 pad78E[0x21];
    u8 f7AF;
    s32 f7B0;
    s32 f7B4[7];
} HoverVehiclePhysicsVars;
typedef struct HoverVehicleMoby09 {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 f20;
    u8 pad21[0x47];
    HoverVehiclePhysicsVars *g;
    u8 pad6C[0x50];
    u8 fBC;
    u8 padBD[0x3];
    vu0_v4 mtx[3];
    f32 fF0;
    f32 fF4;
    f32 fF8;
} HoverVehicleMoby09;

typedef s32 (*Probe_003C92E0)(u8 *, vu0_v4 *, vu0_v4 *, vu0_v4 *, f32, f32, s32 *, f32, s32, vu0_v4 *);

static __inline__ void vzero_003C92E0(vu0_v4 *v) {
    qzero(v);
}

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
    HoverVehicleMoby09 *o = 0;
    HoverVehicleMotion *c;
    HoverVehicleHandling *s = 0;
    HoverVehiclePhysicsVars *g;
    HoverVehiclePad *m;
    HoverVehicleLinkedMoby *u = 0;
    u8 *e = 0;
    u8 *r = 0;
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

    o = (HoverVehicleMoby09 *)a0;
    neg = 0;
    m = 0;
    yawp = 0;
    g = o->g;
    yaw0 = o->fF8;
    c = g->c;
    out = 0;
    if (g->s == 0) {
        return;
    }
    s = g->s;
    if (o->fBC == 0xB && (g->f710 & 8)) {
        return;
    }
    base = (u8 *)moby_array_base_tyhrranosis_us;
    for (i = 0; i < 7; i++) {
        if (g->f7B4[i] != -1) {
            e = base + (g->f7B4[i] << 8);
            *(s32 *)(e + 0x98) = *(s32 *)(*(u8 **)(e + 0x24) + 0x10);
        }
    }
    if (g->f7B0 != -1) {
        u = ((HoverVehicleLinkedMoby *)(moby_array_base_tyhrranosis_us + (g->f7B0 << 8)))->f68;
        if (u->f54 != 0) {
            u->f54->f98 = *(s32 *)(u->f54->f24 + 0x10);
            func_003C7C38(u->f54);
        }
    }
    if (o->f20 == 3) {
        ((HoverVehicleHero *)hero_us)->f25C0->f9C = -1;
        func_003C7C38(((HoverVehicleHero *)hero_us)->f25C0);
    }
    /* FAKEMATCH: c/o->mtx pinned to $4/$5 and the vel copy through a $3 temp, with a volatile barrier before the
     * store, so retail's order (move a0; lq; addiu fp; lwc1 f20; lui/lw s2; jal; sq in the delay slot) comes out. */
    {
        register void *r4 __asm__("$4") = c;
        register void *r5 __asm__("$5") = o->mtx;
        register vu0_q t __asm__("$3") = *(vu0_q *)&((HoverVehicleHero *)hero_us)->vel;
    a = ((HoverVehicleHero *)hero_us)->f2838;
    yawp = &((HoverVehicleHero *)hero_us)->yaw;
    m = (HoverVehiclePad *)hero_pad_us;
        __asm__ volatile(""); /* FAKEMATCH: barrier, sq after the m load */
        *(vu0_q *)&vel = t;
        func_0038D5B0(r4, r5);
    }
    if (c->f138 < 0.0f) {
        neg = 1;
    }
    *(vu0_q *)&oldpos = *(vu0_q *)&o->pos;
    for (j = 0; j < 4; j++) {
        vzero_003C92E0(&g->v660[j]);
    }
    accel = s->f0C;
    if (o->f20 == 2) {
        yaw0 = *yawp;
        tmp = vel.x * a * s->f18;
        if (c->f128) {
            tmp = tmp * 0.15f;
        }
        if (neg) {
            *yawp = func_0038DB00(o->fF8, tmp * 0.017453292f * 0.016666668f);
        } else {
            *yawp = func_0038DAB8(o->fF8, tmp * 0.017453292f * 0.016666668f);
        }
        if ((m->f1A0 & 0x40) && !(g->f710 & 8)) {
            g->f78C += 1;
            a = s->f30;
            b = s->f34;
            if (level_current_us == 0x15CC || level_current_us == 0xBC2 || level_current_us == 0x18) {
                if ((m->f1A0 & 4) || (g->f710 & 2)) {
                    if (func_0038CB00_003C92E0(&g->f71E) != 0) { /* per-caller name: the file declares func_0038CB00 void, retail tests its return */
                        g->f710 &= ~2;
                    }
                    a = a + a;
                    accel = s->f10;
                }
            }
            if (m->f1A0 & 4) {
                accel = accel * 0.8f;
            }
            if (g->f713) {
                a = 0.12f;
                b = 0.1f;
                accel = 23.5f;
            }
            game_spring(&c->f138, &g->f6D4, accel * 0.016666668f, a, b, s->f2C * 0.00027777778f);
        } else {
            g->f78C -= 2;
        }
        if (!(g->f710 & 1) && (m->f1A0 & 4) && 0.05f < fabs_asm(vel.x)) {
            g->f710 |= 1;
            g->f70C = o->fF8;
            g->f71C = 0;
        }
        if ((((m->f1A0 & 0x80) && !(g->f710 & 8)) || ((g->f710 & 8) && 0.0f < c->f138)) && c->f128 == 0) {
            if (c->f138 <= 0.0f) {
                game_spring(&c->f138, &g->f6D4, s->f14 * 0.016666668f, s->f3C, s->f40, s->f38 * 0.00027777778f);
            } else if ((m->f1A0 & 0x40) && !(g->f710 & 8)) {
                game_spring(&c->f138, &g->f6D4, s->f0C * 0.6f * 0.016666668f, s->f30, s->f34, s->f2C * 0.00027777778f);
            } else {
                game_spring(&c->f138, &g->f6D4, 0.0f, s->f54, s->f58, s->f50 * 0.00027777778f);
            }
        }
        if (!(m->f1A0 & 0xC0)) {
            game_spring(&c->f138, &g->f6D4, 0.0f, s->f48, s->f4C, s->f44 * 0.00027777778f);
        }
    } else if (c->f128 == 0) {
        game_spring(&c->f138, &g->f6D4, 0.0f, s->f54, s->f58, s->f50 * 0.00027777778f);
    }
    if (c->f138 < 0.0f) {
        neg = 1;
        spd = -c->f138;
    } else {
        spd = c->f138;
    }
    if ((neg == 0 && c->f138 < 0.0015f) || (o->f20 != 2 && fabs_asm(c->f138) < 0.0025f)) {
        spd = 0.0f;
        c->f138 = spd;
    }
    ratio = spd / (accel * 0.016666668f);
    if (1.0f < ratio) {
        ratio = 1.0f;
    }
    if (o->f20 != 2) {
        a = s->f70;
    } else if (c->f128) {
        a = s->f74;
    } else {
        tmp = quad_ease_out(fabs_asm(vel.x));
        if (g->f710 & 1) {
            g->f71C += 1;
            a = func_003C4088(s->f70, s->f74, tmp);
        } else if (g->f71A < 0x14 && g->f700 < s->f80) {
            a = s->f7C;
        } else if (0.5f < ratio) {
            a = func_003C4088(s->f70, s->f78, tmp);
        } else {
            a = s->f70;
        }
    }
    tmp = func_0038DBA0(o->fF8, func_0038D160(c->vel.x, c->vel.y));
    if (a < g->f6D8) {
        func_003C4138(&g->f6D8, a, g->f700 * 5.0f);
    } else {
        func_003C4138(&g->f6D8, a, g->f700);
    }
    a = s->f1C;
    b = s->f20;
    if ((g->f710 & 1) && 20.0f < (f32)g->f71C) {
        if (c->f12A >= 0x1A || ratio < 0.5f || s->f70 * 0.15f <= g->f6D8) {
            tmp = func_0038DBA0(o->fF8, g->f70C);
            g->f710 &= ~1;
            if (g->f71C >= 11 && 0.43633232f < tmp) {
                g->f710 |= 2;
                g->f71E = 0x1E;
            }
        }
    }
    turn = func_003C4088(s->f04 * 0.017453292f * 0.016666668f, s->f00 * 0.017453292f * 0.016666668f, ratio);
    lim = (1.0f - ratio) + 1.0f;
    if (1.9f < lim) {
        lim = 1.9f;
    }
    a = a * lim;
    if (neg) {
        a = a * 0.5f;
        turn = turn * 0.5f;
    }
    if (spd < s->f08 * 0.016666668f) {
        tmp = spd / (s->f08 * 0.016666668f);

        if (g->f714) {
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
    if (g->f710 & 1) {
        a = a * 1.15f;
        turn = turn * 1.15f;
    }
    if (turn < 0.00029088822f) {
        turn = 0.00029088822f;
    }
    func_003C4138(&g->f6F8, turn, 0.0058177644f);
    if (o->f20 == 2) {
        if (c->f128) {
            if (yaw0 == *yawp) {
                c->fD8 -= c->fD8 * 0.016666668f;
                if (fabs_asm(c->fD8) < 0.001f) {
                    c->fD8 = 0.0f;
                }
                o->fF8 = func_0038DAB8(o->fF8, c->fD8);
            } else {
                tmp = c->fD8;
                angle_spring(&o->fF8, *yawp, &tmp, a, b, g->f6F8, 0);
                if (tmp != 0.0f) {
                    c->fD8 = tmp;
                }
            }
        } else {
            angle_spring(&o->fF8, *yawp, &c->fD8, a, b, g->f6F8, 0);
        }
    } else {
        c->fD8 -= c->fD8 * 0.016666668f;
        if (fabs_asm(c->fD8) < 0.005f) {
            c->fD8 = 0.0f;
        }
        o->fF8 = func_0038DAB8(o->fF8, c->fD8);
    }
    vec_sub_ab(&c->vel, &c->vel, &g->f6A0);
    tmp = 0.0f;
    if (c->f128) {
        a = func_0038D160(c->vel.x, c->vel.y);
    } else {
        tmp = -o->fF4;
        if (neg) {
            a = func_0038DAB8(o->fF8, 3.1415927f);
        } else {
            a = o->fF8;
        }
    }
    func_00382760(&v0, spd, a, tmp);
    func_0038CE20(&v0, &v0, g->f6D8);
    vec_add_ab(&c->vel, &c->vel, &v0);
    if (c->f128) {
        a = 9.0f;
        if (g->f713 == 0) {
            a = s->f24;
        }
        c->vel.z -= a * 0.00027777778f;
        func_L01_0040C1F8(&c->vel, &c->vel, spd);
    } else {
        c->vel.z -= s->f28 * 0.00027777778f;
        if (c->vel.z < s->f28 * -3.0f * 0.016666668f) {
            c->vel.z = s->f28 * -3.0f * 0.016666668f;
        }
        clamp_vector_length(&c->vel, &c->vel, spd);
    }
    *(vu0_q *)&g->v620 = *(vu0_q *)&c->vel;
    g->f6A0 -= g->f6A0 * 0.058333337f;
    if (fabs_asm(g->f6A0) < 0.001f) {
        g->f6A0 = 0.0f;
    }
    g->f6A4 -= g->f6A4 * 0.058333337f;
    if (fabs_asm(g->f6A4) < 0.001f) {
        g->f6A4 = 0.0f;
    }
    g->f6A8 -= g->f6A8 * 0.058333337f;
    if (fabs_asm(g->f6A8) < 0.001f) {
        g->f6A8 = 0.0f;
    }
    vec_add_ab(&c->vel, &c->vel, &g->f6A0);
    n = func_003D4D00(&o->pos, 4.0f, 0, a0, 0);
    for (i = 0; i < n; i++) {
        if (func_003C4B50(coll_query_mobys_tyhrranosis_us[i]) != 0) {
            if (vec_distance_squared(coll_query_mobys_tyhrranosis_us[i] + 0x10, &o->pos) < 4.0f) {
                v80.x = func_0038D098(o->fF8) * 0.2f;
                v80.y = func_0038D0B0(o->fF8) * 0.2f;
                v80.z = 0.0f;
                damage_queue_add(coll_query_mobys_tyhrranosis_us[i], a0, 0x10000, &o->pos, &v80, 1.0f);
            }
        }
    }
    g->f714 = 0;
    g->f7AF = 0;
    g->f7AF |= ((Probe_003C92E0)hover_vehicle_corner_collide_us)(a0, &o->pos, &c->vel, &v10, fabs_asm(c->f138), 0.2f, &out, 1.5f, 0, &outv[0]);
    g->f7AF |= ((Probe_003C92E0)hover_vehicle_corner_collide_us)(a0, &o->pos, &c->vel, &v10, fabs_asm(c->f138), 0.2f, &out, 1.5f, 1, &outv[1]) << 1;
    g->f7AF |= ((Probe_003C92E0)hover_vehicle_corner_collide_us)(a0, &o->pos, &c->vel, &v10, fabs_asm(c->f138), 0.2f, &out, 1.5f, 2, &outv[2]) << 2;
    /* FAKEMATCH: a0, &v10 and the raw c->f138 pinned to $4/$7/$f12 and tied in one empty asm, so the fourth
     * probe call sets up lw a3; move a0; ...; lwc1 f12; addiu t1; lw t0; abs.s; jal; lw t2 as in retail. */
    {
        register u8 *r4 __asm__("$4") = a0;
        register vu0_v4 *r7 __asm__("$7") = &v10;
        register f32 f12 __asm__("$f12") = c->f138;
        __asm__("" : "+r"(r4), "+r"(r7), "+f"(f12));
        g->f7AF |= ((Probe_003C92E0)hover_vehicle_corner_collide_us)(r4, &o->pos, &c->vel, r7, __builtin_fabsf(f12), 0.2f, &out, 1.5f, 3, &outv[3]) << 3;
    }
    vec_add_ab(&o->pos, &o->pos, &c->vel);
    hover_vehicle_suspension_update_us((u8 *)g);
    if (c->f128) {
        if (!neg) {
            func_0038CE20(&v0, &world_up_axis_tyhrranosis_us, -0.0015f);
            vec_add_ba(&g->v660[0], &g->v660[0], &v0);
            vec_add_ab(&g->v660[1], &g->v660[1], &v0);
        }
        c->f12A += 1;
        if (c->f12A >= 0x15) {
            g->f71A = 0;
        }
    } else {
        g->f71A += 1;
        if (g->f71A > 1000) {
            g->f71A = 1000;
        }
        if (c->f12A >= 0x1F) {
            g->f700 = s->f84;
        }
        func_003C4138(&g->f700, s->f80, s->f88 * 0.016666668f);
        c->f12A = 0;
        g->f6DC = o->pos.z;
    }
    for (j = 0; j < 4; j++) {
        vec_sub_ba(&v0, &hover_vehicle_probe_offsets_us[j], &hover_vehicle_tilt_pivot_us);
        func_0038CE90(&v30, &g->v660[j], &v0);
        g->f650 = func_0038DAB8(g->f650, v30.x);
        g->f654 = func_0038DAB8(g->f654, v30.y);
        g->f658 = func_0038DAB8(g->f658, v30.z);
    }
    g->f650 -= g->f650 * 0.33333334f;
    if (fabs_asm(g->f650) < 0.0005f) {
        g->f650 = 0.0f;
    }
    g->f654 -= g->f654 * 0.33333334f;
    if (fabs_asm(g->f654) < 0.0005f) {
        g->f654 = 0.0f;
    }
    g->f658 -= g->f658 * 0.16666667f;
    if (fabs_asm(g->f658) < 0.0005f) {
        g->f658 = 0.0f;
    }
    o->fF0 = func_0038DAB8(o->fF0, g->f650);
    if (0.9f < fabs_asm(o->fF0)) {
        if (o->fF0 < -0.9f) {
            o->fF0 = -0.9f;
            if (g->f650 < 0.0f) {
                g->f650 = 0.0f;
            }
        } else if (0.9f < o->fF0) {
            o->fF0 = 0.9f;
            if (0.0f < g->f650) {
                g->f650 = 0.0f;
            }
        }
    }
    o->fF4 = func_0038DAB8(o->fF4, g->f654);
    if (0.9f < fabs_asm(o->fF4)) {
        if (o->fF4 < -0.9f) {
            o->fF4 = -0.9f;
            if (g->f654 < 0.0f) {
                g->f654 = 0.0f;
            }
        } else if (0.9f < o->fF4) {
            o->fF4 = 0.9f;
            if (0.0f < g->f654) {
                g->f654 = 0.0f;
            }
        }
    }
    o->fF8 = func_0038DAB8(o->fF8, g->f658);
    if (o->f20 == 2) {
        *(vu0_q *)&((HoverVehicleHero *)hero_us)->pos = *(vu0_q *)&o->pos;
        *(vu0_q *)&((HoverVehicleHero *)hero_us)->rot = *(vu0_q *)&o->fF0;
        *(vu0_q *)((u8 *)((HoverVehicleHero *)hero_us)->f25C0 + 0x10) = *(vu0_q *)&o->pos;
        *(vu0_q *)((u8 *)((HoverVehicleHero *)hero_us)->f25C0 + 0xF0) = *(vu0_q *)&o->fF0;
        *(vu0_q *)&((HoverVehicleHero *)hero_us)->campos = *(vu0_q *)&o->pos;
        ((HoverVehicleHero *)hero_us)->campos.z += 0.5f;
    }
    if (g->f7B0 != -1) {
        r = *(u8 **)(moby_array_base_tyhrranosis_us + (g->f7B0 << 8) + 0x68);
        if (*(u8 **)(r + 0x54) != 0) {
            *(s32 *)(*(u8 **)(r + 0x54) + 0x98) = 0;
        }
    }
    if (o->f20 == 3) {
        ((HoverVehicleHero *)hero_us)->f25C0->f9C = 0;
        func_003C7C38(((HoverVehicleHero *)hero_us)->f25C0);
    }
    for (i = 0; i < 7; i++) {
        if (g->f7B4[i] != -1) {
            ((HoverVehicleLinkedMoby *)(moby_array_base_tyhrranosis_us + (g->f7B4[i] << 8)))->f98 = 0;
        }
    }
}
/* localdecomp:end func_L09_003C78E0 */
