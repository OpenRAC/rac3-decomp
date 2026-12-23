#include "common.h"

/* localdecomp:start func_L39_00596630 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00596630;
typedef struct { u8 pad0[0x18]; s32 f18; u8 pad1C[4]; V_00596630 v20; V_00596630 v30; } S_00596630;
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038CEA8(void *);
extern f32 func_L01_00446E38(void *, void *, s32, f32, void *);
extern void func_003C41A0(f32 *, void *, f32, f32, f32, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_003D4D00(void *, s32, f32, void *, void *);
extern f32 func_0038CF00(void *, void *);
extern void func_0038D308(void *, void *);
extern void func_0038D5F0(void *, void *, void *);
extern f32 D_001D7168_sda;
extern f32 D_001D716C_sda;
__asm__(".extern D_001D7168_sda, 4");
__asm__(".extern D_001D716C_sda, 4");
extern S_00596630 D_L39_0025F740_00596630;

/* Places the camera behind the pivot: finds where the offset at +0xC0 puts it, pulls in at once
   when level geometry is in the way, eases back out when clear and sweeps a sphere so it does
   not clip through a wall. */
void func_L39_00596630(u8 *cam, V_00596630 *pivot, V_00596630 *anchor) {
    V_00596630 focus;
    V_00596630 anchor_point;
    V_00596630 delta;
    V_00596630 pivot_point;
    V_00596630 sweep_start;
    V_00596630 wanted_eye;
    V_00596630 hit_pos;
    V_00596630 basis[3];
    f32 dist_sq;
    f32 boom_length;
    f32 hit_fraction;
    V_00596630 *pv0 = &focus;
    V_00596630 *pv10 = &anchor_point;

    focus = *pivot;
    anchor_point = *anchor;
    pivot_point = focus;
    vec_sub_ab(&delta, &focus, &anchor_point);
    dist_sq = func_0038CE68(&delta, &delta);
    boom_length = func_0038CEA8(cam + 0xC0);
    if (fabs_asm(dist_sq) > 0.01f) {
        hit_fraction = func_L01_00446E38(pv10, &focus, 0x84, D_001D7168_sda, *(void **)(cam + 0xBC));
        if (hit_fraction < 1.0f) {
            if (D_L39_0025F740_00596630.f18 == 0 || hit_fraction > 0.0f) {
                focus = D_L39_0025F740_00596630.v30;
            }
        }
    }
    if (boom_length == 0.0f) {
        *(V_00596630 *)(cam + 0x30) = *pv0;
        return;
    }
    if (*(u16 *)(cam + 0xE0) & 4) {
        *(u16 *)(cam + 0xE0) &= ~4;
        func_003C41A0((f32 *)(cam + 0x124), cam + 0x128, 0.0f, 0.032f, 0.064f, 1.6000001f);
    } else {
        func_0038D000(&wanted_eye, cam + 0xC0, cam);
        func_0038CF68(&wanted_eye, &wanted_eye, boom_length + 0.5f);
        vec_add_ab(&wanted_eye, &wanted_eye, &pivot_point);
        if (func_003D3CB0(pv0, &wanted_eye, 4, *(void **)(cam + 0xBC), 0) != 0) {
            *(vu0_q *)&hit_pos = *(vu0_q *)&D_L39_0025F740_00596630.v20;
            if (D_L39_0025F740_00596630.f18 != 0 && func_003D4D00(cam + 0x30, 0, 0.51f, *(void **)(cam + 0xBC), 0) != 0) {
                boom_length = func_0038CF00(&pivot_point, &hit_pos) - 0.5f;
            } else if (func_003D3CB0(pv0, &wanted_eye, 2, *(void **)(cam + 0xBC), 0) != 0) {
                boom_length = func_0038CF00(&pivot_point, &D_L39_0025F740_00596630.v20) - 0.5f;
            }
            if (boom_length < 0.0f) {
                *(V_00596630 *)(cam + 0x30) = *pv0;
                return;
            }
        }
        if (boom_length < *(f32 *)(cam + 0x124)) {
            *(f32 *)(cam + 0x124) = boom_length;
            *(f32 *)(cam + 0x128) = 0.0f;
        } else if (boom_length > *(f32 *)(cam + 0x124)) {
            if (*(f32 *)(cam + 0x128) < 0.0f) {
                *(f32 *)(cam + 0x128) = 0.0f;
            }
            func_003C41A0((f32 *)(cam + 0x124), cam + 0x128, boom_length, 0.008f, 0.008f, 0.40000004f);
        }
    }
    func_0038D000(cam + 0x30, cam + 0xC0, cam);
    func_0038CF68(&sweep_start, cam + 0x30, *(f32 *)(cam + 0x124) - 1.0f);
    func_0038CF68(cam + 0x30, cam + 0x30, *(f32 *)(cam + 0x124));
    vec_add_ba(cam + 0x30, cam + 0x30, &pivot_point);
    vec_add_ba(&sweep_start, &sweep_start, pv0);
    if (func_L01_00446E38(&sweep_start, cam + 0x30, 0x104, D_001D716C_sda, *(void **)(cam + 0xBC)) < 1.0f) {
        *(vu0_q *)(cam + 0x30) = *(vu0_q *)&D_L39_0025F740_00596630.v30;
    }
    func_0038D308(basis, cam + 0xD0);
    func_0038D5F0(cam, cam, basis);
}
/* localdecomp:end func_L39_00596630 */

