#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L07_003D3938 (src/levels/07_annihilation_nation/L07_003D3938.c). */
#include "common.h"

/* localdecomp:start func_L07_003D1DE0 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003D3938;
typedef struct {
    u8 p0[0x10];
    V4_003D3938 pos;
    u8 state;
    u8 p21[3];
    u8 *cls;
    u8 p28[8];
    u8 p30[4];
    u16 flags;
    u8 p36[0x32];
    u8 *vars;
    u8 p6C[0x2C];
    s32 w98;
    u8 p9C[0xE];
    s16 oclass;
    u8 pAC[0xC];
    u8 *owner;
    u8 pBC[4];
    u8 mtx[0x30];
    f32 rot[4];
} MortarShellMoby;
typedef struct {
    V4_003D3938 v;
    u8 *owner;
    s32 w14;
    u8 b18;
    u8 b19;
    s16 h1A;
    f32 f1C;
    s32 w20;
    f32 f24;
    u8 p28[8];
} MortarShellDamage;

extern void func_00388830(void *, void *, f32);
extern void dir_turn_towards(void *, void *, void *, s32, f32);
extern f32 func_00389380(f32, f32);
extern s32 func_00388398(void *);
extern void moby_sounds_stop(void *, s32);
extern s32 mortar_shell_pick_landing(void *, void *);
extern void func_003BD360(void *);
extern s32 func_0039FE80(s32, s32, void *);
extern s32 func_0039FBD8(u8 *, s32, s32, s32, s32);
extern void draw_callback2_add(void (*)(void *), void *);
extern void mortar_shell_draw_marker(void *);
extern s32 moby_state_entered(void *);
extern void moby_list_coll_on(void);
extern s32 func_003CE740(void *, void *, s32, s32, s32);
extern void moby_list_coll_off(void);
extern s32 coll_sphere_push(void *, s32, f32, void *);
extern s32 func_003CF790(void *, s32, f32, void *, void *);
extern void moby_set_triggered(void *, s32);
extern s32 func_L01_0032FE90(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 func_00388770(void *);
extern f32 func_00388A28(f32, f32);
extern f32 func_003887A0(void *);
extern void func_00388BD0(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern void megabot_mortar_exhaust(void *, void *);
extern s32 func_0037E1D8(s32);
extern s16 D_L07_001DE800;
extern s16 D_L07_001DE802;
extern u8 world_up_vector_l07_us[];
extern u8 *annihilation_line_hit_moby_us[];
extern s32 sphere_hit_mobys_l07_us[];
extern u8 hero_us[];

void mortar_shell_update_us(MortarShellMoby *m) {
    u8 *pv = m->vars;
    V4_003D3938 tmp;
    MortarShellDamage s;
    V4_003D3938 dir;
    f32 k;
    f32 drop;
    s32 hit;
    s32 n;
    s32 i;
    void *o;
    u8 *e;

    switch (m->state) {
    case 1:
        if (moby_state_entered(m) && (pv[0xC] & 4)) {
            *(s32 *)pv = (*(s32 *)pv >> 2) + func_0037E1D8(*(s32 *)pv - (*(s32 *)pv >> 2));
        }
        k = (f32)*(s32 *)pv / 100.0f;
        *(f32 *)((u8 *)m + 0x2C) = *(f32 *)(m->cls + 0x24) * 1.25f * k;
        *(s16 *)(pv + 0x38) = (f32)D_L07_001DE800 * k;
        *(s16 *)(pv + 0x3A) = (f32)D_L07_001DE802 * k;
        func_00388830(&dir, pv + 0x10, 1.0f);
        dir_turn_towards(&dir, &dir, world_up_vector_l07_us, 1, 0.00800000038f);
        func_00388830(pv + 0x10, &dir, func_00388770(pv + 0x10));
        m->rot[2] = func_00388A28(*(f32 *)(pv + 0x10), *(f32 *)(pv + 0x14));
        m->rot[1] = -func_00388A28(func_003887A0(pv + 0x10), *(f32 *)(pv + 0x18));
        vec_add_ba(&tmp, &m->pos, pv + 0x10);
        m->rot[0] = func_00389380(m->rot[0], 0.093084231f);
        func_00388BD0(m->mtx, m->rot);
        m->pos = tmp;
        megabot_mortar_exhaust(m, pv);
        if (func_00388398(pv)) {
            if (pv[0xC] & 4) {
                moby_set_state(m, 6, -1);
                return;
            }
            moby_set_state(m, 2, -1);
            m->flags = (m->flags | 0x41) & ~0x1000;
            m->w98 = 0;
            moby_sounds_stop(m, 1);
            if (pv[0xC] & 2) {
                *(s32 *)pv = 240;
            } else {
                *(s32 *)pv = 10;
            }
        }
        break;
    case 2:
        if (func_00388398(pv)) {
            moby_set_state(m, 3, -1);
            if (mortar_shell_pick_landing(m, pv) == 0) {
                func_003BD360(m);
                return;
            }
            *(s32 *)pv = 60;
            func_0039FBD8(*(u8 **)(m->cls + 0x28) + 0x20, 0, 0, (s32)(pv + 0x20), 0x400);
        }
        break;
    case 3:
        draw_callback2_add(mortar_shell_draw_marker, m);
        if (func_00388398(pv)) {
            moby_set_state(m, 4, -1);
            *(s32 *)pv = 5;
        }
        break;
    case 4:
        draw_callback2_add(mortar_shell_draw_marker, m);
        if (func_00388398(pv)) {
            u8 *c;
            u8 *vel = pv + 0x10;
            moby_set_state(m, 5, -1);
            m->flags &= ~0x41;
            c = m->cls;
            m->flags |= *(u16 *)(c + 0x44) & 0x1000;
            m->w98 = *(s32 *)(c + 0x10);
            qzero(vel);
            *(f32 *)(pv + 0x18) = -*(f32 *)(pv + 0x8);
            m->rot[2] = func_00388A28(*(f32 *)(pv + 0x10), *(f32 *)(pv + 0x14));
            m->rot[1] = -func_00388A28(func_003887A0(vel), *(f32 *)(pv + 0x18));
            func_00388BD0(m->mtx, m->rot);
            *(vu0_q *)&m->pos = *(vu0_q *)(pv + 0x20);
            m->pos.z += 20.0f;
            *(s32 *)pv = 240;
        }
        break;
    case 5:
        draw_callback2_add(mortar_shell_draw_marker, m);
        k = *(f32 *)((u8 *)m + 0x2C) / *(f32 *)(m->cls + 0x24) + 0.037499998f;
        if (1.25f < k) {
            k = 1.25f;
        }
        *(f32 *)((u8 *)m + 0x2C) = *(f32 *)(m->cls + 0x24) * k;
        k = k * 0.8f;
        drop = 0.00277777785f;
        *(s16 *)(pv + 0x38) = (f32)D_L07_001DE800 * k;
        *(s16 *)(pv + 0x3A) = (f32)D_L07_001DE802 * k;
        vec_add_ba(&tmp, &m->pos, pv + 0x10);
        *(f32 *)(pv + 0x18) -= drop;
        s.w14 = 0x10001;
        qzero(&s.v);
        s.w20 = 0;
        s.owner = m->owner;
        s.f1C = *(f32 *)(pv + 0x4);
        s.f24 = *(f32 *)(pv + 0x4);
        s.h1A = m->oclass;
        vec_sub_ab(&s.v, &m->pos, m->owner + 0x10);
        s.v.z = 0.0f;
        func_00388830(&s.v, &s.v, 1.66666675f);
        s.b18 = 3;
        s.v.w = 5627.925f;
        s.w20 |= 1;
        o = m->owner;
        moby_list_coll_on();
        hit = func_003CE740(&m->pos, &tmp, 0, (s32)o, (s32)&s);
        if (hit) {
            e = annihilation_line_hit_moby_us[0];
            if (e != 0 && *(s16 *)(e + 0xAA) == 0x186D && e[0x20] != 2 && e[0x20] != 5) {
                e[0x20] = 4;
            }
        }
        moby_list_coll_off();
        if (hit || coll_sphere_push(&m->pos, 1, 0.2f, m->owner) ||
            func_00388398(pv)) {
            n = func_003CF790(&m->pos, 0, 1.5f, m->owner, &s);
            for (i = 0; i < n; i++) {
                s32 *l = sphere_hit_mobys_l07_us;
                u8 *h = hero_us;
                if (l[i] == *(s32 *)(h + 0x25C0)) {
                    moby_set_triggered(m->owner, 1);
                }
            }
            func_0039FE80(0, 0, m);
            func_L01_0032FE90(&m->pos, 0, 0, 6, 6, 3, 0, 0, 0.75f, 0.0f, 0.0f, 2.0f,
                              0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            m->flags = (m->flags | 0x41) & ~0x1000;
            m->w98 = 0;
            moby_sounds_stop(m, 1);
            moby_set_state(m, 7, -1);
            return;
        }
        m->pos = tmp;
        megabot_mortar_exhaust(m, pv);
        break;
    case 6:
        func_0039FE80(0, 0, m);
        m->flags = (m->flags | 0x41) & ~0x1000;
        m->w98 = 0;
        moby_sounds_stop(m, 1);
        func_L01_0032FE90(&m->pos, 0, 0, 6, 6, 3, 0, 0, 0.75f, 0.0f, 0.0f, 2.0f,
                          0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                          0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        moby_set_state(m, 7, -1);
        return;
    case 7:
        if (moby_state_entered(m)) {
            *(s32 *)pv = 60;
        }
        if (func_00388398(pv)) {
            func_003BD360(m);
        }
        break;
    }
}
/* localdecomp:end func_L07_003D1DE0 */
