#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"
#include "names/variants/levels/shared/network/mp_auto_aim_search.h"

/* localdecomp:start func_L39_00648258 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00648258;

typedef struct MpAutoAimMoby MpAutoAimMoby;
typedef struct {
    u8 pad[28];
    s32 (*fn)(void *, s32);
} MpAutoAimObjectVTable;
typedef struct {
    u8 pad[20];
    MpAutoAimObjectVTable *vt;
} MpAutoAimObject;
struct MpAutoAimMoby {
    u8 pad00[0x10];
    V_00648258 pos;          /* 0x10 */
    u8 pad20[0x11];
    u8 f31;                  /* 0x31 */
    u8 pad32[2];
    u16 f34;                 /* 0x34 */
    u8 pad36[0x62];
    void *f98;               /* 0x98 */
    u8 pad9C[0xE];
    s16 fAA;                 /* 0xAA */
    u8 padAC[0x12];
    u8 fBE;                  /* 0xBE */
    u8 padBF;
    u8 mtx[0x40];            /* 0xC0 */
};
typedef struct {
    u8 pad[0x2548];
    s32 f2548;
} MpAutoAimPlayer;
typedef struct {
    V_00648258 dir;          /* 0x00 */
    u8 pad10[0x20];
    V_00648258 pos;          /* 0x30 */
    u8 pad40[0x3C];
    f32 cone_angle;                 /* 0x7C */
    u8 pad80[0xC];
    MpAutoAimMoby *target;     /* 0x8C */
    V_00648258 last;         /* 0x90 */
    V_00648258 vel;          /* 0xA0 */
    f32 lock_strength;       /* 0xB0 */
    u8 padB4[8];
    MpAutoAimMoby *owner;      /* 0xBC */
    u8 padC0[0x22];
    s16 team;                 /* 0xE2 */
    u8 padE4[0x2C];
    V_00648258 aim;          /* 0x110 */
    f32 range;               /* 0x120 */
    u8 pad124[8];
    s32 view_index;          /* 0x12C */
    MpAutoAimPlayer *f130;       /* 0x130 */
} MpAutoAimState;
typedef struct {
    u8 pad[0x18];
    MpAutoAimMoby *target;
} MpAutoAimCollResult;
typedef struct {
    u8 pad[0x424];
    f32 fov;
    u8 pad428[0x38];
} MpAutoAimGameCamera;
typedef struct {
    u8 pad[0x180];
    s32 f180;
} MpAutoAimGameInfo;

extern MpAutoAimCollResult coll_result;
extern V_00648258 coll_hit_point_mp;
extern MpAutoAimGameCamera mp_game_cameras[];
extern MpAutoAimMoby *autoaim_targets[];
extern MpAutoAimGameInfo *mp_staging_match_roster;