/* localdecomp:start func_L39_00596A08 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00596A08;
typedef struct { u8 pad0[0x46]; u8 b46; } P_00596A08;
typedef struct M_00596A08 {
    u8 pad0[0x10];
    V_00596A08 pos;
    u8 pad20[4];
    P_00596A08 *p24;
    u8 pad28[9];
    u8 b31;
    u8 pad32[0x66];
    void *p98;
    u8 pad9C[0xE];
    s16 hAA;
    u8 padAC[0x14];
    u8 mC0[0x40];
} M_00596A08;
typedef struct {
    V_00596A08 forward;
    u8 pad10[0x20];
    V_00596A08 pos;
    u8 pad40[0x3C];
    f32 assist_angle;
    u8 pad80[0xC];
    M_00596A08 *target;
    V_00596A08 target_last_pos;
    V_00596A08 target_motion;
    f32 target_weight;
    u8 padB4[8];
    M_00596A08 *owner;
    u8 padC0[0x24];
    void (*override_update)(void *);
    u8 padE8[0x28];
    V_00596A08 aim_point;
    f32 range;
    u8 pad124[8];
    s32 player;
} O_00596A08;
typedef struct { u8 pad0[0x18]; M_00596A08 *f18; u8 pad1C[4]; V_00596A08 v20; } S_00596A08;
typedef struct { u8 pad0[0x424]; f32 f424; u8 pad428[0x38]; } C_00596A08;
extern void func_0038CF68(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_L39_005B8928(void *);
extern f32 func_0038D098(f32);
extern u8 *func_00382348(void *);
extern void func_0038D000(void *, void *, void *);
extern f32 func_0038CEA8(void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern S_00596A08 D_L39_0025F740;
extern C_00596A08 D_L39_0024DE80[];
extern M_00596A08 *D_L39_00292C20[];

/* Picks the aim assist target: an enemy straight ahead, or else the best visible one inside a
   cone around the view direction and within range. Also keeps the aim point and how far the
   target moved since last frame. A callback at +0xE4 replaces all of this. */
