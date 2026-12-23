#include "common.h"

typedef struct {
    void (*f0)(void *);
    void (*f4)(void *);
} S_3AC810;

/* declared by functions of L13_003ADA98.c, which this file was cut from */
extern void func_003C3A10(u8 *, s32, s32, s32);
extern void func_L13_003AEB48(void *);
extern void func_L13_003AEBC8(void *);

/* localdecomp:start func_L13_003AEB48 */
extern f32 D_L13_001DE678;
__asm__(".extern D_L13_001DE678, 4");
extern f32 D_L13_001DE67C;
__asm__(".extern D_L13_001DE67C, 4");
extern f32 D_L13_001DE680;
__asm__(".extern D_L13_001DE680, 4");
extern void func_L13_003AF048(u8 *, f32, f32, f32);
extern void func_003C3A10(u8 *, s32, s32, s32);

/* Applies the first set of movement speeds and accelerations to the walker and plays animation
   2. */
void func_L13_003AEB48(void *moby_arg) {
    u8 *moby = moby_arg;
    func_L13_003AF048(*(u8 **)(moby + 0x68) + 0x150, D_L13_001DE678 * 0.020000001f, D_L13_001DE67C * 0.00040000002f, D_L13_001DE680 * 0.00040000002f);
    if (moby[0x43] != 2) {
        func_003C3A10(moby, 2, 0, 10);
    }
}
/* localdecomp:end func_L13_003AEB48 */

/* localdecomp:start func_L13_003AEBC8 */
extern f32 D_L13_001DE684;
__asm__(".extern D_L13_001DE684, 4");
extern f32 D_L13_001DE688;
__asm__(".extern D_L13_001DE688, 4");
extern f32 D_L13_001DE68C;
__asm__(".extern D_L13_001DE68C, 4");
extern void func_L13_003AF048(u8 *, f32, f32, f32);
extern void func_003C3A10(u8 *, s32, s32, s32);

/* Applies the second set of movement speeds and accelerations to the walker and plays animation
   3. */
void func_L13_003AEBC8(void *moby_arg) {
    u8 *moby = moby_arg;
    func_L13_003AF048(*(u8 **)(moby + 0x68) + 0x150, D_L13_001DE684 * 0.020000001f, D_L13_001DE688 * 0.00040000002f, D_L13_001DE68C * 0.00040000002f);
    if (moby[0x43] != 3) {
        func_003C3A10(moby, 3, 0, 8);
    }
}
/* localdecomp:end func_L13_003AEBC8 */

/* localdecomp:start func_L13_003AEC48 */
#include "vu0.h"
extern f32 D_L13_001DE6DC, D_L13_001DE6E0, D_L13_001DE6EC;
__asm__(".extern D_L13_001DE6DC, 4");
__asm__(".extern D_L13_001DE6E0, 4");
__asm__(".extern D_L13_001DE6EC, 4");
extern void func_L01_0044EAE0(void *, void *, void *, f32, f32, f32);

/* Hovers in place: bobs the moby, stops its movement and turning, and eases its tilt back to
   level. */
void func_L13_003AEC48(u8 *moby) {
    f32 *moby_floats = (f32 *)moby;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 keep;

    func_L01_0044EAE0(moby, pvars + 0x3B0, pvars + 0x3B4, D_L13_001DE6DC, D_L13_001DE6E0 * 0.017453292f * 0.020000001f, -1.0f);
    qzero(pvars + 0x1F0);
    keep = 1.0f - D_L13_001DE6EC;
    *(s32 *)(pvars + 0x204) = 0;
    moby_floats[0xF0 / 4] *= keep;
    moby_floats[0xF4 / 4] *= keep;
}
/* localdecomp:end func_L13_003AEC48 */

/* localdecomp:start func_L13_003AECE0 */
__asm__(".extern D_L13_001DE6DC, 4");
__asm__(".extern D_L13_001DE6E0, 4");
extern f32 D_L13_001DE6DC;
extern f32 D_L13_001DE6E0;
extern s32 func_L01_0045A748(void *);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);
extern void func_L13_003AEEB0(u8 *, u8 *, f32);
extern f32 func_0038D160(f32, f32);
extern void func_L01_00448890(void *, void *, s32, f32, f32, f32, f32);

/* One frame of flying to a point (passed through in a1): steps the walker without the bob
   offset, reapplies the bob, tilts with the motion and turns towards the target. Returns the
   walker's flags. */