extern void vec_set_length(void *, void *, f32);
extern f32 vec_distance_squared(void *, void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern u8 *moby_damage_record(void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 vec_length(void *);
extern void vec_scale(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern f32 fast_cos(f32);
extern MpAutoAimObject *moby_get_guber(void *);
extern s32 mp_auto_aim_moby_excluded(void *, void *);

/* Finds what the hero is aiming at. First casts a line along the aim direction: a targetable
   moby of another team hit by it becomes the target, and the hit point the aim point (else the
   end of the line). If there is none, searches the auto-aim table for the best moby inside a
   cone, preferring small distance and angle, with a clear line to it. Then tracks the target's
   movement per frame, capped at 0.2. */
void mp_auto_aim_search(MpAutoAimState *self) {
    V_00648258 line_end;
    MpAutoAimMoby *candidates[16];
    V_00648258 candidate_points[16];
    f32 candidate_alignments[16];
    V_00648258 aim_target;
    V_00648258 offset;
    MpAutoAimMoby *previous_target;
    s32 team_mask;
    s32 aim_point_set;
    s32 i;
    s32 line_flags;
    s32 candidate_count;
    s32 j;
    f32 best_score;
    f32 cone_cos;

    previous_target = self->target;
    team_mask = self->team == 0 ? 0x10 : (self->team == 1 ? 8 : 0);
    self->target = 0;
    self->lock_strength = 0.0f;
    vec_set_length(&line_end, self, self->range);
    vec_add_ab(&line_end, &line_end, &self->pos);
    aim_point_set = 0;
    line_flags = 0;
    for (i = 0; coll_line(&self->pos, &line_end, line_flags, self->owner, 0) && i < 2; i++) {
        MpAutoAimMoby *t = coll_result.target;
        s32 blocked = 0;
        if (t != 0 && (t->f34 & 0x1000)) {
            s32 hit = t->fBE & team_mask;
            blocked = hit != 0;
            if (!blocked) {
                MpAutoAimObject *o = moby_get_guber(t);
                if (o != 0) {
                    blocked = 1;
                    if (!o->vt->fn(o, self->team)
                        && !mp_auto_aim_moby_excluded(coll_result.target, o)) {
                        blocked = 0;
                        self->target = coll_result.target;
                        self->lock_strength = 1.0f;
                    }
                }
            }
        }
        if (blocked && i == 0
            && vec_distance_squared(&self->pos, &coll_hit_point_mp) < 25.0f) {
            line_flags = 2;
            continue;
        }
        aim_point_set = 1;
        self->aim = coll_hit_point_mp;
        break;
    }
    if (!aim_point_set) {
        self->aim = line_end;
    }
    if (self->target == 0 && self->range != 0.0f) {
        MpAutoAimMoby **entry;
        s32 k;

        cone_cos = fast_cos(self->cone_angle * ((mp_game_cameras + self->view_index)->fov / 1.1100293f));
        candidate_count = 0;
        best_score = 3.7e7f;
        entry = autoaim_targets;
        for (k = 0; k < 256; k++, entry++) {
            MpAutoAimMoby *candidate = *entry;
            u8 *damage_record;
            MpAutoAimObject *o;
            f32 distance, cos_angle, alignment, score;

            if (candidate == 0) continue;
            if (candidate->f98 == 0) continue;
            if (candidate == self->owner) continue;
            if (mp_staging_match_roster->f180 != 2 && (candidate->fBE & team_mask)) continue;
            if (candidate->f31 == 0) continue;
            damage_record = moby_damage_record(candidate);
            if (damage_record == 0) continue;
            *(vu0_q *)&offset = 0;
            offset.z = *(f32 *)(damage_record + 0x10);
            aim_target = offset;
            vec_rotate_by_matrix(&aim_target, &aim_target, candidate->mtx);
            vec_add_ab(&aim_target, &aim_target, &candidate->pos);
            vec_sub_ab(&offset, &aim_target, &self->pos);
            distance = vec_length(&offset);
            if (self->range < distance) continue;
            vec_scale(&offset, &offset, 1.0f / distance);
            cos_angle = vec3_dot(&offset, self);
            if (cos_angle < cone_cos) continue;
            alignment = (cos_angle - cone_cos) / (1.0f - cone_cos);
            score = distance + (distance + distance) * (1.0f - alignment);
            o = moby_get_guber(candidate);
            if (o != 0 && self->f130 != 0 && o->vt->fn(o, self->f130->f2548)) continue;
            if (!(score < best_score)) continue;
            if (o != 0 && mp_auto_aim_moby_excluded(candidate, o)) continue;
            best_score = score;
            candidates[candidate_count] = candidate;
            *(candidate_points + candidate_count) = aim_target;
            candidate_alignments[candidate_count] = alignment;
            candidate_count++;
            if (candidate_count >= 16) break;
        }
        for (j = candidate_count - 1; j >= 0; j--) {
            if (!coll_line(&self->pos, &candidate_points[j], 0, self->owner, 0)
                || coll_result.target == candidates[j]
                || (candidates[j]->fAA == 0x109F && coll_result.target != 0
                    && coll_result.target->fAA == 0x109E)) {
                self->target = candidates[j];
                self->lock_strength = candidate_alignments[j];
                break;
            }
        }
    }
    if (self->target != 0) {
        if (self->target == previous_target) {
            vec_sub_ab(&self->vel, &self->target->pos, &self->last);
            if (vec_length(&self->vel) > 0.2f) {
                vec_set_length(&self->vel, &self->vel, 0.2f);
            }
        }
        self->last = self->target->pos;
    } else {
        qzero(&self->vel);
    }
}
/* localdecomp:end func_L39_00648258 */
