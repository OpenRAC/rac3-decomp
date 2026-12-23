#include "common.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L02_0037A910 (src/levels/02_florana/L02_0037A910.c) */
#include "vu0.h"

/* localdecomp:start func_L02_00379220 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_37A910;
__asm__(".extern D_L02_001DD570, 4");
__asm__(".extern D_L02_001DD574, 4");
__asm__(".extern D_L02_001D6740_00379220, 4");
extern f32 aim_assist_cone_degrees_florana_us;
extern f32 aim_assist_max_distance_florana_us;
extern s32 D_L02_001D6740_00379220;
extern s32 D_L02_001D673C_00379220;
extern V4_37A910 coll_hit_point_florana_us;
extern u8 *collision_hit_moby_us[];
extern u8 *targetable_mobys_florana_us[];
typedef struct {
    u8 pad0[0x80];
    f32 x80;
    f32 x84;
    u8 pad88[0x344 - 0x88];
    f32 x344;
    u8 pad348[0x368 - 0x348];
    s16 x368;
    u8 pad36A[0x25C0 - 0x36A];
    u8 *x25C0;
} AimAssistHeroView;
extern AimAssistHeroView hero_us;
extern void func_003886E8(void *, void *, f32);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern u8 *func_0037E0B8(void *);
extern f32 func_00388A28(f32, f32);
extern f32 func_00388800(void *, void *);
extern f32 func_00389468(f32, f32);
extern f32 func_003887C8(void *, void *);
extern f32 func_00388730(void *, void *);
extern f32 func_00388770(void *);
extern f32 func_00388990(f32);
extern void func_0037E4B8(void *, f32, f32, f32);

u8 *florana_aim_assist_find_target_us(u8 *m, V4_37A910 *in, f32 *yaw, f32 *pitch) {
    V4_37A910 pos;
    V4_37A910 *pp = &pos;
    V4_37A910 dir;
    V4_37A910 eye;
    u8 *list[128];
    V4_37A910 q;
    V4_37A910 o;
    V4_37A910 u;
    V4_37A910 w;
    u8 *v;
    u8 *res;
    u8 *e;
    u8 *t;
    s32 i;
    s32 n;
    s32 cnt;
    s32 st;
    s32 ok;
    f32 range;
    f32 ay;
    f32 ap;
    f32 dy;
    f32 dist;
    f32 f;
    f32 a;
    f32 g;

    range = aim_assist_max_distance_florana_us;
    *pp = *in;
    v = *(u8 **)(m + 0x68);
    res = 0;
    func_003886E8(&dir, hero_us.x25C0 + 0xE0, 0.5f);
    vec_add_ba(&eye, hero_us.x25C0 + 0x10, &dir);
    if (func_003CE740(&eye, pp, 6, hero_us.x25C0, 0) != 0) {
        *pp = coll_hit_point_florana_us;
        return 0;
    }
    cnt = 0;
    for (i = 0; (e = targetable_mobys_florana_us[i]) != 0; i++) {
        V4_37A910 *z = &coll_hit_point_florana_us;

        st = e[0x20];
        if (st == 0xFE) {
            continue;
        }
        if (st == 0xFD) {
            continue;
        }
        if (*(s16 *)(e + 0xAA) == 0x1BC3 || *(s16 *)(e + 0xAA) == 0x189B || *(s16 *)(e + 0xAA) == 0x1D3E ||
            *(s16 *)(e + 0xAA) == 0x1A90) {
            continue;
        }
        q = *(V4_37A910 *)(e + 0x10);
        t = func_0037E0B8(e);
        if (t == 0 || t[0xE] == 3) {
            continue;
        }
        func_003886E8(&o, e + 0xE0, *(f32 *)(t + 0x10));
        vec_add_ab(&q, &q, &o);
        if (e == 0 || *(u8 **)(e + 0x24) == 0 || (*(u8 **)(e + 0x24))[0x46] != 5) {
            continue;
        }
        ok = 0;
        ay = func_00388A28(q.x - pp->x, q.y - pp->y);
        ap = func_00388A28(func_00388800(pp, &q), q.z - pp->z);
        dy = func_00389468(*yaw, ay);
        dist = func_003887C8(pp, &q);
        if (D_L02_001D673C_00379220 != 0 || hero_us.x368 != 0 || D_L02_001D6740_00379220 != 0) {
            if (dist < 2.5f) {
                f32 d0;
                vec_sub_ab(&u, e + 0x10, hero_us.x25C0 + 0x10);
                d0 = func_00388730(&u, hero_us.x25C0 + 0xE0);
                if (__builtin_fabsf(d0) < 2.0f) {
                    func_003886E8(&w, hero_us.x25C0 + 0xE0, d0);
                    vec_sub_ab(&u, &u, &w);
                    f = func_00388730(&u, hero_us.x25C0 + 0xC0);
                    {
                        f32 d1 = func_00388770(&u);
                        if (d1 != 0.0f && 1.5707964f - func_00388990(f / d1) < 1.0471976f) {
                            ok = 1;
                        }
                    }
                }
            }
        } else if (dist < 2.5f) {
            u8 *c = hero_us.x25C0;
            a = func_00388A28(*(f32 *)(e + 0x10) - hero_us.x80, *(f32 *)(e + 0x14) - hero_us.x84);
            if (func_00389468(*(f32 *)(c + 0xF8), a) < 1.0471976f && __builtin_fabsf(pp->z - q.z) < 2.0f) {
                ok = 1;
            }
        }
        if (ok != 0 && func_003CE740(pp, &q, 6, hero_us.x25C0, 0) == 0) {
            res = e;
            *pitch = -ap;
            *yaw = ay;
            break;
        }
        if (range < dist && e != *(u8 **)(v + 0x10)) {
            continue;
        }
        if (aim_assist_max_distance_florana_us < dist) {
            continue;
        }
        func_0037E4B8(&o, dist, *yaw, *pitch + hero_us.x344 * 0.5f);
        vec_add_ab(&o, &o, pp);
        a = func_00388990(func_003887C8(&o, &q) / (dist + dist));
        a = a + a;
        if (aim_assist_cone_degrees_florana_us * 0.017453292f < a) {
            t = func_0037E0B8(e);
            if (t != 0) {
                f = (f32)t[0xA];
                f = f * 0.125f;
                g = func_00388990(f / dist);
                if (f < dist) {
                    a = a - g;
                    if (a < 0.0f) {
                        a = 0.0f;
                    }
                }
            }
        }
        if (a < aim_assist_cone_degrees_florana_us * 0.017453292f) {
            ok = 1;
            u = *pp;
            for (n = 0; func_003CE740(&u, &q, 6, m, 0) != 0; ) {
                if (++n >= 7) {
                    break;
                }
                t = collision_hit_moby_us[0];
                if (t != 0) {
                    if (*(s16 *)(t + 0xAA) == 0x1BC3 || *(s16 *)(t + 0xAA) == 0x189B || *(s16 *)(t + 0xAA) == 0x1D3E) {
                        list[cnt++] = t;
                        *(s32 *)(t + 0x98) = 0;
                        if (cnt >= 0x80) {
                            break;
                        }
                        u = *z;
                        continue;
                    }
                    if (t == e) {
                        break;
                    }
                }
                ok = 0;
                break;
            }
            if (ok != 0) {
                *pitch = -ap;
                range = dist;
                if (dy < 0.17453292f) {
                    *yaw = ay;
                }
                res = e;
                if (e == *(u8 **)(v + 0x10)) {
                    return res;
                }
            }
        }
    }
    {
        s32 k;
        for (k = 0; k < cnt; k++) {
            *(s32 *)(list[k] + 0x98) = *(s32 *)(*(u8 **)(list[k] + 0x24) + 0x10);
        }
    }
    return res;
}
/* localdecomp:end func_L02_00379220 */
