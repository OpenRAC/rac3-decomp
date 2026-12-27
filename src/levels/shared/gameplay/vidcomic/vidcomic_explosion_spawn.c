#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L30_003B3200 */
typedef struct {
    /* 0x00 */ u8 pad[2];
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 alpha_c;
    /* 0x0D */ u8 alpha_d;
    /* 0x0E */ u8 alpha_e;
    /* 0x0F */ u8 unk_0F;
} VidcomicExplosionVars;
extern f32 vidcomic_explosion_spawn_y_offset;
extern u8 vidcomic_explosion_ring_start_alpha;
extern u8 vidcomic_explosion_glow_start_alpha;
extern u8 vidcomic_explosion_shock_start_alpha;
extern u8 D_L30_001DEC33;
extern struct Moby *moby_spawn(s32, s32);
extern void moby_set_state(struct Moby *, s32, s32);
/* Spawns the explosion effect moby (class 0x1D71) a little below the position (by `vidcomic_explosion_spawn_y_offset`
   in y), with its four starting alphas and the given value in pvars+2. Returns it, or 0. */
struct Moby *vidcomic_explosion_spawn(vu0_v4 *position, s32 param) {
    struct Moby *moby = moby_spawn(7537, 16);
    if (moby == 0) {
        return 0;
    } else {
        VidcomicExplosionVars *pvars;
        moby->update_dist = 255;
        moby->draw_dist = 255;
        pvars = moby->pvar;
        *(vu0_q *)&moby->position = *(vu0_q *)position;
        moby->position.y -= vidcomic_explosion_spawn_y_offset;
        pvars->alpha_c = vidcomic_explosion_ring_start_alpha;
        pvars->alpha_d = vidcomic_explosion_glow_start_alpha;
        pvars->alpha_e = vidcomic_explosion_shock_start_alpha;
        pvars->unk_0F = D_L30_001DEC33;
        pvars->unk_02 = param;
        pvars->unk_04 = 0;
        pvars->unk_08 = 0;
        moby_set_state(moby, 0, -1);
    }
    return moby;
}
/* localdecomp:end func_L30_003B3200 */
