#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "pvars/shared_hero.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/hero_types.h"

/* declared by functions of L39_00639350.c, which this file was cut from */
extern u8 hero_value_decode_table[];

/* localdecomp:start func_L39_0063B970 */
#include "vu0.h"

extern vu0_v4 coll_hit_point_mp;
extern void dir_from_angles(void *, f32, f32, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void hero_point_local_mp(void *, void *, s32, f32, f32, f32);
extern f32 fast_atan2(f32, f32);
extern f32 vec_length_xy(void *);

/*
 * Casts 10 units from the camera along its view; on a hit, stores the yaw and pitch from the
 * hero's hand point to it and returns 1.
 */
s32 hero_aim_at_camera_target_mp(struct MpHero *ratchet) {
    vu0_v4 ray_end;
    vu0_v4 muzzle;
    vu0_v4 to_hit;

    dir_from_angles(&ray_end, 10.0f, ratchet->look_angles.z, -ratchet->look_angles.y);
    vec_add_ab(&ray_end, &ray_end, &ratchet->camera_pos);
    if (coll_line(&ratchet->camera_pos, &ray_end, 4, ratchet->body_moby, 0) != 0) {
        hero_point_local_mp(ratchet, &muzzle, 1, 0.5f, 0.0f, 0.5f);
        vec_sub_ba(&to_hit, &coll_hit_point_mp, &muzzle);
        ratchet->aim_yaw = fast_atan2(to_hit.x, to_hit.y);
        ratchet->aim_pitch = fast_atan2(vec_length_xy(&to_hit), to_hit.z);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_0063B970 */

/* localdecomp:start func_L39_0063BA40 */
#include "vu0.h"


extern void hero_drop_flag_mp(void *arg0, s32 arg1);
extern s32 hero_aim_at_camera_target_mp(struct MpHero *);
extern f32 angle_add(f32, f32);
extern s32 hero_moby_is_wrench_mp();
extern void hero_add_forward_mp(void *, void *, void *, f32);
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern void matrix_to_angles(void *, void *);
extern void initialize_moby_transform_history(void *, char *);
extern void moby_trail_add(void *, int, int, float);
extern void moby_anim_blend(void *, s32, s32, s32);

/* Reads the protected state word whose one-byte handle is given (0 for an empty handle). */
static __inline__ u32 get_state_0063BA40(u8 *handle) {
    ThrowScrambleBuf buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dst;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    dst = buf.b;
    for (i = 0; i < 40; i += 5) {
        *dst++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)handle;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

/* Throws the held item if it is of class 0x18AB (probably the wrench): sets its flight state,
   direction (from the camera aim or the hero's facing) and orientation, starts its trail and
   animation. If +0x251C is set it closes that instead. */
void hero_throw_item_mp(struct MpHero *ratchet) {
    s32 camera_aim;
    struct Moby *item;
    struct HeroThrowItemVars *item_vars;
    u8 *direction;

    if (ratchet->unk_46A != 0) {
        return;
    }
    ratchet->unk_24A0 = 0;
    if (ratchet->unk_251C != 0) {
        hero_drop_flag_mp(ratchet, 0);
        return;
    }
    camera_aim = ratchet->look_cam_mode == 2;
    if ((get_state_0063BA40(&ratchet->state) ^ 1) == 0 || (get_state_0063BA40(&ratchet->state) ^ 0x1D) == 0 ||
        ratchet->unk_24FE != 0) {
        camera_aim = ratchet->state_timer >= 18;
    }
    if (camera_aim && hero_aim_at_camera_target_mp(ratchet) == 0) {
        ratchet->aim_yaw = ratchet->look_angles.z;
        ratchet->aim_pitch = angle_add(-ratchet->look_angles.y, 0.12217305f);
    }
    item = ratchet->item_moby;
    if (hero_moby_is_wrench_mp(ratchet, item) != 0) {
        vu0_v4 angles;
        ThrowRotationMatrix rot;
        ThrowRotationMatrix aim_rot;

        ratchet->unk_46A = 1;
        item->state = 10;
        item->state_time = 0;
        item_vars = item->pvar;
        if (ratchet->wall_probe_distance < 1.2f && 0.663225114f < ratchet->wall_normal_pitch && ratchet->wall_is_crate == 0) {
            item_vars->unk_76 = 1;
        }
        direction = &item_vars->unk_00[64];
        qzero(direction);
        if (!camera_aim) {
            hero_add_forward_mp(ratchet, direction, direction, 1.0f);
        } else {
            dir_from_angles(direction, 1.0f, ratchet->aim_yaw, ratchet->aim_pitch);
        }
        qzero(&angles);
        mat3_from_euler_vu0(&rot, &angles);
        if (camera_aim) {
            angles.x = ratchet->look_angles.x;
            angles.y = ratchet->look_angles.y;
            angles.z = ratchet->look_angles.z;
            mat3_from_euler_vu0(&aim_rot, &angles);
            matrix_multiply(&rot, &aim_rot, &rot);
        } else {
            matrix_multiply(&rot, ratchet->body_moby->matrix, &rot);
        }
        matrix_to_angles(&rot, &item->rotation);
        item->mode_flags &= ~0x100;
        item_vars->unk_60 = 0.460000038f;
        item_vars->unk_64 = 0;
        if (ratchet->unk_1B4 < 0.400000036f) {
            initialize_moby_transform_history(item, ratchet->item_trail);
            moby_trail_add(ratchet->item_trail, 0x30, 3, 0.0f);
            moby_trail_add(ratchet->item_trail, 0x17, 5, 0.0f);
        }
        moby_anim_blend(item, 6, 0, 4);
    }
}
/* localdecomp:end func_L39_0063BA40 */
