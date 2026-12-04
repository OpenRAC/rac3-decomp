#include "common.h"

LINKER_REMNANT("asm/levels", func_L39_005BAF38);

/* localdecomp:start func_L39_005BAFA8 */
#include "vu0.h"
/* Multiplayer variant of func_L01_004501E8. */
typedef struct {
    u8 pad0[0x20];
    u8 type;
    u8 pad21[0x24 - 0x21];
    u8 *cls;
    u8 pad28[0x31 - 0x28];
    u8 b31;
    u8 pad32[0x34 - 0x32];
    u16 flags;
    u8 pad36[0xAA - 0x36];
    s16 id;
} M_5BAFA8;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_5BAFA8;
typedef struct Node_5BAFA8 {
    M_5BAFA8 *m;
    f32 score;
    struct Node_5BAFA8 *next;
    struct Node_5BAFA8 **link;
    V4_5BAFA8 pos;
} Node_5BAFA8;

extern M_5BAFA8 *D_L39_00292C20[];
extern f32 *func_00382348(M_5BAFA8 *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CED8(void *);
extern s32 func_L39_005B8928(void *);
extern void func_L01_00439880(void *, s32 *, s32 *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CEA8(void *);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038D0C8(f32);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_L01_004451D0(f32, f32, f32, f32, f32);
extern void func_L39_005BC330(void *, void *, s32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern Node_5BAFA8 D_L39_002943C0[];
extern s32 D_L39_002429BC;
__asm__(".extern D_L39_002429BC, 16");
extern s32 D_001D72AC_sda;
__asm__(".extern D_001D72AC_sda, 4");

void *func_L39_005BAFA8(f32 *pos, f32 *dir, f32 fA, f32 fB, f32 fC, s32 *count, void **out, s32 max, f32 fD, f32 fE, void **ign_a, s32 flag, s32 *ign_b, s16 s0, s16 s1, s16 s2)
{
    V4_5BAFA8 v00, v10, d, v30, v40, v50, v60, v70, v80;
    s32 raw90, raw94;
    Node_5BAFA8 *head[1];
    Node_5BAFA8 *tail;
    Node_5BAFA8 *n;
    Node_5BAFA8 *p;
    M_5BAFA8 *m;
    M_5BAFA8 *best = 0;
    M_5BAFA8 *first;
    f32 bestscore;
    f32 yawA, pitchB;
    f32 dist, score, thr, ratio;
    f32 f20, f21, f22, f23, zero, dot;
    f32 *sc;
    s32 pool;
    s32 i, k, j, l, isenemy, cone, special;

    tail = 0;
    bestscore = 999999.0f;
    pool = 0;
    *count = 0;
    head[0] = 0;
    if (fA == 0.0f) return 0;
    if (fB == 0.0f) return 0;
    if (fC == 0.0f) return 0;

    yawA = func_0038D160(dir[0], dir[1]);
    pitchB = func_0038D160(func_0038CED8(dir), dir[2]);

    for (i = 0; (m = D_L39_00292C20[i]) != 0; i++) {
        if (s0 != 0 && m->b31 == 0) continue;
        special = 0;
        if (m->id == 0x1A90 || m->id == 0x1ADE) special = 1;
        cone = 0;
        isenemy = func_L39_005B8928(m);
        if (m != 0 && m->cls != 0 && m->cls[0x46] == 0x16 && (m->flags & 0x4000) && m->b31 != 0) {
            func_L01_00439880(m, &raw90, &raw94);
            if (raw94 > 0) {
                special = 1;
                cone = 1;
            }
        }
        if (isenemy != 0 && flag == 0) continue;
        if (cone != 0 && s2 == 0) continue;
        sc = func_00382348(m);
        if ((sc == 0 || (sc[0] <= 0.0f && isenemy == 0)) && cone == 0) continue;
        if (!((m != 0 && m->cls != 0 && m->cls[0x46] == 5) || isenemy != 0 || cone != 0)) continue;

        if (ign_a != 0) {
            for (k = 0; ign_a[k] != 0; k++) {
                if (m == ign_a[k]) break;
            }
            if (ign_a[k] != 0) continue;
        }
        if (ign_b != 0) {
            s32 jj;
            for (jj = 0; ign_b[jj] != -1; jj++) {
                if (m->id == ign_b[jj]) break;
            }
            if (ign_b[jj] != -1) continue;
        }

        v10 = *(V4_5BAFA8 *)((u8 *)m + 0x10);
        if (sc != 0) {
            if (D_L39_002429BC != 0 || s1 != 0) {
                func_0038CE20(&v00, (u8 *)m + 0xE0, sc[4]);
                vec_add_ab(&v10, &v10, &v00);
            } else {
                v10.z = v10.z + sc[4];
            }
        } else {
            if (D_L39_002429BC != 0 || s1 != 0) {
                func_0038CE20(&v00, (u8 *)m + 0xE0, *(f32 *)((u8 *)m + 0xC) * 0.0009765625f);
                vec_add_ab(&v10, &v10, &v00);
            } else {
                v10.z = v10.z + *(f32 *)((u8 *)m + 0xC) * 0.0009765625f;
            }
        }
        vec_sub_ab(&d, &v10, pos);
        dist = func_0038CEA8(&d);
        if (fC < dist) continue;
        if (dist < 0.1f) continue;
        zero = 0.0f;
        ratio = func_L01_004451D0(-2.0f, zero, 1.0f, zero, dist / fC);
        f23 = zero;
        f22 = f23;
        if (fA < 3.1415927f || fB < 3.1415927f) {
            if (D_001D72AC_sda == 0) {
                f22 = func_0038DBA0(func_0038D160(d.x, d.y), yawA);
                thr = fA;
                if (zero < fE) thr = fE + (thr - fE) * ratio;
                if (thr <= f22) continue;
                f23 = func_0038DBA0(func_0038D160(func_0038CED8(&d), d.z), pitchB);
                thr = fB;
                if (zero < fD) thr = fD + (thr - fD) * ratio;
                if (thr <= f23) continue;
            } else {
                func_L39_005BC330(pos, &v30, 1);
                dot = func_0038CE68(&v30, &d);
                func_0038CE20(&v40, &v30, dot);
                vec_sub_ab(&v50, &d, &v40);
                dot = func_0038CE68(&v30, dir);
                func_0038CE20(&v60, &v30, dot);
                vec_sub_ba(&v70, dir, &v60);
                {
                    f32 dot2 = func_0038CE68(&v70, &v50);
                    if (dot2 < 0.0f) continue;
                    f21 = func_0038CEA8(&v50);
                    if (f21 == 0.0f) continue;
                    f20 = func_0038CEA8(&v70);
                    if (f20 == 0.0f) continue;
                    f22 = 1.5707964f - func_0038D0C8(dot2 / (f21 * f20));
                }
                thr = fA;
                if (zero < fE) thr = fE + (thr - fE) * ratio;
                if (thr <= f22) continue;
                func_0038CE20(&v80, &v50, f20 / f21);
                vec_add_ab(&v80, &v80, &v60);
                {
                    f32 len2 = func_0038CEA8(&v80);
                    f23 = 1.5707964f - func_0038D0C8(func_0038CE68(&v80, &d) / (len2 * dist));
                }
                thr = fB;
                if (zero < fD) thr = fD + (thr - fD) * ratio;
                if (thr <= f23) continue;
            }
        }
        score = f22 * 3.0f + f23 * 0.2f * dist + dist * 0.1f;
        if (isenemy != 0 || special != 0) {
            score = score * (fC * 0.8f);
        }
        if (pool < 0x20) {
            n = &D_L39_002943C0[pool];
            pool++;
        } else {
            n = tail;
            *n->link = 0;
        }
        n->pos = v10;
        n->m = m;
        n->score = score;
        if (head[0] != 0) {
            p = head[0];
            while (p != 0) {
                if (n->score < p->score) break;
                p = p->next;
            }
            n->next = p;
            if (p != 0) {
                n->link = p->link;
                *p->link = n;
                p->link = &n->next;
            } else {
                tail->next = n;
                n->link = &tail->next;
                tail = n;
            }
        } else {
            tail = n;
            head[0] = n;
            n->link = head;
            n->next = 0;
        }
    }

    while (head[0] != 0) {
        m = head[0]->m;
        if (head[0]->score < bestscore) {
            if (func_003D3CB0(pos, &head[0]->pos, 0x12, m, 0) != 0) {
                head[0] = head[0]->next;
                continue;
            }
            best = m;
            bestscore = head[0]->score;
        }
        if (out != 0 && *count < max) {
            out[(*count)++] = m;
        }
        head[0] = head[0]->next;
    }

    if (out == 0) return best;
    if (best != 0) {
        for (j = 0; j < max; j++) {
            if (out[j] == best) {
                if (j != 0) {
                    first = out[0];
                    out[0] = best;
                    out[j] = first;
                }
                break;
            }
        }
        if (j == max) {
            out[0] = best;
        }
    }
    if (*count < max) {
        out[*count] = 0;
    }
    return best;
}
/* localdecomp:end func_L39_005BAFA8 */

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
extern Cand_005BB950 D_L39_002943C0_005BB950[];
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
    extern f32 func_0038CED8(void *);
    extern f32 func_0038CEA8(void *);
    extern f32 func_0038DBA0(f32, f32);
    extern void func_0038CE20(void *, void *, f32);
    extern f32 func_L01_004451D0(f32, f32, f32, f32, f32);
    extern f32 *func_00382348(M_5BAFA8 *);
    extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
    extern s32 func_L39_005B8928(void *);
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
            r = func_00382348((M_5BAFA8 *)obj);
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
                e = &D_L39_002943C0_005BB950[poolUsed];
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
