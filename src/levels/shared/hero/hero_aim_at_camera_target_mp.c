#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* declared by functions of L39_00639350.c, which this file was cut from */
extern u8 hero_value_decode_table[];

/* localdecomp:start func_L39_0063B970 */
#include "vu0.h"
typedef struct AimRayPoint {
    f32 x, y, z, w;
} __attribute__((aligned(16))) AimRayPoint;

extern AimRayPoint coll_hit_point_mp;
extern void dir_from_angles(void *, f32, f32, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void hero_point_local_mp(void *, void *, s32, f32, f32, f32);
extern f32 fast_atan2(f32, f32);
extern f32 vec_length_xy(void *);

/* Casts 10 units from the camera along its view; on a hit, stores the yaw and pitch from the
   hero's hand point to it (+0x1084, +0x1088) and returns 1. */
s32 hero_aim_at_camera_target_mp(u8 *ratchet) {
    AimRayPoint ray_end;
    AimRayPoint muzzle;
    AimRayPoint to_hit;

    dir_from_angles(&ray_end, 10.0f, *(f32 *)(ratchet + 0x23B8), -*(f32 *)(ratchet + 0x23B4));
    vec_add_ab(&ray_end, &ray_end, ratchet + 0x23A0);
    if (coll_line(ratchet + 0x23A0, &ray_end, 4, *(void **)(ratchet + 0x2524), 0) != 0) {
        hero_point_local_mp(ratchet, &muzzle, 1, 0.5f, 0.0f, 0.5f);
        vec_sub_ba(&to_hit, &coll_hit_point_mp, &muzzle);
        *(f32 *)(ratchet + 0x1084) = fast_atan2(to_hit.x, to_hit.y);
        *(f32 *)(ratchet + 0x1088) = fast_atan2(vec_length_xy(&to_hit), to_hit.z);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_0063B970 */

/* localdecomp:start func_L39_0063BA40 */
#include "vu0.h"
typedef union ThrowScrambleBuf {
    u8 b[8];
    u32 w[2];
} ThrowScrambleBuf;

typedef struct V_0063BA40 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_0063BA40;

typedef struct ThrowRotationMatrix {
    V_0063BA40 r[3];
} ThrowRotationMatrix;

extern u8 hero_value_decode_table[];
extern void hero_drop_flag_mp(void *arg0, s32 arg1);
extern s32 hero_aim_at_camera_target_mp(u8 *);
extern f32 angle_add(f32, f32);
extern s32 hero_moby_is_wrench_mp();
extern void hero_add_forward_mp(void *, void *, void *, f32);
extern void dir_from_angles(void *, f32, f32, f32);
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
void hero_throw_item_mp(u8 *ratchet) {
    s32 camera_aim;
    u8 *item;
    u8 *item_vars;
    u8 *direction;

    if (ratchet[0x46A] != 0) {
        return;
    }
    *(s16 *)(ratchet + 0x24A0) = 0;
    if (*(s32 *)(ratchet + 0x251C) != 0) {
        hero_drop_flag_mp(ratchet, 0);
        return;
    }
    camera_aim = *(s32 *)(ratchet + 0x1310) == 2;
    if ((get_state_0063BA40(ratchet + 0x19E4) ^ 1) == 0 || (get_state_0063BA40(ratchet + 0x19E4) ^ 0x1D) == 0 ||
        ratchet[0x24FE] != 0) {
        camera_aim = *(s32 *)(ratchet + 0x2F0) >= 18;
    }
    if (camera_aim && hero_aim_at_camera_target_mp(ratchet) == 0) {
        *(f32 *)(ratchet + 0x1084) = *(f32 *)(ratchet + 0x23B8);
        *(f32 *)(ratchet + 0x1088) = angle_add(-*(f32 *)(ratchet + 0x23B4), 0.12217305f);
    }
    item = *(u8 **)(ratchet + 0x450);
    if (hero_moby_is_wrench_mp(ratchet, item) != 0) {
        V_0063BA40 angles;
        ThrowRotationMatrix rot;
        ThrowRotationMatrix aim_rot;

        ratchet[0x46A] = 1;
        item[0x20] = 10;
        *(s16 *)(item + 0x96) = 0;
        item_vars = *(u8 **)(item + 0x68);
        if (*(f32 *)(ratchet + 0x208) < 1.2f && 0.663225114f < *(f32 *)(ratchet + 0x210) && ratchet[0x214] == 0) {
            *(s16 *)(item_vars + 0x76) = 1;
        }
        direction = item_vars + 0x40;
        qzero(direction);
        if (!camera_aim) {
            hero_add_forward_mp(ratchet, direction, direction, 1.0f);
        } else {
            dir_from_angles(direction, 1.0f, *(f32 *)(ratchet + 0x1084), *(f32 *)(ratchet + 0x1088));
        }
        qzero(&angles);
        mat3_from_euler_vu0(&rot, &angles);
        if (camera_aim) {
            angles.x = *(f32 *)(ratchet + 0x23B0);
            angles.y = *(f32 *)(ratchet + 0x23B4);
            angles.z = *(f32 *)(ratchet + 0x23B8);
            mat3_from_euler_vu0(&aim_rot, &angles);
            matrix_multiply(&rot, &aim_rot, &rot);
        } else {
            matrix_multiply(&rot, *(u8 **)(ratchet + 0x2524) + 0xC0, &rot);
        }
        matrix_to_angles(&rot, item + 0xF0);
        *(u16 *)(item + 0x34) &= ~0x100;
        *(f32 *)(item_vars + 0x60) = 0.460000038f;
        *(s32 *)(item_vars + 0x64) = 0;
        if (*(f32 *)(ratchet + 0x1B4) < 0.400000036f) {
            initialize_moby_transform_history(item, (char *)(ratchet + 0x1780));
            moby_trail_add(ratchet + 0x1780, 0x30, 3, 0.0f);
            moby_trail_add(ratchet + 0x1780, 0x17, 5, 0.0f);
        }
        moby_anim_blend(item, 6, 0, 4);
    }
}
/* localdecomp:end func_L39_0063BA40 */
