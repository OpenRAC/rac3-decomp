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

/* The multiplayer levels' gun aim assist: collects mobys inside a yaw and pitch cone and within
   range, scores them by angle and distance and returns the best one with a clear line of sight.
   Optionally fills out with up to max candidates, best first. */
void *func_L39_005BAFA8(f32 *pos, f32 *dir, f32 far_yaw, f32 far_pitch, f32 range, s32 *count, void **out, s32 max_count, f32 near_pitch, f32 near_yaw, void **excluded_mobys, s32 include_type_9, s32 *excluded_classes, s16 require_b31, s16 use_moby_up, s16 include_bangled)
{
    V4_5BAFA8 v00, v10, d, v30, v40, v50, v60, v70, v80;
    s32 raw90, raw94;
    Node_5BAFA8 *list_head[1];
    Node_5BAFA8 *tail;
    Node_5BAFA8 *n;
    Node_5BAFA8 *p;
    M_5BAFA8 *m;
    M_5BAFA8 *best = 0;
    M_5BAFA8 *first;
    f32 bestscore;
    f32 aim_yaw, aim_pitch;
    f32 dist, score, thr, ratio;
    f32 f20, f21, f22, f23, zero, dot;
    f32 *damage_record;
    s32 nodes_used;
    s32 i, k, j, l, is_type_9, bangle_target, special;

    tail = 0;
    bestscore = 999999.0f;
    nodes_used = 0;
    *count = 0;
    list_head[0] = 0;
    if (far_yaw == 0.0f) return 0;
    if (far_pitch == 0.0f) return 0;
    if (range == 0.0f) return 0;

    aim_yaw = func_0038D160(dir[0], dir[1]);
    aim_pitch = func_0038D160(func_0038CED8(dir), dir[2]);

    for (i = 0; (m = D_L39_00292C20[i]) != 0; i++) {
        if (require_b31 != 0 && m->b31 == 0) continue;
        special = 0;
        if (m->id == 0x1A90 || m->id == 0x1ADE) special = 1;
        bangle_target = 0;
        is_type_9 = func_L39_005B8928(m);
        if (m != 0 && m->cls != 0 && m->cls[0x46] == 0x16 && (m->flags & 0x4000) && m->b31 != 0) {
            func_L01_00439880(m, &raw90, &raw94);
            if (raw94 > 0) {
                special = 1;
                bangle_target = 1;
            }
        }
        if (is_type_9 != 0 && include_type_9 == 0) continue;
        if (bangle_target != 0 && include_bangled == 0) continue;
        damage_record = func_00382348(m);
        if ((damage_record == 0 || (damage_record[0] <= 0.0f && is_type_9 == 0)) && bangle_target == 0) continue;
        if (!((m != 0 && m->cls != 0 && m->cls[0x46] == 5) || is_type_9 != 0 || bangle_target != 0)) continue;

        if (excluded_mobys != 0) {
            for (k = 0; excluded_mobys[k] != 0; k++) {
                if (m == excluded_mobys[k]) break;
            }
            if (excluded_mobys[k] != 0) continue;
        }
        if (excluded_classes != 0) {
            s32 jj;
            for (jj = 0; excluded_classes[jj] != -1; jj++) {
                if (m->id == excluded_classes[jj]) break;
            }
            if (excluded_classes[jj] != -1) continue;
        }

        v10 = *(V4_5BAFA8 *)((u8 *)m + 0x10);
        if (damage_record != 0) {
            if (D_L39_002429BC != 0 || use_moby_up != 0) {
                func_0038CE20(&v00, (u8 *)m + 0xE0, damage_record[4]);
                vec_add_ab(&v10, &v10, &v00);
            } else {
                v10.z = v10.z + damage_record[4];
            }
        } else {
            if (D_L39_002429BC != 0 || use_moby_up != 0) {
                func_0038CE20(&v00, (u8 *)m + 0xE0, *(f32 *)((u8 *)m + 0xC) * 0.0009765625f);
                vec_add_ab(&v10, &v10, &v00);
            } else {
                v10.z = v10.z + *(f32 *)((u8 *)m + 0xC) * 0.0009765625f;
            }
        }
        vec_sub_ab(&d, &v10, pos);
        dist = func_0038CEA8(&d);
        if (range < dist) continue;
        if (dist < 0.1f) continue;
        zero = 0.0f;
        ratio = func_L01_004451D0(-2.0f, zero, 1.0f, zero, dist / range);
        f23 = zero;
        f22 = f23;
        if (far_yaw < 3.1415927f || far_pitch < 3.1415927f) {
            if (D_001D72AC_sda == 0) {
                f22 = func_0038DBA0(func_0038D160(d.x, d.y), aim_yaw);
                thr = far_yaw;
                if (zero < near_yaw) thr = near_yaw + (thr - near_yaw) * ratio;
                if (thr <= f22) continue;
                f23 = func_0038DBA0(func_0038D160(func_0038CED8(&d), d.z), aim_pitch);
                thr = far_pitch;
                if (zero < near_pitch) thr = near_pitch + (thr - near_pitch) * ratio;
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
                thr = far_yaw;
                if (zero < near_yaw) thr = near_yaw + (thr - near_yaw) * ratio;
                if (thr <= f22) continue;
                func_0038CE20(&v80, &v50, f20 / f21);
                vec_add_ab(&v80, &v80, &v60);
                {
                    f32 len2 = func_0038CEA8(&v80);
                    f23 = 1.5707964f - func_0038D0C8(func_0038CE68(&v80, &d) / (len2 * dist));
                }
                thr = far_pitch;
                if (zero < near_pitch) thr = near_pitch + (thr - near_pitch) * ratio;
                if (thr <= f23) continue;
            }
        }
        score = f22 * 3.0f + f23 * 0.2f * dist + dist * 0.1f;
        if (is_type_9 != 0 || special != 0) {
            score = score * (range * 0.8f);
        }
        if (nodes_used < 0x20) {
            n = &D_L39_002943C0[nodes_used];
            nodes_used++;
        } else {
            n = tail;
            *n->link = 0;
        }
        n->pos = v10;
        n->m = m;
        n->score = score;
        if (list_head[0] != 0) {
            p = list_head[0];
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
            list_head[0] = n;
            n->link = list_head;
            n->next = 0;
        }
    }

    while (list_head[0] != 0) {
        m = list_head[0]->m;
        if (list_head[0]->score < bestscore) {
            if (func_003D3CB0(pos, &list_head[0]->pos, 0x12, m, 0) != 0) {
                list_head[0] = list_head[0]->next;
                continue;
            }
            best = m;
            bestscore = list_head[0]->score;
        }
        if (out != 0 && *count < max_count) {
            out[(*count)++] = m;
        }
        list_head[0] = list_head[0]->next;
    }

    if (out == 0) return best;
    if (best != 0) {
        for (j = 0; j < max_count; j++) {
            if (out[j] == best) {
                if (j != 0) {
                    first = out[0];
                    out[0] = best;
                    out[j] = first;
                }
                break;
            }
        }
        if (j == max_count) {
            out[0] = best;
        }
    }
    if (*count < max_count) {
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

/* A second target search over the 256-entry moby list: filters by flags, team-like mode bits and
   exclusions, scores those in the aim cone by distance and angle, and returns the best with a
   clear line of sight, filling out with candidates. */
u8 *func_L39_005BB950(f32 *from, f32 *dir, s32 filter_mode, s32 *count, u8 **out, s32 max_count, u8 **excluded_mobys, s32 include_type_9,
                      s32 *excluded_classes, s16 require_b31, f32 far_yaw, f32 far_pitch, f32 range, f32 near_pitch, f32 near_yaw) {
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
    T_005BB950 *guber;
    f32 *damage_record;
    f32 aim_yaw, aim_pitch, dist, w, yaw_error, pitch_error, score, best_score, lim;
    s32 nodes_used;
    s32 i, is_type_9, s19, extra;

    fallback[0] = 1.0f;
    fallback[4] = 0.0f;
    best = 0;
    nodes_used = 0;
    tail = 0;
    *count = 0;
    head[0] = 0;
    best_score = 999999.0f;

    if (far_yaw == 0.0f) {
        return 0;
    }
    if (far_pitch == 0.0f) {
        return 0;
    }
    if (range == 0.0f) {
        return 0;
    }

    aim_yaw = func_0038D160(dir[0], dir[1]);
    aim_pitch = func_0038D160(func_0038CED8(dir), dir[2]);

    for (i = 0; i < 0x100; i++) {
        obj = D_L39_00264D68[i];
        if (obj == 0) {
            continue;
        }
        if (require_b31 != 0) {
            if (obj[0x31] == 0) {
                continue;
            }
        }
        if (!(*(u16 *)(obj + 0x34) & 0x1000)) {
            continue;
        }
        if (filter_mode == 0) {
            if (obj[0xBE] & 0x10) {
                continue;
            }
        } else if (filter_mode == 1) {
            if (obj[0xBE] & 0x8) {
                continue;
            }
        }
        is_type_9 = func_L39_005B8928(obj);
        s19 = (*(s16 *)(obj + 0xAA) == 0x1099);
        if (is_type_9 != 0) {
            if (include_type_9 == 0) {
                continue;
            }
        }
        guber = func_L39_0061D7B0(obj);
        extra = 0;
        if (guber != 0) {
            if ((guber->b3 & 0xF) == 0) {
                if ((decode_005BB950(&guber->b19E6) ^ 0x14) == 0) {
                    continue;
                }
                extra = 1;
            }
            if (guber->vt->f1C(guber, filter_mode) != 0) {
                continue;
            }
            if (*(s16 *)(obj + 0xAA) == 0x109D) {
                if (guber->vt->f1C(guber, -1) != 0) {
                    continue;
                }
            }
        }
        if (s19 == 0) {
            damage_record = func_00382348((M_5BAFA8 *)obj);
        } else {
            damage_record = fallback;
        }
        if (damage_record == 0) {
            continue;
        }
        if (damage_record[0] <= 0.0f) {
            if (is_type_9 == 0) {
                continue;
            }
        }
        if (!(obj != 0 && *(u8 **)(obj + 0x24) != 0 && (*(u8 **)(obj + 0x24))[0x46] == 5)) {
            if (is_type_9 == 0) {
                if (s19 == 0) {
                    continue;
                }
            }
        }
        if (excluded_mobys != 0) {
            s32 n;
            for (n = 0; excluded_mobys[n] != 0; n++) {
                if (obj == excluded_mobys[n]) {
                    break;
                }
            }
            if (excluded_mobys[n] != 0) {
                continue;
            }
        }
        if (excluded_classes != 0) {
            s32 n;
            for (n = 0; excluded_classes[n] != -1; n++) {
                if (*(s16 *)(obj + 0xAA) == excluded_classes[n]) {
                    break;
                }
            }
            if (excluded_classes[n] != -1) {
                continue;
            }
        }
        {
            f32 pos[4] __attribute__((aligned(16)));
            f32 d[4] __attribute__((aligned(16)));
            *(vu0_q *)pos = *(vu0_q *)(obj + 0x10);
            if (*(f32 *)(obj + 0xE8) < 0.95f) {
                func_0038CE20(d, obj + 0xE0, damage_record[4]);
                vec_add_ab(pos, pos, d);
            } else {
                pos[2] += damage_record[4];
            }
            vec_sub_ab(d, pos, from);
            dist = func_0038CEA8(d);
            if (range < dist) {
                continue;
            }
            if (dist < 0.1f) {
                continue;
            }
            w = func_L01_004451D0(-2.0f, 0.0f, 1.0f, 0.0f, dist / range);
            yaw_error = 0.0f;
            pitch_error = 0.0f;
            if (far_yaw < 3.1415927f || far_pitch < 3.1415927f) {
                yaw_error = func_0038DBA0(func_0038D160(d[0], d[1]), aim_yaw);
                lim = far_yaw;
                if (0.0f < near_yaw) {
                    lim = near_yaw + (far_yaw - near_yaw) * w;
                }
                if (lim <= yaw_error) {
                    continue;
                }
                pitch_error = func_0038DBA0(func_0038D160(func_0038CED8(d), d[2]), aim_pitch);
                lim = far_pitch;
                if (0.0f < near_pitch) {
                    lim = near_pitch + (far_pitch - near_pitch) * w;
                }
                if (lim <= pitch_error) {
                    continue;
                }
            }
            score = dist + yaw_error * dist + pitch_error * dist;
            if (is_type_9 != 0) {
                score += 8.0f;
            }
            if (extra != 0) {
                score += -8.0f;
            }
            if (nodes_used < 32) {
                e = &D_L39_002943C0_005BB950[nodes_used];
                nodes_used++;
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
        if (head[0]->score < best_score) {
            if (func_003D3CB0(from, &head[0]->pos, 0x12, m, 0) != 0) {
                head[0] = head[0]->next;
                continue;
            }
            best = m;
            best_score = head[0]->score;
            if (out != 0 && *count < max_count) {
                out[(*count)++] = m;
            }
        }
        head[0] = head[0]->next;
    }

    if (out != 0) {
        if (best != 0) {
            s32 idx;
            for (idx = 0; idx < max_count; idx++) {
                if (out[idx] == best) {
                    if (idx != 0) {
                        u8 *tmp = out[0];
                        out[0] = best;
                        out[idx] = tmp;
                    }
                    break;
                }
            }
            if (idx == max_count) {
                out[0] = best;
            }
        }
        if (*count < max_count) {
            out[*count] = 0;
        }
    }
    return best;
}
/* localdecomp:end func_L39_005BB950 */
