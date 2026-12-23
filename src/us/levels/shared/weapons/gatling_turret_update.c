#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L40_00425BF0 with 60 Hz timing. */
/* localdecomp:start func_L40_004252F8 */
#include "vu0.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Vec4_004252F8;

typedef struct {
    Vec4_004252F8 dir;
    Vec4_004252F8 start;
    Vec4_004252F8 end;
} Ray_004252F8;

typedef struct {
    Vec4_004252F8 a;
    Vec4_004252F8 dir;
    Vec4_004252F8 c;
    Vec4_004252F8 pos;
} Info_004252F8;

typedef struct O_004252F8 O_004252F8;
typedef struct {
    u8 pad0[0x1C];
    s32 (*check)(O_004252F8 *, s32);
} VT_004252F8;
struct O_004252F8 {
    u8 pad0[0x14];
    VT_004252F8 *vt;
    u8 pad18[0x28 - 0x18];
    s32 f28;
};

typedef struct {
    u32 a;
    s32 b;
    s32 c;
    s32 d;
} S220_004252F8;

typedef struct {
    u8 pad0[0x30];
    f32 f30;
    s16 f34;
    u8 pad36[2];
    u8 f38;
    u8 pad39[0x3E - 0x39];
    u8 f3E;
    u8 pad3F[0x70 - 0x3F];
    u8 f70[0x10];
    u8 f80[0x70];
    f32 fF0;
    u8 padF4[0x100 - 0xF4];
    u8 f100[0x70];
    f32 f170;
    u8 pad174[0x180 - 0x174];
    u8 f180[0x64];
    f32 f1E4;
    u8 pad1E8[0x1F0 - 0x1E8];
    f32 f1F0;
    u8 pad1F4[0x220 - 0x1F4];
    S220_004252F8 f220;
    u8 *f230;
    s32 f234;
    s32 f238;
    s32 f23C;
    f32 f240;
    f32 f244;
    f32 f248;
    f32 f24C;
    f32 f250;
    f32 f254;
    f32 f258;
    f32 f25C;
    u8 f260[0x10];
    s32 f270;
    u8 pad274[0x27C - 0x274];
    s32 f27C;
    s32 f280;
    s32 f284;
    s32 f288;
    s32 f28C;
    s32 f290;
    s32 f294;
    s32 f298;
    s32 f29C;
    s32 f2A0;
} V_004252F8;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 f21;
    u8 pad22[0x34 - 0x22];
    u16 f34;
    u8 pad36[0x43 - 0x36];
    u8 f43;
    u8 pad44[0x48 - 0x44];
    f32 f48;
    u8 pad4C[0x60 - 0x4C];
    u8 f60;
    u8 pad61[0x68 - 0x61];
    V_004252F8 *vars;
    u8 pad6C[0x78 - 0x6C];
    u32 f78;
    u8 pad7C[0x96 - 0x7C];
    u16 f96;
    s32 f98;
    u8 pad9C[0xBE - 0x9C];
    u8 fBE;
} M_004252F8;

typedef struct {
    u8 pad0[0x34];
    u16 f34;
    u8 pad36[0x68 - 0x36];
    s32 *f68;
    u8 pad6C[0x98 - 0x6C];
    s32 f98;
    u8 pad9C[0x100 - 0x9C];
} P_004252F8;

typedef struct {
    u8 pad[0x1F8];
    f32 f1F8[1];
} T_004252F8;

typedef struct {
    u8 pad0[0xD0];
    u8 active;
    u8 padD1[0xDC - 0xD1];
    void *owner;
} E_004252F8;

