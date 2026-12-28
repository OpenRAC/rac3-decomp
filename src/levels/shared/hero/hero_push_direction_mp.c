#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_00629DE0 */
extern u8 hero_value_decode_table[];
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 hero_held_item_mp(void *);
extern void hero_stick_move_mp(void *, s32, f32);
extern f32 hero_local_heading_mp(void *, void *, s32);
extern f32 angle_sub(f32, f32);
extern f32 angle_between(f32, f32);

/*
 * Returns which way the hero pushes the stick relative to where he faces: 0 and 1 the two sides
 * (probably left and right), 2 ahead, 3 behind. While strafing it uses the side already stored.
 */
s32 hero_push_direction_mp(struct MpHero *ratchet) {
    s32 direction = 2;
    f32 relative_angle;
    if (ratchet->lockon_strafing != 0 || (ratchet->look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, ratchet->pad) != 0 && hero_held_item_mp(ratchet) != 10)) {
        u8 *state_handle = &ratchet->state;
        s32 state = 0;
        long handle_value = *state_handle;
        if (handle_value != 0) {
            u32 buf[2];
            u8 *out;
            s32 i;
            s32 column;
            s32 rotation;
            s32 slot = *state_handle;
            column = slot + 1;
            rotation = ((s32)state_handle - slot) & 7;
            out = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *out++ = hero_value_decode_table[column + ((rotation + i) & 7) * 255];
            }
            buf[0] ^= (u32)state_handle;
            buf[1] ^= buf[0];
            state = buf[1];
        }
        if ((state ^ 0x10) != 0) {
            u8 side = ratchet->lockon_strafe_dir;
            if (side == 0) {
                direction = 0;
            } else if (side == 3) {
                direction = 3;
            } else {
                direction = (side == 2) ? 2 : 1;
            }
            return direction;
        }
    }
    hero_stick_move_mp(ratchet, 0, 1.0f);
    if (ratchet->gravity_mode != 0) {
        relative_angle = hero_local_heading_mp(ratchet, &ratchet->move_dir, 0);
    } else {
        relative_angle = angle_sub(ratchet->move_yaw, ratchet->rotation.z);
    }
    if (angle_between(relative_angle, DEG_TO_RAD(180.0f)) < DEG_TO_RAD(45.0f)) {
        direction = 3;
    } else if (angle_between(relative_angle, -DEG_TO_RAD(90.0f)) < DEG_TO_RAD(45.0f)) {
        direction = 1;
    } else if (angle_between(relative_angle, DEG_TO_RAD(90.0f)) < DEG_TO_RAD(45.0f)) {
        direction = 0;
    }
    return direction;
}
/* localdecomp:end func_L39_00629DE0 */

/* localdecomp:start func_L39_00629FE0 */
typedef struct {
    u8 pad0[0x1C];
    s32 cuboid;
    f32 max_range;
} SwingshotTargetVars;
extern struct Moby *mp_hero_target_mobys[];
extern f32 vec_distance(void *, void *);
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 hero_target_score_mp(struct MpHero *, void *, s32 *, f32, f32, f32, f32);

/*
 * Picks the hero's auto-aim target from the 32-entry target list: the best-scoring moby in range,
 * height and aiming cone that is inside its required area, then stores it and sets +0x15EE when
 * nothing blocks the line to it.
 */
