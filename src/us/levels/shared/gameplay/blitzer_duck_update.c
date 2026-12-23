#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003D9548 (src/levels/shared/L01_003D9510.c). */
#include "common.h"
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L01_003D7998 */
typedef struct BlitzerDuckMoby BlitzerDuckMoby;

typedef struct {
    u8 pad0[0x46];
    u8 type;                        /* 0x46 */
} Class_003D9548;

struct BlitzerDuckMoby {
    u8 pad0[0x10];
    vu0_v4 pos;                     /* 0x10 */
    u8 state;                       /* 0x20 */
    u8 pad21[3];
    Class_003D9548 *cls;            /* 0x24 */
    u8 pad28[0x34 - 0x28];
    u16 flags;                      /* 0x34 */
    u8 pad36[0x42 - 0x36];
    u8 anim_state;                  /* 0x42 */
    u8 anim;                        /* 0x43 */
    u8 pad44[0x68 - 0x44];
    struct BlitzerDuckVars *vars;     /* 0x68 */
    u8 pad6C[0x98 - 0x6C];
    s32 w98;                        /* 0x98 */
    u8 pad9C[0xC0 - 0x9C];
    u128_t m[3];                    /* 0xC0 */
    u8 padF0[8];
    f32 rot;                        /* 0xF8 */
};

typedef struct BlitzerDuckVars {
    u8 pad0[0x14];
    f32 speed;                      /* 0x14 */
    BlitzerDuckMoby *home;            /* 0x18 */
    f32 turn;                       /* 0x1C */
    u8 pad20[0x28 - 0x20];
    BlitzerDuckMoby *target;          /* 0x28 */
    u8 pad2C[0x3C - 0x2C];
    s32 count;                      /* 0x3C */
    u8 pad40[0x48 - 0x40];
    s32 synced;                     /* 0x48 */
    s32 sound;                      /* 0x4C */
} BlitzerDuckVars;

typedef struct {
    u8 pad0[0x80];
    f32 x;                          /* 0x80 */
    f32 y;                          /* 0x84 */
    u8 pad88[0x25C0 - 0x88];
    BlitzerDuckMoby *ride;            /* 0x25C0 */
} Hero_003D9548;

extern Hero_003D9548 hero_us;
extern f32 hero_position_us[];
extern s32 hero_moby[];
extern u8 item_weapon_rows_us[];
/* a weapon row (include/structs/weapon.h, struct WeaponRow): 0xF0 bytes, damage at 0x6C */
typedef struct {
    u8 pad0[0x6C];
    f32 damage;                     /* 0x6C */
    u8 pad70[0xF0 - 0x70];
} Row_003D9548;

extern Row_003D9548 weapon_table_l01_us[];
extern vu0_v4 hero_duck_point_us __attribute__((section(".sdata")));
extern u8 blitzer_duck_swarm_timer_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E24A0, 16");
__asm__(".extern D_L01_001E24B0, 16");

