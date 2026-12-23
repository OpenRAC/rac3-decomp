#include "common.h"

/* declared by functions of L01_0044E130.c, which this file was cut from */
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CF00(void *, void *);
extern void func_0038D590(void *, void *);

/* localdecomp:start func_L01_0044FD88 */
typedef int s128_44CB08 __attribute__((mode(TI)));

extern void func_003C2EC0(u8 *, int, s128_44CB08 *);
extern void func_0038CE20(void *, void *, f32);
extern void func_003C6FE0(u8 *);
extern void func_003C7C38(u8 *);
extern void func_0038D590(void *, void *);
extern void func_L01_00448E10(void *);
extern void func_003C7DD8(u8 *);

/* Puts a held moby on a joint of its owner: the part takes the joint's position and axes, flags
   1, 2 and 4 negating the first, second and third axis. It is then animated, takes mode bits
   0x41 from the owner and always gets bits 6. */
void func_L01_0044FD88(u8 *owner, u8 *part, int joint, int flags) {
    s128_44CB08 joint_matrix[4];

    func_003C2EC0(owner, joint, joint_matrix);
    *(s128_44CB08 *)(part + 0x10) = joint_matrix[3];
    if (flags & 1) {
        func_0038CE20(&joint_matrix[0], &joint_matrix[0], -1.0f);
    }
    if (flags & 2) {
        func_0038CE20(&joint_matrix[1], &joint_matrix[1], -1.0f);
    }
    if (flags & 4) {
        func_0038CE20(&joint_matrix[2], &joint_matrix[2], -1.0f);
    }
    func_003C6FE0(part);
    if (!(*(u16 *)(part + 0x34) & 4)) {
        func_003C7C38(part);
    }
    func_0038D590(part + 0xC0, joint_matrix);
    func_L01_00448E10(part + 0xC0);
    func_003C7DD8(part);
    if (*(u16 *)(owner + 0x34) & 1) {
        *(u16 *)(part + 0x34) |= 0x41;
    } else {
        *(u16 *)(part + 0x34) &= ~0x41;
    }
    *(u16 *)(part + 0x34) |= 6;
}
/* localdecomp:end func_L01_0044FD88 */

/* localdecomp:start func_L01_0044FE98 */
extern f32 func_0038CF00(void *, void *);
extern f32 func_0038CF38(f32 *, f32 *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern s32 func_003C4B50(f32 *);

/* Scores a moby as a target seen from a point; lower is better: distance plus yaw error times
   distance, plus 8 when func_003C4B50 accepts the moby. Sets the out flag when it is beyond the
   range, or outside the yaw or elevation limit (a limit of 0 or less is ignored). */
f32 func_L01_0044FE98(f32 *from, f32 *moby, f32 ref_yaw, f32 range, f32 max_yaw, f32 max_elevation, s32 *rejected) {
    f32 dist;
    f32 yaw;
    f32 pitch;
    f32 score;
    *rejected = 0;
    dist = ((f32 (*)(f32 *, f32 *))func_0038CF00)(from, moby + 4);
    if (range < dist) {
        *rejected = 1;
    }
    yaw = func_0038DBA0(func_0038D160(moby[4] - from[0], moby[5] - from[1]), ref_yaw);
    pitch = func_0038DBA0(func_0038D160(func_0038CF38(from, moby + 4), moby[6] - from[2]), 0.0f);
    if (0.0f < max_yaw && max_yaw < yaw) {
        *rejected = 1;
    }
    if (0.0f < max_elevation && max_elevation < pitch) {
        *rejected = 1;
    }
    score = dist + yaw * dist;
    if (func_003C4B50(moby)) {
        score += 8.0f;
    }
    return score;
}
/* localdecomp:end func_L01_0044FE98 */
