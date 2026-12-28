#include "common.h"
#include "version.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001e2a58.h"
#include "names/variants/levels/shared/hero/hero_find_rail.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/shared_gameplay_records.h"
#include "structs/shared_hero_records.h"
#include "structs/hero.h"
#include "structs/pad.h"
#include "structs/globals_hero.h"
#include "structs/weapon.h"
#include "structs/effects_types.h"
#include "structs/hero_types.h"
#include "structs/globals_camera.h"
#include "structs/enemy.h"

typedef struct HeroFindRailTargetClassInfo {
    u8 pad0[0x46];
    u8 unk_46;
} HeroFindRailTargetClassInfo;
typedef struct S_4E56A8g {
    u8 pad0[0x80];
    vu0_v4 pos;
    u8 pad90[0x2A8];
    f32 ground_z;
    u8 pad33c[0x2288];
    s32 state;
} S_4E56A8g;
typedef struct {
    u8 pad0[0x1200];
    HeroWalkTurnView *p0;
    HeroWalkTurnView *p4;
    u8 pad8[0x14 - 0x8];
    s32 w14;
    u8 pad18[0x24 - 0x18];
    s32 w24;
    s32 w28;
} HeroItemSlotMobys;
typedef struct {
    /* 0x0000 */ u8 pad0[64];
    /* 0x0040 */ u8 v64[64];
    /* 0x0080 */ vu0_q v128;
    /* 0x0090 */ u8 v144[8];
    /* 0x0098 */ f32 f152;
    /* 0x009C */ u8 pad9c[656 - 156];
    /* 0x0290 */ s32 w656;
    /* 0x0294 */ u8 pad294[5172 - 660];
    /* 0x1434 */ s16 h5172;
    /* 0x1436 */ u8 pad1436[8256 - 5174];
    /* 0x2040 */ vu0_q hist[32];
    /* 0x2240 */ u8 pad2240[8800 - 8768];
    /* 0x2260 */ f32 f8800;
    /* 0x2264 */ f32 f8804;
    /* 0x2268 */ u8 pad2268[9668 - 8808];
    /* 0x25C4 */ s32 w9668;
    /* 0x25C8 */ u8 pad25c8[9716 - 9672];
    /* 0x25F4 */ u8 b9716;
    /* 0x25F5 */ u8 pad25f5[9836 - 9717];
    /* 0x266C */ f32 fhist[32];
    /* 0x26EC */ s32 w9964;
    /* 0x26F0 */ s32 w9968;
    /* 0x26F4 */ s32 w9972;
    /* 0x26F8 */ s32 w9976;
    /* 0x26FC */ u8 pad26fc[10296 - 9980];
    /* 0x2838 */ f32 f10296;
    /* 0x283C */ f32 f10300;
    /* 0x2840 */ f32 f10304;
} func_004EA708_P;
typedef struct {
    /* 0x000 */ u8 pad[432];
    /* 0x1B0 */ s32 a;
    /* 0x1B4 */ s32 b;
} HeroSpeeds;
typedef struct {
    u8 pad0[152];
    u8 unk_98[264];
    f32 yaw_rate;
    u8 unk_1A4[4];
    f32 yaw_error;
    u8 pad1AC[5380];
    s32 look_cam_mode;
    u8 pad16B4[3893];
    u8 unk_25E9;
    u8 pad25EA[10];
    u8 gravity_mode;
} HeroTurnState;






typedef struct {
    u8 pad0[0x1FC];
    s16 unk_1FC;
    u8 pad1FE[0xC0C - 0x1FE];
    s32 anim_changing;
    u8 padC10[0xE80 - 0xC10];
    u8 *overlayE80;
    u8 padE84[0x25C0 - 0xE84];
    u8 *res25C0;
    u8 pad25C4[0x25CC - 0x25C4];
    s32 state_type;
    u8 pad25D0[0x25E9 - 0x25D0];
    u8 firing;
    u8 pad25EA[0x27FC - 0x25EA];
    void *obj27FC;
    u8 pad2800[0x287C - 0x2800];
    s16 unk_287C;
} HeroExtraLayerState;


/* localdecomp:start func_L01_004E8EE0 */

extern u8 D_00142CAE[];
extern u8 hero[];
extern u8 hero_position[];

extern s32 rail_nearest(vu0_q *, s32 *, vu0_q *, s32 *, f32 *, s32 *, s32, s32, s32);

/*
 * Looks each frame for a rail the hero can get on, when the grind boots are owned and his state
 * allows it. A rail point from 0.5 below to 0.57 above his feet is stored in the hero's block and
 * sets the rail-found word.
 */
void hero_find_rail(void) {
    struct HeroFindRailRatchet *ratchet;
    struct Hero *e;
    struct HeroPositionRecord *ratchet_position;
    s32 state_type;
    vu0_q points[2];
    s32 w48;
    s32 w52;
    f32 f56;
    s32 w60;
    f32 height_above_rail;

    if (D_00142CAE[0] == 0) {
        return;
    }
    ratchet = hero;
    ratchet->rail_found = 0;
    if (ratchet->unk_1F4 != 0) {
        return;
    }
    state_type = ratchet->state_type;
    if (state_type == 2 || state_type == 0 || state_type == 1 || state_type == 6) {
        goto go;
    }
    if (ratchet->state == 1) {
        goto go;
    }
    if ((u32)(ratchet->state - 40) < 2) {
        if (ratchet->rail_off_frames != 0 || ratchet->grind_search_flag != 0) {
            goto go;
        }
    }
    if (state_type != 4) {
        return;
    }
    if (ratchet->past_jump_apex == 0 && ratchet->unk_1F6 == 0) {
        return;
    }
go:
    ratchet_position = hero_position;
    points[1] = *(vu0_q *)&ratchet_position->unk_00;
    if (rail_nearest(&points[1], &w48, &points[0], &w52, &f56, &w60, 0, 0, 0) == 0) {
        return;
    }
    ratchet = (u8 *)ratchet_position - 0x80;
    if (ratchet->state == 40 && ratchet->grind_search_flag != 0 && w48 == ratchet->rail_spline) {
        return;
    }
    e = (struct Hero *)hero;
    height_above_rail = e->pos.z - ((vu0_v4 *) &points[0])->z;
    if (!(-0.5f < height_above_rail)) {
        return;
    }
    if (!(height_above_rail < 0.57f) && e->unk_1F6 == 0) {
        return;
    }
    *(vu0_q *)&e->rail_point = points[0];
    *(s32 *)&e->rail_spline = w48;
    e->rail_segment = w52;
    e->rail_segment_distance = f56;
    e->rail_spline_loops = w60;
    e->rail_found = 1;
}
/* localdecomp:end func_L01_004E8EE0 */

/* localdecomp:start func_L01_004E9090 */
extern void hero_point_local(s32, s32, f32, f32, f32);
/* Writes to out the world position of the point 0.3 ahead of the hero and 1.34 above his feet
   (at his hands). */
void hero_hands_point(s32 out) {
    hero_point_local(out, 1, 0.3f, 0.0f, 1.34f);
}
/* localdecomp:end func_L01_004E9090 */

/* localdecomp:start func_L01_004E90C8 */
extern void hero_hands_point(s32 a0);


extern vu0_q hero_rail_point;
extern u8 *hero_pad;

/*
 * Looks for a rail near the hero's hands while he is in state type 4 (with byte +0x46E clear), 2
 * or 15, and records it with the found flag when the hands are less than 0.7 above to 0.4 below it
 * (1.2 above when bit 7 of the pad word is set).
 */
void hero_find_zipline(void) {
    struct HeroRotation hands_point;
    struct HeroRotation rail_point;
    s32 i48;
    s32 i52;
    f32 f56;
    s32 i60;
    f32 min_height;
    f32 height_above_rail;
    s32 state_type;
    struct Hero *g;
    vu0_q *pv;

    ((struct Hero *)&hero)->zipline_found = 0;
    if (((struct Hero *)&hero)->zipline_lockout != 0) {
        return;
    }
    ((void (*)(struct HeroRotation *))hero_hands_point)(&hands_point);
    state_type = ((struct Hero *)&hero)->state_type;
    if ((state_type == 4 && ((struct Hero *)&hero)->past_jump_apex == 0) || state_type == 2 || state_type == 15) {
        if (((s32 (*)(struct HeroRotation *, s32 *, struct HeroRotation *, s32 *, f32 *, s32 *, s32, s32, s32))rail_nearest)(&hands_point, &i48, &rail_point, &i52, &f56, &i60, 0, 0, 1) == 0) {
            return;
        }
        height_above_rail = hands_point.unk_08 - rail_point.unk_08;
        min_height = -0.7f;
        if (((struct Pad *)hero_pad)->pressed & 0x80) {
            min_height = -1.2f;
        }
        if (min_height < height_above_rail && height_above_rail < 0.4f) {
            pv = &hero_rail_point;
            *pv = *(vu0_q *)&rail_point.unk_00;
            g = (struct Hero *)((u8 *)pv - 1648);
            *(s32 *)&g->zip_spline = i48;
            g->zip_segment = i52;
            g->zip_position = f56;
            g->zip_rail_flags = i60;
            g->zipline_found = 1;
        }
    }
}
/* localdecomp:end func_L01_004E90C8 */

/* localdecomp:start func_L01_004E9200 */

/* Returns the moby of the hero's item slot when the slot's state is 2 (item in place), else 0. */
s32 hero_item_moby_in_slot(s32 slot) {
    struct HeroItemInSlotSlotBase *slot_base;

    slot_base = (struct HeroItemInSlotSlotBase *)((slot * 0x50) + hero);
    if ((slot_base->unk_1224) == 2) {
        return (slot_base->unk_1200);
    }
    return 0;
}
/* localdecomp:end func_L01_004E9200 */

/* localdecomp:start func_L01_004E9238 */

/* Returns the item in the hero's item slot when the slot's state is 2 (item in place), else -1. */
s32 hero_item_in_slot(slot)
s32 slot;
{
    struct HeroItemInSlotSlotBase *slot_base = (struct HeroItemInSlotSlotBase *)((slot * 0x50) + hero);

    if (slot_base->unk_1224 == 2) {
        return slot_base->unk_1228;
    }
    return -1;
}
/* localdecomp:end func_L01_004E9238 */

/* localdecomp:start func_L01_004E9270 */
extern s32 hero_item_in_slot();

/* Returns whether the item in place in an item slot is number 30. The slot is passed straight
   through to hero_item_in_slot. */
int hero_slot_holds_item_30(void)
{
    return hero_item_in_slot() == 30;
}
/* localdecomp:end func_L01_004E9270 */

/* localdecomp:start func_L01_004E9298 */

/* Returns whether the item in place in an item slot is number 23. The slot is passed straight
   through to hero_item_in_slot. */
int hero_slot_holds_item_23(void)
{
    return hero_item_in_slot() == 23;
}
/* localdecomp:end func_L01_004E9298 */

/* localdecomp:start func_L01_004E92C0 */

/* Returns 1 when the item in place in an item slot is number 13, 14, 28 or 29, else 0. The slot
   is passed straight through to hero_item_in_slot. */
