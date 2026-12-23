#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00382760 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_37E0F0;
typedef int Q_37E0F0 __attribute__((mode(TI)));
extern u8 *D_001D9A20;
extern void func_0038D3E0_00382760(void *, void *, void *);
/* Tests whether a point lies inside cuboid idx by transforming it into the cuboid's local space,
   where the box spans -1 to 1 on each axis. Returns 1 if inside; writes the local position to
   out when out is given. Returns 0 for index -1. */
s32 func_00382760(void *point, s32 cuboid_index, Q_37E0F0 *local_out) {
    V4_37E0F0 offset;
    V4_37E0F0 local;
    u8 *cuboid;
    Q_37E0F0 p, q, t;
    if (cuboid_index == -1) {
        return 0;
    }
    cuboid = D_001D9A20 + cuboid_index * 0x80;
    __asm__("lqc2 %0, %1" : "=j"(p) : "m"(*(V4_37E0F0 *)point));
    __asm__("lqc2 %0, %1" : "=j"(q) : "m"(*(V4_37E0F0 *)(cuboid + 0x30)));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(t) : "j"(p), "j"(q));
    __asm__("sqc2 %1, %0" : "=m"(offset) : "j"(t));
    offset.w = 0.0f;
    func_0038D3E0_00382760(&local, &offset, cuboid + 0x40);
    if (local_out != 0) {
        *local_out = *(Q_37E0F0 *)&local;
    }
    if (local.x >= -1.0f && local.x <= 1.0f && local.y >= -1.0f && local.y <= 1.0f && local.z >= -1.0f && local.z <= 1.0f) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_00382760 */
