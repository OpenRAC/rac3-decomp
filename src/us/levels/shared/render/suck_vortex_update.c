#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

typedef struct { vu0_v4 r[3]; } AimBasis;
typedef struct {
    u8 pad0[0x34];
    u16 x34;
} SuckHeroMoby;
typedef struct {
    u8 pad0[0x6C0];
    AimBasis m6C0;
    u8 pad6F0[0x25C0 - 0x6F0];
    SuckHeroMoby *p25C0;
    s32 state;
    u8 pad25C8[0x2874 - 0x25C8];
    s16 x2874;
} SuckHeroView;
typedef struct {
    u8 pad0[0xC0];
    vu0_v4 xC0;
    vu0_v4 xD0;
    vu0_v4 xE0;
} SuckCannonMoby;

/* localdecomp:start func_L01_00363E98 */
extern SuckHeroView hero_us;
extern AimBasis camera_forward_us;
extern vu0_v4 D_L01_001E1B40 __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E1B50 __attribute__((section(".sdata")));
extern f32 D_L01_001E1B60_00363E98;
extern f32 suck_ring_spacing_us;
extern s16 D_L01_001E1B90_00363E98[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_0028E420[];
extern s32 suck_wander_frame_us;
extern f32 suck_ring_pulse_phase_us;
extern void func_00388758(void *, void *, void *);
void suck_vortex_start(SuckCannonMoby *moby, vu0_v4 *pos);
typedef struct {
    s16 ring;
    s16 seg;
    f32 dist;
    u8 pad8[4];
    s32 fast;
    f32 t;
    f32 rate;
    f32 speed;
    u8 *part;
} SuckVortexBolt;
extern SuckVortexBolt D_L01_0028CB20[];
extern vu0_v4 suck_ring_points_us[][20];
extern vu0_v4 suck_ring_unit_circle_us[];
extern f32 suck_ring_bend_spring_us[] __attribute__((section(".sdata")));
extern vu0_v4 coll_hit_point_us_l01;
typedef struct {
    u8 pad0;
    u8 level;
    u8 pad2[0xEE];
} WeaponUpgradeRow;
extern WeaponUpgradeRow weapon_table_l01_us[];
extern u8 *particle_type_textures_us[];
extern u8 item_weapon_rows_us[];
void suck_vortex_tube_draw(void);
__asm__(".extern D_L01_001DD7C8, 4");
__asm__(".extern D_L01_001DD7CC, 4");

/* NTSC-U counterpart of func_L01_00364C20: the ring centres move over 60 frames (PAL: 50) and the
 * bolts keep 0.95 of their speed a frame (PAL: 0.94). */
/* The Suck Cannon's vortex: bends the ten ring centres toward the aim, rebuilds the rings and moves
 * the 200 bolt particles along them. */
void suck_vortex_update_us(SuckCannonMoby *moby, vu0_v4 *pos) {
    extern void func_003886E8(vu0_q *, vu0_q *, f32);
    extern void func_00388830(void *, void *, f32);
    extern void func_003888C8(void *, void *, void *);
    extern void func_003886C0(void *, void *, void *, f32);
    extern void func_00389158(void *, void *, void *, f32);
    extern f32 func_00388730(void *, void *);
    extern f32 func_00388770(void *);
    extern f32 func_00388800(void *, void *);
    extern f32 func_00388978(f32);
    extern f32 func_00388990(f32);
    extern f32 func_00389380(f32, f32);
    extern f32 func_003893C8(f32, f32);
    extern f32 func_0037E9B0(f32 *, f32, f32, f32, f32, f32);
    extern f32 func_0037E250(f32, f32);
    extern s32 func_0037E1D8(s32);
    extern s32 func_0037E208(s32, s32);
    extern s32 func_003CE740(void *, void *, s32, void *, s32);
    extern void draw_callback_add(void *, void *);
    extern u8 *particle_spawn_smoke_us(void *, f32, f32, f32, s32, f32, void *, u32, s32);
    extern void func_003C7CE0(void *);
    extern void func_003BEB58(void *, void *, void *, f32);
    vu0_v4 step;
    vu0_v4 fwd;
    AimBasis m;
    vu0_v4 tip;
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 up;
    vu0_v4 d;
    vu0_v4 e;
    vu0_v4 base[3];
    vu0_v4 axis;
    vu0_v4 bend;
    vu0_v4 v100;
    vu0_v4 v110;
    vu0_v4 frame[3];
    vu0_v4 v150;
    vu0_v4 v160;
    vu0_v4 v170;
    f32 t;
    f32 w;
    f32 dt;
    f32 ang;
    f32 rot;
    f32 turn;
    f32 len;
    f32 blen;
    f32 sc;
    f32 size;
    s32 n;
    s32 a;
    s32 b;
    s32 i;
    s32 j;
    s32 k;
    s32 r;
    s32 seg;

    suck_vortex_start(moby, pos);
    if ((hero_us.state == 0x1D || hero_us.state == 1) && (hero_us.p25C0->x34 & 1)) {
        m = camera_forward_us;
    } else if (hero_us.x2874 == 1) {
        func_003886E8((vu0_q *)&m.r[0], (vu0_q *)&moby->xD0, -1.0f);
        m.r[1] = moby->xC0;
        m.r[2] = moby->xE0;
    } else {
        m = hero_us.m6C0;
    }
    func_00388830(&step, &m.r[0], suck_ring_spacing_us);
    func_00388830(&fwd, &m.r[2], 1.0f);
    D_L01_0028E420[0] = *pos;
    func_00388830(&tip, &m.r[0], suck_ring_spacing_us * 10.0f);
    vec_add_ab(&tip, &tip, pos);
    if (func_003CE740(pos, &tip, 0x14, hero_us.p25C0, 0)) {
        n = func_00388800(&coll_hit_point_us_l01, pos) / suck_ring_spacing_us;
        for (a = n; a < 10; a++) {
            if (D_L01_001E1B90_00363E98[a] > 0x20) {
                D_L01_001E1B90_00363E98[a] = 0x20;
            }
            D_L01_001E1B90_00363E98[a] -= 4;
            if (D_L01_001E1B90_00363E98[a] < 0) {
                D_L01_001E1B90_00363E98[a] = 0;
            }
        }
        for (b = n - 1; b >= 0; b--) {
            D_L01_001E1B90_00363E98[b] = D_L01_001E1B90_00363E98[b + 1] + 0x20;
        }
    } else {
        D_L01_001E1B90_00363E98[0] += 4;
        for (b = 1; b < 10; b++) {
            D_L01_001E1B90_00363E98[b] = D_L01_001E1B90_00363E98[b - 1] - 0x20;
        }
    }
    func_003888C8(&from, &D_L01_001E1B40, &m);
    vec_add_ba(&from, &from, &step);
    func_003888C8(&to, &D_L01_001E1B50, &m);
    vec_add_ab(&to, &to, &step);
    w = (f32)suck_wander_frame_us / 60.0f;
    suck_wander_frame_us++;
    step.x = from.x + (to.x - from.x) * w;
    step.y = from.y + (to.y - from.y) * w;
    step.z = from.z + (to.z - from.z) * w;
    if (suck_wander_frame_us >= 60) {
        D_L01_001E1B40 = D_L01_001E1B50;
        func_00388830(&up, &m.r[0], suck_ring_spacing_us);
        *(vu0_q *)&d = 0;
        *(vu0_q *)&e = 0;
        d.z = 0.1f;
        d.w = 1.0f;
        e.x = 1.0f;
        e.w = 1.0f;
        rot = func_00389380(D_L01_001E1B60_00363E98, func_0037E250(45.0f, 315.0f) * 0.01745329238474369f);
        func_00389158(&D_L01_001E1B50, &d, &e, rot);
        D_L01_001E1B60_00363E98 = rot;
        suck_wander_frame_us = 0;
    }
    suck_ring_pulse_phase_us = func_00389380(suck_ring_pulse_phase_us, 0.1f);
    base[2] = up = m.r[2];
    func_00388758(&base[1], &step, &base[2]);
    func_00388830(&base[1], &base[1], 1.0f);
    func_00388758(&base[0], &base[2], &base[1]);
    for (j = 0; j < 20; j++) {
        func_003886E8((vu0_q *)&d, (vu0_q *)&suck_ring_unit_circle_us[j], 0.1f);
        func_003888C8(&d, &d, base);
        vec_add_ab(&suck_ring_points_us[0][j], &D_L01_0028E420[0], &d);
    }
    for (i = 1; i < 10; i++) {
        vec_sub_ab(&d, &D_L01_0028E420[i], &D_L01_0028E420[i - 1]);
        e = step;
        func_00388758(&axis, &e, &d);
        len = func_00388730(&d, &e);
        ang = 1.5707963705062866f - func_00388990(len / (func_00388770(&d) * suck_ring_spacing_us));
        turn = func_0037E9B0(&suck_ring_bend_spring_us[i], 0.0f, ang, 0.05999999865889549f, 0.20000000298023224f, 0.0f);
        dt = func_003893C8(ang, turn);
        if (fabs_asm(dt) > 0.3141592741012573f) {
            turn = func_00389380(turn, func_003893C8(dt, 0.3141592741012573f));
        }
        func_00389158(&bend, &d, &axis, turn);
        func_00388830(&v100, &bend, suck_ring_spacing_us);
        func_003886C0(&bend, &bend, &v100, 1.0f);
        blen = func_00388770(&bend);
        if (blen > 2.0f) {
            func_003886E8((vu0_q *)&bend, (vu0_q *)&bend, 2.0f / blen);
        }
        if (i >= 6) {
            func_003886C0(&bend, &bend, &d, (f32)i / 10.0f + 0.0f);
        }
        vec_add_ab(&D_L01_0028E420[i], &D_L01_0028E420[i - 1], &bend);
        v110 = step;
        if (fabs_asm(step.z) > suck_ring_spacing_us * 0.75f) {
            frame[2] = up;
            func_00388758(&v150, &frame[2], &step);
            vec_sub_ba(&v170, &D_L01_0028E420[i - 2], &D_L01_0028E420[i - 1]);
            func_00388758(&v160, &frame[2], &v170);
            if (func_00388730(&v150, &v160) > 0.0f) {
                func_003886E8((vu0_q *)&frame[2], (vu0_q *)&frame[2], -1.0f);
            }
        } else {
            frame[2] = m.r[2];
        }
        func_00388830(&frame[0], &v110, 1.0f);
        func_00388758(&frame[1], &frame[0], &frame[2]);
        func_00388830(&frame[1], &frame[1], 1.0f);
        func_00388758(&frame[2], &frame[1], &frame[0]);
        up = frame[2];
        for (j = 0; j < 20; j++) {
            sc = (f32)i * 0.20000000298023224f + 0.10000000149011612f;
            sc += func_00388978(func_00389380(suck_ring_pulse_phase_us + (f32)i * 0.699999988079071f, 0.0f)) * 0.10000000149011612f;
            func_003886E8((vu0_q *)&v150, (vu0_q *)&suck_ring_unit_circle_us[j], sc);
            func_003888C8(&v150, &v150, frame);
            vec_add_ab(&suck_ring_points_us[i][j], &D_L01_0028E420[i], &v150);
        }
        func_00388830(&step, &bend, suck_ring_spacing_us);
    }
    draw_callback_add(suck_vortex_tube_draw, moby);
    {
        s32 lvl;
        u32 color;
        s32 spawned;
        u32 tint;
        u8 *p;
        u8 *q;

        lvl = (weapon_table_l01_us + item_weapon_rows_us[0x87])->level;
        color = 0x7F7F7F7F;
        if (lvl >= 2) {
            color = 0x7F406080;
        }
        spawned = 0;
        for (k = 0; k < 200; k++) {
            if (D_L01_0028CB20[k].part == 0 && spawned < 5) {
                for (r = 9; r >= 0 && D_L01_001E1B90_00363E98[r] < 0x20; r--) {
                }
                if (r > 0) {
                    if (r >= 2 && func_0037E1D8(10) == 0) {
                        d = D_L01_0028E420[r];
                        qzero(&e);
                        tint = 0x2F7F7F7F;
                        size = func_0037E250(0.09000000357627869f, 0.20999999344348907f) * 210000.0f;
                        if (lvl >= 2) {
                            size = func_0037E250(0.12999999523162842f, 0.25f) * 210000.0f;
                            tint = 0x273538;
                        }
                        p = particle_spawn_smoke_us(&d, 0.0f, 1.0f, 1.0f, func_0037E208(1, 6), size, &e, tint, 0);
                        D_L01_0028CB20[k].part = p;
                        if (p != 0) {
                            u8 *qa;
                            if (lvl >= 2) {
                                p[2] = particle_type_textures_us[0x61][func_0037E1D8(3) + 10];
                                p[3] = 0x44;
                            } else {
                                p[2] = particle_type_textures_us[0x61][3];
                                p[3] = func_0037E1D8(4) ? 0x48 : 0x44;
                            }
                            qa = p + 0x20;
                            *(s16 *)(p + 0xA) = 200;
                            qa[0xA] = 0x2F;
                            *(s32 *)(qa + 4) = 2;
                            qa[0xB] = 200;
                            spawned++;
                        }
                        D_L01_0028CB20[k].fast = 1;
                        D_L01_0028CB20[k].ring = r;
                        D_L01_0028CB20[k].dist = 0.0f;
                        D_L01_0028CB20[k].t = 0.0f;
                        D_L01_0028CB20[k].seg = func_0037E1D8(20);
                        D_L01_0028CB20[k].rate = func_0037E250(0.20000000298023224f, 0.5f);
                        D_L01_0028CB20[k].speed = func_0037E250(0.5f, 0.8999999761581421f);
                    } else {
                        d = D_L01_0028E420[r];
                        qzero(&e);
                        p = particle_spawn_smoke_us(&d, 0.0f, 1.0f, 1.0f, 6, func_0037E250(90000.0f, 270000.0f), &e, color, 0);
                        D_L01_0028CB20[k].part = p;
                        if (p != 0) {
                            p[3] = func_0037E1D8(4) ? 0x48 : 0x44;
                            *(s16 *)(p + 0xA) = 200;
                            q = p + 0x20;
                            *(s32 *)(q + 4) = 2;
                            q[0xA] = 0x1A;
                            q[0xB] = 200;
                            spawned++;
                        }
                        D_L01_0028CB20[k].ring = r;
                        D_L01_0028CB20[k].dist = 0.0f;
                        D_L01_0028CB20[k].t = 0.0f;
                        D_L01_0028CB20[k].seg = func_0037E1D8(20);
                        D_L01_0028CB20[k].rate = func_0037E250(0.10000000149011612f, 0.30000001192092896f);
                        D_L01_0028CB20[k].speed = func_0037E250(0.10000000149011612f, 0.4000000059604645f);
                    }
                }
            }
            if (D_L01_0028CB20[k].part != 0) {
                vec_sub_ba(&d, &D_L01_0028E420[D_L01_0028CB20[k].ring - 1], &D_L01_0028E420[D_L01_0028CB20[k].ring]);
                len = func_00388770(&d);
                D_L01_0028CB20[k].dist += D_L01_0028CB20[k].speed;
                *(s16 *)(D_L01_0028CB20[k].part + 0xA) = 200;
                if (D_L01_0028CB20[k].dist > len) {
                    if (--D_L01_0028CB20[k].ring <= 0) {
                        func_003C7CE0(D_L01_0028CB20[k].part);
                        D_L01_0028CB20[k].part = 0;
                        D_L01_0028CB20[k].fast = 0;
                    } else {
                        D_L01_0028CB20[k].dist -= len;
                        vec_sub_ba(&d, &D_L01_0028E420[D_L01_0028CB20[k].ring - 1], &D_L01_0028E420[D_L01_0028CB20[k].ring]);
                        len = func_00388770(&d);
                    }
                }
                if (D_L01_0028CB20[k].part != 0) {
                    t = D_L01_0028CB20[k].dist / len;
                    if (D_L01_0028CB20[k].ring == 2) {
                        *(s16 *)(D_L01_0028CB20[k].part + 0xA) = 100;
                    } else if (D_L01_0028CB20[k].ring < 2) {
                        *(s16 *)(D_L01_0028CB20[k].part + 0xA) = (1.0f - t) * 100.0f;
                        if (*(s16 *)(D_L01_0028CB20[k].part + 0xA) < 0x3D) {
                            *(s16 *)(D_L01_0028CB20[k].part + 0xA) = 0x3C;
                        }
                    }
                    if (D_L01_0028CB20[k].ring == 1) {
                        vec_sub_ba(&e, pos, D_L01_0028CB20[k].part + 0x10);
                        func_00388830(&e, &e, D_L01_0028CB20[k].speed);
                        vec_add_ba(D_L01_0028CB20[k].part + 0x10, D_L01_0028CB20[k].part + 0x10, &e);
                        *(f32 *)(D_L01_0028CB20[k].part + 0xC) *= 0.949999988079071f;
                    } else {
                        func_003886E8((vu0_q *)&d, (vu0_q *)&d, t);
                        vec_add_ba(D_L01_0028CB20[k].part + 0x10, &D_L01_0028E420[D_L01_0028CB20[k].ring], &d);
                        seg = D_L01_0028CB20[k].seg;
                        vec_sub_ba(&e, &suck_ring_points_us[D_L01_0028CB20[k].ring][seg], &D_L01_0028E420[D_L01_0028CB20[k].ring]);
                        vec_sub_ba(&axis, &suck_ring_points_us[D_L01_0028CB20[k].ring - 1][seg], &D_L01_0028E420[D_L01_0028CB20[k].ring - 1]);
                        func_003BEB58(&bend, &e, &axis, t);
                        seg = (seg + 19) % 20;
                        vec_sub_ba(&v100, &suck_ring_points_us[D_L01_0028CB20[k].ring][seg], &D_L01_0028E420[D_L01_0028CB20[k].ring]);
                        vec_sub_ba(&v110, &suck_ring_points_us[D_L01_0028CB20[k].ring - 1][seg], &D_L01_0028E420[D_L01_0028CB20[k].ring - 1]);
                        func_003BEB58(&frame[0], &v100, &v110, t);
                        func_003BEB58(&bend, &bend, &frame[0], D_L01_0028CB20[k].t);
                        D_L01_0028CB20[k].t += D_L01_0028CB20[k].rate;
                        if (D_L01_0028CB20[k].t >= 1.0f) {
                            D_L01_0028CB20[k].t -= 1.0f;
                            D_L01_0028CB20[k].seg = seg;
                        }
                        if (D_L01_0028CB20[k].fast != 0) {
                            func_003886E8((vu0_q *)&bend, (vu0_q *)&bend, 2.0f);
                        }
                        vec_add_ba(D_L01_0028CB20[k].part + 0x10, D_L01_0028CB20[k].part + 0x10, &bend);
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L01_00363E98 */