s32 func_L13_003AECE0(u8 *moby) {
    u8 *pvars;
    s32 result;
    f32 angle;
    u8 *yaw = moby + 0xF8;

    pvars = *(u8 **)(moby + 0x68);
    *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) - *(f32 *)(pvars + 0x3B4);
    result = func_L01_0045A748(moby);
    angle = func_0038DAB8(*(f32 *)(pvars + 0x3B0), D_L13_001DE6E0 * 0.017453292f * 0.020000001f);
    *(f32 *)(pvars + 0x3B0) = angle;
    *(f32 *)(pvars + 0x3B4) = func_0038D0B0(angle) * D_L13_001DE6DC;
    *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) + *(f32 *)(pvars + 0x3B4);
    func_L13_003AEEB0(moby, pvars + 0x1F0, *(f32 *)(pvars + 0x204));
    angle = func_0038D160(*(f32 *)(pvars + 0x130) - *(f32 *)(moby + 0x10), *(f32 *)(pvars + 0x134) - *(f32 *)(moby + 0x14));
    func_L01_00448890(yaw, pvars + 0x204, 0, angle, *(f32 *)(pvars + 0x164), *(f32 *)(pvars + 0x168), *(f32 *)(pvars + 0x16C));
    return result;
}
/* localdecomp:end func_L13_003AECE0 */

/* localdecomp:start func_L13_003AEDD8 */
extern s32 func_L01_0045BDE8(void *, s32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D160(f32, f32);
extern s32 func_L01_0045BD10(void *, f32);
extern void func_L13_003AEEB0(u8 *, u8 *, f32);
extern f32 D_L13_001DE6E0;
__asm__(".extern D_L13_001DE6E0, 4");
extern f32 D_L13_001DE6DC;
__asm__(".extern D_L13_001DE6DC, 4");

/* Like func_L13_003AECE0, but follows the path with this index. Returns the path follower's
   result. */
s32 func_L13_003AEDD8(u8 *moby, s32 path_index) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 result;
    f32 angle;

    *(f32 *)(moby + 0x18) -= *(f32 *)(pvars + 0x3B4);
    result = func_L01_0045BDE8(moby, path_index);
    angle = func_0038DAB8(*(f32 *)(pvars + 0x3B0), D_L13_001DE6E0 * 0.017453292f * 0.020000001f);
    *(f32 *)(pvars + 0x3B0) = angle;
    *(f32 *)(pvars + 0x3B4) = func_0038D0B0(angle) * D_L13_001DE6DC;
    *(f32 *)(moby + 0x18) += *(f32 *)(pvars + 0x3B4);
    func_L13_003AEEB0(moby, pvars + 0x1F0, *(f32 *)(pvars + 0x204));
    func_L01_0045BD10(moby, func_0038D160(*(f32 *)(pvars + 0x130) - *(f32 *)(moby + 0x10), *(f32 *)(pvars + 0x134) - *(f32 *)(moby + 0x14)));
    return result;
}
/* localdecomp:end func_L13_003AEDD8 */

/* localdecomp:start func_L13_003AEEB0 */
__asm__(".extern D_L13_001DE6E8, 4");
__asm__(".extern D_L13_001DE6EC, 4");
__asm__(".extern D_L13_001DE6E4, 4");
__asm__(".extern D_L13_001DE660, 4");
extern f32 D_L13_001DE6E8;
extern f32 D_L13_001DE6EC;
extern f32 D_L13_001DE6E4;
extern f32 D_L13_001DE660;
extern f32 func_0038CE68(void *, void *);

/* Tilts a flying moby: roll follows the sideways velocity and the turn rate, pitch follows the
   forward velocity, both eased. */
void func_L13_003AEEB0(u8 *moby, u8 *velocity, f32 turn_speed) {
    f32 roll_limit;
    f32 pitch_limit;
    f32 roll_target;
    f32 pitch_target;

    f32 roll = *(f32 *)(moby + 0xF0);
    roll_limit = -(D_L13_001DE6E4 * 0.017453292f);
    *(f32 *)(moby + 0xF0) = roll - turn_speed * D_L13_001DE6E8 * D_L13_001DE6EC;
    roll_target = (func_0038CE68(velocity, moby + 0xD0) / (D_L13_001DE660 * 0.020000001f) < 1.0f)
            ? roll_limit * (func_0038CE68(velocity, moby + 0xD0) / (D_L13_001DE660 * 0.020000001f))
            : roll_limit;
    pitch_limit = D_L13_001DE6E4 * 0.017453292f;
    *(f32 *)(moby + 0xF0) = *(f32 *)(moby + 0xF0) * (1.0f - D_L13_001DE6EC) + roll_target * D_L13_001DE6EC;
    pitch_target = (func_0038CE68(velocity, moby + 0xC0) / (D_L13_001DE660 * 0.020000001f) < 1.0f)
            ? pitch_limit * (func_0038CE68(velocity, moby + 0xC0) / (D_L13_001DE660 * 0.020000001f))
            : pitch_limit;
    *(f32 *)(moby + 0xF4) = *(f32 *)(moby + 0xF4) * (1.0f - D_L13_001DE6EC) + pitch_target * D_L13_001DE6EC;
}
/* localdecomp:end func_L13_003AEEB0 */
