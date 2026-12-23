#include "common.h"

/* localdecomp:start func_L07_0037F620 */
#include "vu0.h"
typedef struct {
    u8 pad0[0xA];
    u8 xA;
    u8 padB[0xE - 0xB];
    u8 xE;
    u8 padF;
    f32 x10;
} S_37F620r;

typedef struct {
    u8 pad0[0x10];
    void *x10;
    u8 pad14[0x46 - 0x14];
    u8 x46;
} S_37F620c;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 x20;
    u8 pad21[0x24 - 0x21];
    S_37F620c *x24;
    u8 pad28[0x68 - 0x28];
    void *x68;
    u8 pad6C[0x98 - 0x6C];
    void *x98;
    u8 pad9C[0xAA - 0x9C];
    s16 xAA;
    u8 padAC[0xC0 - 0xAC];
    vu0_v4 xC0;
    vu0_v4 xD0;
    vu0_v4 xE0;
    f32 xF0;
    f32 xF4;
    f32 xF8;
} S_37F620m;

__asm__(".extern D_L07_001DDBF4, 4");
__asm__(".extern D_L07_001DDBF0, 4");
extern u8 D_001A4BE0[];
extern f32 D_L07_001DDBF4;
extern f32 D_L07_001DDBF0;
extern s32 D_001D673C;
extern s32 D_001D6740;
extern S_37F620m *D_L07_0021C460[];
extern S_37F620m *D_L07_001E8C18[];
extern vu0_v4 D_L07_001E8C20[];
extern void func_0038CE20(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern S_37F620r *func_00382348(void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038CF00(void *, void *);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038CEA8(void *);
extern f32 func_0038D0C8(f32);
extern void func_00382760(void *, f32, f32, f32);

/* Adapted from the level 20 sibling, func_L20_00388080. */
/* Auto-aim: from a point and a yaw and pitch, picks the best visible target moby, preferring one
   right beside the hero, otherwise the nearest near the aim direction. Writes the yaw and pitch
   towards it and returns it, or 0; if the start point is behind a wall it moves the point to the
   wall and returns 0. */
S_37F620m *func_L07_0037F620(S_37F620m *shooter, vu0_v4 *start, f32 *yaw, f32 *pitch) {
    vu0_v4 pos;
    vu0_v4 off;
    vu0_v4 to;
    S_37F620m *ignored[0x80];
    vu0_v4 mpos;
    vu0_v4 v240;
    vu0_v4 v250;
    vu0_v4 v260;
    f32 best;
    void *vars;
    S_37F620m *best_target;
    S_37F620m *m;
    S_37F620m *o;
    S_37F620r *r;
    s32 n;
    s32 i;
    s32 j;
    s32 flag;
    f32 target_yaw;
    f32 target_pitch;
    f32 yaw_error;
    f32 distance;
    f32 d;
    f32 len;
    f32 a;
    f32 w;
    f32 c;
    vu0_v4 *pp;
    u8 *h1;
    u8 *h2;
    u8 *h3;
    u8 *h4;
    u8 *h5;

    pp = &pos;
    h1 = D_001A4BE0;
    *pp = *start;
    best = D_L07_001DDBF4;
    vars = shooter->x68;
    best_target = 0;
    func_0038CE20(&off, &(*(S_37F620m **)(h1 + 0x25C0))->xE0, 0.5f);
    vec_add_ba(&to, &(*(S_37F620m **)(h1 + 0x25C0))->pos, &off);
    if (func_003D3CB0(&to, pp, 6, *(S_37F620m **)(h1 + 0x25C0), 0) != 0) {
        *pp = D_L07_001E8C20[0];
        return 0;
    }
    n = 0;
    for (i = 0; (m = D_L07_0021C460[i]) != 0; i++) {
        vu0_v4 *hit = D_L07_001E8C20;

        if (m->x20 == 0xFE) {
            continue;
        }
        if (m->x20 == 0xFD) {
            continue;
        }
        if (m->xAA == 0x1BC3 || m->xAA == 0x189B || m->xAA == 0x1D3E || m->xAA == 0x1A90) {
            continue;
        }
        mpos = m->pos;
        r = func_00382348(m);
        if (r == 0 || r->xE == 3) {
            continue;
        }
        func_0038CE20(&v240, &m->xE0, r->x10);
        vec_add_ab(&mpos, &mpos, &v240);
        if (m == 0 || m->x24 == 0 || m->x24->x46 != 5) {
            continue;
        }
        flag = 0;
        target_yaw = func_0038D160(mpos.x - pp->x, mpos.y - pp->y);
        target_pitch = func_0038D160(func_0038CF38(pp, &mpos), mpos.z - pp->z);
        yaw_error = func_0038DBA0(*yaw, target_yaw);
        distance = func_0038CF00(pp, &mpos);
        if (D_001D673C != 0 || (h2 = D_001A4BE0, *(s16 *)(h2 + 0x368) != 0) || D_001D6740 != 0) {
            if (distance < 2.5f) {
                h3 = D_001A4BE0;
                vec_sub_ab(&v250, &m->pos, &(*(S_37F620m **)(h3 + 0x25C0))->pos);
                d = func_0038CE68(&v250, &(*(S_37F620m **)(h3 + 0x25C0))->xE0);
                if (fabs_asm(d) < 2.0f) {
                    func_0038CE20(&v260, &(*(S_37F620m **)(h3 + 0x25C0))->xE0, d);
                    vec_sub_ab(&v250, &v250, &v260);
                    w = func_0038CE68(&v250, &(*(S_37F620m **)(h3 + 0x25C0))->xC0);
                    len = func_0038CEA8(&v250);
                    if (len != 0.0f) {
                        if (1.5707964f - func_0038D0C8(w / len) < 1.0471976f) {
                            flag = 1;
                        }
                    }
                }
            }
        } else {
            if (distance < 2.5f) {
                if (func_0038DBA0((*(S_37F620m **)(h2 + 0x25C0))->xF8,
                                  func_0038D160(m->pos.x - *(f32 *)(h2 + 0x80),
                                                m->pos.y - *(f32 *)(h2 + 0x84))) < 1.0471976f) {
                    if (fabs_asm(pp->z - mpos.z) < 2.0f) {
                        flag = 1;
                    }
                }
            }
        }
        if (flag != 0 && (h4 = D_001A4BE0, func_003D3CB0(pp, &mpos, 6, *(S_37F620m **)(h4 + 0x25C0), 0) == 0)) {
            *pitch = -target_pitch;
            best_target = m;
            *yaw = target_yaw;
            break;
        }
        if (best < distance && m != ((S_37F620m **)vars)[4]) {
            continue;
        }
        if (D_L07_001DDBF4 < distance) {
            continue;
        }
        h5 = D_001A4BE0;
        func_00382760(&v240, distance, *yaw, *pitch + *(f32 *)(h5 + 0x344) * 0.5f);
        vec_add_ab(&v240, &v240, pp);
        a = func_0038D0C8(func_0038CF00(&v240, &mpos) / (distance + distance));
        a = a + a;
        if (D_L07_001DDBF0 * 0.017453292f < a) {
            r = func_00382348(m);
            if (r != 0) {
                w = r->xA;
                w *= 0.125f;
                c = func_0038D0C8(w / distance);
                if (w < distance) {
                    a -= c;
                    if (a < 0.0f) {
                        a = 0.0f;
                    }
                }
            }
        }
        if (!(a < D_L07_001DDBF0 * 0.017453292f)) {
            continue;
        }
        flag = 1;
        v250 = *pp;
        j = 0;
        while (func_003D3CB0(&v250, &mpos, 6, shooter, 0) != 0 && ++j < 7) {
            o = D_L07_001E8C18[0];
            if (o != 0) {
                if (o->xAA == 0x1BC3 || o->xAA == 0x189B || o->xAA == 0x1D3E) {
                    ignored[n++] = o;
                    o->x98 = 0;
                    if (n >= 0x80) {
                        break;
                    }
                    v250 = *hit;
                    continue;
                }
                if (o == m) {
                    break;
                }
            }
            flag = 0;
            break;
        }
        if (flag != 0) {
            *pitch = -target_pitch;
            best = distance;
            if (yaw_error < 0.17453292f) {
                *yaw = target_yaw;
            }
            best_target = m;
            if (m == ((S_37F620m **)vars)[4]) {
                goto done;
            }
        }
    }
    if (n > 0) {
        s32 remaining = n;
        S_37F620m **slot = ignored;
        do {
            S_37F620m *entry = *slot++;
            entry->x98 = entry->x24->x10;
        } while (--remaining != 0);
    }
done:
    return best_target;
}
/* localdecomp:end func_L07_0037F620 */
