#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L24_0035A470 */
extern f32 hover_enemy_height_offset;
__asm__(".extern D_L24_001DD5C8, 4");
extern f32 vec_distance_xy(void *, void *);
extern f32 hover_enemy_search_radius(void *);
extern s32 coll_line(void *, void *, s32, void *, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} HoverEnemyVarsUnk140;


/* Returns 1 when the enemy has a sighted target in range and no collision blocks the line from
   just above itself to just above the target. */
s32 hover_enemy_can_see_target(struct Moby *moby) {
    struct HoverEnemyVars *pvars = moby->pvar;
    f32 from[4] __attribute__((aligned(16)));
    f32 to[4] __attribute__((aligned(16)));

    if (pvars->target_info.valid != 1) return 0;
    if (pvars->target_info.target == 0) return 0;
    if (pvars->zone != -1) {
        f32 distance = vec_distance_xy(&pvars->target_info.position, &moby->position);
        if (hover_enemy_search_radius(moby) < distance) return 0;
    }
    *(vu0_q *)from = *(vu0_q *)&moby->position;
    from[2] += hover_enemy_height_offset;
    *(vu0_q *)to = ((HoverEnemyVarsUnk140 *)pvars->target_info.target)->unk_10;
    to[2] += 0.4f;
    return coll_line(from, to, 2, 0, 0) == 0;
}
/* localdecomp:end func_L24_0035A470 */
