#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* declared by functions of L01_0044E130.c, which this file was cut from */
extern void vec_scale(void *, void *, f32);
extern f32 vec_distance(void *, void *);
extern void copy_matrix_rows3(void *, void *);

/* localdecomp:start func_L01_0044FD88 */
typedef int s128_44CB08 __attribute__((mode(TI)));

extern void moby_joint_matrix(u8 *, int, s128_44CB08 *);
extern void vec_scale(void *, void *, f32);
extern void moby_anim_advance(u8 *);
extern void moby_update_bounds(u8 *);
extern void copy_matrix_rows3(void *, void *);
extern void mat3_normalize_columns(void *);
extern void refresh_moby_spatial_bounds_from_basis(u8 *);

/* Puts a held moby on a joint of its owner: the part takes the joint's position and axes, flags
   1, 2 and 4 negating the first, second and third axis. It is then animated, takes mode bits
   0x41 from the owner and always gets bits 6. */
void moby_attach_to_joint(u8 *owner, u8 *part, int joint, int flags) {
    s128_44CB08 joint_matrix[4];

    moby_joint_matrix(owner, joint, joint_matrix);
    *(s128_44CB08 *)(part + 0x10) = joint_matrix[3];
    if (flags & 1) {
        vec_scale(&joint_matrix[0], &joint_matrix[0], -1.0f);
    }
    if (flags & 2) {
        vec_scale(&joint_matrix[1], &joint_matrix[1], -1.0f);
    }
    if (flags & 4) {
        vec_scale(&joint_matrix[2], &joint_matrix[2], -1.0f);
    }
    moby_anim_advance(part);
    if (!(*(u16 *)(part + 0x34) & 4)) {
        moby_update_bounds(part);
    }
    copy_matrix_rows3(part + 0xC0, joint_matrix);
    mat3_normalize_columns(part + 0xC0);
    refresh_moby_spatial_bounds_from_basis(part);
    if (*(u16 *)(owner + 0x34) & 1) {
        *(u16 *)(part + 0x34) |= 0x41;
    } else {
        *(u16 *)(part + 0x34) &= ~0x41;
    }
    *(u16 *)(part + 0x34) |= 6;
}
/* localdecomp:end func_L01_0044FD88 */

/* localdecomp:start func_L01_0044FE98 */
extern f32 vec_distance(void *, void *);
extern f32 vec_distance_xy(f32 *, f32 *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern s32 moby_is_class_500_to_540(f32 *);

/* Scores a moby as a target seen from a point; lower is better: distance plus yaw error times
   distance, plus 8 when `moby_is_class_500_to_540` accepts the moby. Sets the out flag when it is beyond the
   range, or outside the yaw or elevation limit (a limit of 0 or less is ignored). */
f32 target_l01_score(f32 *from, f32 *moby, f32 ref_yaw, f32 range, f32 max_yaw, f32 max_elevation, s32 *rejected) {
    f32 dist;
    f32 yaw;
    f32 pitch;
    f32 score;
    *rejected = 0;
    dist = ((f32 (*)(f32 *, f32 *))vec_distance)(from, moby + 4);
    if (range < dist) {
        *rejected = 1;
    }
    yaw = angle_between(fast_atan2(moby[4] - from[0], moby[5] - from[1]), ref_yaw);
    pitch = angle_between(fast_atan2(vec_distance_xy(from, moby + 4), moby[6] - from[2]), 0.0f);
    if (0.0f < max_yaw && max_yaw < yaw) {
        *rejected = 1;
    }
    if (0.0f < max_elevation && max_elevation < pitch) {
        *rejected = 1;
    }
    score = dist + yaw * dist;
    if (moby_is_class_500_to_540(moby)) {
        score += 8.0f;
    }
    return score;
}
/* localdecomp:end func_L01_0044FE98 */
