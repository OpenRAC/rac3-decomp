#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"
#include "names/variants/levels/shared/camera/camera_boom_collide_mp.h"
#include "structs/shared_camera_records.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/camera.h"
#include "structs/enemy.h"

/* localdecomp:start func_L39_00596630 */
#include "vu0.h"
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern f32 coll_sphere_cast(void *, void *, s32, f32, void *);
extern void approach_eased(f32 *, void *, f32, f32, f32, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 ball_damage(void *, s32, f32, void *, void *);
extern f32 vec_distance(void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern f32 D_001D7168_sda;
extern f32 D_001D716C_sda;
__asm__(".extern D_001D7168_sda, 4");
__asm__(".extern D_001D716C_sda, 4");
extern struct CollResult coll_result_00596630;

/*
 * Places the camera behind the pivot: finds where the offset puts it, pulls in at once when level
 * geometry is in the way, eases back out when clear and sweeps a sphere so it does not clip
 * through a wall.
 */
void camera_boom_collide_mp(struct CameraBoomCollideCam *cam, vu0_v4 *pivot, vu0_v4 *anchor) {
    vu0_v4 focus;
    vu0_v4 anchor_point;
    vu0_v4 delta;
    vu0_v4 pivot_point;
    vu0_v4 sweep_start;
    vu0_v4 wanted_eye;
    vu0_v4 hit_pos;
    vu0_v4 basis[3];
    f32 dist_sq;
    f32 boom_length;
    f32 hit_fraction;
    vu0_v4 *pv0 = &focus;
    vu0_v4 *pv10 = &anchor_point;

    focus = *pivot;
    anchor_point = *anchor;
    pivot_point = focus;
    vec_sub_ab(&delta, &focus, &anchor_point);
    dist_sq = vec3_dot(&delta, &delta);
    boom_length = vec_length(&cam->boom);
    if (fabs_asm(dist_sq) > 0.01f) {
        hit_fraction = coll_sphere_cast(pv10, &focus, 0x84, D_001D7168_sda, cam->skip_moby);
        if (hit_fraction < 1.0f) {
            if (coll_result_00596630.moby == 0 || hit_fraction > 0.0f) {
                focus = coll_result_00596630.corrected;
            }
        }
    }
    if (boom_length == 0.0f) {
        *(vu0_v4 *)&cam->pos = *pv0;
        return;
    }
    if (cam->flags & 4) {
        cam->flags &= ~4;
        approach_eased(&cam->boom_length, &cam->vel_x, 0.0f, 0.032f, 0.064f, 1.6000001f);
    } else {
        vec_rotate_by_matrix(&wanted_eye, &cam->boom, cam);
        vec_set_length(&wanted_eye, &wanted_eye, boom_length + 0.5f);
        vec_add_ab(&wanted_eye, &wanted_eye, &pivot_point);
        if (coll_line(pv0, &wanted_eye, 4, cam->skip_moby, 0) != 0) {
            *(vu0_q *)&hit_pos = *(vu0_q *)&coll_result_00596630.pos;
            if (coll_result_00596630.moby != 0 && ball_damage(&cam->pos, 0, 0.51f, cam->skip_moby, 0) != 0) {
                boom_length = vec_distance(&pivot_point, &hit_pos) - 0.5f;
            } else if (coll_line(pv0, &wanted_eye, 2, cam->skip_moby, 0) != 0) {
                boom_length = vec_distance(&pivot_point, &coll_result_00596630.pos) - 0.5f;
            }
            if (boom_length < 0.0f) {
                *(vu0_v4 *)&cam->pos = *pv0;
                return;
            }
        }
        if (boom_length < cam->boom_length) {
            cam->boom_length = boom_length;
            cam->vel_x = 0.0f;
        } else if (boom_length > cam->boom_length) {
            if (cam->vel_x < 0.0f) {
                cam->vel_x = 0.0f;
            }
            approach_eased(&cam->boom_length, &cam->vel_x, boom_length, 0.008f, 0.008f, 0.40000004f);
        }
    }
    vec_rotate_by_matrix(&cam->pos, &cam->boom, cam);
    vec_set_length(&sweep_start, &cam->pos, cam->boom_length - 1.0f);
    vec_set_length(&cam->pos, &cam->pos, cam->boom_length);
    vec_add_ba(&cam->pos, &cam->pos, &pivot_point);
    vec_add_ba(&sweep_start, &sweep_start, pv0);
    if (coll_sphere_cast(&sweep_start, &cam->pos, 0x104, D_001D716C_sda, cam->skip_moby) < 1.0f) {
        *(vu0_q *)&cam->pos = *(vu0_q *)&coll_result_00596630.corrected;
    }
    mat3_from_euler_vu0(basis, cam->unk_D0);
    matrix_multiply(cam, cam, basis);
}
/* localdecomp:end func_L39_00596630 */

/* localdecomp:start func_L39_00596A08 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 pad0[0x46];
    /* 0x46 */ u8 unk_46;
} MpAimAssistMobyClass;
typedef struct MpAimAssistMoby {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 pad20[4];
    MpAimAssistMobyClass *unk_24;
    u8 pad28[9];
    u8 unk_31;
    u8 pad32[0x66];
    void *unk_98;
    u8 pad9C[0xE];
    s16 unk_AA;
    u8 padAC[0x14];
    u8 unk_C0[0x40];
} MpAimAssistMoby;
typedef struct {
    vu0_v4 forward;
    u8 pad10[0x20];
    vu0_v4 pos;
    u8 pad40[0x3C];
    f32 assist_angle;
    u8 pad80[0xC];
    MpAimAssistMoby *target;
    vu0_v4 target_last_pos;
    vu0_v4 target_motion;
    f32 target_weight;
    u8 padB4[8];
    MpAimAssistMoby *owner;
    u8 padC0[0x24];
    void (*override_update)(void *);
    u8 padE8[0x28];
    vu0_v4 aim_point;
    f32 range;
    u8 pad124[8];
    s32 player;
} MpFpsAimCamera;
extern s32 moby_is_class_type_9_mp(void *);
extern f32 fast_cos(f32);
extern struct DamageRecord *moby_damage_record(void *);
extern void vec_scale(void *, void *, f32);
extern struct CollResult coll_result;
extern struct GameCamera mp_game_cameras[];
extern MpAimAssistMoby *mp_target_mobys[];

/*
 * Picks the aim assist target: an enemy straight ahead, or else the best visible one inside a cone
 * around the view direction and within range. Also keeps the aim point and how far the target
 * moved since last frame. A callback replaces all of this.
 */
void fps_cam_find_target_mp(MpFpsAimCamera *cam) {
    vu0_v4 ray_end;
    MpAimAssistMoby *candidates[16];
    vu0_v4 aim_points[16];
    f32 weights[16];
    vu0_v4 aim_point;
    vu0_v4 delta;
    struct Moby *last_target;
    struct Moby *moby;
    struct DamageRecord *damage_record;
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
    vec_set_length(&ray_end, &cam->forward, cam->range);
    vec_add_ab(&ray_end, &ray_end, &cam->pos);
    if (coll_line(&cam->pos, &ray_end, 0, cam->owner, 0) != 0) {
        struct Moby *t = (struct MpAimAssistMoby *)coll_result.moby;
        if (t != 0 && t->pclass != 0 && t->pclass->kind == 5 && t->oclass != 0x19C0 && t->oclass != 0x1AE6) {
            cam->target = t;
            cam->target_weight = 1.0f;
        }
        *(vu0_q *)&cam->aim_point = *(vu0_q *)&coll_result.pos;
    } else {
        cam->aim_point = ray_end;
    }
    if (cam->target != 0 && moby_is_class_type_9_mp(cam->target) != 0) {
        cam->target = 0;
        cam->aim_point = ray_end;
    }
    if (cam->target == 0) {
        candidate_count = 0;
        best = 37000000.0f;
#ifdef VERSION_KR
        {
            f32 zoom = ((struct GameCamera *)(cam->player * 0x460 + (s32)mp_game_cameras))->fov / DEG_TO_RAD(63.6f);
            min_dot = fast_cos(cam->assist_angle * zoom);
        }
#else
        min_dot = fast_cos(cam->assist_angle * (((struct GameCamera *)(cam->player * 0x460 + (s32)mp_game_cameras))->fov / DEG_TO_RAD(63.6f)));
#endif
        for (i = 0; (moby = mp_target_mobys[i]) != 0; i++) {
            if (moby->in_view == 0) continue;
            if (moby->pclass == 0) continue;
            if (moby->pclass->kind != 5) continue;
            if (moby->collision == 0) continue;
            if (moby == cam->owner) continue;
            if (moby->oclass == 0x19C0) continue;
            if (moby->oclass == 0x1AE6) continue;
            damage_record = moby_damage_record(moby);
            if (damage_record == 0) continue;
            *(vu0_q *)&delta = 0;
            delta.z = damage_record->aim_height;
            aim_point = delta;
            vec_rotate_by_matrix(&aim_point, &aim_point, &moby->matrix[0]);
            vec_add_ab(&aim_point, &aim_point, &moby->position);
            vec_sub_ab(&delta, &aim_point, &cam->pos);
            dist = vec_length(&delta);
            if (cam->range < dist) continue;
            vec_scale(&delta, &delta, 1.0f / dist);
            dot = vec3_dot(&delta, &cam->forward);
            if (dot < min_dot) continue;
            closeness = (dot - min_dot) / (1.0f - min_dot);
            /* The score grows toward the center of the cone, so of two mobys equally far the one
               nearer the edge scores better. */
            score = dist + dist * closeness;
            if (moby_is_class_type_9_mp(moby) != 0) continue;
            if (moby_is_class_type_9_mp(moby) != 0) {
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
            if (coll_line(&cam->pos, &aim_points[i], 0, cam->owner, 0) == 0 || (struct MpAimAssistMoby *)coll_result.moby == candidates[i]) {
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
