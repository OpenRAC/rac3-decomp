#include "common.h"

/* localdecomp:start func_L39_00648258 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00648258;

typedef struct Mb_00648258 Mb_00648258;
typedef struct {
    u8 pad[28];
    s32 (*fn)(void *, s32);
} VT_00648258;
typedef struct {
    u8 pad[20];
    VT_00648258 *vt;
} Ob_00648258;
struct Mb_00648258 {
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
} Pl_00648258;
typedef struct {
    V_00648258 dir;          /* 0x00 */
    u8 pad10[0x20];
    V_00648258 pos;          /* 0x30 */
    u8 pad40[0x3C];
    f32 cone_angle;                 /* 0x7C */
    u8 pad80[0xC];
    Mb_00648258 *target;     /* 0x8C */
    V_00648258 last;         /* 0x90 */
    V_00648258 vel;          /* 0xA0 */
    f32 lock_strength;       /* 0xB0 */
    u8 padB4[8];
    Mb_00648258 *owner;      /* 0xBC */
    u8 padC0[0x22];
    s16 team;                 /* 0xE2 */
    u8 padE4[0x2C];
    V_00648258 aim;          /* 0x110 */
    f32 range;               /* 0x120 */
    u8 pad124[8];
    s32 view_index;          /* 0x12C */
    Pl_00648258 *f130;       /* 0x130 */
} Self_00648258;
typedef struct {
    u8 pad[0x18];
    Mb_00648258 *target;
} G_00648258;
typedef struct {
    u8 pad[0x424];
    f32 fov;
    u8 pad428[0x38];
} Cam_00648258;
typedef struct {
    u8 pad[0x180];
    s32 f180;
} Gm_00648258;

extern G_00648258 D_L39_0025F740;
extern V_00648258 D_L39_0025F760;
extern Cam_00648258 D_L39_0024DE80[];
extern Mb_00648258 *D_L39_00264D68[];
extern Gm_00648258 *D_001D5F30_sda;

extern void func_0038CF68(void *, void *, f32);
extern f32 func_L01_0040E548(void *, void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern u8 *func_00382348(void *);
extern void func_0038D000(void *, void *, void *);
extern f32 func_0038CEA8(void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038D098(f32);
extern Ob_00648258 *func_L39_0061D7B0(void *);
extern s32 func_L39_006487E8(void *, void *);

/* Finds what the hero is aiming at. First casts a line along the aim direction: a targetable
   moby of another team hit by it becomes the target, and the hit point the aim point (else the
   end of the line). If there is none, searches the auto-aim table for the best moby inside a
   cone, preferring small distance and angle, with a clear line to it. Then tracks the target's
   movement per frame, capped at 0.2. */
void func_L39_00648258(Self_00648258 *self) {
    V_00648258 line_end;
    Mb_00648258 *candidates[16];
    V_00648258 candidate_points[16];
    f32 candidate_alignments[16];
    V_00648258 aim_target;
    V_00648258 offset;
    Mb_00648258 *previous_target;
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
    func_0038CF68(&line_end, self, self->range);
    vec_add_ab(&line_end, &line_end, &self->pos);
    aim_point_set = 0;
    line_flags = 0;
    for (i = 0; func_003D3CB0(&self->pos, &line_end, line_flags, self->owner, 0) && i < 2; i++) {
        Mb_00648258 *t = D_L39_0025F740.target;
        s32 blocked = 0;
        if (t != 0 && (t->f34 & 0x1000)) {
            s32 hit = t->fBE & team_mask;
            blocked = hit != 0;
            if (!blocked) {
                Ob_00648258 *o = func_L39_0061D7B0(t);
                if (o != 0) {
                    blocked = 1;
                    if (!o->vt->fn(o, self->team)
                        && !func_L39_006487E8(D_L39_0025F740.target, o)) {
                        blocked = 0;
                        self->target = D_L39_0025F740.target;
                        self->lock_strength = 1.0f;
                    }
                }
            }
        }
        if (blocked && i == 0
            && func_L01_0040E548(&self->pos, &D_L39_0025F760) < 25.0f) {
            line_flags = 2;
            continue;
        }
        aim_point_set = 1;
        self->aim = D_L39_0025F760;
        break;
    }
    if (!aim_point_set) {
        self->aim = line_end;
    }
    if (self->target == 0 && self->range != 0.0f) {
        Mb_00648258 **entry;
        s32 k;

        cone_cos = func_0038D098(self->cone_angle * ((D_L39_0024DE80 + self->view_index)->fov / 1.1100293f));
        candidate_count = 0;
        best_score = 3.7e7f;
        entry = D_L39_00264D68;
        for (k = 0; k < 256; k++, entry++) {
            Mb_00648258 *candidate = *entry;
            u8 *damage_record;
            Ob_00648258 *o;
            f32 distance, cos_angle, alignment, score;

            if (candidate == 0) continue;
            if (candidate->f98 == 0) continue;
            if (candidate == self->owner) continue;
            if (D_001D5F30_sda->f180 != 2 && (candidate->fBE & team_mask)) continue;
            if (candidate->f31 == 0) continue;
            damage_record = func_00382348(candidate);
            if (damage_record == 0) continue;
            *(vu0_q *)&offset = 0;
            offset.z = *(f32 *)(damage_record + 0x10);
            aim_target = offset;
            func_0038D000(&aim_target, &aim_target, candidate->mtx);
            vec_add_ab(&aim_target, &aim_target, &candidate->pos);
            vec_sub_ab(&offset, &aim_target, &self->pos);
            distance = func_0038CEA8(&offset);
            if (self->range < distance) continue;
            func_0038CE20(&offset, &offset, 1.0f / distance);
            cos_angle = func_0038CE68(&offset, self);
            if (cos_angle < cone_cos) continue;
            alignment = (cos_angle - cone_cos) / (1.0f - cone_cos);
            score = distance + (distance + distance) * (1.0f - alignment);
            o = func_L39_0061D7B0(candidate);
            if (o != 0 && self->f130 != 0 && o->vt->fn(o, self->f130->f2548)) continue;
            if (!(score < best_score)) continue;
            if (o != 0 && func_L39_006487E8(candidate, o)) continue;
            best_score = score;
            candidates[candidate_count] = candidate;
            *(candidate_points + candidate_count) = aim_target;
            candidate_alignments[candidate_count] = alignment;
            candidate_count++;
            if (candidate_count >= 16) break;
        }
        for (j = candidate_count - 1; j >= 0; j--) {
            if (!func_003D3CB0(&self->pos, &candidate_points[j], 0, self->owner, 0)
                || D_L39_0025F740.target == candidates[j]
                || (candidates[j]->fAA == 0x109F && D_L39_0025F740.target != 0
                    && D_L39_0025F740.target->fAA == 0x109E)) {
                self->target = candidates[j];
                self->lock_strength = candidate_alignments[j];
                break;
            }
        }
    }
    if (self->target != 0) {
        if (self->target == previous_target) {
            vec_sub_ab(&self->vel, &self->target->pos, &self->last);
            if (func_0038CEA8(&self->vel) > 0.2f) {
                func_0038CF68(&self->vel, &self->vel, 0.2f);
            }
        }
        self->last = self->target->pos;
    } else {
        qzero(&self->vel);
    }
}
/* localdecomp:end func_L39_00648258 */
