#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L39_005BB950 */
typedef struct Cand_005BB950 {
    u8 *obj;
    f32 score;
    struct Cand_005BB950 *next;
    struct Cand_005BB950 **prev;
    vu0_q pos;
} Cand_005BB950;

typedef struct {
    u8 pad0[0x1C];
    s32 (*f1C)(void *, s32);
} VT_005BB950;
typedef struct {
    u8 pad0[3];
    u8 b3;
    u8 pad4[0x14 - 4];
    VT_005BB950 *vt;
    u8 pad18[0x19E6 - 0x18];
    u8 b19E6;
} T_005BB950;

extern u8 *D_L39_00264D68[];
extern Cand_005BB950 D_L39_002943C0[];
extern u8 D_L39_004997E0[];

typedef union Buf_005BB950 {
    u8 b[8];
    u32 w[2];
} Buf_005BB950;

static __inline__ u32 decode_005BB950(u8 *p) {
    Buf_005BB950 buf;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*p == 0) {
        return 0;
    }
    n = *p;
    k = ((u32)p - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)p;
    buf.w[1] ^= buf.w[0];
    return buf.w[1];
}

u8 *func_L39_005BB950(f32 *org, f32 *dir, s32 mode, s32 *count, u8 **out, s32 max, u8 **excl, s32 flag,
                      s32 *ids, s16 req, f32 aLim, f32 bLim, f32 maxDist, f32 bMin, f32 aMin) {
    extern f32 func_0038D160(f32, f32);
    extern f32 func_0038CED8(f32 *);
    extern f32 func_0038CEA8(void *);
    extern f32 func_0038DBA0(f32, f32);
    extern void func_0038CE20(f32 *, void *, f32);
    extern f32 func_L01_004451D0(f32, f32, f32, f32, f32);
    extern f32 *func_00382348(void *);
    extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
    extern s32 func_L39_005B8928(u8 *);
    extern T_005BB950 *func_L39_0061D7B0(u8 *);
    f32 fallback[16];
    Cand_005BB950 *head[1];
    Cand_005BB950 *tail;
    Cand_005BB950 *e;
    Cand_005BB950 *p;
    u8 *best;
    u8 *obj;
    u8 *m;
    T_005BB950 *t;
    f32 *r;
    f32 heading, pitch, dist, w, angA, angB, score, thr, lim;
    s32 poolUsed;
    s32 i, s18, s19, extra;

    fallback[0] = 1.0f;
    fallback[4] = 0.0f;
    best = 0;
    poolUsed = 0;
    tail = 0;
    *count = 0;
    head[0] = 0;
    thr = 999999.0f;

    if (aLim == 0.0f) {
        return 0;
    }
    if (bLim == 0.0f) {
        return 0;
    }
    if (maxDist == 0.0f) {
        return 0;
    }

    heading = func_0038D160(dir[0], dir[1]);
    pitch = func_0038D160(func_0038CED8(dir), dir[2]);

    for (i = 0; i < 0x100; i++) {
        obj = D_L39_00264D68[i];
        if (obj == 0) {
            continue;
        }
        if (req != 0) {
            if (obj[0x31] == 0) {
                continue;
            }
        }
        if (!(*(u16 *)(obj + 0x34) & 0x1000)) {
            continue;
        }
        if (mode == 0) {
            if (obj[0xBE] & 0x10) {
                continue;
            }
        } else if (mode == 1) {
            if (obj[0xBE] & 0x8) {
                continue;
            }
        }
        s18 = func_L39_005B8928(obj);
        s19 = (*(s16 *)(obj + 0xAA) == 0x1099);
        if (s18 != 0) {
            if (flag == 0) {
                continue;
            }
        }
        t = func_L39_0061D7B0(obj);
        extra = 0;
        if (t != 0) {
            if ((t->b3 & 0xF) == 0) {
                if ((decode_005BB950(&t->b19E6) ^ 0x14) == 0) {
                    continue;
                }
                extra = 1;
            }
            if (t->vt->f1C(t, mode) != 0) {
                continue;
            }
            if (*(s16 *)(obj + 0xAA) == 0x109D) {
                if (t->vt->f1C(t, -1) != 0) {
                    continue;
                }
            }
        }
        if (s19 == 0) {
            r = func_00382348(obj);
        } else {
            r = fallback;
        }
        if (r == 0) {
            continue;
        }
        if (r[0] <= 0.0f) {
            if (s18 == 0) {
                continue;
            }
        }
        if (!(obj != 0 && *(u8 **)(obj + 0x24) != 0 && (*(u8 **)(obj + 0x24))[0x46] == 5)) {
            if (s18 == 0) {
                if (s19 == 0) {
                    continue;
                }
            }
        }
        if (excl != 0) {
            s32 n;
            for (n = 0; excl[n] != 0; n++) {
                if (obj == excl[n]) {
                    break;
                }
            }
            if (excl[n] != 0) {
                continue;
            }
        }
        if (ids != 0) {
            s32 n;
            for (n = 0; ids[n] != -1; n++) {
                if (*(s16 *)(obj + 0xAA) == ids[n]) {
                    break;
                }
            }
            if (ids[n] != -1) {
                continue;
            }
        }
        {
            f32 pos[4] __attribute__((aligned(16)));
            f32 d[4] __attribute__((aligned(16)));
            *(vu0_q *)pos = *(vu0_q *)(obj + 0x10);
            if (*(f32 *)(obj + 0xE8) < 0.95f) {
                func_0038CE20(d, obj + 0xE0, r[4]);
                vec_add_ab(pos, pos, d);
            } else {
                pos[2] += r[4];
            }
            vec_sub_ab(d, pos, org);
            dist = func_0038CEA8(d);
            if (maxDist < dist) {
                continue;
            }
            if (dist < 0.1f) {
                continue;
            }
            w = func_L01_004451D0(-2.0f, 0.0f, 1.0f, 0.0f, dist / maxDist);
            angA = 0.0f;
            angB = 0.0f;
            if (aLim < 3.1415927f || bLim < 3.1415927f) {
                angA = func_0038DBA0(func_0038D160(d[0], d[1]), heading);
                lim = aLim;
                if (0.0f < aMin) {
                    lim = aMin + (aLim - aMin) * w;
                }
                if (lim <= angA) {
                    continue;
                }
                angB = func_0038DBA0(func_0038D160(func_0038CED8(d), d[2]), pitch);
                lim = bLim;
                if (0.0f < bMin) {
                    lim = bMin + (bLim - bMin) * w;
                }
                if (lim <= angB) {
                    continue;
                }
            }
            score = dist + angA * dist + angB * dist;
            if (s18 != 0) {
                score += 8.0f;
            }
            if (extra != 0) {
                score += -8.0f;
            }
            if (poolUsed < 32) {
                e = &D_L39_002943C0[poolUsed];
                poolUsed++;
            } else {
                e = tail;
                *e->prev = 0;
            }
            e->pos = *(vu0_q *)pos;
            e->obj = obj;
        }
        e->score = score;
        if (head[0] != 0) {
            p = head[0];
            while (p != 0) {
                if (e->score < p->score) {
                    break;
                }
                p = p->next;
            }
            e->next = p;
            if (p != 0) {
                e->prev = p->prev;
                *p->prev = e;
                p->prev = &e->next;
            } else {
                tail->next = e;
                e->prev = &tail->next;
                tail = e;
            }
        } else {
            tail = e;
            head[0] = e;
            e->prev = head;
            e->next = 0;
        }
    }

    while (head[0] != 0) {
        m = head[0]->obj;
        if (head[0]->score < thr) {
            if (func_003D3CB0(org, &head[0]->pos, 0x12, m, 0) != 0) {
                head[0] = head[0]->next;
                continue;
            }
            best = m;
            thr = head[0]->score;
            if (out != 0 && *count < max) {
                out[(*count)++] = m;
            }
        }
        head[0] = head[0]->next;
    }

    if (out != 0) {
        if (best != 0) {
            s32 idx;
            for (idx = 0; idx < max; idx++) {
                if (out[idx] == best) {
                    if (idx != 0) {
                        u8 *tmp = out[0];
                        out[0] = best;
                        out[idx] = tmp;
                    }
                    break;
                }
            }
            if (idx == max) {
                out[0] = best;
            }
        }
        if (*count < max) {
            out[*count] = 0;
        }
    }
    return best;
}
/* localdecomp:end func_L39_005BB950 */
