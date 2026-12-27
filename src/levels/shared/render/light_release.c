#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/hero_types.h"


/* localdecomp:start func_L30_0034DAC0 */
extern void light_remove(s32);

/* Frees the light held by a handle, if any, and sets the handle to -1. */
void light_release(s32 *light_handle) {
    if (*light_handle != -1) {
        light_remove(*light_handle);
        *light_handle = -1;
    }
}
/* localdecomp:end func_L30_0034DAC0 */

LINKER_REMNANT("asm/levels", func_L30_0034DB08);

/* localdecomp:start func_L30_0034DB30 */
extern f32 hero_position[];
extern f32 vidcomic_wall_probe_x_offset;
extern s32 coll_line(GatlingVec4 *, GatlingVec4 *, s32, struct Moby *, s32);
/* Casts a line to the moby from just to the hero's side of it on the x axis, and returns 1 when
   something is in the way. */
s32 vidcomic_moby_behind_wall(struct Moby *moby) {
    GatlingVec4 from;
    f32 hero_x = hero_position[0];
    from.q = *(vu0_q *)&moby->position;
    if (hero_x < moby->position.x) {
        from.f[0] = hero_x - vidcomic_wall_probe_x_offset;
    } else {
        from.f[0] = hero_x + vidcomic_wall_probe_x_offset;
    }
    return coll_line(&from, &moby->position, 2, moby, 0) != 0;
}
/* localdecomp:end func_L30_0034DB30 */

/* localdecomp:start func_L30_0034DBA0 */
extern s32 rand_int(s32, s32);

/* Returns a random color with each of its four bytes chosen between the matching bytes of two
   colors. */
s32 rand_color_between(s32 color_a, s32 color_b) {
    s32 a0 = (color_a >> 24) & 0xFF;
    s32 a1 = (color_a >> 16) & 0xFF;
    s32 a2 = (color_a >> 8) & 0xFF;
    s32 a3 = color_a & 0xFF;
    s32 b0 = (color_b >> 24) & 0xFF;
    s32 b1 = (color_b >> 16) & 0xFF;
    s32 b2 = (color_b >> 8) & 0xFF;
    s32 b3 = color_b & 0xFF;
    s32 c0 = rand_int(a0, b0);
    s32 c1 = rand_int(a1, b1);
    s32 c2 = rand_int(a2, b2);
    s32 c3 = rand_int(a3, b3);
    return (c0 << 24) | (c1 << 16) | (c2 << 8) | c3;
}
/* localdecomp:end func_L30_0034DBA0 */
