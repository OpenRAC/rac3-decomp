#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/collision/point_in_cuboid.h"
#include "vu0.h"
#include "structs/cuboid.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00382760 */
extern u8 *level_cuboids;
extern void vec_rotate_by_matrix(void *, void *, void *);


/* Tests whether a point lies inside cuboid idx by transforming it into the cuboid's local space,
   where the box spans -1 to 1 on each axis. Returns 1 if inside; writes the local position to
   out when out is given. Returns 0 for index -1. */
s32 point_in_cuboid(void *point, s32 cuboid_index, vu0_q *local_out) {
    vu0_v4 offset;
    vu0_v4 local;
    u8 *cuboid;
    vu0_q p, q, t;
    if (cuboid_index == -1) {
        return 0;
    }
    cuboid = level_cuboids + cuboid_index * 0x80;
    __asm__("lqc2 %0, %1" : "=j"(p) : "m"(*(vu0_v4 *)point));
    __asm__("lqc2 %0, %1" : "=j"(q) : "m"(((Cuboid *)cuboid)->position));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(t) : "j"(p), "j"(q));
    __asm__("sqc2 %1, %0" : "=m"(offset) : "j"(t));
    offset.w = 0.0f;
    vec_rotate_by_matrix(&local, &offset, cuboid + 0x40);
    if (local_out != 0) {
        *local_out = *(vu0_q *)&local;
    }
    if (local.x >= -1.0f && local.x <= 1.0f && local.y >= -1.0f && local.y <= 1.0f && local.z >= -1.0f && local.z <= 1.0f) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_00382760 */
