#include "common.h"

/* localdecomp:start func_L39_005F0FA0 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_005F0FA0;
extern V4_005F0FA0 D_L39_0024DE00;
extern V4_005F0FA0 D_L39_0025F760;
extern s32 D_001FE020[];
extern void func_00382580(void *, f32, f32);
extern s32 func_003D3CB0(void *, void *, s32, s32, s32);
extern void func_0038CE20(void *, void *, f32);

/* Picks a random point 0.5 to 6 units from origin (the listener if null); if something blocks
   the line to it, pulls the point back to three quarters of the way to the hit. */
void func_L39_005F0FA0(void *point_out, void *origin) {
    if (origin == 0) {
        origin = &D_L39_0024DE00;
    }
    func_00382580(point_out, 0.5f, 6.0f);
    vec_add_ab(point_out, point_out, origin);
    if (func_003D3CB0(origin, point_out, 0x82, D_001FE020[0x11], 0) != 0) {
        vec_sub_ba(point_out, &D_L39_0025F760, origin);
        func_0038CE20(point_out, point_out, 0.75f);
        vec_add_ba(point_out, point_out, origin);
    }
}
/* localdecomp:end func_L39_005F0FA0 */

/* localdecomp:start func_L39_005F1058 */
extern void func_L01_0040E6B8(void *, void *, f32);
extern f32 func_L01_0040E548(void *, void *);

/* Tests whether a sound is occluded: traces from the given point towards the sound (pulled in
   toward the listener and capped at 64 units), ignoring the sound's own moby. Returns 0 if the
   two are more than 30 units apart or nothing is hit. */
s32 func_L39_005F1058(u8 *sound, void *from, void *listener) {
    vu0_v4 target;

    if (listener == 0) {
        listener = &D_L39_0024DE00;
    }
    vec_sub_ba(&target, sound + 0x20, listener);
    func_0038CE20(&target, &target, 0.75f);
    func_L01_0040E6B8(&target, &target, 64.0f);
    vec_add_ba(&target, &target, listener);
    if (900.0f < func_L01_0040E548(from, &target)) {
        return 0;
    }
    return func_003D3CB0(from, &target, 0x82, *(s32 *)(sound + 0x1C), 0);
}
/* localdecomp:end func_L39_005F1058 */
