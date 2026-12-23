#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L09_003BF2F8.c, which this file was cut from */
extern void vec_scale(void *, void *, f32);

/* localdecomp:start func_L09_003BF9B8 */
extern void vec_scale(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
__asm__(".extern D_001A4C60, 16");
extern u8 hero_position[];

/* Returns 1 if the hero is less than 5 units ahead of the moby along its forward axis, or
   anywhere behind that point. */
s32 boss_is_hero_close_ahead(u8 *boss) {
    u8 *forward = boss + 0xC0;
    vu0_v4 points[2];

    vec_scale(points, forward, 5.0f);
    vec_add_ba(points, boss + 0x10, points);
    vec_sub_ba(&points[1], points, hero_position);
    *(s32 *)((u8 *)points + 0x18) = 0;
    return vec3_dot(forward, &points[1]) > 0.0f;
}
/* localdecomp:end func_L09_003BF9B8 */
