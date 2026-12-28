#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/gun_aim_target_mp.h"
#include "structs/moby.h"
#include "structs/globals_weapons.h"
#include "structs/enemy.h"

LINKER_REMNANT("asm/levels", func_L39_005BAF38);

/* localdecomp:start func_L39_005BAFA8 */
#include "vu0.h"
typedef struct AimCandidate {
    struct Moby *m;
    f32 score;
    struct AimCandidate *next;
    struct AimCandidate **link;
    vu0_v4 pos;
} AimCandidate;

extern struct Moby *mp_target_mobys[];
extern f32 *moby_damage_record(struct Moby *);
extern f32 fast_atan2(f32, f32);
extern f32 vec_length_xy(void *);
extern s32 moby_is_class_type_9_mp(void *);
extern void moby_class_bangles(void *, s32 *, s32 *);
extern void vec_scale(void *, void *, f32);
extern f32 vec_length(void *);
extern f32 vec3_dot(void *, void *);
extern f32 fast_asin(f32);
extern f32 angle_between(f32, f32);
extern f32 scalar_cubic(f32, f32, f32, f32, f32);
extern void gravity_up_at_mp(void *, void *, s32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern AimCandidate aim_candidate_pool_mp[];
extern s32 non_flat_gravity_mp;
__asm__(".extern D_L39_002429BC, 16");
extern s32 non_flat_gravity_mp_sda;
__asm__(".extern D_001D72AC_sda, 4");

/* The multiplayer levels' gun aim assist: collects mobys inside a yaw and pitch cone and within
   range, scores them by angle and distance and returns the best one with a clear line of sight.
   Optionally fills out with up to max candidates, best first. */
void *gun_aim_target_mp(f32 *pos, f32 *dir, f32 far_yaw, f32 far_pitch, f32 range, s32 *count, void **out, s32 max_count, f32 near_pitch, f32 near_yaw, void **excluded_mobys, s32 include_type_9, s32 *excluded_classes, s16 require_b31, s16 use_moby_up, s16 include_bangled)
{
    vu0_v4 v00, v10, d, v30, v40, v50, v60, v70, v80;
    s32 raw90, raw94;
    AimCandidate *list_head[1];
    AimCandidate *tail;
    AimCandidate *n;
    AimCandidate *p;
    struct Moby *m;
    struct Moby *best = 0;
    struct Moby *first;
    f32 bestscore;
    f32 aim_yaw, aim_pitch;
    f32 dist, score, thr, ratio;
    f32 f20, f21, f22, f23, zero, dot;
    struct DamageRecord *damage_record;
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

    aim_yaw = fast_atan2(dir[0], dir[1]);
    aim_pitch = fast_atan2(vec_length_xy(dir), dir[2]);

    for (i = 0; (m = mp_target_mobys[i]) != 0; i++) {
        if (require_b31 != 0 && m->in_view == 0) continue;
        special = 0;
        if (m->oclass == 0x1A90 || m->oclass == 0x1ADE) special = 1;
        bangle_target = 0;
        is_type_9 = moby_is_class_type_9_mp(m);
        if (m != 0 && m->pclass != 0 && m->pclass->kind == 0x16 && (m->mode_flags & 0x4000) && m->in_view != 0) {
            moby_class_bangles(m, &raw90, &raw94);
            if (raw94 > 0) {
                special = 1;
                bangle_target = 1;
            }
        }
        if (is_type_9 != 0 && include_type_9 == 0) continue;
        if (bangle_target != 0 && include_bangled == 0) continue;
        damage_record = moby_damage_record(m);
        if ((damage_record == 0 || (damage_record->health <= 0.0f && is_type_9 == 0)) && bangle_target == 0) continue;
        if (!((m != 0 && m->pclass != 0 && m->pclass->kind == 5) || is_type_9 != 0 || bangle_target != 0)) continue;

        if (excluded_mobys != 0) {
            for (k = 0; excluded_mobys[k] != 0; k++) {
                if (m == excluded_mobys[k]) break;
            }
            if (excluded_mobys[k] != 0) continue;
        }
        if (excluded_classes != 0) {
            s32 jj;
            for (jj = 0; excluded_classes[jj] != -1; jj++) {
                if (m->oclass == excluded_classes[jj]) break;
            }
            if (excluded_classes[jj] != -1) continue;
        }

        v10 = m->position;
        if (damage_record != 0) {
            if (non_flat_gravity_mp != 0 || use_moby_up != 0) {
                vec_scale(&v00, &m->matrix[2], damage_record->aim_height);
                vec_add_ab(&v10, &v10, &v00);
            } else {
                v10.z = v10.z + damage_record->aim_height;
            }
        } else {
            if (non_flat_gravity_mp != 0 || use_moby_up != 0) {
                vec_scale(&v00, &m->matrix[2], m->bsphere.w * 0.0009765625f);
                vec_add_ab(&v10, &v10, &v00);
            } else {
                v10.z = v10.z + m->bsphere.w * 0.0009765625f;
            }
        }
        vec_sub_ab(&d, &v10, pos);
        dist = vec_length(&d);
        if (range < dist) continue;
        if (dist < 0.1f) continue;
        zero = 0.0f;
        ratio = scalar_cubic(-2.0f, zero, 1.0f, zero, dist / range);
        f23 = zero;
        f22 = f23;
        if (far_yaw < DEG_TO_RAD(180.0f) || far_pitch < DEG_TO_RAD(180.0f)) {
            if (non_flat_gravity_mp_sda == 0) {
                f22 = angle_between(fast_atan2(d.x, d.y), aim_yaw);
                thr = far_yaw;
                if (zero < near_yaw) thr = near_yaw + (thr - near_yaw) * ratio;
                if (thr <= f22) continue;
                f23 = angle_between(fast_atan2(vec_length_xy(&d), d.z), aim_pitch);
                thr = far_pitch;
                if (zero < near_pitch) thr = near_pitch + (thr - near_pitch) * ratio;
                if (thr <= f23) continue;
            } else {
                gravity_up_at_mp(pos, &v30, 1);
                dot = vec3_dot(&v30, &d);
                vec_scale(&v40, &v30, dot);
                vec_sub_ab(&v50, &d, &v40);
                dot = vec3_dot(&v30, dir);
                vec_scale(&v60, &v30, dot);
                vec_sub_ba(&v70, dir, &v60);
                {
                    f32 dot2 = vec3_dot(&v70, &v50);
                    if (dot2 < 0.0f) continue;
                    f21 = vec_length(&v50);
                    if (f21 == 0.0f) continue;
                    f20 = vec_length(&v70);
                    if (f20 == 0.0f) continue;
                    f22 = 1.5707964f - fast_asin(dot2 / (f21 * f20));
                }
                thr = far_yaw;
                if (zero < near_yaw) thr = near_yaw + (thr - near_yaw) * ratio;
                if (thr <= f22) continue;
                vec_scale(&v80, &v50, f20 / f21);
                vec_add_ab(&v80, &v80, &v60);
                {
                    f32 len2 = vec_length(&v80);
                    f23 = 1.5707964f - fast_asin(vec3_dot(&v80, &d) / (len2 * dist));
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
            n = &aim_candidate_pool_mp[nodes_used];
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
            if (coll_line(pos, &list_head[0]->pos, 0x12, m, 0) != 0) {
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

typedef struct {
    u8 pad0[0x1C];
    s32 (*unk_1C)(void *, s32);
} VT_005BB950;
typedef struct {
    u8 pad0[3];
    u8 unk_03;
    u8 pad4[0x14 - 4];
    VT_005BB950 *vt;
    u8 pad18[0x19E6 - 0x18];
    u8 unk_19E6;
} T_005BB950;

extern u8 *autoaim_targets[];
extern struct AimCandidatePoolMp aim_candidate_pool_mp_005BB950[];
extern u8 hero_value_decode_table[];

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
        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)p;
    buf.w[1] ^= buf.w[0];
    return buf.w[1];
}

/* A second target search over the 256-entry moby list: filters by flags, team-like mode bits and
   exclusions, scores those in the aim cone by distance and angle, and returns the best with a
   clear line of sight, filling out with candidates. */
u8 *find_aim_target_in_list_mp(f32 *from, f32 *dir, s32 filter_mode, s32 *count, u8 **out, s32 max_count, u8 **excluded_mobys, s32 include_type_9,
                      s32 *excluded_classes, s16 require_b31, f32 far_yaw, f32 far_pitch, f32 range, f32 near_pitch, f32 near_yaw) {
    extern f32 fast_atan2(f32, f32);
    extern f32 vec_length_xy(void *);
    extern f32 vec_length(void *);
    extern f32 angle_between(f32, f32);
    extern void vec_scale(void *, void *, f32);
    extern f32 scalar_cubic(f32, f32, f32, f32, f32);
    extern f32 *moby_damage_record(struct Moby *);
    extern s32 coll_line(void *, void *, s32, void *, s32);
    extern s32 moby_is_class_type_9_mp(void *);
    extern T_005BB950 *moby_get_guber(struct Moby *);
    f32 fallback[16];
    struct AimCandidatePoolMp *head[1];
    struct AimCandidatePoolMp *tail;
    struct AimCandidatePoolMp *e;
    struct AimCandidatePoolMp *p;
    u8 *best;
    struct Moby *obj;
    u8 *m;
    T_005BB950 *guber;
    struct DamageRecord *damage_record;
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

    aim_yaw = fast_atan2(dir[0], dir[1]);
    aim_pitch = fast_atan2(vec_length_xy(dir), dir[2]);

    for (i = 0; i < 0x100; i++) {
        obj = autoaim_targets[i];
        if (obj == 0) {
            continue;
        }
        if (require_b31 != 0) {
            if (obj->in_view == 0) {
                continue;
            }
        }
        if (!(obj->mode_flags & 0x1000)) {
            continue;
        }
        if (filter_mode == 0) {
            if (obj->pending_flags & 0x10) {
                continue;
            }
        } else if (filter_mode == 1) {
            if (obj->pending_flags & 0x8) {
                continue;
            }
        }
        is_type_9 = moby_is_class_type_9_mp(obj);
        s19 = (obj->oclass == 0x1099);
        if (is_type_9 != 0) {
            if (include_type_9 == 0) {
                continue;
            }
        }
        guber = moby_get_guber(obj);
        extra = 0;
        if (guber != 0) {
            if ((guber->unk_03 & 0xF) == 0) {
                if ((decode_005BB950(&guber->unk_19E6) ^ 0x14) == 0) {
                    continue;
                }
                extra = 1;
            }
            if (guber->vt->unk_1C(guber, filter_mode) != 0) {
                continue;
            }
            if (obj->oclass == 0x109D) {
                if (guber->vt->unk_1C(guber, -1) != 0) {
                    continue;
                }
            }
        }
        if (s19 == 0) {
            damage_record = moby_damage_record(obj);
        } else {
            damage_record = fallback;
        }
        if (damage_record == 0) {
            continue;
        }
        if (damage_record->health <= 0.0f) {
            if (is_type_9 == 0) {
                continue;
            }
        }
        if (!(obj != 0 && obj->pclass != 0 && obj->pclass->kind == 5)) {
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
                if (obj->oclass == excluded_classes[n]) {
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
            *(vu0_q *)pos = *(vu0_q *)&obj->position;
            if (obj->matrix[2].z < 0.95f) {
                vec_scale(d, &obj->matrix[2], damage_record->aim_height);
                vec_add_ab(pos, pos, d);
            } else {
                pos[2] += damage_record->aim_height;
            }
            vec_sub_ab(d, pos, from);
            dist = vec_length(d);
            if (range < dist) {
                continue;
            }
            if (dist < 0.1f) {
                continue;
            }
            w = scalar_cubic(-2.0f, 0.0f, 1.0f, 0.0f, dist / range);
            yaw_error = 0.0f;
            pitch_error = 0.0f;
            if (far_yaw < DEG_TO_RAD(180.0f) || far_pitch < DEG_TO_RAD(180.0f)) {
                yaw_error = angle_between(fast_atan2(d[0], d[1]), aim_yaw);
                lim = far_yaw;
                if (0.0f < near_yaw) {
                    lim = near_yaw + (far_yaw - near_yaw) * w;
                }
                if (lim <= yaw_error) {
                    continue;
                }
                pitch_error = angle_between(fast_atan2(vec_length_xy(d), d[2]), aim_pitch);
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
                e = &aim_candidate_pool_mp_005BB950[nodes_used];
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
        m = (u8 *)head[0]->obj;
        if (head[0]->score < best_score) {
            if (coll_line(from, &head[0]->pos, 0x12, m, 0) != 0) {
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