void hero_find_aim_target_mp(struct MpHero *ratchet, s32 wide_cone) {
    struct Moby *target;
    struct Moby *best_target;
    f32 best_score;
    s32 i;

    ratchet->swing_target_in_sight = 0;
    best_score = 1e8f;
    best_target = 0;
    for (i = 0; i < 32 && (target = mp_hero_target_mobys[i]) != 0; i++) {
        SwingshotTargetVars *target_vars;
        f32 distance;
        f32 cone_a, cone_b;
        f32 score;
        f32 range;
        f32 own_range;
        f32 yaw;
        s32 rejected;
        u32 state;
        if (target->mode_flags & 1) {
            continue;
        }
        if (ratchet->position.z - target->position.z > 3.0f) {
            continue;
        }
        target_vars = target->pvar;
        distance = vec_distance(&ratchet->position, &target->position);
        if (target_vars->max_range != 0.0f && distance > target_vars->max_range) {
            continue;
        }
        if (distance > 16.0f) {
            continue;
        }
        cone_a = DEG_TO_RAD(45.0f);
        {
            u8 *q = &ratchet->state;
            u8 buf[16];
            s32 n, k, m, j;
            u8 *bp;
            if (*q == 0) {
                state = 0;
            } else {
                n = *q;
                k = ((u32)q - n) & 7;
                m = n + 1;
                bp = buf;
                for (j = 0; j < 40; j += 5) {
                    *bp++ = hero_value_decode_table[m + ((k + j) & 7) * 255];
                }
                ((u32 *)buf)[0] ^= (u32)q;
                ((u32 *)buf)[1] ^= ((u32 *)buf)[0];
                state = ((u32 *)buf)[1];
            }
        }
        if ((state ^ 0x2C) == 0 || wide_cone != 0) {
            cone_a = DEG_TO_RAD(85.0f);
        }
        cone_b = DEG_TO_RAD(45.0f);
        {
            u8 *q = &ratchet->state;
            u8 buf[16];
            s32 n, k, m, j;
            u8 *bp;
            if (*q == 0) {
                state = 0;
            } else {
                n = *q;
                k = ((u32)q - n) & 7;
                m = n + 1;
                bp = buf;
                for (j = 0; j < 40; j += 5) {
                    *bp++ = hero_value_decode_table[m + ((k + j) & 7) * 255];
                }
                ((u32 *)buf)[0] ^= (u32)q;
                ((u32 *)buf)[1] ^= ((u32 *)buf)[0];
                state = ((u32 *)buf)[1];
            }
        }
        if ((state ^ 0x2C) == 0 || wide_cone != 0) {
            cone_b = DEG_TO_RAD(85.0f);
        }
        {
            u8 *q = &ratchet->state;
            u8 buf[16];
            s32 n, k, m, j;
            u8 *bp;
            if (*q == 0) {
                state = 0;
            } else {
                n = *q;
                k = ((u32)q - n) & 7;
                m = n + 1;
                bp = buf;
                for (j = 0; j < 40; j += 5) {
                    *bp++ = hero_value_decode_table[m + ((k + j) & 7) * 255];
                }
                ((u32 *)buf)[0] ^= (u32)q;
                ((u32 *)buf)[1] ^= ((u32 *)buf)[0];
                state = ((u32 *)buf)[1];
            }
        }
        if ((state ^ 1) == 0) {
            cone_b = DEG_TO_RAD(5.0f);
            cone_a = cone_b;
        } else {
        {
            u8 *q = &ratchet->state;
            u8 buf[16];
            s32 n, k, m, j;
            u8 *bp;
            if (*q == 0) {
                state = 0;
            } else {
                n = *q;
                k = ((u32)q - n) & 7;
                m = n + 1;
                bp = buf;
                for (j = 0; j < 40; j += 5) {
                    *bp++ = hero_value_decode_table[m + ((k + j) & 7) * 255];
                }
                ((u32 *)buf)[0] ^= (u32)q;
                ((u32 *)buf)[1] ^= ((u32 *)buf)[0];
                state = ((u32 *)buf)[1];
            }
        }
        if ((state ^ 0x1D) == 0 || ratchet->unk_24FE != 0) {
            cone_b = DEG_TO_RAD(5.0f);
            cone_a = cone_b;
        }
        }
        own_range = target_vars->max_range;
        yaw = ratchet->rotation.z;
        range = 16.0f;
        if (own_range != 0.0f) {
            range = own_range;
        }
        score = hero_target_score_mp(ratchet, target, &rejected, yaw, range, cone_a, cone_b);
        if (rejected != 0) {
            continue;
        }
        if (target->in_view == 0) {
            score += 10.0f;
        }
        if (target_vars->cuboid >= 0 && point_in_cuboid(&ratchet->position, target_vars->cuboid, 0) != 0) {
            continue;
        }
        if (score < best_score) {
            best_score = score;
            best_target = target;
        }
    }
    ratchet->best_target = best_target;
    if (best_target != 0) {
        vu0_v4 from;
        vu0_v4 to;
        from = *(vu0_v4 *)&ratchet->position;
        from.z += 0.5f;
        to = best_target->position;
        if (coll_line(&from, &to, 2, best_target, 0) == 0) {
            if (ratchet->unk_2CC != 0) {
                to.z = from.z;
                if (coll_line(&from, &to, 4, (void *)ratchet->body_moby, 0) != 0) {
                    return;
                }
            }
            ratchet->best_score = best_score;
            ratchet->swing_target_in_sight = 1;
        }
    }
}
/* localdecomp:end func_L39_00629FE0 */