s32 hero_slot_holds_hacker_item(void) {
    s32 item = hero_item_in_slot();

    if (item == 13 || item == 28 || item == 29 || item == 14) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_004E92C0 */

/* localdecomp:start func_L01_004E9308 */

/* Returns 1 in hero state types 17 and 18 (swimming) and in states 108, 119, 120 and 132, where
   the hand item cannot be fired, else 0. */
int hero_hand_blocks_firing(void)
{
    struct Hero *ratchet = &(*(struct Hero *)&hero);
    if ((u32)(ratchet->state_type - 17) < 2 || ratchet->state == 108 || ratchet->state == 132 || ratchet->state == 120 || ratchet->state == 119) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_004E9308 */

/* localdecomp:start func_L01_004E9358 */
/* Returns the sequence given, or the moby's byte when the sequence is 255. */
s32 moby_anim_resolve_sequence(struct Moby *moby, s32 sequence) {
    if (sequence == 255) sequence = moby->prev_seq2;
    return sequence;
}
/* localdecomp:end func_L01_004E9358 */

/* localdecomp:start func_L01_004E9370 */
extern f32 D_001A57F8[];

/* Returns 1 for the hero sequences that the arm hold layers do not follow, else 0. Also writes
   the arm lift in radians: -55 degrees in sequence 50, -75 degrees in 28, 29 and 31 once
   D_001A57F8 (probably the animation frame) is past 25, otherwise 0. */
s32 hero_arms_rest(s32 sequence, f32 *lift)
{
    *lift = 0.0f;
    switch (sequence) {
    case 50:
        *lift = -DEG_TO_RAD(55.0f);
        return 1;
    case 44: case 45: case 66: case 67:
    case 72: case 80: case 84: case 85:
        return 1;
    case 28: case 29: case 31:
        if (D_001A57F8[0] > 25.0f) {
            *lift = -DEG_TO_RAD(75.0f);
        }
        return 1;
    default:
        return 0;
    }
}
/* localdecomp:end func_L01_004E9370 */

/* localdecomp:start func_L01_004E93F8 */
/* Returns the hero's yaw from the given number of frames ago, limited to 31 and to the number of
   frames recorded. */
f32 hero_yaw_back(s32 frames_back) {
    s32 back;
    s32 recorded;
    back = frames_back < 32 ? frames_back : 31;
    recorded = ((struct Hero *)&hero)->yaw_history_count;
    if (recorded < back) {
        back = recorded;
    }
    return ((struct Hero *)&hero)->yaw_history[(((struct Hero *)&hero)->yaw_history_next - back + 31) % 32];
}
/* localdecomp:end func_L01_004E93F8 */

/* localdecomp:start func_L01_004E9450 */
extern void enemy_roster_swap();
 
/* Calls `enemy_roster_swap`, which swaps the enemy roster in. */
void hero_enemy_roster_swap(void) {
    enemy_roster_swap();
}
/* localdecomp:end func_L01_004E9450 */

/* localdecomp:start func_L01_004E9470 */
extern struct CameraTransform camera_transform;
extern f32 vec_distance(vu0_v4 *a, vu0_v4 *b);
extern f32 vec_distance_xy(vu0_v4 *a, vu0_v4 *b);
extern f32 fast_atan2(f32 a, f32 b);
extern f32 angle_between(f32 a, f32 b);
extern s32 moby_is_class_500_to_540(struct Moby *m);
/* Scores one auto-aim target from the third-person view; lower is better. The score is the
   distance from the hero plus that distance times the yaw off the aim direction, and *rejected
   is set when the target is beyond the range, cone or rise. In hero states 1 and 29 the angles
   are also measured from the camera. 80% of the range is added when `moby_is_class_500_to_540` accepts the
   target or its class byte is 22. */
f32 target_score(struct Moby *moby, f32 aim_yaw, f32 range, f32 cone, f32 rise, s32 *rejected) {
    S_4E56A8g *g;
    vu0_v4 position;
    f32 distance;
    f32 yaw_off;
    f32 angle;
    f32 pitch;
    f32 t;
    f32 score;

    *rejected = 0;
    position = (*(vu0_v4 *)&hero_position);
    g = (S_4E56A8g *)((u8 *)&(*(vu0_v4 *)&hero_position) - 0x80);
    if (g->state == 20) {
        position.z = g->ground_z;
    }
    distance = vec_distance(&position, &moby->position);
    if (range < distance) {
        *rejected = 1;
    }
    yaw_off = angle_between(fast_atan2(moby->position.x - position.x, moby->position.y - position.y), aim_yaw);
    angle = yaw_off;
    pitch = angle_between(fast_atan2(vec_distance_xy(&position, &moby->position), moby->position.z - position.z), 0.0f);
    if (g->state == 1 || g->state == 29) {
        t = angle_between(fast_atan2(moby->position.x - camera_transform.pos, moby->position.y - camera_transform.y), camera_transform.yaw);
        pitch = angle_between(fast_atan2(vec_distance_xy(&*(vu0_v4 *)&camera_transform.pos, &moby->position), moby->position.z - camera_transform.z), -camera_transform.pitch);
#ifdef VERSION_KR
        yaw_off = t + pitch;
        angle = t > pitch ? t : pitch;
#else
        angle = pitch;
        yaw_off = t + pitch;
        if (pitch < t) {
            angle = t;
        }
#endif
    }
    if (0.0f < cone && cone < angle) {
        *rejected = 1;
    }
    if (0.0f < rise && rise < pitch) {
        *rejected = 1;
    }
    score = distance + yaw_off * distance;
    if (moby_is_class_500_to_540(moby) != 0) {
        score += range * 0.8f;
    } else if (moby != 0 && moby->pclass != 0 && ((struct HeroFindRailTargetClassInfo *)moby->pclass)->unk_46 == 22) {
        score += range * 0.8f;
    }
    return score;
}
/* localdecomp:end func_L01_004E9470 */

/* localdecomp:start func_L01_004E96E8 */
#include "vu0.h"
extern u8 hero_rotation_matrix[];
extern void vec4_transform(struct HeroRotation *out, void *a, void *b);
extern f32 vec_length_xy(void *a0);

typedef struct {
    /* 0x0000 */ u8 pad_00[0x2584];
    /* 0x2584 */ s32 unk_2584;
} HeroFindRailHeroMatrix;

/* target_search's score of one target in first person (`target_score` is the third-person
 * one): the target's distance from the hero plus the distance times its yaw off the aim direction,
 * measured in the hero's frame (in the camera's when the hero is in state 1 or 29), with *out set
 * when it is beyond the range, the cone or the rise; 80% of the range is added when
 * `moby_is_class_500_to_540` accepts the target. */
f32 target_score_first_person(struct Moby *moby, struct HeroRotation *forward, f32 range, f32 cone, f32 rise, s32 *out, void *view_matrix) {
    struct HeroRotation position, direction, facing, camera_direction;
    struct TargetScoreFirstRatchet *ratchet;
    HeroFindRailHeroMatrix *hero_matrix;
    f32 distance, angle, facing_angle, yaw, pitch, limit, result;
    *out = 0;
    *(vu0_q *)&position.unk_00 = *(vu0_q *)hero_position;
    ratchet = hero_position - 0x80;
    if (ratchet->state == 20 && ratchet->ground_z > 0.0f) {
        *(vu0_q *)&position.unk_00 = *(vu0_q *)&ratchet->ground_point;
    }
    distance = vec_distance((vu0_v4 *)&position, &moby->position);
    if (range < distance) *out = 1;
    vec_sub_ba(&direction, &moby->position, &position);
    hero_matrix = hero_rotation_matrix;
    vec4_transform(&direction, &direction, hero_matrix);
    *(vu0_q *)&facing.unk_00 = *(vu0_q *)&forward->unk_00;
    vec4_transform(&facing, &facing, hero_matrix);
    angle = fast_atan2(direction.unk_00, direction.pitch);
    facing_angle = fast_atan2(facing.unk_00, facing.pitch);
    yaw = angle_between(angle, facing_angle);
    limit = yaw;
    pitch = fast_atan2(vec_length_xy(&direction), direction.unk_08);
    if (hero_matrix->unk_2584 == 1 || hero_matrix->unk_2584 == 29) {
        vec_sub_ab(&camera_direction, &moby->position, &*(vu0_v4 *)&camera_transform.pos);
        vec4_transform(&camera_direction, &camera_direction, view_matrix);
        angle = fast_atan2(camera_direction.unk_00, camera_direction.pitch);
        pitch = fast_atan2(vec_length_xy(&camera_direction), camera_direction.unk_08);
#ifdef VERSION_KR
        yaw = angle + pitch;
        limit = pitch < angle ? angle : pitch;
#else
        limit = pitch;
        yaw = angle + pitch;
        if (pitch < angle) limit = angle;
#endif
    }
    if (0.0f < cone && cone < limit) *out = 1;
    if (0.0f < rise && rise < pitch) *out = 1;
    result = distance + yaw * distance;
    if (moby_is_class_500_to_540(moby)) result += range * 0.8f;
    return result;
}
/* localdecomp:end func_L01_004E96E8 */

/* localdecomp:start func_L01_004E9980 */
#include "vu0.h"
extern u8 camera_matrix[];
extern struct Moby *target_mobys[];
extern void matrix_transpose_rotation(void *a0, void *a1);
extern struct DamageRecord *moby_damage_record(void *);
extern f32 target_score_first_person(struct Moby *moby, struct HeroRotation *forward, f32 range, f32 cone, f32 rise, s32 *out, void *view_matrix);
extern f32 target_score(struct Moby *m, f32 a, f32 b, f32 c, f32 d, s32 *out);
extern void vec_set_length(void *, s32, float);
extern s32 coll_line(void *, void *, s32, s32, s32);
/*
 * The best target in the target list (flag 0x1000) within range, cone and rise, optionally of one
 * class category only (5: lock-on, with a nonzero first word of target data) and only when a ray
 * from the hero reaches it.
 */
struct Moby *target_search(void *aim, f32 range, f32 yaw, f32 cone, f32 rise, s32 cls, s32 in_sight) {
    struct { vu0_q view[4]; vu0_q start; SpawnExplosionEffectsView end; s32 reject; } local;
    s32 i;
    struct Moby *m;
    struct Moby *best = 0;
    f32 score, best_score = 100000000.0f;

    if (((struct Hero *)hero)->gravity_mode) {
        matrix_transpose_rotation(local.view, camera_matrix);
    }
    i = 0;
    while ((m = target_mobys[i]) != 0) {
        if (cls != -1 && ((struct HeroFindRailTargetClassInfo *)m->pclass)->unk_46 != cls) goto next;
        if (cls == 5) {
            struct DamageRecord *data = moby_damage_record(m);
            if (!data || *(f32 *)data == 0.0f) goto next;
        }
        if (m->mode_flags & 0x1000) {
            if (((struct Hero *)hero)->gravity_mode) {
                score = target_score_first_person(m, aim, range, cone, rise, &local.reject, local.view);
            } else {
                score = target_score(m, yaw, range, cone, rise, &local.reject);
            }
            if (!local.reject && score < best_score) {
                if (in_sight) {
                    local.start = *(vu0_q *)&((struct Hero *)hero)->pickup_point;
                    vec_set_length(&local.end, (s32)&m->matrix[2], 1.0f);
                    vec_add_ab(&local.end, &local.end, &m->position);
                    if (coll_line(&local.start, &local.end, 2, 0, 0)) goto next;
                }
                best_score = score;
                best = m;
            }
        }
next:
        i++;
    }
    return best;
}
/* localdecomp:end func_L01_004E9980 */

/* localdecomp:start func_L01_004E9BB0 */
/* Returns sequence 0x60, 0x5E or 0x5C for values 1, 2 and 3, and 0 for anything else. */
s32 hero_hurt_layer_sequence(s32 value) {
    switch (value) {
    case 1: return 0x60;
    case 2: return 0x5E;
    case 3: return 0x5C;
    default: return 0;
    }
}
/* localdecomp:end func_L01_004E9BB0 */

/* localdecomp:start func_L01_004E9C08 */
extern f32 approach_float(f32 *, f32, f32);
extern void moby_anim_layer_free(struct Moby *, s32 *);
extern void moby_anim_layer_update(u8 *, struct HeroAnimLayersLayer *);
extern f32 moby_anim_layer_frame_number(struct HeroAnimLayersLayer *);
/*
 * Updates an array of animation layers on the hero's moby. A layer flagged fades out by 0.12 a
 * frame and is freed at zero; the others move their weight towards the entry's target and are
 * updated. Each result of `moby_anim_layer_frame_number` is stored in the entry; when the entry
 * has keep clear, its layer starts fading once bit 1 of the layer byte +5 is set.
 */
void hero_anim_layers_update(HeroAnimLayerEntry *entries, s32 count) {
    s32 i = 0;
    struct Hero *ratchet;
    HeroAnimLayerEntry *entry;
    if (count > i) {
        ratchet = (struct Hero *)hero;
        entry = entries;
        do {
            struct HeroAnimLayersLayer *layer = entry->layer;
            if (layer != 0 && layer->unk_34 != 0) {
                if (approach_float((f32 *)layer->unk_08, 0.0f, 0.120000005f) == 0.0f) {
                    moby_anim_layer_free(ratchet->body_moby, (s32 *)entry);
                }
            }
            if (entry->layer != 0) {
                if (layer->unk_34 == 0) {
                    approach_float((f32 *)layer->unk_08, entry->target, 0.3f);
                }
                moby_anim_layer_update(ratchet->body_moby, layer);
                entry->out = moby_anim_layer_frame_number(layer);
                if (entry->keep == 0 && (layer->unk_05 & 2)) {
                    layer->unk_34 = 1;
                    layer->unk_28 = 0;
                }
            }
            i++;
            entry++;
        } while (i < count);
    }
}
/* localdecomp:end func_L01_004E9C08 */

LINKER_REMNANT("asm/levels", func_L01_004E9D38);

/* localdecomp:start func_L01_004E9D40 */
__asm__(".extern D_L01_001DBDA8, 4");
extern s32 D_L01_001DBDA8;
extern u8 hero_extra_layer_pose_buffers[];
extern s32 hero_hurt_layer_sequence(s32);
extern s32 hero_low_health(void);
extern struct HeroFireLayersLayer *moby_anim_layer_new(void *, s32, s32, s32);
extern void moby_anim_layer_blend_from_pose(u8 *, u8 *, s32, s32, s32, s32);

/*
 * Keeps an extra animation layer (hero +0xE80) on the hero's moby. It is wanted, with a sequence
 * that depends on the reason, while he has an object with a damage record, a nonzero halfword, low
 * health, or a held gun (items 16, 17, 47, 71 and 119) is firing; it fades in to its weight and
 * fades out and is freed otherwise.
 */
void hero_extra_layer_update(void)
{
    s32 wanted = 0;
    s32 sequence = 0;
    s32 item;
    f32 weight = 1.0f;
    struct DamageRecord *damage_record;
    u8 *layer;

    if ((*(HeroExtraLayerState *)&hero).obj27FC) {
        damage_record = moby_damage_record((*(HeroExtraLayerState *)&hero).obj27FC);
        if (damage_record) {
            wanted = 1;
            sequence = 0x60;
            if (damage_record->look_animation) {
                sequence = hero_hurt_layer_sequence(damage_record->look_animation);
                if ((*(HeroExtraLayerState *)&hero).state_type == 1) {
                    weight = 0.7f;
                }
            }
        }
    }
    if ((*(HeroExtraLayerState *)&hero).unk_1FC) {
        wanted = 1;
        sequence = hero_hurt_layer_sequence((*(HeroExtraLayerState *)&hero).unk_287C);
    }
    if (hero_low_health()) {
        s32 anim = (*(HeroExtraLayerState *)&hero).res25C0[0x43];
        wanted = 1;
        if (anim == 0x4A || anim == 0x66 || anim == 0x4E) {
            if (!(*(HeroExtraLayerState *)&hero).anim_changing) {
                wanted = 0;
            }
        }
        weight = 0.8f;
        sequence = 0x62;
    }
    item = hero_item_in_slot(0);
    if (item == 0x2F || item == 0x10 || item == 0x11 || item == 0x47 || item == 0x77) {
        if ((*(HeroExtraLayerState *)&hero).firing) {
            wanted = 1;
            weight = 0.8f;
            sequence = 0x5D;
        }
    }
    if (wanted) {
        if (!(*(HeroExtraLayerState *)&hero).overlayE80) {
            (*(HeroExtraLayerState *)&hero).overlayE80 = moby_anim_layer_new((*(HeroExtraLayerState *)&hero).res25C0, 0x18, D_L01_001DBDA8, 0x840);
            ((struct HeroExtraLayerOverlayE80 *)(*(HeroExtraLayerState *)&hero).overlayE80)->unk_08 = 0;
        }
    } else {
        if (!(*(HeroExtraLayerState *)&hero).overlayE80) {
            return;
        }
        if (approach_float((f32 *)((*(HeroExtraLayerState *)&hero).overlayE80 + 8), 0.0f, 0.060000002f) == 0.0f) {
            moby_anim_layer_free((struct Moby *)(*(HeroExtraLayerState *)&hero).res25C0, (s32 *)&(*(HeroExtraLayerState *)&hero).overlayE80);
        }
    }
    layer = (*(HeroExtraLayerState *)&hero).overlayE80;
    if (!layer) {
        return;
    }
    if (!wanted) {
        return;
    }
    approach_float((f32 *)(layer + 8), weight, 0.060000002f);
    ((struct HeroExtraLayerOverlayE80 *)(*(HeroExtraLayerState *)&hero).overlayE80)->unk_38 = hero_extra_layer_pose_buffers;
    ((struct HeroExtraLayerOverlayE80 *)(*(HeroExtraLayerState *)&hero).overlayE80)->unk_3C = hero_extra_layer_pose_buffers + 0x600;
    if ((*(HeroExtraLayerState *)&hero).overlayE80[0x23] != sequence) {
        moby_anim_layer_blend_from_pose((*(HeroExtraLayerState *)&hero).res25C0, (*(HeroExtraLayerState *)&hero).overlayE80, sequence, 0, 10, 1);
    }
    moby_anim_layer_update((*(HeroExtraLayerState *)&hero).res25C0, (*(HeroExtraLayerState *)&hero).overlayE80);
}
/* localdecomp:end func_L01_004E9D40 */

/* localdecomp:start func_L01_004E9FB0 */
__asm__(".extern D_L01_001DBD48, 8");
__asm__(".extern D_L01_001DBDA0, 8");
extern s32 D_L01_001DBD48[2];
extern s32 D_L01_001DBDA0[2];
extern u8 moby_class_slots_l01[];
extern u8 *moby_class_table[];
extern u8 hero_joint_springs[];
extern u8 hero_hold_layer_pose_buffers[];
extern u8 hero_hold_layer_short_pose_buffers[];
extern s32 moby_anim_resolve_sequence(struct Moby *, s32);
extern s32 hero_arms_rest(s32, f32 *);
extern u32 hero_sequence_passthrough(s32);

/* Updates the two arm hold layers each frame: the right arm's for hold type 1 or 2 and the
   left's for 2. A layer follows the hero moby's sequence, keyframes and progress, blends between
   sequences, and lifts the clavicle springs for the sequences hero_arms_rest lists. Layers fade
   out and are freed when not wanted. */
void hero_hold_layers_update(void)
{
    s32 i, j, wanted, sequence_changed, arms_rest; struct { s16 v; } transition; f32 lift;
    HeroHoldLayer *p;
    for (i = 0; i < 2; i++) {
        HeroHoldLayerState *g = (HeroHoldLayerState *)hero;
        HeroHoldLayer *t0 = ((HeroHoldLayerState *)hero)->slots[i];
        if (t0 && t0->destroy) {
            if (approach_float(&t0->opacity, 0.0f, 0.120000005f) == 0.0f)
                moby_anim_layer_free((struct Moby *)g->body_moby, (s32 *)&((HeroHoldLayerState *)hero)->slots[i]);
        } else {
            wanted = 0;
            if (g->hold_type && (i == 0 || g->hold_type == 2)) wanted = 1;
            { HeroHoldLayerState *k = (HeroHoldLayerState *)hero;
            if (k->no_hold) {
                wanted = 0;
                if (((HeroHoldLayerState *)hero)->slots[i]) ((HeroHoldLayerState *)hero)->slots[i]->destroy = 1;
            } }
            if (wanted) {
                HeroHoldLayerState *h = (HeroHoldLayerState *)hero;
                if (!((HeroHoldLayerState *)hero)->slots[i]) {
                    ((HeroHoldLayerState *)hero)->slots[i] = (HeroHoldLayer *)moby_anim_layer_new(h->body_moby, D_L01_001DBD48[i], D_L01_001DBDA0[i], 0x3C0);
                    ((HeroHoldLayerState *)hero)->slots[i]->opacity = 0.0f;
                    ((HeroHoldLayerState *)hero)->slots[i]->icon = moby_class_table[moby_class_slots_l01[i + 1]];
                }
            } else {
                HeroHoldLayerState *h = (HeroHoldLayerState *)hero;
                if (!((HeroHoldLayerState *)hero)->slots[i]) continue;
                if (approach_float(&((HeroHoldLayerState *)hero)->slots[i]->opacity, 0.0f, 0.18f) == 0.0f)
                    moby_anim_layer_free((struct Moby *)h->body_moby, (s32 *)&((HeroHoldLayerState *)hero)->slots[i]);
            }
        }
        {
        HeroHoldLayerState *h = (HeroHoldLayerState *)hero;
        p = ((HeroHoldLayerState *)hero)->slots[i]; if (!p) continue;
        sequence_changed = h->body_moby->modes[0] != h->body_moby->modes[1];
        if (h->fire_layers && !h->fire_layers_fade)
            approach_float(&p->opacity, 0.0f, 0.18f);
        else if (!p->destroy) approach_float(&p->opacity, 1.0f, 0.3f);
        transition.v = 0;
        if (sequence_changed && ((HeroHoldLayerState *)hero)->anim_changing &&
            hero_sequence_passthrough(p->modes[1]) != hero_sequence_passthrough(((HeroHoldLayerState *)hero)->body_moby->modes[1]))
            transition.v = p->modes[0] != p->modes[1];
        p->transition = transition.v;
        arms_rest = hero_arms_rest(g->body_moby->modes[1], &lift);
        if (arms_rest || p->active) {
            if (lift != 0.0f) {
                ((HeroClavicleSprings *)hero_joint_springs)->f6d4 = 0.072000004f; ((HeroClavicleSprings *)hero_joint_springs)->f6d8 = 0.43200004f;
                ((HeroClavicleSprings *)hero_joint_springs)->unk_694 = lift; ((HeroClavicleSprings *)hero_joint_springs)->f5e4 = lift;
                ((HeroClavicleSprings *)hero_joint_springs)->unk_624 = 0.072000004f; ((HeroClavicleSprings *)hero_joint_springs)->unk_628 = 0.43200004f;
            }
            if (arms_rest && (!p->active || p->modes[1])) {
                if (p->modes[0] == p->modes[1] || p->progress > 0.5f) { p->modes[0] = p->modes[1]; p->ids[0] = p->ids[1]; }
                { u8 v = 1; p->active = v; p->speed = 0.083333336f; p->progress = 0.0f; v = 0; p->modes[1] = v; p->ids[1] = 0; p->scale = 1.0f; p->fading = 0; }
            }
            if (!arms_rest) {
                if (!p->fading) {
                    p->modes[1] = moby_anim_resolve_sequence((u8 *)g->body_moby, g->body_moby->modes[1]);
                    p->fading = 1; p->ids[1] = 0; p->progress = 0; p->scale = 0;
                } else {
                    p->progress += 0.120000005f; if (p->progress > 1.0f) p->progress = 1.0f;
                    if (p->progress == 1.0f) p->active = 0;
                }
            } else p->scale = 1.0f;
            { s32 k;
            for (k = 0; k < 2; k++) {
                if (p->modes[k] < 23) { p->flags[k] = 1; p->buffers[k] = hero_hold_layer_short_pose_buffers + (i * 2 + k) * 0x400; }
                else { p->flags[k] = 0; p->buffers[k] = hero_hold_layer_pose_buffers + (i * 2 + k) * 0x600; }
            }
            }
            moby_anim_layer_update((u8 *)g->body_moby, (u8 *)p);
        } else {
            if (!p->transition) for (j = 0; j < 2; j++) {
                if (sequence_changed && j != 1) continue;
                p->modes[j] = moby_anim_resolve_sequence((u8 *)((HeroHoldLayerState *)hero)->body_moby, ((HeroHoldLayerState *)hero)->body_moby->modes[j]);
            }
            if (p->transition) {
                p->progress += 0.18f;
                if (p->progress >= 1.0f) { p->modes[0] = p->modes[1]; p->ids[0] = p->ids[1]; p->transition = 0; }
            } else {
                if (!sequence_changed) {
                    p->ids[0] = g->body_moby->ids[0];
                    p->ids[1] = g->body_moby->ids[1];
                    p->progress = g->body_moby->progress;
                } else {
                    p->ids[1] = g->body_moby->ids[1];
                    p->progress = g->body_moby->progress;
                }
            }
            { s32 l;
            for (l = 0; l < 2; l++) {
                if (p->modes[l] < 23) { p->flags[l] = 1; p->buffers[l] = hero_hold_layer_short_pose_buffers + (i * 2 + l) * 0x400; }
                else { p->flags[l] = 0; p->buffers[l] = hero_hold_layer_pose_buffers + (i * 2 + l) * 0x600; }
            }
            }
            moby_anim_layer_update((u8 *)g->body_moby, (u8 *)p);
        }
        }
    }
}
/* localdecomp:end func_L01_004E9FB0 */

/* localdecomp:start func_L01_004EA638 */
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_l01[];
extern struct HeroFireLayerPoseBuffers hero_fire_layer_pose_buffers[];
__asm__(".extern D_L01_001DBD48, 8");
__asm__(".extern D_L01_001DBDA0, 8");
extern void moby_anim_layer_set(void *, struct HeroFireLayersLayer *, s32, s32, s32, s32);

/* Starts the arms-only firing layers again, one or two for two-handed items, when a held gun is
   firing. Does nothing unless the first argument is 0 and the second is nonzero. */
void hero_fire_layers_resume(s32 prev_state, s32 state) {
    s32 sequence, i;

    if (((HeroFireResumeState *)hero)->disabled || !((HeroFireResumeState *)hero)->enabled ||
        !((HeroFireResumeState *)hero)->active || prev_state || !state)
        return;

    sequence = ((struct WeaponRow *)((u8 *)weapon_table_l01 + item_weapon_rows[hero_item_in_slot(0)] * 0xF0))->fire_anim_arms;
    if (sequence == -1)
        return;

    for (i = 0; i < 2; i++) {
        struct HeroFireLayersLayer *layer;

        if (((HeroFireResumeState *)hero)->objects[i])
            continue;
        if (i == 1 && ((HeroFireResumeState *)hero)->mode != 2)
            break;

        layer = moby_anim_layer_new(((HeroFireResumeState *)hero)->resource, D_L01_001DBD48[i], D_L01_001DBDA0[i], 0x3C0);
        ((HeroFireResumeState *)hero)->objects[i] = layer;
        if (layer) {
            ((HeroFireResumeState *)hero)->pending = 0;
            layer->unk_08 = 0;
            layer->unk_38 = hero_fire_layer_pose_buffers[i].first;
            layer->unk_3C = hero_fire_layer_pose_buffers[i].second;
            moby_anim_layer_set(((HeroFireResumeState *)hero)->resource, layer, sequence, 0, 12, 1);
            layer->unk_28 = 1.0f;
        }
    }
}
/* localdecomp:end func_L01_004EA638 */

/* localdecomp:start func_L01_004EA7D8 */
/* fabs is the game's fabs_asm (include/vu0.h) at every site of this file. */
#include "vu0.h"
extern u8 camera_setting[];
__asm__(".extern D_L01_001DBD48, 8");
__asm__(".extern D_L01_001DBDA0, 8");

extern void hero_glance_reset(void);
extern s32 rand_int();
extern void hero_anim_set(s32, s32, f32);

/* Starts firing the given item, or the one in the hand for -1: sets the firing flags and plays
   its firing animation on the whole body when standing still enough, else on the arm layers only
   (two for a two-handed item). */
void hero_fire_anim(s32 item)
{
    s32 blend_ticks, body_sequence, arms_sequence, layer_blend_ticks, i;
    HeroFindRailHeroFireLayer *layer;
    struct WeaponRow *row;

    if (item == -1)
        item = hero_item_in_slot(0);
    if (item == -1 || item == 0)
        return;
    ((HeroFireAnimState *)hero)->item = item;
    row = &weapon_table_l01[item_weapon_rows[item]];
    body_sequence = row->fire_anim;
    arms_sequence = row->fire_anim_arms;
    if (((HeroFireAnimState *)hero)->controlMode == 12)
        arms_sequence = row->fire_anim_arms_crouch;
    ((HeroFireAnimState *)hero)->active = 1;
    { s32 flags = *(s32 *)&row->firing_held; ((HeroFireAnimState *)hero)->flags = flags; }
    blend_ticks = -1;
    if (*(s32 *)&weapon_table_l01[item_weapon_rows[item]].hold_type == 0)
        blend_ticks = 9;
    else if (body_sequence == 0x31 || item == 0x12 || item == 0x27)
        blend_ticks = 2;
    else if (item == 0x2F)
        blend_ticks = 4;
    layer_blend_ticks = blend_ticks;
    if (layer_blend_ticks < 0)
        layer_blend_ticks = 9;
    hero_glance_reset();
    { s32 t = rand_int(75, 100); ((HeroFireAnimState *)hero)->idleTimer = t; }
    if (((HeroFireAnimState *)hero)->controlMode == 0 && ((HeroFireAnimState *)hero)->suppressed == 0) {
        if (camera_setting[0] != 1 || fabs_asm(((HeroFireAnimState *)hero)->stick) < 0.17453292f) {
            ((HeroFireAnimState *)hero)->animation = body_sequence;
            hero_anim_set(body_sequence, 0, (f32)blend_ticks);
            return;
        }
    }
    if (arms_sequence == -1)
        return;
    for (i = 0; i < 2 && (i != 1 || ((HeroFireAnimState *)hero)->dual == 2); i++) {
        if (((HeroFireAnimState *)hero)->slots[i])
            moby_anim_layer_free((struct Moby *)((HeroFireAnimState *)hero)->moby, &((HeroFireAnimState *)hero)->slots[i]);
        layer = (HeroFindRailHeroFireLayer *)moby_anim_layer_new((void *)((HeroFireAnimState *)hero)->moby, D_L01_001DBD48[i], D_L01_001DBDA0[i], 0x3C0);
        ((HeroFireAnimState *)hero)->slots[i] = (s32)layer;
        if (layer) {
            ((HeroFireAnimState *)hero)->animation = arms_sequence;
            ((HeroFireAnimState *)hero)->cancel = 0;
            layer->weight = 1.0f;
            layer->first = hero_fire_layer_pose_buffers[i].first;
            layer->second = hero_fire_layer_pose_buffers[i].second;
            moby_anim_layer_set((void *)((HeroFireAnimState *)hero)->moby, layer, ((HeroFireAnimState *)hero)->animation, 0, layer_blend_ticks, 1);
        }
    }
}
/* localdecomp:end func_L01_004EA7D8 */

/* localdecomp:start func_L01_004EAA80 */
extern s32 hero_idle_sequence(s32);

/* Ends firing: fades the arm layers out, or puts the idle sequence back on the body, and clears
   the firing and held-firing flags. */
void hero_fire_stop(void)
{
    struct Hero *ratchet = (struct Hero *)hero;
    u8 *hero_after;

    if (ratchet->firing == 0) {
        return;
    }
    if (ratchet->fire_layers != 0) {
        ratchet->fire_layers_fade = 1;
    } else if (ratchet->state == 0 && (*(u8 **)&ratchet->body_moby)[67] == ratchet->rest_sequence) {
        hero_anim_set(hero_idle_sequence(0), 0, -2.0f);
    }
    hero_after = hero;
    hero_after[9705] = 0;
    hero_after[9707] = 0;
}
/* localdecomp:end func_L01_004EAA80 */

/* localdecomp:start func_L01_004EAB10 */
#include "vu0.h"
extern s32 ammo_get(s32);
extern void hero_fire_stop(void);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern void mat3_from_euler_vu0(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern s32 pad_pressed_within(s32, s32, s32, s32);
/*
 * Runs the two arm layers of the firing animation (fading in at 0.24 a frame, out at 0.084, or 0.3
 * when cut), stops firing when the held gun is done, and sets the fire direction (gun_matrix,
 * gun_rot) from the hero's matrix and angles: toward the target in mode 15, else with the yaw
 * turned by the camera's unless in first person.
 */
void hero_gun_update(void) {
    vu0_q matrix[3];
    struct HeroRotation v;
    HeroGunState *ratchet;
    s32 i;
    f32 angle;

    if (((HeroGunState *)hero)->active && ((HeroGunState *)hero)->flags && !ammo_get(-1)) {
        hero_fire_stop();
    }
    for (i = 0; i < 2; i++) {
        s32 item;
        if (!((HeroGunState *)hero)->hands[i]) continue;
        ((struct HeroGunHands *)((HeroGunState *)hero)->hands[i])->unk_38 = hero_fire_layer_pose_buffers[i].first;
        ((struct HeroGunHands *)((HeroGunState *)hero)->hands[i])->unk_3C = hero_fire_layer_pose_buffers[i].second;
        item = hero_item_in_slot(0);
        if (item == ((HeroGunState *)hero)->item) {
            struct WeaponRow *def = &weapon_table_l01[item_weapon_rows[item]];
            s32 anim = def->fire_anim_arms;
            if (((HeroGunState *)hero)->mode == 12) anim = def->fire_anim_arms_crouch;
            if (anim != -1 && ((HeroGunState *)hero)->hands[i][0x23] != anim) {
                ((HeroGunState *)hero)->anim = anim;
                moby_anim_layer_set(((HeroGunState *)hero)->moby, ((HeroGunState *)hero)->hands[i], anim, 0, 7, 1);
            }
        }
        moby_anim_layer_update(((HeroGunState *)hero)->moby, ((HeroGunState *)hero)->hands[i]);
        if (((HeroGunState *)hero)->holster) {
            if (((HeroGunState *)hero)->holster == 2) {
                approach_float((f32 *)(((HeroGunState *)hero)->hands[i] + 8), 0.0f, 0.3f);
            } else {
                approach_float((f32 *)(((HeroGunState *)hero)->hands[i] + 8), 0.0f, 0.084000006f);
            }
            if (((struct HeroGunHands *)((HeroGunState *)hero)->hands[i])->unk_08 == 0.0f) {
                moby_anim_layer_free(((HeroGunState *)hero)->moby, (s32 *)&((HeroGunState *)hero)->hands[i]);
                return;
            }
        } else {
            approach_float((f32 *)(((HeroGunState *)hero)->hands[i] + 8), 1.0f, 0.24000001f);
            if ((((HeroGunState *)hero)->hands[i][5] & 2) && !((HeroGunState *)hero)->flags) {
                ((HeroGunState *)hero)->holster = 1;
                ((struct HeroGunHands *)((HeroGunState *)hero)->hands[i])->unk_28 = 0;
                ((HeroGunState *)hero)->active = 0;
                return;
            }
        }
    }
    ratchet = (HeroGunState *)hero;
    if (ratchet->mode == 15) {
        struct Moby *target = (struct Moby *)ratchet->target;
        vu0_q *m;
        if (target) {
            f32 x = ratchet->x;
            f32 y = ratchet->y;
            ratchet->gun_rot = ratchet->rot;
            ((vu0_v4 *) &ratchet->gun_rot)->z = fast_atan2(target->position.x - x, target->position.y - y);
            ((vu0_v4 *) &ratchet->gun_rot)->y = -ratchet->pitch;
        } else {
            ratchet->gun_rot = ratchet->rot;
            ((vu0_v4 *) &ratchet->gun_rot)->z = angle_add(ratchet->yaw, ratchet->target_yaw);
            ((vu0_v4 *) &ratchet->gun_rot)->y = -ratchet->pitch;
        }
        m = ((HeroGunState *)hero)->gun_matrix;
        mat3_from_euler_vu0(m, m + 4);
        qzero(m + 3);
        *(f32 *)&m[3] = 1.0f;
        vec_rotate_by_matrix(m + 3, m + 3, m);
        return;
    }
    angle = 0.0f;
    if (ratchet->lock == 0 && (ratchet->camera_mode != 1 || !pad_pressed_within(40, 2, 0, 0))) {
        struct HeroGunCamera *camera = (struct HeroGunCamera *)hero_joint_springs;
        f32 yaw = camera->yaw;
        angle = angle_add(camera->angle, yaw);
    }
    qzero(&v);
    v.unk_08 = angle;
    mat3_from_euler_vu0(matrix, &v);
    {
        vu0_q *m = ((HeroGunState *)hero)->gun_matrix;
        struct Moby *moby;
        matrix_multiply(m, m, matrix);
        moby = ((HeroGunState *)hero)->moby;
        m[0] = *(vu0_q *)&moby->matrix[0];
        m[1] = *(vu0_q *)&moby->matrix[1];
        m[2] = *(vu0_q *)&moby->matrix[2];
        qzero(&((HeroGunState *)hero)->gun_pos);
        *(f32 *)&((HeroGunState *)hero)->gun_pos = 1.0f;
        vec_rotate_by_matrix(&((HeroGunState *)hero)->gun_pos, &((HeroGunState *)hero)->gun_pos, ((HeroGunState *)hero)->gun_matrix);
        ((HeroGunState *)hero)->gun_rot = ((HeroGunState *)hero)->rot;
        if (!((HeroGunState *)hero)->first_person) {
            ((f32 *)&((HeroGunState *)hero)->gun_rot)[2] = angle_add(((f32 *)&((HeroGunState *)hero)->gun_rot)[2], angle);
        }
    }
}
/* localdecomp:end func_L01_004EAB10 */

/* localdecomp:start func_L01_004EAEE8 */
extern void hero_hold_layers_update(void);
extern void hero_gun_update();
extern void hero_extra_layer_update();
/* Runs the hero's per-frame hand work: the arm hold layers, the gun firing update and the extra
   animation layer. */
void hero_hand_update(void) {
    hero_hold_layers_update();
    hero_gun_update();
    hero_extra_layer_update();
}
/* localdecomp:end func_L01_004EAEE8 */

/* localdecomp:start func_L01_004EAF18 */
typedef int s64_4EAF18 __attribute__((mode(DI)));

typedef struct {
    u8 pad0[0x234];
    s32 giant_clank;
    u8 pad238[0x1200 - 0x238];
    u8 *hand_moby;
    u8 pad1204[0x1210 - 0x1204];
    s32 fire_button;
    s32 unk_1214;
    u8 unk_1218;
    u8 pad1219[0x1224 - 0x1219];
    s32 hand_mode;
    s32 item_in_hand;
    u8 pad122C[0x1250 - 0x122C];
    u8 *unk_1250;
    u8 *unk_1254;
    u8 pad1258[0x1274 - 0x1258];
    s32 unk_1274;
    s32 unk_1278;
    u8 pad127C[0x12A0 - 0x127C];
    u8 *unk_12A0;
    u8 pad12A4[0x12C4 - 0x12A4];
    s32 unk_12C4;
    s32 unk_12C8;
    u8 pad12CC[0x12F0 - 0x12CC];
    u8 *back_pack;
    u8 *back_clank;
    u8 pad12F8[0x1314 - 0x12F8];
    s32 back_state;
    s32 back_item;
    u8 pad131C[0x1340 - 0x131C];
    u8 *unk_1340;
    u8 *unk_1344;
    u8 *unk_1348;
    u8 pad134C[0x1364 - 0x134C];
    s32 unk_1364;
    s32 unk_1368;
    u8 pad136C[0x1390 - 0x136C];
    u8 *unk_1390;
    u8 pad1394[0x13B4 - 0x1394];
    s32 unk_13B4;
    s32 unk_13B8;
    u8 pad13BC[0x25C0 - 0x13BC];
    u8 *body_moby;
    u8 pad25C4[0x25EC - 0x25C4];
    u8 hold_type;
    u8 pad25ED[0x25F8 - 0x25ED];
    s32 unk_25F8;
    u8 pad25FC[0x2614 - 0x25FC];
    s32 unk_2614;
    u8 pad2618[0x2620 - 0x2618];
    s32 unk_2620;
    u8 pad2624[0x2884 - 0x2624];
    s16 unk_2884;
} HeroItemSpawnState;

typedef struct {
    u8 pad0[0x24];
    u8 *cls;
    u8 pad28[0x31 - 0x28];
    u8 drawn;
    u16 draw_dist;
    u16 mode;
    u8 pad36[0x38 - 0x36];
    s64_4EAF18 unk_38;
    u8 pad40[0x63 - 0x40];
    u8 b63;
    u8 *update;
    u8 pad68[0x7E - 0x68];
    u8 armor_tint;
} HeroItemSpawnMoby;

typedef struct {
    u8 pad0[6];
    u8 metal;
} ItemMobyClass;

typedef struct {
    u8 pad0[0x10];
    s32 class_a;
    s32 class_b;
    u8 hold;
    u8 pad19[0x8A - 0x19];
    u16 max_ammo;
    u8 padEnd[0xF0 - 0x8C];
} R_4EAF18;

typedef struct {
    u8 pad0[0x30];
    u8 unk_30;
    u8 unk_31;
    u8 pad32[0x40 - 0x32];
    s16 unk_40;
    u8 pad42[0x4C - 0x42];
    s16 unk_4C;
    u8 pad4E[0x78 - 0x4E];
    s32 unk_78;
} PlayerSaveItems;

extern s32 item_ammo[];
extern s32 equipped_gun[2];
extern s32 equipped_suit[2];
extern u8 player_bolts[];
extern u8 D_00142CA5[];
extern u8 wrench_pickup_long_range[];
extern u8 item_owned_1e_us[];
extern u8 hero_has_nanopak[];
typedef struct {
    u8 pad0[0x4590 + DISC_TOC_SHIFT];
    struct {
        s32 cls;
        u8 pad4[0x10];
    } e[48];
} Z_4EAF18;
extern Z_4EAF18 disc_toc[];
typedef struct {
    u8 pad0[0xA0];
    s16 h_a0;
    u8 padA2[0xB0 - 0xA2];
} Q_4EAF18;
extern Q_4EAF18 D_001A6A10[];
extern s32 frame_flip_count;
extern s32 frame_counter;
extern void *moby_spawn(s32, s32);
extern void moby_remove(HeroWalkTurnView *a0);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void fill_words(void *, s32, s32);
extern void gadget_select(s32);
extern void thruster_pack_flame_spawn(s32);
extern s32 skin_get(void);

/*
 * Spawns the mobys of the hand item, the back pack and Clank, the suit, the boots and the four
 * extra slots (open-rac-engine: hero_spawn_item_mobys). The globals `equipped_gun`..4C4C are the
 * equipped gun, boots, suit and back slots; declared as two 2-word arrays so gcc keeps their
 * stores out of delay slots, as retail does.
 */
void hero_spawn_item_mobys(void)
{
    s32 equipped, item, back, hide_armor, i, moby_class;
    HeroItemSpawnMoby *hand_moby, *pack_moby, *clank_moby, *suit_moby, *boot_moby, *second_boot_moby, *item5_moby, *item26_moby, *item32_moby, *item30_moby;

    if (((HeroItemSpawnState *)hero)->hand_moby == 0 && frame_flip_count > ((HeroItemSpawnState *)hero)->unk_1214) {
        if (((HeroItemSpawnState *)hero)->unk_25F8 == 0 || ((HeroItemSpawnState *)hero)->unk_25F8 == ((HeroItemSpawnState *)hero)->unk_2614) {
            item = ((HeroItemSpawnState *)hero)->unk_2614;
            if (item == 0) {
                if (((PlayerSaveItems *)player_bolts)->unk_30 != 0 || (equipped = equipped_gun[0]) == 0) {
                    item = 9;
                } else {
                    item = equipped;
                }
            }
            moby_class = ((R_4EAF18 *)weapon_table_l01)[item_weapon_rows[item]].class_a;
            if (!(moby_class_slots_l01[moby_class] != 0xFF && moby_class_table[moby_class_slots_l01[moby_class]] != 0)) {
                for (i = 0; i < 48; i++) {
                    if (disc_toc[0].e[i].cls == moby_class) {
                        break;
                    }
                }
                if (i == 48) {
                    ((HeroItemSpawnState *)hero)->unk_2614 = 0;
                    ((PlayerSaveItems *)player_bolts)->unk_30 = 1;
                    item = 9;
                    equipped_gun[0] = 0;
                }
            }
            gadget_select(((R_4EAF18 *)weapon_table_l01)[item_weapon_rows[item]].class_a);
            for (i = 0; i < 3; i++) {
                fill_words(&D_001A6A10[i], 0, 0xB0);
                D_001A6A10[i].h_a0 = -1;
            }
            ((HeroItemSpawnState *)hero)->item_in_hand = item;
            hand_moby = moby_spawn(((R_4EAF18 *)weapon_table_l01)[item_weapon_rows[item]].class_a, 0x80);
            if (hand_moby != 0) {
                hand_moby->draw_dist = 0x20;
                hand_moby->drawn = 1;
                hand_moby->unk_38 = *(s64_4EAF18 *)&((struct Moby *)((HeroItemSpawnState *)hero)->body_moby)->light;
                if (hand_moby->cls != 0 && ((ItemMobyClass *)hand_moby->cls)->metal != 0) {
                    hand_moby->b63 = 0x10;
                }
                ((HeroItemSpawnState *)hero)->hand_moby = (u8 *)hand_moby;
                ((HeroItemSpawnState *)hero)->unk_1218 = 0;
                ((HeroItemSpawnState *)hero)->hand_mode = 2;
                if (((R_4EAF18 *)weapon_table_l01)[item_weapon_rows[item]].max_ammo != 0 && item_ammo[item] == 0) {
                    ((HeroItemSpawnState *)hero)->unk_1218 = 0xFF;
                }
                if (item == 9) {
                    ((HeroItemSpawnState *)hero)->fire_button = 0x80;
                    ((HeroItemSpawnState *)hero)->hand_mode = 2;
                    moby_anim_blend(hand_moby, 1, 0, 1);
                } else {
                    ((HeroItemSpawnState *)hero)->fire_button = 0x20;
                }
                ((HeroItemSpawnState *)hero)->hold_type = ((R_4EAF18 *)weapon_table_l01)[item_weapon_rows[((HeroItemSpawnState *)hero)->item_in_hand]].hold;
            }
        }
    }

    if (((HeroItemSpawnState *)hero)->back_pack == 0) {
        back = ((HeroItemSpawnState *)hero)->unk_2620;
        if (back == 0) {
            back = equipped_suit[1];
            if (back == 0 || back == 4) {
                back = ((PlayerSaveItems *)player_bolts)->unk_31 ? 3 : 2;
                if (back != 0) {
                    equipped_suit[1] = back;
                }
            }
        }
        ((HeroItemSpawnState *)hero)->back_item = back;
        pack_moby = moby_spawn(((R_4EAF18 *)weapon_table_l01)[item_weapon_rows[back]].class_a, 0x80);
        if (pack_moby != 0) {
            pack_moby->draw_dist = 0x20;
            pack_moby->drawn = 1;
            pack_moby->unk_38 = *(s64_4EAF18 *)&((struct Moby *)((HeroItemSpawnState *)hero)->body_moby)->light;
            if (pack_moby->cls != 0 && ((ItemMobyClass *)pack_moby->cls)->metal != 0) {
                pack_moby->b63 = 0x10;
            }
            ((HeroItemSpawnState *)hero)->back_state = 2;
            ((HeroItemSpawnState *)hero)->back_pack = (u8 *)pack_moby;
            if (((HeroItemSpawnState *)hero)->unk_2884 != 0) {
                pack_moby->mode |= 0x41;
            }
            if (((HeroItemSpawnState *)hero)->unk_2884 == 0 && ((HeroItemSpawnState *)hero)->back_item == 3) {
                thruster_pack_flame_spawn(0);
                thruster_pack_flame_spawn(1);
            }
        }
    }

    if (((HeroItemSpawnState *)hero)->back_clank == 0) {
        clank_moby = (HeroItemSpawnMoby *)moby_spawn(((R_4EAF18 *)weapon_table_l01)[item_weapon_rows[1]].class_a, 0x80);
        if (clank_moby != 0) {
            clank_moby->draw_dist = 0x20;
            clank_moby->drawn = 1;
            clank_moby->unk_38 = *(s64_4EAF18 *)&((struct Moby *)((HeroItemSpawnState *)hero)->body_moby)->light;
            if (clank_moby->cls != 0 && ((ItemMobyClass *)clank_moby->cls)->metal != 0) {
                clank_moby->b63 = 0x10;
            }
            ((HeroItemSpawnState *)hero)->back_state = 2;
            ((HeroItemSpawnState *)hero)->back_clank = (u8 *)clank_moby;
            if (((HeroItemSpawnState *)hero)->unk_2884 != 0) {
                clank_moby->mode |= 0x41;
            }
        }
    }

    hide_armor = (((PlayerSaveItems *)player_bolts)->unk_40 == 4) || (skin_get() > 0) || (((HeroItemSpawnState *)hero)->giant_clank != 0);
    if (((HeroItemSpawnState *)hero)->unk_12A0 != 0 && hide_armor) {
        moby_remove((HeroWalkTurnView *)((HeroItemSpawnState *)hero)->unk_12A0);
        ((HeroItemSpawnState *)hero)->unk_12A0 = 0;
    }
    if (((HeroItemSpawnState *)hero)->unk_12A0 == 0 && !hide_armor) {
        s32 suit = equipped_suit[0];
        if (suit == 0) {
            suit = 0x17;
        }
        ((HeroItemSpawnState *)hero)->unk_12C8 = suit;
        suit_moby = (HeroItemSpawnMoby *)moby_spawn(((R_4EAF18 *)weapon_table_l01)[item_weapon_rows[suit]].class_a, 0x80);
        if (suit_moby != 0) {
            suit_moby->draw_dist = 0x20;
            suit_moby->drawn = 1;
            suit_moby->unk_38 = *(s64_4EAF18 *)&((struct Moby *)((HeroItemSpawnState *)hero)->body_moby)->light;
            suit_moby->mode |= 2;
            suit_moby->update = 0;
            if (suit_moby->cls != 0 && ((ItemMobyClass *)suit_moby->cls)->metal != 0) {
                suit_moby->b63 = 0x10;
            }
            suit_moby->mode |= 0x800;
            ((HeroItemSpawnState *)hero)->unk_12C4 = 2;
            ((HeroItemSpawnState *)hero)->unk_12A0 = (u8 *)suit_moby;
            suit_moby->armor_tint &= 0x8F;
            if ((u32)(((PlayerSaveItems *)player_bolts)->unk_78 - 1) < 3) {
                suit_moby->armor_tint = (suit_moby->armor_tint & 0x8F) | ((((PlayerSaveItems *)player_bolts)->unk_78 << 4) | -0x80);
            }
        }
    }

    hide_armor = (((PlayerSaveItems *)player_bolts)->unk_40 == 4) || (skin_get() > 0);
    if (hide_armor) {
        if (((HeroItemSpawnState *)hero)->unk_1250 != 0) {
            moby_remove((HeroWalkTurnView *)((HeroItemSpawnState *)hero)->unk_1250);
            ((HeroItemSpawnState *)hero)->unk_1250 = 0;
        }
        if (((HeroItemSpawnState *)hero)->unk_1254 != 0) {
            moby_remove((HeroWalkTurnView *)((HeroItemSpawnState *)hero)->unk_1254);
            ((HeroItemSpawnState *)hero)->unk_1254 = 0;
        }
    }
    if (((HeroItemSpawnState *)hero)->unk_1250 == 0 && !hide_armor) {
        if (frame_counter < 3) {
            ((HeroItemSpawnState *)hero)->unk_1278 = ((PlayerSaveItems *)player_bolts)->unk_4C;
            equipped_gun[1] = ((PlayerSaveItems *)player_bolts)->unk_4C;
        } else {
            ((HeroItemSpawnState *)hero)->unk_1278 = equipped_gun[1];
        }
        if (((HeroItemSpawnState *)hero)->unk_1278 != 0) {
            boot_moby = (HeroItemSpawnMoby *)moby_spawn(((R_4EAF18 *)weapon_table_l01)[item_weapon_rows[((HeroItemSpawnState *)hero)->unk_1278]].class_a, 0x80);
            if (boot_moby != 0) {
                boot_moby->draw_dist = 0x20;
                boot_moby->drawn = 1;
                boot_moby->unk_38 = *(s64_4EAF18 *)&((struct Moby *)((HeroItemSpawnState *)hero)->body_moby)->light;
                boot_moby->update = 0;
                if (boot_moby->cls != 0 && ((ItemMobyClass *)boot_moby->cls)->metal != 0) {
                    boot_moby->b63 = 0x10;
                }
                ((HeroItemSpawnState *)hero)->unk_1250 = (u8 *)boot_moby;
                ((HeroItemSpawnState *)hero)->unk_1274 = 2;
            }
            second_boot_moby = (HeroItemSpawnMoby *)moby_spawn(((R_4EAF18 *)weapon_table_l01)[item_weapon_rows[((HeroItemSpawnState *)hero)->unk_1278]].class_b, 0x80);
            if (second_boot_moby != 0) {
                second_boot_moby->draw_dist = 0x20;
                second_boot_moby->drawn = 1;
                second_boot_moby->unk_38 = *(s64_4EAF18 *)&((struct Moby *)((HeroItemSpawnState *)hero)->body_moby)->light;
                second_boot_moby->update = 0;
                if (second_boot_moby->cls != 0 && ((ItemMobyClass *)second_boot_moby->cls)->metal != 0) {
                    second_boot_moby->b63 = 0x10;
                }
                ((HeroItemSpawnState *)hero)->unk_1254 = (u8 *)second_boot_moby;
                ((HeroItemSpawnState *)hero)->unk_1274 = 2;
            }
        }
    }

    if (((HeroItemSpawnState *)hero)->unk_1340 == 0 && D_00142CA5[0] != 0) {
        item5_moby = (HeroItemSpawnMoby *)moby_spawn(((R_4EAF18 *)weapon_table_l01)[item_weapon_rows[5]].class_a, 0x80);
        ((HeroItemSpawnState *)hero)->unk_1368 = 5;
        if (item5_moby != 0) {
            item5_moby->draw_dist = 0x20;
            item5_moby->drawn = 1;
            item5_moby->unk_38 = *(s64_4EAF18 *)&((struct Moby *)((HeroItemSpawnState *)hero)->body_moby)->light;
            if (item5_moby->cls != 0 && ((ItemMobyClass *)item5_moby->cls)->metal != 0) {
                item5_moby->b63 = 0x10;
            }
            ((HeroItemSpawnState *)hero)->unk_1340 = (u8 *)item5_moby;
            ((HeroItemSpawnState *)hero)->unk_1364 = 2;
        }
    }

    if (((HeroItemSpawnState *)hero)->unk_1344 == 0 && wrench_pickup_long_range[0] != 0) {
        item26_moby = (HeroItemSpawnMoby *)moby_spawn(((R_4EAF18 *)weapon_table_l01)[item_weapon_rows[0x1A]].class_a, 0x80);
        ((HeroItemSpawnState *)hero)->unk_1368 = 0x1A;
        if (item26_moby != 0) {
            item26_moby->draw_dist = 0x20;
            item26_moby->drawn = 1;
            item26_moby->unk_38 = *(s64_4EAF18 *)&((struct Moby *)((HeroItemSpawnState *)hero)->body_moby)->light;
            ((HeroItemSpawnState *)hero)->unk_1344 = (u8 *)item26_moby;
            ((HeroItemSpawnState *)hero)->unk_1364 = 2;
        }
    }

    if (((HeroItemSpawnState *)hero)->unk_1348 == 0 && hero_has_nanopak[0] != 0) {
        item32_moby = (HeroItemSpawnMoby *)moby_spawn(((R_4EAF18 *)weapon_table_l01)[item_weapon_rows[0x20]].class_a, 0x80);
        ((HeroItemSpawnState *)hero)->unk_1368 = 0x20;
        if (item32_moby != 0) {
            item32_moby->draw_dist = 0x20;
            item32_moby->drawn = 1;
            item32_moby->unk_38 = *(s64_4EAF18 *)&((struct Moby *)((HeroItemSpawnState *)hero)->body_moby)->light;
            ((HeroItemSpawnState *)hero)->unk_1348 = (u8 *)item32_moby;
            ((HeroItemSpawnState *)hero)->unk_1364 = 2;
        }
    }

    if (((HeroItemSpawnState *)hero)->unk_1390 == 0 && item_owned_1e_us[0] != 0) {
        item30_moby = (HeroItemSpawnMoby *)moby_spawn(((R_4EAF18 *)weapon_table_l01)[item_weapon_rows[0x1E]].class_a, 0x80);
        ((HeroItemSpawnState *)hero)->unk_13B8 = 0x1E;
        if (item30_moby != 0) {
            item30_moby->draw_dist = 0x20;
            item30_moby->drawn = 1;
            item30_moby->unk_38 = *(s64_4EAF18 *)&((struct Moby *)((HeroItemSpawnState *)hero)->body_moby)->light;
            ((HeroItemSpawnState *)hero)->unk_1390 = (u8 *)item30_moby;
            ((HeroItemSpawnState *)hero)->unk_13B4 = 2;
        }
    }
}
/* localdecomp:end func_L01_004EAF18 */

/* localdecomp:start func_L01_004EB918 */
/* Returns the sum of the absolute differences between the 3x3 parts of two matrices. */
f32 mat3_abs_difference(f32 matrix_a[][4], f32 matrix_b[][4]) {
    s32 i, j;
    f32 sum = 0.0f;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            sum += fabs_asm(matrix_a[i][j] - matrix_b[i][j]);
        }
    }
    return sum;
}
/* localdecomp:end func_L01_004EB918 */

/* localdecomp:start func_L01_004EB978 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ struct HeroRotation row[3];
} HeroHandMatrix;
typedef struct {
    u8 pad0[0x1D8];
    s32 state_timer;
    u8 pad1DC[0x16E0 - 0x1DC];
    HeroHandMatrix history[16];
    u8 pad19E0[0x25C4 - 0x19E0];
    s32 state;
    u8 pad25C8[0x25E9 - 0x25C8];
    u8 firing;
    u8 pad25EA[0x26FC - 0x25EA];
    s32 history_next;
    s32 history_count;
    s32 smoothing;
} HeroHandSmoothing;
/* level data read through $gp: 0x1DBD34 in level 01, elsewhere in some levels (0x1DBC74 in 19) */
__asm__(".extern D_L01_001DBD34_004EB978, 4");
extern s32 D_L01_001DBD34_004EB978;
extern void copy_matrix_rows3(void *, void *);
extern void mat3_normalize_columns(void *);
extern void vec_scale(void *, void *, f32);
extern f32 mat3_abs_difference(f32 a[][4], f32 b[][4]);
extern void matrix_to_angles(struct HeroRotation *, struct HeroRotation *);
/*
 * Keeps the last 16 hand matrices (history_next, history_count) and, when enabled, sets the held
 * object's matrix (self + 0xF0) to the average of the last n (2 to 7, 3 while firing early): each
 * scored by its summed difference from the others, the outliers left out when only one or two
 * stand out.
 */
void hero_hand_smooth(struct Moby *moby, void *matrix, s32 enabled) {
    struct HeroRotation sum[4];
    f32 scores[16]; /* never cleared, as in retail */
    s32 i, j, k, sample_count;
    s32 outlier_count, averaged_count;
    f32 highest_score;

    copy_matrix_rows3(&((HeroHandSmoothing *)hero)->history[((HeroHandSmoothing *)hero)->history_next], matrix);
    mat3_normalize_columns(&((HeroHandSmoothing *)hero)->history[((HeroHandSmoothing *)hero)->history_next]);
    ((HeroHandSmoothing *)hero)->history_next = (((HeroHandSmoothing *)hero)->history_next + 1) % 16;
    ((HeroHandSmoothing *)hero)->history_count++;
    if (((HeroHandSmoothing *)hero)->history_count > 16) {
        ((HeroHandSmoothing *)hero)->history_count = 16;
    }
    if (!enabled) return;
    for (k = 2; k >= 0; k--) qzero(&sum[k]);
    if (((HeroHandSmoothing *)hero)->state == 2) D_L01_001DBD34_004EB978 = 5;
    else D_L01_001DBD34_004EB978 = 7;
    if (((HeroHandSmoothing *)hero)->smoothing < D_L01_001DBD34_004EB978) ((HeroHandSmoothing *)hero)->smoothing++;
    else if (((HeroHandSmoothing *)hero)->smoothing > D_L01_001DBD34_004EB978) ((HeroHandSmoothing *)hero)->smoothing--;
    sample_count = ((HeroHandSmoothing *)hero)->smoothing;
    if (sample_count < 2) sample_count = 2;
    if (((HeroHandSmoothing *)hero)->firing && ((HeroHandSmoothing *)hero)->state_timer < 8 && sample_count > 3) sample_count = 3;
    if (((HeroHandSmoothing *)hero)->history_count < sample_count) return;
    outlier_count = 0;
    for (i = 0; i < sample_count; i++) {
        s32 back = i - 15;
        s32 row = (((HeroHandSmoothing *)hero)->history_next - back) % 16;
        for (j = 0; j < sample_count; j++) {
            if (i != j) {
                s32 back2 = j - 15;
                s32 other = (((HeroHandSmoothing *)hero)->history_next - back2) % 16;
                scores[i] += mat3_abs_difference((f32 (*)[4])&((HeroHandSmoothing *)hero)->history[row], (f32 (*)[4])&((HeroHandSmoothing *)hero)->history[other]);
            }
        }
    }
    highest_score = 0.0f;
    for (i = 0; i < sample_count; i++) if (scores[i] > highest_score) highest_score = scores[i];
    for (i = 0; i < sample_count; i++) if (scores[i] > highest_score * 0.2f) outlier_count++;
    averaged_count = 0;
    for (i = 0; i < sample_count; i++) {
        if (!(scores[i] > highest_score * 0.2f && outlier_count > 0 && outlier_count < 3)) {
            s32 back = i - 15;
            s32 row = (((HeroHandSmoothing *)hero)->history_next - back) % 16;
            averaged_count++;
            for (k = 0; k < 3; k++) {
                vec_add_ab(&sum[k], &sum[k], &((HeroHandSmoothing *)hero)->history[row].row[k]);
            }
        }
    }
    for (k = 0; k < 3; k++) vec_scale(&sum[k], &sum[k], 1.0f / (f32)averaged_count);
    matrix_to_angles(sum, &moby->rotation);
}
/* localdecomp:end func_L01_004EB978 */

/* localdecomp:start func_L01_004EBDA8 */
extern u8 *hero_moby[];
extern s32 game_mode_current;
__asm__(".extern D_L01_001DBD30, 4");
extern s32 D_L01_001DBD30;
extern u8 D_L01_002F44F0[];
extern u8 D_L01_00251480[];
extern u8 hero_prop_pose_buffer_1[];
extern u8 hero_prop_pose_buffer_2[];
extern u8 hero_prop_pose_buffer_3[];
extern u8 D_L01_001DBD60[];
extern u8 D_L01_001DBD70[];
extern u8 D_L01_001DBD88[];
typedef int s64_X __attribute__((mode(DI)));
extern struct HeroAttachMats hero_attach_mats[];
typedef struct H_4EBDA8_row {
    u8 pad_0[0x0C];
    s32 attach;
    u8 pad_10[0x18 - 0x10];
    s32 hold;
    u8 pad_1C[0xF0 - 0x1C];
} H_4EBDA8_row;
typedef struct H_4EBDA8_moby {
    u8 pad_0[0x10];
    vu0_q pos;
    u8 pad_20[0x24 - 0x20];
    s32 moby_class;
    u8 pad_28[0x2C - 0x28];
    f32 scale;
    u8 pad_30[0x34 - 0x30];
    u16 unk_34;
    u8 pad_36[0x40 - 0x36];
    s32 unk_40;
    s32 unk_44;
    u8 pad_48[0x58 - 0x48];
    u8 *unk_58;
    u8 *unk_5C;
    u8 pad_60[0x78 - 0x60];
    s32 unk_78;
    u8 pad_7C[0xC0 - 0x7C];
    u8 pad_C0[0xF0 - 0xC0];
    f32 rot_x;
    f32 rot_y;
    f32 rot_z;
} H_4EBDA8_moby;

extern void moby_anim_advance(u8 *);
extern void moby_update_bounds(u8 *);
extern void refresh_moby_spatial_bounds_from_basis(u8 *);
extern f32 vec_length_xy(void *);
extern f32 fast_sin(f32);
/* retail passes k in a0 to these three (defined above without a parameter) */
extern s32 hero_slot_holds_item_30_004EBDA8(s32) __asm__("func_L01_004E9270");
extern s32 hero_slot_holds_item_23_004EBDA8(s32) __asm__("func_L01_004E9298");
extern s32 hero_slot_holds_hacker_item_004EBDA8(s32) __asm__("func_L01_004E92C0");
extern void moby_joint_matrix(u8 *, s32, void *);
extern void hero_queue_glow_draw(void);
extern void build_pose_frame(void *, void *, s32, s32, s32);
extern void hero_hand_smooth(struct Moby *, void *, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ s32 unk_38;
} HeroFindRailMoby;

typedef struct {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ s32 unk_38;
} HeroFindRailPack;


/* hero_place_item_mobys: puts each item slot's moby on its attach matrix (his joints), and
   the slot's own position and angles from it; the back's Clank and pack are made here.
   Ported from rac2's update_hero_item_mobys_pal (rac2 src/pal/levels/shared/L00_002B0860-cc-g8.c):
   random_range is its function-wide int, the 128-bit copies go through a qcopy helper at rac2's qcopy
   sites (a plain C copy here: retail's lq/sq are scheduled apart), the glow colour has its own local. */
static __inline__ void qcopy_4EBDA8(void *dst, const void *src) {
    *(vu0_q *)dst = *(const vu0_q *)src;
}

/* Puts the mobys of the items that the hero wears or holds on their joints. */
void hero_place_item_mobys(s32 moby_arg)
{
    f32 axis[4];
    vu0_q scratch[4];
    f32 f;
    u8 *ratchet_moby;
    s32 k;
    s32 moby_index;
    s32 mode;
    f32 hundred;
    struct HeroPlaceItemMobysSlot *slot;
    H_4EBDA8_moby *moby;
    s32 joint;
    s32 has_item_30, has_item_23, has_item_13_14_28_29;
    s32 random_range = 100;
    u8 *joint_mtx;
    struct HeroPlaceItemMobysPack *pack;

    ratchet_moby = (u8 *)moby_arg;
    if (ratchet_moby == 0) {
        ratchet_moby = hero_moby[0];
    }
    hundred = 100.0f;
    for (k = 0; k < 7; k++) {
        mode = game_mode_current;
        if (mode == 2 || mode == 6) {
            if (!((k == 2 && (*(HeroFindRailView *)&hero).slot[2].item == 0x17) || k == 1 || k == 5 || k == 4)) {
                continue;
            }
        }
        joint_mtx = (u8 *)hero_attach_mats;
        for (moby_index = 0; moby_index < 3; moby_index++) {
            if (moby_index > 0 && !(k == 1 || k == 3 || k == 4)) {
                break;
            }
            slot = (struct HeroPlaceItemMobysSlot *)((u8 *)&hero + k * 0x50);
            moby = slot->item;
            if (moby_index == 1) {
                moby = slot->unk_1204;
            } else if (moby_index == 2) {
                moby = slot->unk_1208;
            }
            if (moby != 0) {
                *(s64_X *)&((HeroFindRailMoby *)moby)->unk_38 = *(s64_X *)&((struct Moby *)(*(HeroFindRailView *)&hero).moby)->light;
                joint = ((H_4EBDA8_row *)&weapon_table_l01[item_weapon_rows[(*(HeroFindRailView *)&hero).slot[k].item]])->attach;
                if (k == 1 && moby_index == 1) {
                    joint = 3;
                }
                if ((*(HeroFindRailView *)&hero).slot[k].thrown != 0) {
                    qcopy_4EBDA8(&(*(HeroFindRailView *)&hero).slot[k].pos, &(*(HeroFindRailView *)&hero).joint[joint].unk_30);
                    matrix_to_angles((struct HeroRotation *)(struct HeroAttachMats *)(joint * 0x40 + (s32)joint_mtx), (struct HeroRotation *)&(*(HeroFindRailView *)&hero).slot[k].rot);
                    moby_anim_advance((u8 *)moby);
                    moby_update_bounds((u8 *)moby);
                    moby->unk_34 &= ~4;
                } else {
                    qcopy_4EBDA8(&moby->pos, &(*(HeroFindRailView *)&hero).joint[joint].unk_30);
                    if (D_L01_001DBD30 == 0 || ((H_4EBDA8_row *)&weapon_table_l01[item_weapon_rows[(*(HeroFindRailView *)&hero).slot[k].item]])->hold == 0) {
                        if (k == 0) {
                            hero_hand_smooth((u8 *)moby, (struct HeroAttachMats *)(joint * 0x40 + (s32)joint_mtx), 0);
                        }
                        has_item_30 = hero_slot_holds_item_30_004EBDA8(k);
                        has_item_23 = hero_slot_holds_item_23_004EBDA8(k);
                        has_item_13_14_28_29 = hero_slot_holds_hacker_item_004EBDA8(k);
                        if (!has_item_30 && !has_item_23 && !has_item_13_14_28_29) {
                            moby_anim_advance((u8 *)moby);
                        }
                        moby_update_bounds((u8 *)moby);
                        copy_matrix_rows3(moby->pad_C0, (struct HeroAttachMats *)(joint * 0x40 + (s32)joint_mtx));
                        if (!has_item_30 && !has_item_23 && !has_item_13_14_28_29) {
                            mat3_normalize_columns(moby->pad_C0);
                        }
                        axis[0] = 1.0f;
                        axis[1] = 0.0f;
                        axis[2] = 0.0f;
                        vec_rotate_by_matrix(axis, axis, moby->pad_C0);
                        f = vec_length_xy(axis);
                        moby->rot_y = -fast_atan2(f, axis[2]);
                        moby->rot_z = fast_atan2(axis[0], axis[1]);
                        refresh_moby_spatial_bounds_from_basis((u8 *)moby);
                        moby->unk_34 |= 6;
                        if (has_item_30) {
                            build_pose_frame(D_L01_002F44F0, D_L01_00251480, moby->moby_class, 0, (s32)ratchet_moby);
                            moby->unk_44 = 0;
                            moby->unk_40 = 0;
                            moby->unk_58 = D_L01_00251480;
                            moby->unk_5C = D_L01_00251480;
                        } else if (has_item_23) {
                            build_pose_frame(D_L01_001DBD60, hero_prop_pose_buffer_1, moby->moby_class, 0, (s32)ratchet_moby);
                            moby->unk_44 = 0;
                            moby->unk_40 = 0;
                            moby->unk_58 = hero_prop_pose_buffer_1;
                            moby->unk_5C = hero_prop_pose_buffer_1;
                        } else if (has_item_13_14_28_29) {
                            if (moby_index == 0) {
                                build_pose_frame(D_L01_001DBD70, hero_prop_pose_buffer_2, moby->moby_class, 0, (s32)ratchet_moby);
                                moby->unk_58 = hero_prop_pose_buffer_2;
                                moby->unk_5C = hero_prop_pose_buffer_2;
                            } else {
                                build_pose_frame(D_L01_001DBD88, hero_prop_pose_buffer_3, moby->moby_class, 0, (s32)ratchet_moby);
                                moby->unk_58 = hero_prop_pose_buffer_3;
                                moby->unk_5C = hero_prop_pose_buffer_3;
                            }
                            moby->unk_44 = 0;
                            moby->unk_40 = 0;
                        }
                    } else {
                        moby_anim_advance((u8 *)moby);
                        if (D_L01_001DBD30 == 0 || k != 0) {
                            matrix_to_angles((struct HeroRotation *)(struct HeroAttachMats *)(joint * 0x40 + (s32)joint_mtx), (struct HeroRotation *)&((struct Moby *) moby)->rotation);
                        } else {
                            hero_hand_smooth((u8 *)moby, (struct HeroAttachMats *)(joint * 0x40 + (s32)joint_mtx), 1);
                        }
                        moby_update_bounds((u8 *)moby);
                        refresh_moby_spatial_bounds_from_basis((u8 *)moby);
                        moby->unk_34 |= 6;
                    }
                }
            }
            if (k == 3 && moby_index == 1 && moby != 0) {
                if ((*(HeroFindRailView *)&hero).slot[3].pack == 0) {
                    (*(HeroFindRailView *)&hero).slot[3].pack = moby_spawn(0x4B4, 0x80);
                    if ((*(HeroFindRailView *)&hero).slot[3].pack == 0) {
                        continue;
                    }
                    ((H_4EBDA8_moby *)(*(HeroFindRailView *)&hero).slot[3].pack)->unk_78 = (s32)0x801432D7;
                    qcopy_4EBDA8((*(HeroFindRailView *)&hero).slot[3].pack + 0x10, &(*(HeroFindRailView *)&hero).unk_80);
                    qcopy_4EBDA8((*(HeroFindRailView *)&hero).slot[3].pack + 0xF0, &(*(HeroFindRailView *)&hero).unk_90);
                    ((struct HeroPlaceItemMobysPack *)(*(HeroFindRailView *)&hero).slot[3].pack)->unk_32 = 0x40;
                    (*(HeroFindRailView *)&hero).slot[3].pack[0x31] = 1;
                    (*(HeroFindRailView *)&hero).slot[3].pack[0x30] = 0;
                    ((struct HeroPlaceItemMobysPack *)(*(HeroFindRailView *)&hero).slot[3].pack)->unk_34 = 0;
                    ((H_4EBDA8_moby *)(*(HeroFindRailView *)&hero).slot[3].pack)->scale = ((H_4EBDA8_moby *)(*(HeroFindRailView *)&hero).slot[3].pack)->scale * 1.3f;
                    moby_update_bounds((*(HeroFindRailView *)&hero).slot[3].pack);
                    if ((*(HeroFindRailView *)&hero).slot[3].pack == 0) {
                        continue;
                    }
                }
                pack = (struct HeroPlaceItemMobysPack *)(*(HeroFindRailView *)&hero).slot[3].pack;
                if ((*(u8 *)&pack->unk_34 ^ 1) & 1) {
                    moby_joint_matrix((u8 *)moby, 8, scratch);
                    qcopy_4EBDA8(&(*(HeroFindRailView *)&hero).unk_22C0, &scratch[3]);
                    hero_queue_glow_draw();
                    qcopy_4EBDA8(pack->unk_10, &scratch[3]);
                    copy_matrix_rows3(&pack->unk_C0, scratch);
                    moby_update_bounds((u8 *)pack);
                    {
                        f32 s;
                        s32 red, green, blue, color_red, color;
                        s32 rem = frame_counter % random_range;
                    *(s64_X *)&((HeroFindRailPack *)pack)->unk_38 = *(s64_X *)&((struct Moby *)(*(HeroFindRailView *)&hero).moby)->light;
                        s = fast_sin((((f32)rem / hundred) * 2.0f) * 3.14159274f + (-3.14159274f));
                        color_red = (s32)(s * 90.0f);
                        green = (s32)(s * 50.0f);
                        blue = (s32)(s * 10.0f);
                        color = ((blue + 20) << 16) | 0x80000000;
                        red = color_red + 215;
                        if (red > 255)
                            red = 255;
                        pack->unk_34 |= 16;
                        ((H_4EBDA8_moby *)pack)->unk_78 = color | ((green + 50) << 8) | red;
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L01_004EBDA8 */

/* localdecomp:start func_L01_004EC468 */


/* Removes an item slot's mobys, first running the slot moby's update once with the slot state at
   3. frame is stored in the slot so the next spawn waits until then; the hand back moby of slot
   3 is kept. */
void hand_slot_remove(s32 slot, s32 frame) {
    HeroItemSlotMobys *slot_base;
    HeroItemSlotMobys *slot_data;
    HeroWalkTurnView *moby;

    slot_base = (HeroItemSlotMobys *)(hero + slot * 80);
    slot_base->w14 = frame;
    if (slot_base->w24 != 3) {
        moby = slot_base->p0;
        slot_base->w24 = 3;
        if (moby != 0 && moby->unk_20 != 254 && moby->unk_20 != 253 && moby->fn64 != 0) {
            moby->fn64();
        }
    }
    slot_data = (HeroItemSlotMobys *)(hero + slot * 80);
    slot_data->w24 = 0;
    slot_data->w28 = 0;
    if (slot_data->p0 != 0) {
        moby_remove(slot_data->p0);
        slot_data->p0 = 0;
    }
    if (slot_data->p4 != 0 && slot != 3) {
        moby_remove(slot_data->p4);
        slot_data->p4 = 0;
    }
}
/* localdecomp:end func_L01_004EC468 */

/* localdecomp:start func_L01_004EC540 */
/*
 * For items 19, 39, 63 and 151, sets the halfword at hero +0x287C to 3 and the one to 58, which
 * makes the extra animation layer play for a while.
 */
void hero_item_layer_trigger(s32 item) {
    struct Hero *ratchet;
    switch (item) {
    case 0x13:
    case 0x27:
    case 0x3F:
    case 0x97:
        ratchet = (struct Hero *)hero;
        ratchet->unk_287C = 3;
        ratchet->unk_1FC = 0x3A;
        break;
    }
}
/* localdecomp:end func_L01_004EC540 */

/* localdecomp:start func_L01_004EC598 */
extern s32 hero_move_to_status(void);
/*
 * Returns 1 when item 30 may be switched on: no scripted hero move is running, body kind is 0, the
 * state type is 0, 1, 2 or 4, and +0x368 and +0x1476 are clear.
 */
s32 hero_can_enable_item_30(void) {
    struct Hero *ratchet;
    u32 state_type;
    if (hero_move_to_status() != 0) {
        return 0;
    }
    ratchet = (struct Hero *)hero;
    if (ratchet->body_kind != 0) {
        return 0;
    }
    state_type = (u32)(ratchet)->state_type;
    if (state_type < 3 || state_type == 4) {
        if (ratchet->gravity_boots_on != 0) {
            return 0;
        }
        return ratchet->in_puddle == 0;
    }
    return 0;
}
/* localdecomp:end func_L01_004EC598 */

/* localdecomp:start func_L01_004EC600 */
extern u8 item_flags[];
extern u8 gravity_boots_owned[];
extern s32 hero_hand_blocks_firing(void);
extern s32 hero_camera_allowed(void);
extern s32 hero_can_enable_item_30(void);
extern void hero_item_layer_trigger(s32 a0);
extern s32 timer_tick_byte(void *);
extern s32 gadget_is_ready(s32);
extern void gadget_prefetch(s32);
extern void shield_charger_fire(s32);

/* One of the hero's seven item slots (0 the hand, 1..6 the back, suit, boots and others) */
typedef struct {
    u8 *moby;
    u8 *back_moby;
    u8 pad8[0x19 - 0x8];
    u8 unk_19;
    u8 unk_1A;
    u8 pad1B;
    u8 unk_1C;
    u8 unk_1D;
    u8 pad1E[2];
    s32 held_frames;
    s32 hand_mode;
    s32 item;
    u8 pad2C[0x50 - 0x2C];
} HeroEquipSlot;
/* The hero's block seen from slot i's own place, `hero` + i * 0x50 */
typedef struct {
    u8 pad0[0x1200];
    u8 *moby;
    u8 *back_moby;
    u8 pad1208[0x1219 - 0x1208];
    u8 b19;
    u8 b1A;
    u8 pad121B;
    u8 b1C;
    u8 b1D;
    u8 pad121E[2];
    s32 held_frames;
    s32 hand_mode;
    s32 item;
} HS_4EC600;
typedef struct {
    u8 pad0[0x368];
    s16 unk_368;
    u8 pad36A[0x69C - 0x36A];
    s32 found_zip;
    u8 pad6A0[0xE70 - 0x6A0];
    u8 *hold_layer[2];
    u8 padE78[0x1180 - 0xE78];
    s32 idle_timer;
    u8 pad1184[0x1200 - 0x1184];
    HeroEquipSlot slot[7];
    u8 pad1430[0x1479 - 0x1430];
    u8 walk_slow_flag;
    u8 pad147A[0x1660 - 0x147A];
    f32 look_cam_range;
    u8 pad1664[0x25C4 - 0x1664];
    s32 state;
    u8 pad25C8[4];
    s32 state_type;
    u8 pad25D0[0x25E6 - 0x25D0];
    u8 wrench_request;
    u8 gun_request;
    u8 unk_25E8;
    u8 firing;
    u8 pad25EA[2];
    u8 hold_type;
    u8 no_firing;
    u8 pad25EE[0x25F8 - 0x25EE];
    s32 request[7];
    s32 item[7];
    s32 remembered[7];
    s32 restore[7];
    s32 pending_gadget;
    u8 pad266C[0x2878 - 0x266C];
    u8 unk_2878;
    u8 pad2879[0x2888 - 0x2879];
    s16 unk_2888;
    s16 unk_288A;
    s16 guise_timer;
    u8 pad288E[0x28C9 - 0x288E];
    u8 unk_28C9;
    u8 unk_28CA;
} HeroItemSwitchState;
typedef struct {
    u8 pad0;
    u8 level;
    u8 pad2[0x10 - 0x2];
    s32 gadget;
    u8 pad14[0x18 - 0x14];
    s32 hold_type;
    u8 pad1C[0x20 - 0x1C];
    s32 unk_20;
    u8 pad24[0xF0 - 0x24];
} Row;

typedef struct {
    /* 0x00 */ u8 pad_00[0x34];
    /* 0x34 */ s32 unk_34;
} HeroItemSwitchStateHoldLayer;


/*
 * Brings out the item asked for in slot `slot`: Square the wrench, Circle the equipped gun, L2+R2
 * with the wrench out the gun when its lock-on mod is set; then the requests, the slot's change
 * and the per-gun camera range.
 */
void hero_item_switch(s32 slot)
{
    s32 changed;
    s32 locked;
    s32 forced;
    s32 remembered_item;
    s32 wanted;
    s32 clank_or_skin;
    s32 held;
    unsigned long flag_bits;

    if (slot == 0) {
        if (((HeroItemSwitchState *)hero)->unk_25E8 != 0 && ((HeroItemSwitchState *)hero)->slot[0].item != 9) {
            ((HeroItemSwitchState *)hero)->gun_request = 0;
            ((HeroItemSwitchState *)hero)->wrench_request = 1;
        }
    }
    if (slot == 0) {
        if (((HeroItemSwitchState *)hero)->unk_25E8 != 0 && ((HeroItemSwitchState *)hero)->slot[0].item == 9) {
            if (((HeroItemSwitchState *)hero)->state == 0xB0) {
                ((HeroItemSwitchState *)hero)->request[0] = 0;
            }
            if (((HeroItemSwitchState *)hero)->request[0] == 0x16) {
                shield_charger_fire(((Row *)weapon_table_l01)[item_weapon_rows[0x16]].level);
                ((HeroItemSwitchState *)hero)->request[0] = 0;
            }
        }
    }
    if (((HeroItemSwitchState *)hero)->no_firing != 0 && slot == 0
        && (((HeroItemSwitchState *)hero)->wrench_request == 0 || ((HeroItemSwitchState *)hero)->slot[0].item == 9)) {
        ((HeroItemSwitchState *)hero)->wrench_request = 0;
    } else if (((HeroItemSwitchState *)hero)->unk_28C9 != 0 && slot == 0
        && (((HeroItemSwitchState *)hero)->wrench_request == 0 || ((HeroItemSwitchState *)hero)->slot[0].item == 9)) {
        ((HeroItemSwitchState *)hero)->wrench_request = 0;
    } else {
        changed = 0;
        /* Square: the wrench */
        if (pad_pressed_within(0x80, 3, 0, 0) != 0 || ((HeroItemSwitchState *)hero)->wrench_request != 0) {
            if (slot == 0 && ((HeroItemSwitchState *)hero)->slot[0].item != 9 && ((HeroItemSwitchState *)hero)->unk_28CA == 0) {
                if (((HeroItemSwitchState *)hero)->wrench_request != 0) {
                    s32 gun = ((HeroItemSwitchState *)hero)->slot[0].item;

                    if (gun != 0 && gun != 0x1E && gun != 0x16) {
                        ((HeroItemSwitchState *)hero)->remembered[0] = gun;
                    }
                }
                ((HeroItemSwitchState *)hero)->item[slot] = 9;
                changed = 1;
            }
        }
        ((HeroItemSwitchState *)hero)->unk_28CA = 0;
        if (((HeroItemSwitchState *)hero)->gun_request != 0) {
            s32 gun = ((HeroItemSwitchState *)hero)->slot[0].item;

            if (gun != 0xB && ((HeroItemSwitchState *)hero)->item[0] != 0xB) {
                if (gun != 0) {
                    ((HeroItemSwitchState *)hero)->remembered[0] = gun;
                }
                ((HeroItemSwitchState *)hero)->item[0] = 0xB;
                changed = 1;
            }
        }
        if (((HeroItemSwitchState *)hero)->item[slot] == 9 && changed != 0 && ((HeroItemSwitchState *)hero)->found_zip != 0
            && ((HeroItemSwitchState *)hero)->slot[0].item != 0 && ((HeroItemSwitchState *)hero)->slot[0].item != 9) {
            ((HeroItemSwitchState *)hero)->remembered[0] = ((HeroItemSwitchState *)hero)->slot[0].item;
        }
        /* Circle (or R1): the equipped gun; L2+R2 with the lock-on mod */
        if (slot == 0) {
            locked = 0;
            if (((HeroItemSwitchState *)hero)->slot[0].item == 9 && equipped_gun[0] != 0
                && (((flag_bits = item_flags[equipped_gun[0]]) >> 5) & 1) == 1
                && (((struct Pad *)hero_pad)->held & 3) == 3) {
                if ((((struct Pad *)hero_pad)->pressed & 3) != 0) {
                    locked = 1;
                }
            }
            if ((((struct Pad *)hero_pad)->pressed & 0x20) != 0
                || ((((struct Pad *)hero_pad)->pressed & 8) != 0 && hero_camera_allowed() != 0) || locked != 0) {
                if (((HeroItemSwitchState *)hero)->unk_25E8 == 0 && ((HeroItemSwitchState *)hero)->gun_request == 0
                    && ((HeroItemSwitchState *)hero)->slot[0].item != equipped_gun[slot] && equipped_gun[slot] != 0) {
                    changed = 1;
                    ((HeroItemSwitchState *)hero)->item[slot] = equipped_gun[slot];
                }
            }
        }
        clank_or_skin = 0;
        if (((HeroItemSwitchView *)player_bolts)->unk_40 == 4 || skin_get() > 0) {
            clank_or_skin = 1;
        }
        if (slot == 1 && clank_or_skin == 0) {
            if (((HeroItemSwitchState *)hero)->state_type == 0xF && D_00142CAE[0] != 0
                && (equipped_gun[1] != 0xE || ((HS_4EC600 *)(hero + slot * 0x50))->item == 0)) {
                ((HeroItemSwitchState *)hero)->request[1] = 0xE;
                if (((HS_4EC600 *)(hero + slot * 0x50))->item == 0) {
                    ((HeroItemSwitchState *)hero)->remembered[slot] = 0xCC;
                } else {
                    ((HeroItemSwitchState *)hero)->remembered[slot] = ((HS_4EC600 *)(hero + slot * 0x50))->item;
                }
            }
            if (((HeroItemSwitchState *)hero)->walk_slow_flag != 0 && gravity_boots_owned[0] != 0
                && (equipped_gun[1] != 0xD || ((HS_4EC600 *)(hero + slot * 0x50))->item == 0)) {
                ((HeroItemSwitchState *)hero)->request[1] = 0xD;
                if (((HS_4EC600 *)(hero + slot * 0x50))->item != 0) {
                    ((HeroItemSwitchState *)hero)->remembered[slot] = ((HS_4EC600 *)(hero + slot * 0x50))->item;
                } else {
                    ((HeroItemSwitchState *)hero)->remembered[slot] = 0xCC;
                }
            }
        }
        if (slot == 2) {
            struct Moby *moby = ((HeroItemSwitchState *)hero)->slot[2].moby;

            if (moby != 0) {
                if (((HeroItemSwitchState *)hero)->state_type == 0x11 || ((HeroItemSwitchState *)hero)->state == 0x78
                    || ((HeroItemSwitchState *)hero)->state == 0x6C || ((HeroItemSwitchState *)hero)->state == 0x84
                    || ((HeroItemSwitchState *)hero)->unk_2878 != 0) {
                    ((struct Moby *)((HS_4EC600 *)(hero + slot * 0x50))->moby)->bangles = 1;
                } else {
                    moby->bangles = 0;
                }
            }
        }
        forced = 0;
        if (slot == 3) {
            if (hero_hand_blocks_firing() != 0 || ((HeroItemSwitchState *)hero)->state == 0x12) {
                if (equipped_suit[1] != 4 && ((HeroItemSwitchState *)hero)->slot[3].item != 4) {
                    ((HeroItemSwitchState *)hero)->remembered[3] = ((HeroItemSwitchState *)hero)->slot[3].item;
                    forced = 1;
                    ((HeroItemSwitchState *)hero)->request[3] = 4;
                }
            } else if (((HeroItemSwitchState *)hero)->slot[3].item == 4 && ((HeroItemSwitchState *)hero)->remembered[3] != 0) {
                ((HeroItemSwitchState *)hero)->restore[3] = 1;
            }
            if (((HeroItemSwitchState *)hero)->state == 8 && equipped_gun[slot] == 4) {
                if (((HeroItemSwitchView *)player_bolts)->unk_31 != 0) {
                    ((HeroItemSwitchState *)hero)->request[slot] = 3;
                } else {
                    ((HeroItemSwitchState *)hero)->request[slot] = 2;
                }
            }
        }
        /* Put back the remembered item */
        if (((HeroItemSwitchState *)hero)->restore[slot] != 0) {
            ((HeroItemSwitchState *)hero)->restore[slot] = 0;
            remembered_item = ((HeroItemSwitchState *)hero)->remembered[slot];
            if (remembered_item != 0 && remembered_item != ((HS_4EC600 *)(hero + slot * 0x50))->item) {
                s32 item = remembered_item;

                if (remembered_item == 0xCC) {
                    item = 0;
                }

                if (remembered_item != 9) {
                    equipped_gun[slot] = item;
                }
                ((HeroItemSwitchState *)hero)->item[slot] = item;
                ((HeroItemSwitchState *)hero)->remembered[slot] = 0;
                if (slot == 0) {
                    ((Row *)weapon_table_l01)[item_weapon_rows[((HeroItemSwitchState *)hero)->item[0]]].unk_20 = 0x20;
                }
                changed = 1;
            }
        }
        if (((HeroItemSwitchState *)hero)->request[slot] == 0x1E) {
            if (hero_can_enable_item_30() != 0) {
                if (((HeroItemSwitchState *)hero)->guise_timer == 0) {
                    ((HeroItemSwitchState *)hero)->unk_2888 = 1;
                    ((HeroItemSwitchState *)hero)->guise_timer = 0x12;
                    ((HeroItemSwitchState *)hero)->unk_288A = 1;
                }
                changed = 1;
            }
            ((HeroItemSwitchState *)hero)->request[slot] = 0;
        }
        if (((HeroItemSwitchState *)hero)->request[slot] == 0x16) {
            shield_charger_fire(((Row *)weapon_table_l01)[item_weapon_rows[0x16]].level);
            ((HeroItemSwitchState *)hero)->request[slot] = 0;
        }
        if (((HeroItemSwitchState *)hero)->request[slot] != 0) {
            if (((HeroItemSwitchState *)hero)->request[slot] != ((HeroItemSwitchState *)hero)->item[slot]) {
                if (slot == 1
                    && (((HeroItemSwitchState *)hero)->unk_368 == 0 || ((HeroItemSwitchState *)hero)->request[1] == 0xD)
                    && ((HeroItemSwitchState *)hero)->remembered[1] == 0) {
                    ((HeroItemSwitchView *)player_bolts)->unk_4C = ((HeroItemSwitchState *)hero)->request[1];
                    if (((HeroItemSwitchView *)player_bolts)->unk_4C == 0xCC) {
                        ((HeroItemSwitchView *)player_bolts)->unk_4C = 0;
                    }
                }
                wanted = ((HeroItemSwitchState *)hero)->request[slot];
                if (wanted == 0xCC) {
                    ((HeroItemSwitchState *)hero)->item[slot] = 0;
                    equipped_gun[slot] = 0;
                } else {
                    ((HeroItemSwitchState *)hero)->item[slot] = wanted;
                    if (forced == 0 || wanted != 4) {
                        equipped_gun[slot] = wanted;
                    }
                    if (slot == 0) {
                        ((Row *)weapon_table_l01)[item_weapon_rows[((HeroItemSwitchState *)hero)->item[0]]].unk_20 = 0x20;
                    }
                }
                changed = 1;
            } else {
                ((HeroItemSwitchState *)hero)->request[slot] = 0;
            }
        }
        if (((HS_4EC600 *)(hero + slot * 0x50))->b1C == 2) {
            changed = 0;
        }
        if (((HS_4EC600 *)(hero + slot * 0x50))->b1C == 1 && ((HS_4EC600 *)(hero + slot * 0x50))->b19 == 0) {
            ((HS_4EC600 *)(hero + slot * 0x50))->b19 = ((HS_4EC600 *)(hero + slot * 0x50))->b1D;
        }
        if (timer_tick_byte(&((HS_4EC600 *)(hero + slot * 0x50))->b19) == 0) {
            changed = 0;
        }
        /* A gadget waits until its class has streamed in */
        if (slot == 0) {
            if (changed != 0) {
                ((HeroItemSwitchState *)hero)->pending_gadget = ((HeroItemSwitchState *)hero)->item[slot];
                changed = 0;
            }
            if (((HeroItemSwitchState *)hero)->pending_gadget != 0) {
                s32 gadget = ((Row *)weapon_table_l01)[item_weapon_rows[((HeroItemSwitchState *)hero)->pending_gadget]].gadget;

                if (gadget_is_ready(gadget) == 0) {
                    gadget_prefetch(gadget);
                } else {
                    changed = 1;
                    ((HeroItemSwitchState *)hero)->item[slot] = ((HeroItemSwitchState *)hero)->pending_gadget;
                    ((HeroItemSwitchState *)hero)->pending_gadget = 0;
                }
            }
        }
        if (changed != 0) {
            ((HS_4EC600 *)(hero + slot * 0x50))->held_frames = 3;
            hero_glance_reset();
            ((HeroItemSwitchState *)hero)->idle_timer = rand_int(0x2A, 0x4B);
            hero_item_layer_trigger(((HeroItemSwitchState *)hero)->item[slot]);
            if (((HeroItemSwitchState *)hero)->firing != 0) {
                hero_fire_stop();
            }
            if (slot == 0) {
                if (((HeroItemSwitchState *)hero)->item[0] == 9) {
                    ((HeroItemSwitchView *)player_bolts)->wrench_out = 1;
                } else {
                    ((HeroItemSwitchView *)player_bolts)->wrench_out = 0;
                    switch (((HeroItemSwitchState *)hero)->item[0]) {
                    case 0x6F:
                        ((HeroItemSwitchState *)hero)->look_cam_range = 120.0f;
                        break;
                    case 0x2F:
                        ((HeroItemSwitchState *)hero)->look_cam_range = 33.0f;
                        break;
                    case 0x27:
                        ((HeroItemSwitchState *)hero)->look_cam_range = 20.0f;
                        break;
                    case 0x37:
                        ((HeroItemSwitchState *)hero)->look_cam_range = 20.0f;
                        break;
                    case 0x3F:
                        ((HeroItemSwitchState *)hero)->look_cam_range = 80.0f;
                        break;
                    case 0x4F:
                        ((HeroItemSwitchState *)hero)->look_cam_range = 80.0f;
                        break;
                    case 0x87:
                        ((HeroItemSwitchState *)hero)->look_cam_range = 40.0f;
                        break;
                    case 0x97:
                        ((HeroItemSwitchState *)hero)->look_cam_range = 60.0f;
                        break;
                    default:
                        ((HeroItemSwitchState *)hero)->look_cam_range = 60.0f;
                        break;
                    }
                }
            }
            if (slot == 3) {
                if (((HeroItemSwitchState *)hero)->slot[3].item == 3) {
                    ((HeroItemSwitchView *)player_bolts)->unk_31 = 1;
                } else {
                    ((HeroItemSwitchView *)player_bolts)->unk_31 = 0;
                }
            }
            ((HS_4EC600 *)(hero + slot * 0x50))->b1A = 0;
            ((HeroItemSwitchState *)hero)->request[slot] = 0;
            ((HeroItemSwitchState *)hero)->wrench_request = 0;
            ((HeroItemSwitchState *)hero)->gun_request = 0;
            held = ((HeroItemSwitchState *)hero)->item[slot];
            if (slot == 0
                && ((Row *)weapon_table_l01)[item_weapon_rows[held]].hold_type
                       != ((HeroItemSwitchState *)hero)->hold_type) {
                if (((HeroItemSwitchState *)hero)->hold_layer[0] != 0) {
                    ((HeroItemSwitchStateHoldLayer *)((HeroItemSwitchState *)hero)->hold_layer[0])->unk_34 = 1;
                }
                if (((HeroItemSwitchState *)hero)->hold_layer[1] != 0) {
                    ((HeroItemSwitchStateHoldLayer *)((HeroItemSwitchState *)hero)->hold_layer[1])->unk_34 = 1;
                }
            }
            if (((HS_4EC600 *)(hero + slot * 0x50))->moby != 0
                && ((u8 *)((struct Moby *)((HS_4EC600 *)(hero + slot * 0x50))->moby)->pclass)[0xC] >= 3) {
                moby_anim_blend(((HS_4EC600 *)(hero + slot * 0x50))->moby, 2, 0, 2);
            }
            if (((HS_4EC600 *)(hero + slot * 0x50))->back_moby != 0 && slot != 3
                && ((u8 *)((struct Moby *)((HS_4EC600 *)(hero + slot * 0x50))->back_moby)->pclass)[0xC] >= 3) {
                moby_anim_blend(((HS_4EC600 *)(hero + slot * 0x50))->back_moby, 2, 0, 2);
            }
            ((HS_4EC600 *)(hero + slot * 0x50))->hand_mode = 3;
        }
        if (slot == 2 && equipped_suit[0] == 0 && ((HeroItemSwitchState *)hero)->slot[2].moby == 0) {
            ((HeroItemSwitchState *)hero)->request[2] = 0x17;
        }
    }
}
/* localdecomp:end func_L01_004EC600 */

/* localdecomp:start func_L01_004ED188 */
extern void hero_item_switch(s32);
extern void hand_slot_remove(s32, s32);

/* Updates the seven item slots. A slot in place runs hero_item_switch and starts its sequence
   blend; a leaving slot is removed (at once for the hand and slot 1). Each moby's own update is
   then called, except for slot 6. */
void hand_slots_update(void)
{
    int i;

    for (i = 0; i < 7; i++) {
        u8 *ratchet = hero;
        struct HandSlotsSlotData *slot_data = ratchet + i * 80;
        struct Moby *moby = slot_data->obj;
        void (*callback)(u8 *);

        if (moby != 0) {
            switch (slot_data->unk_1224) {
            case 2:
                ++slot_data->unk_1220;
                hero_item_switch(i);
                if ((moby->anim_flags & 2) && moby->cur_seq == 0
                    && moby->pclass->seq_count >= 2)
                    moby_anim_blend(moby, 1, 0, 2);
                break;
            case 3:
                ++slot_data->unk_121B;
                if ((moby->anim_flags & 2) || i == 1 || i == 0)
                    hand_slot_remove(i, frame_flip_count + 2);
                break;
            }
            {
                struct HandSlotsHeroAgain *hero_again = hero;

                if (hero_again->unk_16B0 == 2 && i == 0
                    && hero_again->unk_1228 != 9)
                    continue;
            }
            if (moby != 0 && moby->state != 254 && moby->state != 253 && i != 6) {
                callback = moby->update;
                if (callback != 0)
                    callback(moby);
            }
        } else {
            hero_item_switch(i);
        }
    }
}
/* localdecomp:end func_L01_004ED188 */

/* localdecomp:start func_L01_004ED328 */

extern void hero_spawn_item_mobys(void);
extern void hero_place_item_mobys(s32);
extern void hero_item_colors_update(void);
extern void hero_hand_item_glow(void);
extern void hand_slots_update(void);

/* Sets the hand's request and no-firing flags from the hero's state, then spawns, places and
   updates the item mobys. */
void hero_items_frame(void) {
    if (hero_hand_blocks_firing() != 0 || ((struct Hero *)&hero)[0].state == 176) {
        ((struct Hero *)&hero)[0].item_select_blocked = 1;
        ((struct Hero *)&hero)[0].no_firing = 1;
    }
    if (hero_hand_blocks_firing() != 0 || ((struct Hero *)&hero)[0].state == 49 || ((struct Hero *)&hero)[0].state_type == 3 ||
        ((struct Hero *)&hero)[0].state == 18 || ((struct Hero *)&hero)[0].state == 135 ||
        ((struct Hero *)&hero)[0].state == 176) {
        ((struct Hero *)&hero)[0].unk_25EF = 1;
    } else {
        ((struct Hero *)&hero)[0].unk_25EF = 0;
    }
    hero_spawn_item_mobys();
    hero_place_item_mobys(((struct Hero *)&hero)[0].body_moby);
    hero_item_colors_update();
    hero_hand_item_glow();
    hand_slots_update();
}
/* localdecomp:end func_L01_004ED328 */

/* localdecomp:start func_L01_004ED3F8 */
extern s32 level_current;
extern s32 clank_texture_state;
__asm__(".extern D_L01_001DBD58, 4");
extern f32 hero_look_eye_height_body2;
extern void clear_moby_transform_history(void *);
extern void set_hero_item_moby_flag_bit0(s32);
extern void moby_env_transition_apply(void *);
extern void hero_scale_update(void);
extern void clank_texture_load(s32);
extern void hero_anim_cut(s32, s32);
extern void front_hud_widget_set(s32, s32, void *, void *, void *, s32, s32);
extern void clank_ring_init(void);
extern void clank_ring_update(void);
extern void clank_ring_draw(void);
extern void hero_restore_character_004ED3F8(s32);
extern void hero_sounds_stop(void);
extern void hero_joint_springs_reset(void);
extern void hero_body_size_update(s32);
extern void hero_clear_queued_sequence(void);
extern void hud_run_slot_callback(s32);
extern void hero_change_state(s32, s32);

/* The hero's block at `hero`, as far as hero_set_character uses it (hero.h has the rest) */
typedef struct HeroCharacterState {
    u8 pad_0[0xBF4];
    u8 *body_set;
    u8 *hero_moby_c18;             /* 0xBF8: the hero's moby */
    u8 pad_BFC[4];
    f32 anim_rate;                 /* 0xC00 */
    f32 anim_key_rate;             /* 0xC04 */
    u8 pad_C08[0x16CC - 0xC08];
    f32 look_eye_height;           /* 0x16CC */
    u8 pad_16D0[0x1A50 - 0x16D0];
    s32 unk_1A50;
    u8 pad_1A54[0x1A58 - 0x1A54];
    s32 unk_1A58;
    u8 pad_1A5C[0x1B90 - 0x1A5C];
    u8 blk_1B90[0x1CE0 - 0x1B90];  /* passed as an address */
    u8 blk_1CE0[0x25C0 - 0x1CE0];  /* passed as an address */
    u8 *body_moby;                 /* 0x25C0 */
    s32 state;                     /* 0x25C4 */
    u8 pad_25C8[0x25E4 - 0x25C8];
    u8 critter_mode;               /* 0x25E4: 1 while he plays Clank */
    u8 look_cam_ready;
    u8 unk_25E6;
    u8 pad_25E7[0x2850 - 0x25E7];
    s32 health;                    /* 0x2850 */
    s32 health_clank;
    u16 health_ratchet;
} HeroCharacterState;

/*
 * Makes the hero play Ratchet (0) or Clank (1): critter mode, the moby, the look height and the
 * animation rates.
 */
void hero_set_character(s32 character, s32 new_state, struct Moby *moby) {
    HeroCharacterState *ratchet = (HeroCharacterState *)&hero;
    u16 flags;
    s32 health;
    u16 ratchet_health;

    if (ratchet->critter_mode == character) {
        return;
    }
    if (ratchet->critter_mode != 0) {
        hero_restore_character_004ED3F8(0);
    }
    flags = moby->mode_flags & 0xFFBE;
    moby->mode_flags = flags;
    hero_fire_stop();
    ratchet->unk_25E6 = 1;
    hand_slots_update();
    ratchet->body_moby = ratchet->hero_moby_c18;
    clear_moby_transform_history(ratchet->blk_1B90);
    clear_moby_transform_history(ratchet->blk_1CE0);
    ((struct Moby *)ratchet->body_moby)->ray_coll = -1;
    set_hero_item_moby_flag_bit0(1);
    hero_sounds_stop();
    hero_joint_springs_reset();
    ratchet->critter_mode = character;
    ratchet->body_set = moby;
    ratchet->body_moby = moby;
    if ((u8)character == 2) {
        ratchet->look_eye_height = hero_look_eye_height_body2;
    }
    if (ratchet->critter_mode == 1) {
        ratchet->look_eye_height = 1.1f;
        if ((u32)((struct Pad *)hero_pad)->held & 0x10) {
            front_hud_widget_set(0x23, 0, clank_ring_init, clank_ring_update, clank_ring_draw, 0, 0);
            hud_run_slot_callback(3);
        }
    }
    ratchet = (HeroCharacterState *)&hero;
    hero_body_size_update(1);
    ((struct Moby *)ratchet->body_moby)->mode_flags |= 6;
    ratchet->anim_rate = 1.0f;
    ratchet->anim_key_rate = 1.0f;
    hero_clear_queued_sequence();
    moby_env_transition_apply(ratchet->body_moby);
    hero_scale_update();
    if (character == 1) {
        ratchet_health = *(u16 *)&ratchet->health;
        health = ratchet->health_clank;
        ratchet->health_ratchet = ratchet_health;
        ratchet->health = health;
        if (health >= 5) {
            ratchet->health = 4;
        }
        ratchet->unk_1A50 = 0;
        ratchet->unk_1A58 = 0;
        if (level_current == 0x17 && clank_texture_state != character) {
            clank_texture_load(1);
        }
        hero_anim_cut(0x14, 0);
    }
    hero_change_state(new_state, 2);
}
/* localdecomp:end func_L01_004ED3F8 */

/* localdecomp:start func_L01_004ED5F8 */
#include "vu0.h"
/* Stops the hero: zeroes his speeds and velocity vectors. */
void hero_stop_motion(void) {
    extern void hero_clear_speed(void);
    extern u8 hero_velocity[];
    u8 *motion = hero_velocity;
    struct HeroStopMotionRatchet *ratchet;
    qzero(motion);
    hero_clear_speed();
    ratchet=motion-0x110;
    qzero(motion-0x20);
    qzero(motion);
    qzero(motion+0x10);
    qzero(motion+0x20);
    qzero(motion+0x50);
    qzero(motion-0x70);
    qzero(motion-0x10);
    ratchet->unk_1A4=0;
    ratchet->unk_178=0;
    ratchet->unk_170=0;
}
/* localdecomp:end func_L01_004ED5F8 */

/* localdecomp:start func_L01_004ED658 */


extern u8 quick_select_ring_init[];
extern u8 quick_select_ring_update[];
extern u8 quick_select_ring_draw[];
extern u8 hero_pose_buffer[];
extern u8 hero_next_pose_buffer[8];
extern s32 moby_anim_frame(struct Moby *, s32, s32, void *);

/* Turns the hero back into Ratchet's normal body: removes Clank's parts and restores Ratchet's
   health when the body was Clank, removes the extra mobys, and puts Ratchet's moby and animation
   back. */
void hero_restore_character(void) {
    struct Moby *moby;

    if (((struct Hero *)&hero)->body_kind == 1) {
        ((struct Hero *)&hero)->health_clank = ((struct Hero *)&hero)->health;
        ((struct Hero *)&hero)->health = ((struct Hero *)&hero)->health_ratchet;
        if (((struct Hero *)&hero)->unk_1A20) {
            ((void (*)(struct Moby *))moby_remove)(((struct Hero *)&hero)->unk_1A20);
            ((struct Hero *)&hero)->unk_1A20 = 0;
        }
        if (((struct Hero *)&hero)->unk_1A24) {
            ((void (*)(struct Moby *))moby_remove)(((struct Hero *)&hero)->unk_1A24);
            ((struct Hero *)&hero)->unk_1A24 = 0;
        }
        if (((struct Hero *)&hero)->charge_shot_moby) {
            ((void (*)(struct Moby *))moby_remove)(((struct Hero *)&hero)->charge_shot_moby);
            ((struct Hero *)&hero)->charge_shot_moby = 0;
        }
        if (((struct Hero *)&hero)->unk_1A58) {
            ((void (*)(struct Moby *))moby_remove)(((struct Hero *)&hero)->unk_1A58);
            ((struct Hero *)&hero)->unk_1A58 = 0;
        }
        if (((struct Hero *)&hero)->unk_1A10) {
            moby_anim_layer_free(((struct Hero *)&hero)->body_moby, &((struct Hero *)&hero)->unk_1A10);
        }
    }
    hero_joint_springs_reset();
    ((struct Hero *)&hero)->body_kind = 0;
    front_hud_widget_set(35, 0, quick_select_ring_init, quick_select_ring_update, quick_select_ring_draw, 0, 0);
    hud_run_slot_callback(3);
    if (((struct Hero *)&hero)->body_set) {
        ((struct Hero *)&hero)->body_set->mode_flags &= 0xFFF9;
    }
    ((struct Hero *)&hero)->body_set = 0;
    if (((struct Hero *)&hero)->guise_moby) {
        ((void (*)(struct Moby *))moby_remove)(((struct Hero *)&hero)->guise_moby);
        ((struct Hero *)&hero)->guise_moby = 0;
    }
    hero_sounds_stop();
    ((struct Hero *)&hero)->body_moby = ((struct Hero *)&hero)->own_moby;
    *(vu0_q *)&((struct Hero *)&hero)->own_moby->position.x = *(vu0_q *)&((struct Hero *)&hero)->pos;
    ((struct Hero *)&hero)->body_moby->ray_coll = 0;
    ((struct Hero *)&hero)->anim_key_rate = 1.0f;
    hero_clear_queued_sequence();
    moby = ((struct Hero *)&hero)->body_moby;
    if (moby->prev_seq != 255) {
        *(s32 *)&((struct Hero *)&hero)->body_moby->prev_keyframe = moby_anim_frame(moby, moby->prev_seq, moby->prev_key, hero_pose_buffer);
    }
    moby = ((struct Hero *)&hero)->body_moby;
    *(s32 *)&((struct Hero *)&hero)->body_moby->cur_keyframe = moby_anim_frame(moby, moby->cur_seq, moby->cur_key, hero_next_pose_buffer);
    if (((struct Hero *)&hero)->state != 101 || (game_mode_current != 2 && game_mode_current != 6)) {
        hero_change_state(0, 1);
    }
}
/* localdecomp:end func_L01_004ED658 */

/* localdecomp:start func_L01_004ED838 */
extern void hero_scale_across_up(s32, s32);
extern void hero_scale_up_component(s32, s32, f32);
extern void hero_frame_set_length_xy(s32, s32);
extern void hero_set_up_component(s32, s32, f32);
/* Changes a knockback vector in the hero's frame: sets its length across his up axis to length
   and its up component to up. With from_direction set it goes through `hero_scale_across_up` and
   `hero_scale_up_component` instead, which do not use length. */
void hero_adjust_knockback(s32 vector, s32 from_direction, f32 length, f32 up) {
    if (from_direction != 0) {
        hero_scale_across_up(vector, vector);
        hero_scale_up_component(vector, vector, up);
    } else {
        hero_frame_set_length_xy(vector, vector);
        hero_set_up_component(vector, vector, up);
    }
}
/* localdecomp:end func_L01_004ED838 */

/* localdecomp:start func_L01_004ED8A8 */
#include "vu0.h"

extern struct Hero hero_004ED8A8;
extern s32 game_mode_current_004ED8A8;
extern struct DamageQueueEntries damage_queue_entries[];
extern u8 player_bolts_004ED8A8[];
extern s16 armor_worn __attribute__((section(".data")));
extern s32 challenge_mode_active_004ED8A8(void);
extern f32 shield_charger_points_get(void);
extern f32 shield_charger_absorb(f32);
extern f32 hero_armor_damage_factor(s32);
extern void hero_sounds_stop_004ED8A8(void);
extern void hero_point_local_004ED8A8(void *, s32, f32, f32, f32);
extern void hero_change_state_004ED8A8(s32, s32);
extern struct Moby *damage_queue_get(void *, s32, s32);
extern void hero_damage(s32);
extern void rumble_start_id(s32, s32);
extern void hero_play_sound(s32, s32);
extern void hero_adjust_knockback_004ED8A8(void *, s32, f32, f32);
extern void hero_scale_up_component_004ED8A8(void *, void *, f32);

/* Handles a hit on the hero from the damage queue and returns 1 when it takes effect, else 0.
   With apply set it chooses the hurt state for his body kind and adds the knockback to his
   velocities; without it, it takes the damage and starts the invulnerability timer. Shield
   Charger points and armor reduce the damage first. */
s32 hero_take_hit(s32 apply) {
    struct DamageQueueEntries *contact;
    vu0_v4 knockback;
    struct Moby *moby;
    s32 armor;
    s32 from_direction;
    f32 push_length;

    if (hero_004ED8A8.state_type == 20 || hero_004ED8A8.state_type == 7) {
        return 0;
    }
    if (hero_004ED8A8.state == 0x74) {
        return 0;
    }
    if (hero_004ED8A8.state == 0x31) {
        return 0;
    }
    if (hero_004ED8A8.invulnerable_frames != 0) {
        return 0;
    }
    if (game_mode_current_004ED8A8 != 0) {
        return 0;
    }
    hero_004ED8A8.attacker = 0;
    if (hero_004ED8A8.body_moby->hit == 0xFF) {
        return 0;
    }
    contact = &damage_queue_entries[hero_004ED8A8.body_moby->hit];
    if (contact->owner != hero_004ED8A8.body_moby) {
        return 0;
    }
    if (!(contact->flags & 9)) {
        return 0;
    }
    if (hero_004ED8A8.giant_clank != 0) {
        return 0;
    }
    if (contact->amount != 0.0f && challenge_mode_active_004ED8A8() != 0 && hero_004ED8A8.body_kind != 5) {
        player_bolts_004ED8A8[0x5A] = 0;
        player_bolts_004ED8A8[0x5B] = 0;
    }
    if (shield_charger_points_get() != 0.0f && hero_004ED8A8.body_kind == 0 && !(contact->flags & 0x20000000)) {
        contact->amount = shield_charger_absorb(contact->amount);
        if (contact->amount == 0.0f) {
            return 0;
        }
    }
    if ((contact->flags & 0x20000000) && hero_004ED8A8.body_kind == 0) {
        armor = armor_worn;
        if (armor > 4) {
            armor = 4;
        }
        if (armor < 0) {
            armor = 0;
        }
        contact->amount /= hero_armor_damage_factor(armor);
    }
    hero_004ED8A8.attacker = contact->target;
    if (hero_004ED8A8.state_type == 15) {
        hero_004ED8A8.pending_hit = contact;
        hero_004ED8A8.grind_hit = 1;
        return 0;
    }
    if (apply) {
        hero_sounds_stop_004ED8A8();
        from_direction = 0;
        if (contact->flags30 & 1) {
            knockback = contact->direction;
            if (contact->direction.w == 5627.9248046875f) {
                from_direction = 1;
            }
        } else if (contact->target) {
            vec_sub_ba(&knockback, &hero_004ED8A8.pos, (u8 *)contact->target + 0x10);
        } else {
            hero_point_local_004ED8A8(&knockback, 0, -1.0f, 0.0f, 0.0f);
        }
        switch (hero_004ED8A8.body_kind) {
        case 0:
            moby = hero_004ED8A8.attacker;
            if (moby != 0 && (moby->oclass == 0x4EB || moby->oclass == 0x558 || moby->oclass == 0x1C5F)) {
                hero_change_state_004ED8A8(0x82, 1);
                return 1;
            }
            if ((hero_004ED8A8.state == 1 || hero_004ED8A8.state == 0x1D || hero_004ED8A8.look_cam_mode == 2) && !(contact->flags & 8)) {
                moby = damage_queue_get(hero_004ED8A8.body_moby, 1, 0);
                if (moby) {
                    hero_damage(((struct MobyHit *)moby)->damage);
                }
                if (hero_004ED8A8.health == 0) {
                    hero_change_state_004ED8A8(0x16, 1);
                } else {
                    rumble_start_id(0x12, 0);
                }
                hero_004ED8A8.invulnerable_frames = 0x40;
                if (hero_004ED8A8.unk_21C == 0) {
                    hero_004ED8A8.unk_21C = 15;
                }
                hero_play_sound(20, 0);
                return 0;
            }
            if (hero_004ED8A8.state_type == 18) {
                hero_change_state_004ED8A8(0x77, 1);
            } else if (hero_004ED8A8.state_type == 17) {
                hero_change_state_004ED8A8(0x78, 1);
            } else if (contact->flags & 8) {
                hero_change_state_004ED8A8(0x91, 1);
            } else {
                hero_change_state_004ED8A8(0x16, 1);
            }
            if (hero_004ED8A8.state == 0x91) {
                qzero(&knockback);
            } else {
                push_length = 0.066000007f;
                if (hero_004ED8A8.walk_slow_flag) {
                    push_length = 0.0f;
                }
                hero_adjust_knockback_004ED8A8(&knockback, from_direction, push_length, 0.034000002f);
                if (from_direction && contact->kind == 4) {
                    hero_scale_up_component_004ED8A8(&knockback, &knockback, 2.0f);
                }
            }
            break;
        case 1:
            hero_change_state_004ED8A8(0x42, 1);
            hero_adjust_knockback_004ED8A8(&knockback, from_direction, 0.060000002f, 0.060000002f);
            break;
        case 3:
            hero_change_state_004ED8A8(0x55, 1);
            hero_adjust_knockback_004ED8A8(&knockback, from_direction, 0.10000001f, 0.048000004f);
            break;
        }
        vec_add_ba(&hero_004ED8A8.intended_vel, &hero_004ED8A8.intended_vel, &knockback);
        vec_add_ba(&hero_004ED8A8.vel, &hero_004ED8A8.vel, &knockback);
    } else if (hero_004ED8A8.invulnerable_frames == 0) {
        moby = damage_queue_get(hero_004ED8A8.body_moby, 1, 0);
        if (moby) {
            hero_damage(((struct MobyHit *)moby)->damage);
        } else {
            hero_damage(1);
        }
        hero_004ED8A8.invulnerable_frames = 0x40;
    }
    return 1;
}
/* localdecomp:end func_L01_004ED8A8 */

/* localdecomp:start func_L01_004EDE10 */
extern s32 level_death_counts[];
extern s32 hero_death_count;
extern s32 frame_counter;        /* a sized extern with no hint: Ps2EeAs reads it with `lui` */
extern u8 progress_flags[][16];
extern s32 area_deaths[][16];
extern s32 area_death_counts[] __attribute__((section(".sdata"))); /* deaths per area: small data to the compiler (one `la`) */
extern void help_records_clear_high_bit(void);
extern void fade_to_black(s32);
extern void hero_mesh_swap(s32 restore);
extern s32 challenge_mode_active(void);

/* Counts the death in the stats and asks the level to bring him back. */
void hero_death_done(void) {
    s32 min_frames;
    u8 area;

    level_death_counts[level_current]++;
    hero_death_count++;
    help_records_clear_high_bit();
    if (((struct Hero *)hero)->area != 0xFF) {
        if (((struct Hero *)hero)->state == 0x79 || ((struct Hero *)hero)->state == 0x7E) {
            min_frames = 1500;
        } else {
            min_frames = 750;
        }
        if (frame_counter >= min_frames) {
            area = ((struct Hero *)hero)->area;
            if (!(progress_flags[level_current][area] & 0x80)) {
                area_deaths[level_current][area & 0xF]++;
            }
        }
        area_death_counts[((struct Hero *)hero)->area & 0xF]++;
    }
    fade_to_black(13);
    if (((struct Hero *)hero)->giant_clank != 0) {
        ((Stats *)player_bolts)->unk_40 = ((Stats *)player_bolts)->unk_78;
        hero_mesh_swap(0);
        ((struct Hero *)hero)->unk_28C9 = 0;
        if (((struct Hero *)hero)->unk_28CC != 0) {
            moby_remove(((struct Hero *)hero)->unk_28CC);
            ((struct Hero *)hero)->unk_28CC = 0;
        }
    }
    if (challenge_mode_active() != 0) {
        ((Stats *)player_bolts)->unk_5A = 0;
        ((Stats *)player_bolts)->unk_5B = 0;
    }
    ((struct Hero *)hero)->fall_fade_pending = 1;
}
/* localdecomp:end func_L01_004EDE10 */

/* localdecomp:start func_L01_004EDFA8 */
/* Returns whether a moby is the wrench (class 0x47); 0 for no moby. */
s32 moby_is_wrench(struct Moby *moby) {
    if (moby == 0) return 0;
    return moby->oclass == 0x47;
}
/* localdecomp:end func_L01_004EDFA8 */

/* localdecomp:start func_L01_004EDFC8 */
extern f32 camera_yaw[];
extern f32 hero_frame_yaw(void *, s32);

/* While L2 or R2 is held, or a strafe timer runs, returns 1 if the hero's facing is still at
   least the given angle off the camera's yaw, else 0. */
s32 hero_strafe_off_camera(f32 angle) {
    f32 difference;

    if (((u32)((struct Pad *)hero_pad)->held & 3) != 0 ||
        ((*(HeroTurnState *)&hero).look_cam_mode != 0 && (*(func_004EA708_P *)&hero).h5172 != 0)) {
        if ((*(func_004EA708_P *)&hero).b9716 != 0) {
            difference = hero_frame_yaw(camera_matrix, 0);
            difference = fabs_asm(difference);
        } else {
            difference = angle_between((*(func_004EA708_P *)&hero).f152, camera_yaw[0]);
        }
        if (difference < angle) {
            return 0;
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_004EDFC8 */

/* localdecomp:start func_L01_004EE068 */
extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);

/* Sets the target top, bottom and radius of the hero's collision body from his body kind and
   state, and eases the current values towards them when there is room. With snap set they jump
   straight to the targets first. */
void hero_body_size_update(s32 snap) {
    switch (((struct Hero *)&hero)->body_kind) {
    case 0:
        ((struct Hero *)&hero)->capsule_top_target = 0.8f;
        ((struct Hero *)&hero)->capsule_bottom_target = 0.7f;
        ((struct Hero *)&hero)->radius_target = 0.45f;
        break;
    case 1:
        ((struct Hero *)&hero)->capsule_top_target = 0.55f;
        ((struct Hero *)&hero)->capsule_bottom_target = 0.45f;
        ((struct Hero *)&hero)->radius_target = 0.25f;
        break;
    case 3:
        ((struct Hero *)&hero)->capsule_top_target = 0.8f;
        ((struct Hero *)&hero)->capsule_bottom_target = 0.6f;
        ((struct Hero *)&hero)->radius_target = 0.45f;
        break;
    }
    if (((struct Hero *)&hero)->state_type == 4) {
        if (((struct Hero *)&hero)->jump_push_frames < ((struct Hero *)&hero)->state_timer &&
            !((struct Hero *)&hero)->past_jump_apex)
            ((struct Hero *)&hero)->capsule_bottom_target = ((struct Hero *)&hero)->jump_capsule_bottom;
    } else if (((struct Hero *)&hero)->state == 6) {
        ((struct Hero *)&hero)->capsule_bottom_target = 0.5f;
    } else if (((struct Hero *)&hero)->state == 4) {
        ((struct Hero *)&hero)->capsule_top_target = 0.3500000238418579f;
    } else if ((u32)(((struct Hero *)&hero)->state_type - 17) < 2) {
        ((struct Hero *)&hero)->capsule_top_target = 0.0f;
        ((struct Hero *)&hero)->capsule_bottom_target = 0.0f;
    } else if (((struct Hero *)&hero)->strafe_flag_wade && ((struct Hero *)&hero)->ground_frames) {
        ((struct Hero *)&hero)->capsule_top_target = 0.8f;
        ((struct Hero *)&hero)->capsule_bottom_target = 0.9f;
    } else if (((struct Hero *)&hero)->state == 129) {
        ((struct Hero *)&hero)->radius_target = 0.8f;
    } else if (((struct Hero *)&hero)->state == 80) {
        ((struct Hero *)&hero)->radius_target = 0.5f;
    }
    if (snap != 0) {
        ((struct Hero *)&hero)->capsule_top = ((struct Hero *)&hero)->capsule_top_target;
        ((struct Hero *)&hero)->capsule_bottom = ((struct Hero *)&hero)->capsule_bottom_target;
        ((struct Hero *)&hero)->radius = ((struct Hero *)&hero)->radius_target;
    }
    if (!((struct Hero *)&hero)->wall_hit ||
        ((struct Hero *)&hero)->prev_state_type == 18 ||
        ((struct Hero *)&hero)->prev_state_type2 == 18 ||
        (((struct Hero *)&hero)->body_kind == 0 && ((struct Hero *)&hero)->capsule_bottom < 0.53f) ||
        ((struct Hero *)&hero)->state_type == 17 ||
        ((struct Hero *)&hero)->in_puddle ||
        vec_distance_xy(&((struct Hero *)&hero)->wall_contact_point, &((struct Hero *)&hero)->pos) >
            ((struct Hero *)&hero)->radius * 0.5f) {
        approach_float(&((struct Hero *)&hero)->capsule_top, ((struct Hero *)&hero)->capsule_top_target, 0.024f);
        approach_float(&((struct Hero *)&hero)->capsule_bottom, ((struct Hero *)&hero)->capsule_bottom_target, 0.024f);
        game_spring(&((struct Hero *)&hero)->radius, &((struct Hero *)&hero)->radius_velocity,
                          ((struct Hero *)&hero)->radius_target, 0.0288000014f, 0.43200004f, 0.08000000566f);
    }
}
/* localdecomp:end func_L01_004EE068 */

/* localdecomp:start func_L01_004EE388 */
extern void hero_turn_towards(f32 gain, f32 damping, f32 cap, s32 a);


/* Turns the hero towards the camera's yaw while strafing, keeping the turn rate in +0x143C. */
void hero_strafe_turn(void) {
    struct Hero *ratchet = (struct Hero *)hero;
    ratchet->move_angle = camera_transform.yaw;
    *(vu0_q *)&ratchet->move_dir = ((struct CameraTransform *)&camera_transform)->vector;
    ratchet->yaw_rate = ratchet->lockon_strafe_turn_rate;
    hero_turn_towards(0.060480002f, 0.36f, 0.38397247f, 0);
    ratchet->lockon_strafe_turn_rate = ratchet->yaw_rate;
}
/* localdecomp:end func_L01_004EE388 */

/* localdecomp:start func_L01_004EE400 */
extern s32 timer_tick_short(void *a0);
extern void hero_strafe_turn(void);
/* The walk's strafing step: takes the strafe heading from the move angle, slows him briefly when
   he changes side, turns him with hero_strafe_turn, then zeroes the walk's yaw rate and angle
   error. */
void hero_strafe_walk(void) {
    struct Hero *ratchet = (struct Hero *)hero;
    struct Hero *hero_after;
    f32 scale;
    ratchet->lockon_strafe_heading_vec = ratchet->move_dir;
    ratchet->lockon_strafe_heading = ratchet->move_angle;
    timer_tick_short(ratchet->lockon_strafe_rev_timers);
    timer_tick_short(&ratchet->lockon_strafe_rev_timers[1]);
    scale = 1.0f;
    if (ratchet->body_kind == 0) {
        if (ratchet->lockon_strafe_dir == 0) {
            ratchet->lockon_strafe_rev_timers[1] = 3;
            if (ratchet->lockon_strafe_rev_timers[0] != 0) {
                scale = 0.0f;
            }
        } else if (ratchet->lockon_strafe_dir == 1) {
            ratchet->lockon_strafe_rev_timers[0] = 3;
            if (ratchet->lockon_strafe_rev_timers[1] != 0) {
                scale = (3.0f - (f32)*(s16 *)&ratchet->lockon_strafe_rev_timers[1]) / 3.0f;
            }
        }
    }
    hero_after = (struct Hero *)hero;
    hero_after->speed *= scale;
    hero_strafe_turn();
    hero_after->turn_left = 0.0f;
    hero_after->yaw_rate = 0.0f;
}
/* localdecomp:end func_L01_004EE400 */

/* localdecomp:start func_L01_004EE4E0 */


extern u8 hero_previous_position[];
extern u8 strafing[];
extern u8 hero_pick_gravity_mode(void);
extern f32 stick_magnitude(void);
extern void **class_vtable_get(s32 a0, s32 a1, s32 a2);
extern void hero_update_state(void);
extern void matrix_from_angles(void *a0, void *a1);
extern void mat4_identity(void *a0);
extern void hero_body_size_update(s32 a0);
extern void hero_probe_wall_and_drop(void);
extern void hero_timers_update(void);

/* Runs the hero's frame: reads the sticks (using the d-pad when the stick is under 0.25),
   updates the state, records yaw and position history, rebuilds his matrix and body size, and
   calls the class 7791 hooks around it. */
void hero_update(void) {
    void **hooks;
    s32 pad;
    struct Pad *pad_state;
    func_004EA708_P *ratchet;
    s32 axis;

    *(vu0_q *)hero_previous_position = *(vu0_q *)(hero_previous_position - 8800);
    if (((u32)((struct Pad *)hero_pad)->held & 3) && hero_camera_allowed() == 0) {
        ratchet = (func_004EA708_P *)(hero_previous_position - 8928);
        if (ratchet->h5172 <= 0) {
            ratchet->h5172 = 1;
        }
    } else {
        timer_tick_short(strafing);
    }
    if ((*(func_004EA708_P *)&hero).w9668 == 16) {
        (*(func_004EA708_P *)&hero).h5172 = 0;
    }
    (*(func_004EA708_P *)&hero).b9716 = hero_pick_gravity_mode();
    (*(func_004EA708_P *)&hero).w656 = 0;
    (*(func_004EA708_P *)&hero).f8800 = ((struct Pad *)hero_pad)->lx;
    (*(func_004EA708_P *)&hero).f8804 = -((struct Pad *)hero_pad)->ly;
    (*(func_004EA708_P *)&hero).f10300 = stick_magnitude();
    if (vec_length_xy(&(*(func_004EA708_P *)&hero).f8800) < 0.25f) {
        pad_state = hero_pad;
        axis = ((pad_state->raw_held >> 13) & 1) - ((pad_state->raw_held >> 15) & 1);
        (*(func_004EA708_P *)&hero).f8800 = (f32)axis;
        axis = (pad_state->raw_held >> 14) & 1;
        (*(func_004EA708_P *)&hero).f8804 = (f32)((pad_state->raw_held & 0x1000) ? 1 - axis : -axis);
    }
    (*(func_004EA708_P *)&hero).f10296 = stick_magnitude();
    (*(func_004EA708_P *)&hero).f10304 = fast_atan2((*(func_004EA708_P *)&hero).f8800, (*(func_004EA708_P *)&hero).f8804);
    hooks = class_vtable_get(7791, 0, 12);
    if (hooks != 0) {
        ((void (*)(void))hooks[1])();
    }
    hero_update_state();
    (*(func_004EA708_P *)&hero).fhist[(*(func_004EA708_P *)&hero).w9964] = (*(func_004EA708_P *)&hero).f152;
    (*(func_004EA708_P *)&hero).w9964 = ((*(func_004EA708_P *)&hero).w9964 + 1) % 32;
    if (++(*(func_004EA708_P *)&hero).w9968 > 32) {
        (*(func_004EA708_P *)&hero).w9968 = 32;
    }
    (*(func_004EA708_P *)&hero).hist[(*(func_004EA708_P *)&hero).w9972] = (*(func_004EA708_P *)&hero).v128;
    (*(func_004EA708_P *)&hero).w9972 = ((*(func_004EA708_P *)&hero).w9972 + 1) % 32;
    if (++(*(func_004EA708_P *)&hero).w9976 > 32) {
        (*(func_004EA708_P *)&hero).w9976 = 32;
    }
    matrix_from_angles(&(*(func_004EA708_P *)&hero), (*(func_004EA708_P *)&hero).v144);
    mat4_identity((*(func_004EA708_P *)&hero).v64);
    matrix_transpose_rotation((*(func_004EA708_P *)&hero).v64, &(*(func_004EA708_P *)&hero));
    hero_body_size_update(0);
    hero_probe_wall_and_drop();
    hero_timers_update();
    if (hooks != 0) {
        ((void (*)(void))hooks[2])();
    }
}
/* localdecomp:end func_L01_004EE4E0 */

/* localdecomp:start func_L01_004EE780 */
extern f32 vec_length(void *);
/* Returns the hero's stick magnitude: the mean of the larger axis and the vector length, at most
   1. */
f32 stick_magnitude(void) {
    struct Hero *ratchet = (struct Hero *)hero;
    f32 abs_x = fabs_asm(ratchet->stick_x);
    f32 abs_y = fabs_asm(ratchet->stick_y);
    f32 larger;
    f32 magnitude;

    if (abs_y < abs_x) larger = abs_x; else larger = abs_y;
    magnitude = (larger + vec_length(&ratchet->stick_x)) * 0.5f;
    if (1.0f < magnitude) magnitude = 1.0f;
    return magnitude;
}
/* localdecomp:end func_L01_004EE780 */

/* localdecomp:start func_L01_004EE7F8 */
/*
 * Returns 1 when the hero's animation passed the given frame this tick, that is, the frame is
 * beyond it by no more than the step.
 */
int anim_frame_crossed(f32 frame)
{
    struct Hero *ratchet = (struct Hero *)hero;
    if (frame < ratchet->anim_frame) {
        if (ratchet->anim_frame - frame <= ratchet->anim_step)
            return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_004EE7F8 */

/* localdecomp:start func_L01_004EE838 */
/* Zeroes the hero's target speed and speed. */
void hero_clear_speed(void) {
    (*(HeroSpeeds *)&hero).a = 0;
    (*(HeroSpeeds *)&hero).b = 0;
}
/* localdecomp:end func_L01_004EE838 */

/* localdecomp:start func_L01_004EE850 */
extern f32 angle_add(f32 a, f32 b);
extern f32 hero_facing_yaw(void);
extern void divide_vector_xyz(void *a0, void *a1, f32 len);
extern void vec_rotate_by_matrix(void *a0, void *a1, void *a2);

typedef struct HeroStickState {
    u8 pad0[0x98];
    f32 move_angle2;
    u8 pad9C[0x190 - 0x9C];
    vu0_v4 move;
    f32 move_angle;
    u8 pad1A4[0x1B0 - 0x1A4];
    f32 target_speed;
    u8 pad1B4[0x1434 - 0x1B4];
    s16 h5172;
    u8 backpedal;
    u8 strafe_side;
    u8 pad1438[0x16B0 - 0x1438];
    s32 look_cam_mode;
    u8 pad16B4[0x2260 - 0x16B4];
    f32 stick_x;
    f32 stick_y;
    u8 pad2268[0x25C0 - 0x2268];
    u8 *res25C0;
    u8 pad25C4[0x25F4 - 0x25C4];
    u8 strafe_active;
    u8 pad25F5[0x2838 - 0x25F5];
    f32 stick_mag;
} HeroStickState;

/*
 * Turns the stick into the move angle (0x1A0), the target speed (0x1B0) and the move vector
 * (0x190), and while strafing sorts it into a side. mode 1 zeroes an axis under 0.12 while the
 * other is over 0.7.
 */
void hero_stick_move(f32 max_speed, s32 mode) {
    vu0_v4 stick;
    vu0_v4 one;
    f32 length;
    f32 angle;
    s32 side;
    f32 stick_angle;
    f32 nx;
    f32 zero;
    f32 oy;
    f32 ox;

    stick.x = (*(HeroStickState *)&hero).stick_x;
    stick.y = -(*(HeroStickState *)&hero).stick_y;
    if (mode == 1) {
        if (fabs_asm(stick.y) > 0.7f && fabs_asm(stick.x) < 0.12f) {
            stick.x = 0.0f;
        }
        if (fabs_asm(stick.x) > 0.7f && fabs_asm(stick.y) < 0.12f) {
            stick.y = 0.0f;
        }
    }
    length = vec_length_xy(&stick);
    if (1.0f < length) {
        divide_vector_xyz(&stick, &stick, length);
    }
    if (stick.x == 0.0f && stick.y == 0.0f) {
        (*(HeroStickState *)&hero).target_speed = 0.0f;
        if ((*(HeroStickState *)&hero).strafe_active) {
            (*(HeroStickState *)&hero).move_angle = hero_facing_yaw();
        } else {
            (*(HeroStickState *)&hero).move_angle = (*(HeroStickState *)&hero).move_angle2;
        }
        *(vu0_q *)&one = 0;
        one.x = 1.0f;
        vec_rotate_by_matrix(&(*(HeroStickState *)&hero).move, &one,
                      (*(HeroStickState *)&hero).res25C0 + 0xC0);
        return;
    }
    angle = fast_atan2(-stick.y, -stick.x);
    (*(HeroStickState *)&hero).move_angle = angle;
    if ((*(HeroStickState *)&hero).h5172 != 0 ||
        ((*(HeroStickState *)&hero).look_cam_mode == 1 && pad_pressed_within(40, 2, 0, 0) != 0)) {
        side = 2;
        stick_angle = fast_atan2(stick.x, stick.y);
        if (angle_between(stick_angle, DEG_TO_RAD(90.0f)) < DEG_TO_RAD(45.0f)) {
            side = 3;
        } else if (angle_between(stick_angle, 0.0f) < DEG_TO_RAD(45.0f)) {
            side = 1;
        } else if (angle_between(stick_angle, DEG_TO_RAD(180.0f)) < DEG_TO_RAD(45.0f)) {
            side = 0;
        }
        (*(HeroStickState *)&hero).strafe_side = side;
        if (side == 3 && 0.15f < (*(HeroStickState *)&hero).stick_mag) {
            (*(HeroStickState *)&hero).backpedal = 1;
        } else {
            (*(HeroStickState *)&hero).backpedal = 0;
        }
    }
    zero = 0.0f;
    (*(HeroStickState *)&hero).move_angle =
        angle_add((*(HeroStickState *)&hero).move_angle, camera_transform.yaw);
    ox = stick.x;
    oy = stick.y;
    stick.y = -ox;
    stick.x = -oy;
    stick.w = zero;
    stick.z = zero;
    vec_rotate_by_matrix(&(*(HeroStickState *)&hero).move, &stick, &camera_transform.vector);
    hero_set_up_component((s32)&(*(HeroStickState *)&hero).move,
                      (s32)&(*(HeroStickState *)&hero).move, zero);
    vec_set_length(&(*(HeroStickState *)&hero).move, (s32)&(*(HeroStickState *)&hero).move, 1.0f);
    (*(HeroStickState *)&hero).target_speed = max_speed * vec_length_xy(&stick);
}
/* localdecomp:end func_L01_004EE850 */

/* localdecomp:start func_L01_004EEBA8 */
extern f32 hero_walk_speed_factor;
extern void hero_stick_move(f32 max_speed, s32 mode);
/* Sets the hero's walk target speed from the stick: 0.02 times the walk speed factor and stick
   magnitude, reduced on level 21 when +0x1479 is set and in state 0x75 (with a floor of 0.05). */
void hero_walk_target(void) {
    struct Hero *ratchet;
    hero_stick_move(1.0f, 0);
    ratchet = (struct Hero *)hero;
    if (0.0f < ratchet->speed_target) {
        ratchet->speed_target = hero_walk_speed_factor * 0.020000001f * ratchet->stick_mag;
    }
    if (level_current == 0x15 && ratchet->walk_slow_flag != 0) {
        ratchet->speed_target *= 0.85f;
    }
    ratchet = (struct Hero *)hero;
    if (ratchet->state == 0x75) {
        ratchet->speed_target *= 0.8f;
        if (ratchet->speed_target < 0.050000004f) {
            ratchet->speed_target = 0.050000004f;
        }
    }
}
/* localdecomp:end func_L01_004EEBA8 */

/* localdecomp:start func_L01_004EEC98 */

extern struct HeroRotation hero_rotation[4];
extern void mat4_multiply(struct HeroRotation *, struct HeroRotation *, struct HeroRotation *);

/*
 * Turns the hero by the angles x, y and z: composes their matrix with that of his rotation and
 * reads the new angles back.
 */
void hero_rotate_by_angles(f32 x, f32 y, f32 z) {
    struct HeroRotation angles;
    struct HeroRotation turn[4];
    struct HeroRotation rotation[4];

    angles.unk_00 = x;
    angles.pitch = y;
    angles.unk_08 = z;
    ((void (*)(struct HeroRotation *, struct HeroRotation *))matrix_from_angles)(turn, &angles);
    ((void (*)(struct HeroRotation *, struct HeroRotation *))matrix_from_angles)(rotation, hero_rotation);
    mat4_multiply(rotation, rotation, turn);
    matrix_to_angles(rotation, hero_rotation);
}
/* localdecomp:end func_L01_004EEC98 */

/* localdecomp:start func_L01_004EED18 */

extern u8 hero_move_vector[];

extern f32 fast_atan2(f32 x, f32 y);
extern f32 angle_spring(f32 *out, void *a, void *b, f32 f0, f32 f1, f32 f2, f32 f3);
extern void hero_rotate_by_angles(f32 a, f32 b, f32 c);

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ f32 angle;
} HeroFindRailMove;


/*
 * Turns the hero towards his move vector within his own frame: springs a yaw step towards the
 * vector's local yaw, stores the remaining error and rotates him by the step.
 */
void hero_turn_towards_in_frame(void *mode, f32 gain, f32 damping, f32 cap) {
    struct HeroRotation v;
    f32 yaw_step;
    f32 move_yaw;
    u8 *move = hero_move_vector;
    f32 zero = 0.0f;
    vec4_transform(&v, move, move - 336);
    move_yaw = fast_atan2(v.unk_00, v.pitch);
    yaw_step = zero;
    ((HeroFindRailMove *)move)->angle = angle_spring(&yaw_step, move + 20, mode, move_yaw, gain, damping, cap);
    hero_rotate_by_angles(zero, zero, yaw_step);
}
/* localdecomp:end func_L01_004EED18 */

/* localdecomp:start func_L01_004EEDD0 */
extern void hero_turn_towards_in_frame(void *arg, f32 a, f32 b, f32 c);


/* Turns the hero towards his move direction with a damped spring given by gain, damping and rate
   cap. Gain and cap are tripled in camera mode 1 while firing or after a recent R1 press. */
void hero_turn_towards(f32 gain, f32 damping, f32 cap, s32 mode) {
    HeroTurnState *g;
    HeroTurnState *h;
    h = &(*(HeroTurnState *)&hero);
    if (h->look_cam_mode == 1) {
        if (h->unk_25E9 != 0 || pad_pressed_within(40, 2, 0, 0) != 0) {
            gain *= 3.0f;
            cap *= 3.0f;
        }
    }
    g = &(*(HeroTurnState *)&hero);
    if (g->gravity_mode != 0) {
        ((void (*)(f32, f32, f32, s32))hero_turn_towards_in_frame)(gain, damping, cap, mode);
    } else {
        g->yaw_error = ((f32 (*)(void *, void *, f32, f32, f32, f32, s32))angle_spring)(g->unk_98, g->unk_1A4, g->yaw_rate, gain, damping, cap, mode);
    }
}
/* localdecomp:end func_L01_004EEDD0 */

LINKER_REMNANT("asm/levels", func_L01_004EEEB8);

/* localdecomp:start func_L01_004EEEC0 */
extern void hero_turn_towards(f32 x, f32 y, f32 z, s32 a);

/* Turns the hero while setting off on a walk, with the spring's gain, damping and cap scaled by
   his stick magnitude. Skidding and firing certain guns (items 16, 17, 39, 47) use their own
   values. */
void hero_walk_turn(void)
{
    float speed = ((struct Hero *)hero)->stick_mag;
    float gain;
    float damping;
    float cap;
    if (speed == 1.0f) {
        gain = 0.0316800028f;
    } else {
        gain = speed * 0.0288000014f;
        if (gain > 0.0316800028f)
            gain = 0.0316800028f;
        if (gain < 0.0144000007f)
            gain = 0.0144000007f;
    }
    if (((struct Hero *)hero)->stick_mag == 1.0f) {
        cap = 0.111701079f;
    } else {
        cap = speed * 0.0767944903f;
        if (cap > 0.111701079f)
            cap = 0.111701079f;
        if (cap < 0.038397245f)
            cap = 0.038397245f;
    }
    damping = 0.388800025f;
    if (((struct Hero *)hero)->skid) {
        gain = 0.050400004f;
        cap = 0.233874128f;
    }
    switch (hero_item_in_slot(0)) {
    case 16:
    case 17:
    case 39:
    case 47:
        if (((struct Hero *)hero)->firing && !((struct Hero *)hero)->skid) {
            if (speed > 0.95f) {
                gain = 0.0244800021f;
                damping = 0.259200007f;
                cap = 0.174532936f;
            } else {
                gain = speed * 0.01296f;
                damping = 0.216000021f;
                cap = speed * 0.094247788f;
            }
        }
        break;
    default:
        break;
    }
    hero_turn_towards(gain, damping, cap, 0);
}
/* localdecomp:end func_L01_004EEEC0 */

/* localdecomp:start func_L01_004EF128 */
/* Moves the hero's speed towards his target speed, by at most accel when speeding up and decel
   when slowing down. */
void hero_approach_speed(f32 accel, f32 decel) {
    struct Hero *ratchet = (struct Hero *)hero;
    if (ratchet->speed < ratchet->speed_target) {
        approach_float((f32 *)&ratchet->speed, ratchet->speed_target, accel);
    } else {
        approach_float((f32 *)&ratchet->speed, ratchet->speed_target, decel);
    }
}
/* localdecomp:end func_L01_004EF128 */

/* localdecomp:start func_L01_004EF178 */
extern char hero_intended_velocity[];
extern f32 fast_cos(f32);
extern void dir_from_angles(void *, f32, f32, f32);
/*
 * Sets the hero's intended velocity from his speed along a yaw: the given yaw, or his facing when
 * it is above pi. In his own frame (+0x25F4 set) it points along his local axis instead.
 */
void hero_velocity_along(f32 yaw) {
    struct Hero *ratchet = (struct Hero *)hero;
    struct HeroRotation velocity;
    f32 heading = ratchet->rot.z;
    f32 speed;
    if (yaw <= 3.1415927f) {
        heading = yaw;
    }
    speed = ratchet->speed;
    if (ratchet->gravity_mode) {
        struct HeroRotation v;
        f32 z = 0.0f;
        v.unk_00 = fast_cos(z) * speed;
        v.pitch = fast_sin(z) * speed;
        v.unk_08 = z;
        vec4_transform(&v, &v, ratchet);
        *(vu0_q *)&velocity.unk_00 = *(vu0_q *)&v.unk_00;
    } else {
        dir_from_angles(&velocity, speed, heading, ratchet->ground_pitch);
    }
    *(vu0_q *)hero_intended_velocity = *(vu0_q *)&velocity.unk_00;
}
/* localdecomp:end func_L01_004EF178 */

/* localdecomp:start func_L01_004EF238 */
/* Sets the hero's velocity to the given direction with his current speed as its length. */
void hero_velocity_set_direction(s32 direction) {
    struct Moby *velocity = (struct Moby *)hero_intended_velocity;
    vec_set_length(velocity, direction, velocity->matrix[0].y);
}
/* localdecomp:end func_L01_004EF238 */

/* localdecomp:start func_L01_004EF268 */
#include "vu0.h"
/*
 * Pushes the hero off a steep surface: when the surface normal tilts 50 degrees or more, removes
 * the part of his velocity that goes into it and lowers the vertical velocity by 0.0432.
 */
void hero_slide_off_steep_surface(void) {
    extern f32 vec_length_xy(void *);
    extern f32 fast_atan2(f32, f32);
    extern void func_0012FE98(void *, void *);
    extern void vec_scale(void *, void *, f32);
    struct HeroRotation normal;
    struct Hero *ratchet = (struct Hero *)hero;
    f32 into_surface;
    if (ratchet->air_frames != 0 &&
        ratchet->ground_clearance < 0.15f &&
        ratchet->vel.z > 0.0f &&
        ratchet->wall_hit != 0 &&
        ratchet->wall_contact_normal.z > 0.0f) {
        f32 horizontal = vec_length_xy(&ratchet->wall_contact_normal);
        if (fast_atan2(ratchet->wall_contact_normal.z, horizontal) >= 0.87266463f) {
            *(vu0_q *)&normal.unk_00 = *(vu0_q *)&ratchet->wall_contact_normal;
            normal.unk_08 = 0.0f;
            func_0012FE98(&normal, &normal);
            into_surface = -ratchet->intended_vel.x * normal.unk_00 - ratchet->intended_vel.y * normal.pitch;
            if (into_surface > 0.0f) {
                vec_scale(&normal, &normal, into_surface);
                vec_add_ab(&ratchet->intended_vel, &ratchet->intended_vel, &normal);
                ratchet->intended_vel.z -= 0.0432f;
            }
        }
    }
}

/* localdecomp:end func_L01_004EF268 */