void func_L39_00596A08(O_00596A08 *cam) {
    V_00596A08 ray_end;
    M_00596A08 *candidates[16];
    V_00596A08 aim_points[16];
    f32 weights[16];
    V_00596A08 aim_point;
    V_00596A08 delta;
    M_00596A08 *last_target;
    M_00596A08 *moby;
    u8 *damage_record;
    f32 min_dot;
    f32 best;
    f32 dist;
    f32 score;
    f32 dot;
    f32 closeness;
    s32 candidate_count;
    s32 i;

    if (cam->override_update != 0) {
        cam->override_update(cam);
        return;
    }
    last_target = cam->target;
    cam->target = 0;
    cam->target_weight = 0.0f;
    func_0038CF68(&ray_end, &cam->forward, cam->range);
    vec_add_ab(&ray_end, &ray_end, &cam->pos);
    if (func_003D3CB0(&cam->pos, &ray_end, 0, cam->owner, 0) != 0) {
        M_00596A08 *t = D_L39_0025F740.f18;
        if (t != 0 && t->p24 != 0 && t->p24->b46 == 5 && t->hAA != 0x19C0 && t->hAA != 0x1AE6) {
            cam->target = t;
            cam->target_weight = 1.0f;
        }
        *(vu0_q *)&cam->aim_point = *(vu0_q *)&D_L39_0025F740.v20;
    } else {
        cam->aim_point = ray_end;
    }
    if (cam->target != 0 && func_L39_005B8928(cam->target) != 0) {
        cam->target = 0;
        cam->aim_point = ray_end;
    }
    if (cam->target == 0) {
        candidate_count = 0;
        best = 37000000.0f;
        min_dot = func_0038D098(cam->assist_angle * (((C_00596A08 *)(cam->player * 0x460 + (s32)D_L39_0024DE80))->f424 / 1.1100293f));
        for (i = 0; (moby = D_L39_00292C20[i]) != 0; i++) {
            if (moby->b31 == 0) continue;
            if (moby->p24 == 0) continue;
            if (moby->p24->b46 != 5) continue;
            if (moby->p98 == 0) continue;
            if (moby == cam->owner) continue;
            if (moby->hAA == 0x19C0) continue;
            if (moby->hAA == 0x1AE6) continue;
            damage_record = func_00382348(moby);
            if (damage_record == 0) continue;
            *(vu0_q *)&delta = 0;
            delta.z = *(f32 *)(damage_record + 0x10);
            aim_point = delta;
            func_0038D000(&aim_point, &aim_point, moby->mC0);
            vec_add_ab(&aim_point, &aim_point, &moby->pos);
            vec_sub_ab(&delta, &aim_point, &cam->pos);
            dist = func_0038CEA8(&delta);
            if (cam->range < dist) continue;
            func_0038CE20(&delta, &delta, 1.0f / dist);
            dot = func_0038CE68(&delta, &cam->forward);
            if (dot < min_dot) continue;
            closeness = (dot - min_dot) / (1.0f - min_dot);
            /* The score grows toward the center of the cone, so of two mobys equally far the one
               nearer the edge scores better. */
            score = dist + dist * closeness;
            if (func_L39_005B8928(moby) != 0) continue;
            if (func_L39_005B8928(moby) != 0) {
                score += 10.0f;
            }
            if (score < best) {
                best = score;
                candidates[candidate_count] = moby;
                *(vu0_q *)&aim_points[candidate_count] = *(vu0_q *)&aim_point;
                weights[candidate_count] = closeness;
                candidate_count++;
                if (candidate_count >= 16) break;
            }
        }
        for (i = candidate_count - 1; i >= 0; i--) {
            if (func_003D3CB0(&cam->pos, &aim_points[i], 0, cam->owner, 0) == 0 || D_L39_0025F740.f18 == candidates[i]) {
                cam->target = candidates[i];
                cam->target_weight = weights[i];
                break;
            }
        }
    }
    if (cam->target != 0) {
        if (cam->target == last_target) {
            vec_sub_ab(&cam->target_motion, &cam->target->pos, &cam->target_last_pos);
        }
        cam->target_last_pos = cam->target->pos;
    } else {
        qzero(&cam->target_motion);
    }
}
/* localdecomp:end func_L39_00596A08 */