/* the 8-byte stub at 0x3D9540 in level 01; other levels call another copy of it (func_L01_003BEAA0 in level 02) */
extern s32 sphere_gravity_mode(void);
extern s32 gravity_turns_check(void);
extern s32 func_L01_003D8420(void *);
extern void duck_v5_update(u8 *);
extern void qwack_duck_v5_glow_draw(void *);
extern s32 func_00388398(void *);
/* the file declares func_L01_004450F0 with void * and with u8 * (in other functions): an alias of its own */
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern u8 *func_0037E0B8(void *);
extern void func_003886E8(void *, void *, f32);
extern f32 vec_distance_squared(void *, void *);
extern void func_L01_00445208_003D7998(void *, void *, void *, f32, f32, f32);
extern f32 func_00388A28(f32, f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern s32 func_0039FE80(s32, s32, void *);
extern void ball_damage_pushed(void *, void *, s32, f32, f32, f32, s32, s32, s32);
extern BlitzerDuckMoby *target_search_level(void *, f32, f32, f32, f32, s32);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern f32 func_0037E250(f32, f32);
extern f32 moby_anim_frame_number(void *);
extern f32 func_00388800(void *, void *);
extern void func_00388830(void *, void *, f32);
extern f32 func_003887C8(void *, void *);
/* declared as func_L01_003DF1B0 (waiting to land in this file) declares it: the callback takes the moby */
extern void draw_callback2_add(void (*)(u8 *), void *);

/* moves pos toward target through vel, the same acceleration on both axes */
static __inline__ void move_003D9548(vu0_v4 *pos, vu0_v4 *target, f32 *vel, f32 acc, f32 max) {
    func_L01_00445208_003D7998(pos, target, vel, acc, acc, max);
}

void blitzer_duck_update_us(BlitzerDuckMoby *m) {
    BlitzerDuckVars *v = m->vars;
    vu0_v4 a, b, c;
    f32 f;                          /* the distance, then the turn angle */
    f32 d4;
    f32 saved;                      /* the distance in state 2, the old speed in state 4 */
    f32 saved2;
    u8 *r;
    BlitzerDuckMoby *t;
    BlitzerDuckMoby *n;
    BlitzerDuckMoby *h;

    if (func_L01_003D8420(m) != 0) {
        return;
    }

    switch (m->state) {
    case 0:
        if (func_00388398(blitzer_duck_swarm_timer_us) == 0) {
            duck_v5_update((u8 *)m);
        } else {
            moby_set_state(m, 3, -1);
            if (m->anim != 2) {
                func_003BE4F0(m, 2, 0, 0);
            }
        }
        break;
    case 1:
        break;
    case 2:
        m->w98 = 0;
        if (sphere_gravity_mode() || ((s32 (*)(void *))gravity_turns_check)(m)) {
            v->synced = 1;
            m->flags |= 0x100;
            m->m[0] = hero_us.ride->m[0];
            m->m[1] = hero_us.ride->m[1];
            m->m[2] = hero_us.ride->m[2];
        }
        t = v->target;
        if (t != 0 && t->state != 0xFE && t->state != 0xFD) {
            *(u128_t *)&a = *(u128_t *)&t->pos;
            r = func_0037E0B8(v->target);
            if (r != 0) {
                func_003886E8(&a, v->target->m + 2, *(f32 *)(r + 0x10));
                vec_add_ab(&a, &a, &v->target->pos);
            }
            f = vec_distance_squared(&a, &m->pos);
            move_003D9548(&m->pos, &a, &v->speed, 0.00111111114f, 0.216666684f);
            saved = f;
            if (!(sphere_gravity_mode() || ((s32 (*)(void *))gravity_turns_check)(m))) {
                f32 *rot = &m->rot;
                f = func_00388A28(a.x - m->pos.x, a.y - m->pos.y);
                angle_approach(rot, f, &v->turn, 0.0043633231f, 0.0043633231f, 0.261799395f, 0);
            }
            if (saved < 0.75f) {
                if (v->sound == 0) {
                    v->sound = 10;
                    func_0039FE80(3, 0, m);
                }
                v->count++;
                ball_damage_pushed(m, &m->pos, 0x110000, 2.0f, (weapon_table_l01_us + item_weapon_rows_us[0x8F])->damage * 0.2f, 1.0f, 0, 1, 0);
                *(u128_t *)&b = *(u128_t *)&m->pos;
                n = target_search_level(&b, 1.0471976f, 30.0f, -1.0f, -1.0f, 0);
                v->target = n;
                if (n != 0 && !(n->flags & 2) && n->state != 0xFE && n->state != 0xFD && n->cls != 0 && n->cls->type == 5) {
                    *(u128_t *)&b = *(u128_t *)&n->pos;
                    r = func_0037E0B8(v->target);
                    if (r != 0) {
                        func_003886E8(&b, v->target->m + 2, *(f32 *)(r + 0x10));
                        vec_add_ab(&b, &b, &v->target->pos);
                    }
                    if (func_003CE740(&m->pos, &b, 2, m, 0) != 0) {
                        v->target = 0;
                        moby_set_state(m, 3, -1);
                        if (m->anim != 3) {
                            func_003BE4F0(m, 3, 0, 0);
                        }
                    }
                } else {
                    v->target = 0;
                }
            }
        } else {
            v->target = 0;
            moby_set_state(m, 3, -1);
            if (m->anim != 3) {
                func_003BE4F0(m, 3, 0, 0);
            }
        }
        break;
    case 3:
        if (sphere_gravity_mode() || ((s32 (*)(void *))gravity_turns_check)(m)) {
            v->synced = 1;
            m->flags |= 0x100;
            m->m[0] = hero_us.ride->m[0];
            m->m[1] = hero_us.ride->m[1];
            m->m[2] = hero_us.ride->m[2];
        }
        m->w98 = 0;
        func_L01_00445208_003D7998(&m->pos, &hero_duck_point_us, &v->speed,
                          func_0037E250(3.0f, 4.0f) * 0.000277777785f,
                          func_0037E250(2.0f, 3.0f) * 0.000277777785f,
                          func_0037E250(6.0f, 8.0f) * 0.0166666675f);
        if (!(sphere_gravity_mode() || ((s32 (*)(void *))gravity_turns_check)(m))) {
            angle_approach(&m->rot, func_00388A28(hero_us.x - m->pos.x, hero_us.y - m->pos.y), &v->turn, 0.00872664619f, 0.00872664619f, 0.52359879f, 0);
        }
        {
            f32 t3 = moby_anim_frame_number(m);
            if (m->anim_state == 2 && t3 >= 9.0f && m->anim != 3) {
                func_003BE4F0(m, 3, 0, 0);
            }
        }
        if (func_00388800(&m->pos, &hero_duck_point_us) < 0.5f) {
            moby_set_state(m, 4, -1);
            if (m->anim != 3) {
                func_003BE4F0(m, 3, 0, 0);
            }
        }
        break;
    case 4:
        if (sphere_gravity_mode() || ((s32 (*)(void *))gravity_turns_check)(m)) {
            v->synced = 1;
            m->flags |= 0x100;
            m->m[0] = hero_us.ride->m[0];
            m->m[1] = hero_us.ride->m[1];
            m->m[2] = hero_us.ride->m[2];
        }
        m->w98 = 0;
        d4 = vec_distance_squared(&m->pos, hero_position_us);
        if (d4 > 50.0f) {
            move_003D9548(&m->pos, &hero_duck_point_us, &v->speed, 0.00111111114f, 0.166666672f);
        } else if (d4 > 20.0f && d4 < 50.0f) {
            *(u128_t *)&a = *(u128_t *)&m->pos;
            saved = v->speed;
            move_003D9548(&a, &hero_duck_point_us, &v->speed, 0.00111111114f, 0.166666672f);
            vec_sub_ba(&b, &a, &m->pos);
            func_00388830(&b, &b, 0.2f);
            vec_add_ab(&c, &b, &m->pos);
            if (func_003CE740(&m->pos, &c, 0, m, 0) != 0) {
                v->speed = saved;
            } else {
                *(u128_t *)&m->pos = *(u128_t *)&a;
            }
        } else {
            *(u128_t *)&a = *(u128_t *)&m->pos;
            saved2 = v->speed;
            func_L01_00445208_003D7998(&a, &hero_duck_point_us, &v->speed,
                              func_0037E250(0.5f, 1.0f) * 0.000277777785f,
                              func_0037E250(0.5f, 1.0f) * 0.000277777785f,
                              func_0037E250(3.0f, 6.0f) * 0.0166666675f);
            vec_sub_ba(&b, &a, &m->pos);
            func_00388830(&b, &b, 0.2f);
            vec_add_ab(&c, &b, &m->pos);
            if (func_003CE740(&m->pos, &c, 0, m, 0) != 0) {
                v->speed = saved2;
            } else {
                *(u128_t *)&m->pos = *(u128_t *)&a;
            }
        }
        if (!(sphere_gravity_mode() || ((s32 (*)(void *))gravity_turns_check)(m))) {
            h = v->home;
            if (h != 0 && h->state != 0xFE && h->state != 0xFD) {
                angle_approach(&m->rot, func_00388A28(h->pos.x - m->pos.x, h->pos.y - m->pos.y), &v->turn, 0.00872664619f, 0.00872664619f, 0.52359879f, 0);
            } else if (func_003887C8(&m->pos, &hero_duck_point_us) < 0.1f) {
                vec_add_ab(&a, &m->pos, (u8 *)hero_moby[0] + 0xC0);
                angle_approach(&m->rot, func_00388A28(a.x - m->pos.x, a.y - m->pos.y), &v->turn, 0.00193925481f, 0.00193925481f, 0.116355292f, 0);
            } else {
                angle_approach(&m->rot, func_00388A28(hero_duck_point_us.x - m->pos.x, hero_duck_point_us.y - m->pos.y), &v->turn, 0.0043633231f, 0.0043633231f, 0.261799395f, 0);
            }
        }
        break;
    case 5:
        break;
    }

    if (!(sphere_gravity_mode() || ((s32 (*)(void *))gravity_turns_check)(m)) && v != 0 && v->synced != 0) {
        v->synced = 0;
        m->flags &= ~0x100;
        m->m[0] = hero_us.ride->m[0];
        m->m[1] = hero_us.ride->m[1];
        m->m[2] = hero_us.ride->m[2];
    }
    draw_callback2_add((void (*)(u8 *))qwack_duck_v5_glow_draw, m);
}
/* localdecomp:end func_L01_003D7998 */
