#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_4.h"
#include "structs/moby.h"

/* localdecomp:start func_L32_0039FE78 */
#include "vu0.h"
extern struct Moby *moby_spawn(s32, s32);
extern void vidcomic_enemy_1946_init_vars(struct Moby *, s32);
extern void vidcomic_enemy_set_state(struct Moby *, s32);
extern s32 vidcomic4_counted_enemy_count;
__asm__(".extern D_L32_001DE4EC, 4");
extern s32 vidcomic4_counted_enemy_limit;
__asm__(".extern D_L32_001DE4F0, 4");

/* Spawns a vid-comic enemy of class 0x1946 at pos following the given path shapes, optionally
   overriding two settings. With flag 1 it counts against a limit. Returns the moby, or 0. */
struct Moby *vidcomic_enemy_1946_spawn(vu0_q *pos, s32 shapes, s32 flags, f32 *value_78, f32 *value_74) {
    struct Moby *moby;
    struct VidcomicEnemy1946Vars *pvars;

    if ((flags & 1) && !(vidcomic4_counted_enemy_count < vidcomic4_counted_enemy_limit)) {
        return 0;
    }
    moby = moby_spawn(0x1946, 0x190);
    if (moby == 0) {
        return 0;
    }
    if (flags & 1) {
        vidcomic4_counted_enemy_count++;
    }
    *(vu0_q *)&moby->position = *pos;
    moby->update_dist = 0xFF;
    moby->draw_dist = 0x40;
    pvars = moby->pvar;
    qzero(&pvars->unk_20);
    pvars->unk_20.z = -1.0f;
    pvars->position = moby->position;
    pvars->flags = flags;
    vidcomic_enemy_1946_init_vars(moby, shapes);
    if (value_78) {
        pvars->unk_78 = *value_78;
    }
    if (value_74) {
        pvars->unk_74 = *value_74;
    }
    if (pvars->flags & 0x10) {
        vidcomic_enemy_set_state(moby, 4);
    } else {
        vidcomic_enemy_set_state(moby, 2);
    }
    return moby;
}
/* localdecomp:end func_L32_0039FE78 */
