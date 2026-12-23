#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"

/* localdecomp:start func_L24_0035A470 */
typedef int Q_0035A470 __attribute__((mode(TI)));
extern f32 hover_enemy_height_offset;
__asm__(".extern D_L24_001DD5C8, 4");
extern f32 vec_distance_xy(void *, void *);
extern f32 hover_enemy_search_radius(void *);
extern s32 coll_line(void *, void *, s32, void *, s32);

/* Returns 1 when the enemy has a sighted target in range and no collision blocks the line from
   just above itself to just above the target. */
s32 hover_enemy_can_see_target(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 from[4] __attribute__((aligned(16)));
    f32 to[4] __attribute__((aligned(16)));

    if (*(s16 *)(pvars + 0x144) != 1) return 0;
    if (*(u8 **)(pvars + 0x140) == 0) return 0;
    if (*(s32 *)(pvars + 0x180) != -1) {
        f32 distance = vec_distance_xy(pvars + 0x130, moby + 0x10);
        if (hover_enemy_search_radius(moby) < distance) return 0;
    }
    *(Q_0035A470 *)from = *(Q_0035A470 *)(moby + 0x10);
    from[2] += hover_enemy_height_offset;
    *(Q_0035A470 *)to = *(Q_0035A470 *)(*(u8 **)(pvars + 0x140) + 0x10);
    to[2] += 0.4f;
    return coll_line(from, to, 2, 0, 0) == 0;
}
/* localdecomp:end func_L24_0035A470 */
