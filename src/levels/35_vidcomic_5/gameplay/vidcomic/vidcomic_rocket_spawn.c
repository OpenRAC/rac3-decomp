#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_35.h"
#include "pvars/vidcomic_5.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/vidcomic_5_records.h"

/* localdecomp:start func_L35_003A5780 */
extern struct Moby *moby_spawn(s32, s32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 vidcomic_rocket_acceleration;
extern f32 vidcomic_rocket_scale;
extern f32 D_L35_001DEA98_003A5780;
extern const s32 vidcomic_rocket_lifetime;
__asm__(".extern D_L35_001DEA74, 4");
__asm__(".extern D_L35_001DEA84, 4");
__asm__(".extern D_L35_001DEA98_003A5780, 4");
__asm__(".extern D_L35_001DEA9C, 4");

/* Spawns a rocket at pos flying at angle ang in the x/z plane, with its starting velocity,
   acceleration and lifetime. Returns the moby, or 0 if none is free. */
struct Moby *vidcomic_rocket_spawn(void *pos, f32 angle) {
    struct Moby *moby = moby_spawn(0x19FB, 0x80);
    struct VidcomicRocketVars *pvars;

    if (moby == 0) {
        return 0;
    }
    moby->update_dist = 0xFF;
    moby->draw_dist = 0x40;
    pvars = moby->pvar;
    moby->scale = vidcomic_rocket_scale * moby->pclass->scale;
    *(vu0_q *)&moby->position = *(vu0_q *)pos;
    pvars->angle = angle;
    pvars->push.x = fast_cos(angle) * D_L35_001DEA98_003A5780;
    pvars->push.z = fast_sin(pvars->angle) * D_L35_001DEA98_003A5780;
    *(s32 *)&pvars->push.y = 0;
    pvars->unk_00.x = fast_cos(pvars->angle) * vidcomic_rocket_acceleration;
    pvars->unk_00.z = fast_sin(pvars->angle) * vidcomic_rocket_acceleration;
    pvars->unk_28 = -1;
    pvars->unk_24 = vidcomic_rocket_lifetime;
    *(s32 *)&pvars->unk_00.y = 0;
    return moby;
}
/* localdecomp:end func_L35_003A5780 */

/* localdecomp:start func_L35_003A5878 */
/* Raises the height (+8) of every active 0x20-byte entry in the moby's pvars by rise, capped at
   max_height. */
void vidcomic_hazard_raise_entries(struct Moby *moby, f32 rise, f32 max_height) {
    f32 height;
    s32 i;
    struct VidcomicHazardRaiseEntriesVars *pvars;
    struct VidcomicHazardRaiseEntriesEntry *entry;

    if (moby != 0) {
        pvars = moby->pvar;
        entry = (void *)pvars + 0x60;
        if (pvars != 0) {
            i = 0;
            if ((pvars->unk_20) > 0) {
                do {
                    if ((entry->unk_14) != -1) {
                        height = (entry->unk_08) + rise;
                        entry->unk_08 = height;
                        if (max_height < height) {
                            entry->unk_08 = max_height;
                        }
                    }
                    i += 1;
                    entry = (struct VidcomicHazardRaiseEntriesEntry *)((u8 *)entry + 0x20);
                } while (i < (pvars->unk_20));
            }
        }
    }
}
/* localdecomp:end func_L35_003A5878 */

/* localdecomp:start func_L35_003A58E8 */
void vidcomic_hazard_build_surface(void *);
void vidcomic_hazard_touch_hero(void *);
void vidcomic_hazard_init(void *);
void vidcomic_hazard_rise(void *);
void vidcomic_hazard_wait(void *);

/* Update of the rising hazard (probably acid or lava): runs the init, waiting or rising state,
   then rebuilds the surface and checks whether the hero is in it. */
void vidcomic_hazard_update(struct Moby *moby) {
    u8 state;

    state = moby->state;
    switch (state) {                              /* irregular */
    case 0:
        vidcomic_hazard_init(moby);
        break;
    case 1:
        vidcomic_hazard_wait(moby);
        break;
    case 2:
        vidcomic_hazard_rise(moby);
        break;
    }
    vidcomic_hazard_build_surface(moby);
    vidcomic_hazard_touch_hero(moby);
}
/* localdecomp:end func_L35_003A58E8 */
