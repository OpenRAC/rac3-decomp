#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_00241128.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/shared_hero_records.h"
#include "structs/globals_movie.h"
#include "structs/hero_types.h"
#include "structs/enemy.h"

/* localdecomp:start func_L39_00639350 */


typedef union TargetScoreOrigin {
    vu0_q q;
    f32 f[4];
} TargetScoreOrigin;

extern u8 hero_value_decode_table[];
extern f32 vec_distance(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern s32 moby_is_class_type_9_mp(void *);

/* Reads the protected state word whose one-byte handle is given (0 for an empty handle). */
static __inline__ s32 get_state_00639350(u8 *handle) {
    TargetScoreDecodeBuf buf;
    u8 *dst;
    s32 m;
    s32 k;
    s32 n;
    s32 i;
    long t;

    t = *handle;
    if (t == 0) {
        return 0;
    }
    n = *handle;
    m = n + 1;
    k = ((s32)handle - n) & 7;
    dst = buf.b;
    for (i = 0; i < 40; i += 5) {
        *dst++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)handle;
    buf.w[1] ^= buf.w[0];
    return buf.w[1];
}

/* Scores a moby as a target for the hero; lower is better. The score is the distance, weighted
   by the angle off the given yaw (the camera's in states 1 and 0x1D or with +0x24FE set), plus a
   penalty for class category 9 or 0x16. rejected is set to 1 when the target is beyond range or
   the angle limits. */
f32 hero_target_score_mp(struct MpHero *ratchet, void *target_ptr, f32 yaw, f32 range, f32 max_angle, f32 max_pitch, s32 *rejected) {
    struct Moby *target = target_ptr;
    TargetScoreOrigin origin;
    f32 dist;
    f32 yaw_off;
    f32 pitch_off;
    f32 angle_off;
    f32 cam_yaw_off;
    f32 score;

    *rejected = 0;
    origin.q = *(vu0_q *)&ratchet->position;
    if ((get_state_00639350(&ratchet->state) ^ 0x14) == 0) {
        origin.f[2] = ratchet->ground_z;
    }
    dist = vec_distance(&origin, &target->position);
    if (range < dist) {
        *rejected = 1;
    }
    yaw_off = angle_between(fast_atan2(target->position.x - origin.f[0], target->position.y - origin.f[1]), yaw);
    angle_off = yaw_off;
    pitch_off = angle_between(fast_atan2(vec_distance_xy(&origin, &target->position), target->position.z - origin.f[2]), 0.0f);
    if ((get_state_00639350(&ratchet->state) ^ 1) == 0 || (get_state_00639350(&ratchet->state) ^ 0x1D) == 0 || ratchet->unk_24FE != 0) {
        cam_yaw_off = angle_between(fast_atan2(target->position.x - ratchet->camera_pos.x,
                                        target->position.y - ratchet->camera_pos.y),
                          ratchet->look_angles.z);
        pitch_off = angle_between(fast_atan2(vec_distance_xy(&ratchet->camera_pos, &target->position),
                                         target->position.z - ratchet->camera_pos.z),
                           -ratchet->look_angles.y);
#ifdef VERSION_KR
        yaw_off = cam_yaw_off + pitch_off;
        angle_off = pitch_off < cam_yaw_off ? cam_yaw_off : pitch_off;
#else
        angle_off = pitch_off;
        yaw_off = cam_yaw_off + pitch_off;
        if (pitch_off < cam_yaw_off) {
            angle_off = cam_yaw_off;
        }
#endif
    }
    if (0.0f < max_angle && max_angle < angle_off) {
        *rejected = 1;
    }
    if (0.0f < max_pitch && max_pitch < pitch_off) {
        *rejected = 1;
    }
    score = dist + yaw_off * dist;
    if (moby_is_class_type_9_mp(target) != 0) {
        score += range * 0.8f;
    } else if (target != 0 && target->pclass != 0 && target->pclass->kind == 0x16) {
        score += range * 0.8f;
    }
    return score;
}
/* localdecomp:end func_L39_00639350 */

/* localdecomp:start func_L39_00639740 */
#include "vu0.h"


typedef union TargetScoreLocalVec {
    vu0_q q;
    f32 f[4];
} __attribute__((aligned(16))) TargetScoreLocalVec;

extern f32 vec_length_xy(void *);
extern void vec4_transform(void *, void *, void *);

/* Reads the protected state word whose one-byte handle is given (0 for an empty handle). */
static __inline__ s32 get_state_00639740(u8 *handle) {
    TargetScoreDecodeBuf buf;
    u8 *dst;
    s32 m;
    s32 k;
    s32 n;
    s32 i;
    long t;

    t = *handle;
    if (t == 0) {
        return 0;
    }
    n = *handle;
    m = n + 1;
    k = ((s32)handle - n) & 7;
    dst = buf.b;
    for (i = 0; i < 40; i += 5) {
        *dst++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)handle;
    buf.w[1] ^= buf.w[0];
    return buf.w[1];
}

/*
 * Gravity-frame form of `hero_target_score_mp`: angles are measured in the hero's local frame
 * against a direction, or in the camera's frame (mtx) in the camera-aimed states. Returns the
 * score and sets rejected when out of range or angle.
 */
f32 hero_target_score_gravity_mp(struct MpHero *ratchet, u8 *target, void *direction, f32 range, f32 max_angle, f32 max_pitch, s32 *rejected, void *mtx) {
    TargetScoreLocalVec origin;
    f32 dist;
    f32 yaw_off;
    f32 pitch_off;
    f32 angle_off;
    f32 t;
    f32 score;

    *rejected = 0;
    origin.q = *(vu0_q *)&ratchet->position;
    if ((get_state_00639740(&ratchet->state) ^ 0x14) == 0 && 0.0f < ratchet->ground_z) {
        origin.q = *(vu0_q *)&ratchet->ground_point;
    }
    dist = vec_distance(&origin, target + 0x10);
    if (range < dist) {
        *rejected = 1;
    }
    {
        TargetScoreLocalVec d;
        TargetScoreLocalVec e;
        vec_sub_ba(&d, target + 0x10, &origin);
        vec4_transform(&d, &d, &ratchet->inverse_matrix);
        e.q = *(vu0_q *)direction;
        vec4_transform(&e, &e, &ratchet->inverse_matrix);
        t = fast_atan2(d.f[0], d.f[1]);
        yaw_off = angle_between(t, fast_atan2(e.f[0], e.f[1]));
        angle_off = yaw_off;
        pitch_off = fast_atan2(vec_length_xy(&d), d.f[2]);
    }
    if ((get_state_00639740(&ratchet->state) ^ 1) == 0 || (get_state_00639740(&ratchet->state) ^ 0x1D) == 0 ||
        ratchet->unk_24FE != 0) {
        TargetScoreLocalVec w;
        vec_sub_ba(&w, target + 0x10, &ratchet->camera_pos);
        vec4_transform(&w, &w, mtx);
        t = fast_atan2(w.f[0], w.f[1]);
        pitch_off = fast_atan2(vec_length_xy(&w), w.f[2]);
        angle_off = pitch_off;
        yaw_off = t + pitch_off;
        if (pitch_off < t) {
            angle_off = t;
        }
    }
    if (0.0f < max_angle && max_angle < angle_off) {
        *rejected = 1;
    }
    if (0.0f < max_pitch && max_pitch < pitch_off) {
        *rejected = 1;
    }
    score = dist + yaw_off * dist;
    if (moby_is_class_type_9_mp(target) != 0) {
        score += range * 0.8f;
    }
    return score;
}
/* localdecomp:end func_L39_00639740 */

/* localdecomp:start func_L39_00639B70 */
#include "vu0.h"

extern u8 *mp_target_mobys[];
extern void matrix_transpose_rotation(void *, void *);
extern struct DamageRecord *moby_damage_record(void *);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 hero_target_score_gravity_mp(struct MpHero *, u8 *, void *, f32, f32, f32, s32 *, void *);
extern f32 hero_target_score_mp(struct MpHero *, void *, f32, f32, f32, f32, s32 *);

/* Returns the best target for the hero among the targetable mobys (flag 0x1000), or 0: keeps the
   lowest score within the range and angle limits, optionally only one class category (key;
   category 5 also needs a nonzero damage record) and only targets in line of sight. */
u8 *hero_find_target_mp(struct MpHero *ratchet, f32 range, f32 yaw, f32 max_angle, f32 max_pitch, void *direction, s32 category, s32 need_sight) {
    u8 buf[0x40];
    vu0_v4 from;
    vu0_v4 to;
    s32 out;
    u8 *best;
    f32 best_score;
    f32 score;
    struct Moby *moby;
    u8 **list;

    best = 0;
    best_score = 1.0e8f;
    if (ratchet->gravity_mode != 0) {
        matrix_transpose_rotation(buf, &ratchet->forward_23C0);
    }
    for (list = mp_target_mobys; (moby = *list) != 0; list++) {
        if (category != -1 && (((u8 *)moby->pclass))[0x46] != category) {
            continue;
        }
        if (category == 5) {
            struct DamageRecord *h = moby_damage_record(moby);
            if (h == 0 || h->health == 0.0f) {
                continue;
            }
        }
        if (!(moby->mode_flags & 0x1000)) {
            continue;
        }
        if (ratchet->gravity_mode != 0) {
            score = hero_target_score_gravity_mp(ratchet, moby, direction, range, max_angle, max_pitch, &out, buf);
        } else {
            score = hero_target_score_mp(ratchet, moby, yaw, range, max_angle, max_pitch, &out);
        }
        if (out != 0) {
            continue;
        }
        if (!(score < best_score)) {
            continue;
        }
        if (need_sight != 0) {
            from = ratchet->body_center;
            vec_set_length(&to, &moby->matrix[2], 1.0f);
            vec_add_ab(&to, &to, &moby->position);
            if (coll_line(&from, &to, 2, 0, 0) != 0) {
                continue;
            }
        }
        best_score = score;
        best = moby;
    }
    return best;
}
/* localdecomp:end func_L39_00639B70 */

/* localdecomp:start func_L39_00639D90 */

extern struct MpPlayerSettings mp_player_settings;
extern s32 mp_current_mode;


__asm__(".extern D_L39_00241128, 16");

/* Reads the protected state word whose one-byte handle is given (0 for an empty handle). */
static __inline__ s32 get_state_00639D90(u8 *handle) {
    TargetScoreDecodeBuf buf;
    u8 *dst;
    s32 m;
    s32 k;
    s32 n;
    s32 i;
    long t;

    t = *handle;
    if (t == 0) {
        return 0;
    }
    n = *handle;
    m = n + 1;
    k = ((s32)handle - n) & 7;
    dst = buf.b;
    for (i = 0; i < 40; i += 5) {
        *dst++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)handle;
    buf.w[1] ^= buf.w[0];
    return buf.w[1];
}

/* Returns the player's setting byte at `mp_player_settings`+0xA4 (probably the camera or strafe control
   option), or 0 when it cannot apply now: +0x35C set, game mode 2 or 6, a camera target of type
   5, or hero states 0x71, 0x31, 0x1C and 0x8E. */
s32 hero_camera_option_active_mp(struct GetStateRecord *hero_ptr) {
    struct MpHero *ratchet = (struct MpHero *)hero_ptr;
    HeroTargetScoreMpCamTarget *cam_target;

    if (mp_player_settings.time[ratchet->player_index] == 0) {
        return 0;
    }
    if (ratchet->timer_35C != 0) {
        return 0;
    }
    if (mp_current_mode == 2 || mp_current_mode == 6) {
        return 0;
    }
    if (ratchet->is_local != 0) {
        cam_target = ((struct HeroCameraRecord *)ratchet->own_camera)->cam_target;
        if (cam_target != 0 && cam_target->unk_86 == 5) {
            return 0;
        }
    }
    if ((get_state_00639D90(&ratchet->state) ^ 0x71) == 0) {
        return 0;
    }
    if ((get_state_00639D90(&ratchet->state) ^ 0x31) == 0) {
        return 0;
    }
    if ((get_state_00639D90(&ratchet->state) ^ 0x1C) == 0) {
        return 0;
    }
    if ((get_state_00639D90(&ratchet->state) ^ 0x8E) != 0) {
        return mp_player_settings.time[ratchet->player_index];
    } else {
        return 0;
    }
}
/* localdecomp:end func_L39_00639D90 */
