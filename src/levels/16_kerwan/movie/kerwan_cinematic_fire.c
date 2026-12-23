#include "common.h"

/* localdecomp:start func_L16_004345B8 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_004345B8;
extern f32 func_003824E0(f32, f32);
extern void func_0038CF68(V4_004345B8 *out, V4_004345B8 *v, f32 r);
extern void func_003C4C18(f32 *v, f32 r);
extern void *func_L01_003AEA58(void *, void *, void *, s32, f32);
extern void *func_L01_003CD878(void *, void *, void *, s32, s32, f32);
extern s32 func_00382468(s32);
extern s32 func_L01_004AAC98(s32, s32, void *, s32);

/* Spawns a projectile from a random point in a box around the moby plus an offset, aimed back
   towards it with some jitter; the kind picks which of two spawners is used, and half the time
   it plays a sound. */
void func_L16_004345B8(void *moby, V4_004345B8 offset, V4_004345B8 min_offset, V4_004345B8 max_offset, s32 kind) {
    V4_004345B8 pos;
    V4_004345B8 start_offset;
    V4_004345B8 velocity;
    void *spawned;

    start_offset.x = func_003824E0(min_offset.x, max_offset.x);
    start_offset.y = func_003824E0(min_offset.y, max_offset.y);
    start_offset.z = func_003824E0(min_offset.z, max_offset.z);
    velocity = start_offset;
    func_0038CF68(&velocity, &velocity, -0.6f);
    func_003C4C18(&velocity.x, 0.3f);
    vec_add_ba(&pos, (u8 *)moby + 0x10, &start_offset);
    vec_add_ab(&pos, &pos, &offset);
    if (kind == 3) {
        spawned = func_L01_003AEA58(0, &velocity, &pos, 0, 0.0f);
    } else {
        spawned = func_L01_003CD878(0, &pos, &velocity, 0, 200, 0.0f);
    }
    if (spawned != 0 && func_00382468(2) == 0) {
        func_L01_004AAC98(0, 0, spawned, 0x1F7C);
    }
}
/* localdecomp:end func_L16_004345B8 */