extern s32 gatling_team_from_light(V_004252F8 *);
extern O_004252F8 *moby_get_guber(M_004252F8 *);
extern void gatling_turret_check_target_alive(M_004252F8 *);
extern void draw_callback2_add(void *, void *);
extern void moby_colour_pulse_update_us(void *, void *);
extern void moby_sounds_stop_mp(void *, s32);
extern void tie_hide_nearest(void *, s32);
extern void func_003BD360(void *);
extern O_004252F8 *moby_make_guber(void *, s32, s32);
extern void func_L39_00619A68(void *, s32);
extern void func_00388B98(void *, f32);
extern void func_00388440(void *, s32, s32);
extern void func_003BE418(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 gatling_link_is_base_light(void *);
extern void turret_link_add_base_light(s32, s32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern void sound_stop_mp(s32);
extern void gatling_aim_step(void *);
extern void gatling_turret_take_hit(void *);
extern void func_003BE4F0(void *, s32, s32, s32);
extern f32 func_00389380(f32, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern void draw_callback_add(void *, void *);
extern void func_003BDA38(void *, s32, void *);
extern f32 rand_range_mp_us(f32, f32);
extern void func_00388830(void *, void *, f32);
extern void *func_L39_005C3D70(void *, void *, s32, s32, s32, s32, s32, s32);
extern void func_003BD9A0(void *, s32, void *);
extern void laser_bolt_spawn(void *, void *, void *, s32, void *, s32, u32, f32, f32);
extern void particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern void particle_spawn_burst(void *, s32, f32, f32, s32, s32, s32, void *, s32, s32, s32, s32);
extern f32 vec_distance_squared(void *, void *);
extern void ball_damage_pushed(void *, void *, s32, s32, s32, s32, f32, f32, f32);
extern void gatling_turret_range_ring_draw();
extern void gatling_turret_muzzle_step();

extern s8 *D_L40_002417C0;
__asm__(".extern D_L40_002417C0, 16");
extern s32 frame_counter_l40_us;
__asm__(".extern D_L40_002412AC, 16");
extern P_004252F8 *moby_array_base_us;
extern char D_L40_001FE1A0[];
extern T_004252F8 siege_match_state_us;
extern int *team_code_table_us[];
extern u8 ranger_debris_pieces_us[8];
typedef struct { u8 v[1]; } B_004252F8;
extern B_004252F8 team_colour_red_table_us;
extern B_004252F8 D_L40_00246449;
extern B_004252F8 D_L40_0024644A;
__asm__(".extern D_L40_00246449, 16");
__asm__(".extern D_L40_0024644A, 16");
extern s32 D_L40_002478D0;
extern s32 D_L40_00247904;
extern s32 D_L40_00247908;
extern s32 D_L40_0024790C;
extern s32 D_L40_00247910;
extern s32 D_L40_00247914;
extern s32 D_L40_00247918;
extern s32 D_L40_0024791C;
extern f32 shock_bolt_lifetime;
extern s32 shock_bolt_bend_depth;
extern s32 D_L40_00247928;
extern f32 D_L40_0024792C;
extern f32 shock_bolt_muzzle_offset;
extern f32 D_L40_00247934;
extern f32 D_L40_00247938;
extern f32 D_L40_0024793C;
/* These three fields have different PAL and NTSC-U linker bindings. */
extern f32 D_L40_00247940_004252F8;
extern f32 D_L40_00247944_004252F8;
extern f32 D_L40_00247948_004252F8;

__asm__(".extern D_L40_002478D0, 4");
__asm__(".extern D_L40_00247904, 4");
__asm__(".extern D_L40_00247908, 4");
__asm__(".extern D_L40_0024790C, 4");
__asm__(".extern D_L40_00247910, 4");
__asm__(".extern D_L40_00247914, 4");
__asm__(".extern D_L40_00247918, 4");
__asm__(".extern D_L40_0024791C, 4");
__asm__(".extern D_L40_00247920, 4");
__asm__(".extern D_L40_00247924, 4");
__asm__(".extern D_L40_00247928, 4");
__asm__(".extern D_L40_0024792C, 4");
__asm__(".extern D_L40_00247930, 4");
__asm__(".extern D_L40_00247934, 4");
__asm__(".extern D_L40_00247938, 4");
__asm__(".extern D_L40_0024793C, 4");
__asm__(".extern D_L40_00247940_004252F8, 4");
__asm__(".extern D_L40_00247944_004252F8, 4");
__asm__(".extern D_L40_00247948_004252F8, 4");

void func_L40_004252F8(M_004252F8 *m) {
    V_004252F8 *v = m->vars;
    s32 s;
    P_004252F8 *o;
    O_004252F8 *p;
    E_004252F8 *e;
    s32 i;
    Vec4_004252F8 pos;
    Ray_004252F8 ray;
    Info_004252F8 info;
    Vec4_004252F8 tmp;
    Vec4_004252F8 at;

    if (m->f96 < 0xFFFF) {
        m->f96++;
    }
    s = gatling_team_from_light(v);
    if (m->state != 0) {
        if (s != v->f27C) {
            p = moby_get_guber(m);
            v->f27C = s;
            p->f28 = s;
        }
        gatling_turret_check_target_alive(m);
        if (m->state != 0 && m->state != 5) {
            if (v->f23C > 0 || v->f230 == 0 || v->f2A0 != 0) {
                draw_callback2_add(gatling_turret_range_ring_draw, m);
            }
        }
    }
    if (m->state != 5) {
        moby_colour_pulse_update_us(m, v->f70);
    }

    switch (m->state) {
    case 0:
        if (D_L40_002417C0[0x194] == 0) {
            if (v->f284 >= 0) {
                o = moby_array_base_us;
                o += v->f284;
                o->f98 = 0;
                o->f34 = (o->f34 | 0x41) & ~0x1000;
                moby_sounds_stop_mp(o, 1);
                tie_hide_nearest(o, v->f290);
            }
            if (v->f288 >= 0) {
                o = moby_array_base_us;
                o += v->f288;
                o->f98 = 0;
                o->f34 = (o->f34 | 0x41) & ~0x1000;
                moby_sounds_stop_mp(o, 1);
                tie_hide_nearest(o, v->f294);
            }
            if (v->f28C >= 0) {
                o = moby_array_base_us;
                o += v->f28C;
                o->f98 = 0;
                o->f34 = (o->f34 | 0x41) & ~0x1000;
                moby_sounds_stop_mp(o, 1);
                tie_hide_nearest(o, v->f298);
            }
            func_003BD360(m);
            return;
        } else {
            O_004252F8 *a = moby_make_guber(m, -1, 1);
            p = moby_get_guber(m);
            v->f27C = s;
            a->f28 = s;
            v->f2A0 = 0;
            if (p->vt->check(p, 0)) {
                m->fBE = (m->fBE | 0x10) & ~0x8;
            } else if (p->vt->check(p, 1)) {
                m->fBE = (m->fBE | 0x8) & ~0x10;
            } else {
                m->fBE &= ~0x18;
            }
            m->f34 &= ~0x1000;
            func_L39_00619A68(m, -1);
            func_00388B98(&pos, 1.0f);
            {
                S220_004252F8 *q = &v->f220;
                q->a = 0xFFFFFFFF;
                q->c = 0;
                q->d = 0;
                q->b = -1;
            }
            v->f3E = 3;
            v->f234 = 0;
            m->f34 |= 0x4000;
            func_00388440(v->f80, 0, 0x80);
            func_00388440(v->f100, 0, 0x80);
            func_00388440(v->f180, 0, 0x80);
            v->f248 = v->f248 * 0.0174532924f * 0.0166666675f;
            v->f24C = v->f24C * 0.0174532924f * 0.0166666675f;
            v->f244 = v->f244 * 0.0174532924f * 0.0166666675f;
            {
                f32 r = v->f254 * 0.75f;
                v->f258 = r * r;
            }
            v->f30 = v->f34;
            v->fF0 = 1.0f;
            v->f170 = 1.0f;
            v->f280 = -1;
            v->f250 = 0.0f;
            v->f1F0 = 1.0f;
            v->f23C = 0x80;
            v->f29C = -1;
            if (v->f284 >= 0) {
                P_004252F8 *t = moby_array_base_us;
                t += v->f284;
                t->f34 |= 0x41;
            }
            if (v->f288 >= 0) {
                P_004252F8 *t = moby_array_base_us;
                t += v->f288;
                t->f34 |= 0x41;
            }
            if (v->f28C >= 0) {
                P_004252F8 *t = moby_array_base_us;
                t += v->f28C;
                t->f34 |= 0x41;
            }
            func_003BE418(m, 1, 0);
            moby_set_state(m, 1, -1);
        }
        break;
    case 1:
        if (moby_state_entered(m)) {
            o = moby_array_base_us + v->f238;
            if (gatling_link_is_base_light(o)) {
                turret_link_add_base_light(o->f68[7], m->f21);
            }
            m->f34 &= ~0x1000;
        }
        if (v->f29C == -1 || (e = (E_004252F8 *)(D_L40_001FE1A0 + v->f29C * 128))->owner != m || e->active == 0) {
            v->f29C = moby_play_sound_mp(2, 4, m);
        }
        if (m->f60 & 2) {
            func_003BE418(m, 1, 0);
        }
        if (v->f280 != -1 && (e = (E_004252F8 *)(D_L40_001FE1A0 + v->f280 * 128))->owner == m && e->active != 0) {
            sound_stop_mp(v->f280);
        }
        v->f280 = -1;
        v->f38 = v->f27C;
        gatling_aim_step(m);
        gatling_turret_take_hit(m);
        break;
    case 2:
        if (moby_state_entered(m)) {
            m->f48 = 1.0f;
            if (m->f43 != 2) {
                func_003BE4F0(m, 2, 0, 10);
            }
            if (v->f280 == -1 || (e = (E_004252F8 *)(D_L40_001FE1A0 + v->f280 * 128))->owner != m || e->active == 0) {
                v->f280 = moby_play_sound_mp(0, 4, m);
            }
            m->f34 |= 0x1000;
        }
        if (m->f60 & 2) {
            func_003BE418(m, 3, 0);
        }
        gatling_aim_step(m);
        gatling_turret_take_hit(m);
        v->f240 += v->f248;
        if (v->f240 > v->f244) {
            v->f240 = v->f244;
        }
        if (v->f240 < 0.0f) {
            v->f240 = 0.0f;
        }
        if (v->f240 >= v->f244) {
            v->f240 = v->f244;
            moby_set_state(m, 3, -1);
        }
        {
            f32 t = func_00389380(v->f250, v->f240);
            v->f250 = t;
            v->f1E4 = t;
        }
        joint_layer_drive(m, v->f180, 2, 0.03f, 0.3f);
        if (v->f29C != -1 && (e = (E_004252F8 *)(D_L40_001FE1A0 + v->f29C * 128))->owner == m && e->active != 0) {
            sound_stop_mp(v->f29C);
        }
        v->f29C = -1;
        break;
    case 4:
        if (moby_state_entered(m)) {
            if (m->f43 != 2) {
                func_003BE4F0(m, 2, 0, 10);
            }
            m->f48 = -1.0f;
            if (v->f29C == -1 || (e = (E_004252F8 *)(D_L40_001FE1A0 + v->f29C * 128))->owner != m || e->active == 0) {
                v->f29C = moby_play_sound_mp(2, 4, m);
            }
            m->f34 &= ~0x1000;
        }
        if (m->f60 & 2) {
            func_003BE418(m, 1, 0);
        }
        gatling_aim_step(m);
        gatling_turret_take_hit(m);
        v->f240 -= v->f248;
        if (v->f240 > v->f244) {
            v->f240 = v->f244;
        }
        if (v->f240 < 0.0f) {
            v->f240 = 0.0f;
        }
        if (v->f240 <= 0.0f) {
            v->f240 = 0.0f;
            moby_set_state(m, 1, -1);
        }
        {
            f32 t = func_00389380(v->f250, v->f240);
            v->f250 = t;
            v->f1E4 = t;
        }
        joint_layer_drive(m, v->f180, 2, 0.03f, 0.3f);
        if (v->f280 != -1 && (e = (E_004252F8 *)(D_L40_001FE1A0 + v->f280 * 128))->owner == m && e->active != 0) {
            sound_stop_mp(v->f280);
        }
        v->f280 = -1;
        break;
    case 3:
        if (moby_state_entered(m)) {
            m->f34 |= 0x1000;
        }
        if (m->f60 & 2) {
            func_003BE418(m, 3, 0);
        }
        if (v->f29C != -1 && (e = (E_004252F8 *)(D_L40_001FE1A0 + v->f29C * 128))->owner == m && e->active != 0) {
            sound_stop_mp(v->f29C);
        }
        v->f29C = -1;
        gatling_aim_step(m);
        gatling_turret_take_hit(m);
        {
            f32 t = func_00389380(v->f250, v->f240);
            v->f250 = t;
            v->f1E4 = t;
        }
        joint_layer_drive(m, v->f180, 2, 0.03f, 0.3f);
        m->f96++;
        if (v->f270 > 0) {
            draw_callback_add(gatling_turret_muzzle_step, m);
        }
        func_003BDA38(m, 3, &pos);
        for (i = 0; i < shock_bolt_bend_depth; i++) {
            ray.start.q = 0;
            ray.start.f[0] = rand_range_mp_us(D_L40_0024792C, shock_bolt_muzzle_offset);
            ray.start.f[1] = rand_range_mp_us(D_L40_0024792C, shock_bolt_muzzle_offset);
            ray.start.f[2] = rand_range_mp_us(D_L40_00247934, D_L40_00247938);
            ray.dir = ray.start;
            func_00388830(&ray.dir, &ray.dir, shock_bolt_lifetime * 0.0166666675f);
            func_L39_005C3D70(&pos, &ray.dir,
                              (D_L40_00247910 << 24) | (D_L40_0024790C << 16) | (D_L40_00247908 << 8) | D_L40_00247904,
                              (D_L40_0024790C << 16) | (D_L40_00247908 << 8) | D_L40_00247904,
                              D_L40_00247914, D_L40_00247918, D_L40_0024791C, D_L40_00247928);
        }
        if (D_L40_002478D0 < m->f96) {
            v->f270 = 5;
            m->f96 = 0;
            func_003BD9A0(m, 3, &info);
            ray.dir = info.dir;
            ray.start = info.pos;
            func_00388830(&ray.dir, &ray.dir, D_L40_0024793C * 0.0166666675f);
            tmp = info.pos;
            at = info.pos;
            vec_add_ab(&ray.end, &tmp, &ray.dir);
            laser_bolt_spawn(&tmp, &ray, m, 4, v->f260, -1, 0xFFFFFFFF, D_L40_00247940_004252F8,
                              v->f25C + siege_match_state_us.f1F8[v->f27C] * 2.5f);
            particle_spawn_sparkle(&at, 9, D_L40_00247944_004252F8 * 7.0f, 0.1f, 0xBF204080, 2, 1, ranger_debris_pieces_us, 0.0f, 1);
            particle_spawn_sparkle(&at, 9, D_L40_00247944_004252F8 * 5.0f, 0.1f, 0xBF2040A0, 2, -1, ranger_debris_pieces_us, 0.0f, 1);
            particle_spawn_sparkle(&at, 9, D_L40_00247944_004252F8 * 3.5f, 0.1f, 0xC0FFFFFF, 2, 1, ranger_debris_pieces_us, 0.0f, 1);
            particle_spawn_sparkle(&at, 9, D_L40_00247944_004252F8 * 2.5f, 0.1f, 0xB0FFFFFF, 2, -1, ranger_debris_pieces_us, 0.0f, 1);
            particle_spawn_burst(&at, 7, 1.08000004f, 0.840000033f, 0x46787878, 2, 2, ranger_debris_pieces_us, 0, 2, 6, 1);
            particle_spawn_burst(&at, 10, 2.0400002f, 0.840000033f, 0x46787878, 2, -1, ranger_debris_pieces_us, 1, 2, 6, 1);
            particle_spawn_burst(&at, 10, 2.4000001f, 1.80000007f, 0x2D787878, 2, 1, ranger_debris_pieces_us, 1, 2, 6, 1);
        }
        if ((frame_counter_l40_us & 0xF) == (((s32)m >> 8) & 0xF)) {
            f32 r = D_L40_00247948_004252F8 * D_L40_00247948_004252F8;
            if (vec_distance_squared(&pos, v->f230 + 0x10) < r) {
                ball_damage_pushed(m, v->f230 + 0x10, 0x10001, 1, 1, 0, 0.5f,
                                  v->f25C + siege_match_state_us.f1F8[v->f27C] * 2.5f, 1.0f);
            }
        }
        break;
    case 5:
        if (v->f280 != -1 && (e = (E_004252F8 *)(D_L40_001FE1A0 + v->f280 * 128))->owner == m && e->active != 0) {
            sound_stop_mp(v->f280);
        }
        v->f280 = -1;
        if (v->f29C != -1 && (e = (E_004252F8 *)(D_L40_001FE1A0 + v->f29C * 128))->owner == m && e->active != 0) {
            sound_stop_mp(v->f29C);
        }
        v->f29C = -1;
        if (moby_state_entered(m)) {
            m->f98 = 0;
            m->f34 = (m->f34 | 0x41) & ~0x1000;
            moby_sounds_stop_mp(m, 1);
        }
        break;
    }

    if (v->f238 >= 0) {
        if (gatling_link_is_base_light(moby_array_base_us + v->f238)) {
            s32 *state = (moby_array_base_us + v->f238)->f68;
            int *q = team_code_table_us[0] + state[7];
            s32 c = q[0x22];
            if (c >= 0) {
                s32 o = c * 3;
                m->f78 = 0x80000000 | (D_L40_0024644A.v[o] << 16) | (D_L40_00246449.v[o] << 8) | team_colour_red_table_us.v[o];
            } else {
                m->f78 = 0x80FFFFFF;
            }
        }
    }
}
/* localdecomp:end func_L40_004252F8 */
