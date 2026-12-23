#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"

typedef struct { s32 cuboid; f32 open_amount; } PhoenixHingedCoverVars;
typedef struct { u8 pad0[0x20]; u8 state; u8 pad1[0x47]; PhoenixHingedCoverVars *s; u8 pad2[0x3C]; u8 fA8; u8 padA9; s16 hAA; u8 padAC[0x48]; f32 fF4; } PhoenixHingedCoverMoby;
typedef struct { u8 pad[0x20]; PhoenixHingedCoverMoby *q; } PhoenixHingedCoverHit;

/* localdecomp:start func_L03_003A20E0 */
extern f32 phoenix_hinged_cover_open_rate; __asm__(".extern D_001DE3E0, 4");
extern f32 phoenix_hinged_cover_open_degrees; __asm__(".extern D_001DE3DC, 4");
extern u8 hero_position[];
extern void phoenix_hinged_cover_init(void *);
extern int phoenix_hinged_cover_flags_complete();
extern void moby_set_state(void *, s32, s32);
extern PhoenixHingedCoverHit *damage_queue_get(void *, s32, s32);
extern void help_show(s32, s32);
extern s32 point_in_cuboid(void *, s32, s32);
extern f32 cosine_ease(f32, f32, f32);

/* Update for a hinged cover. Unlocks for good once progress flags 0xB0-0xBE are all set;
   otherwise a hit from class 0x47 shows message 0xA18. While the hero is in its cuboid it swings
   open, and closes again when he leaves. */
void phoenix_hinged_cover_update(PhoenixHingedCoverMoby *moby) {
    PhoenixHingedCoverVars *pvars;
    PhoenixHingedCoverHit *hit;
    phoenix_hinged_cover_init(moby);
    pvars = moby->s;
    switch (moby->state) {
    case 1:
        if (phoenix_hinged_cover_flags_complete(moby)) {
            moby_set_state(moby, 5, -1);
        } else {
            hit = damage_queue_get(moby, 0x30000, 0);
            if (hit != 0) {
                moby->fA8 = 0xFF;
                if (hit->q != 0) {
                    if (hit->q->hAA == 0x47) {
                        help_show(0xA18, 5);
                    }
                }
            }
        }
        break;
    case 2:
        pvars->open_amount = pvars->open_amount + phoenix_hinged_cover_open_rate * 1.2f;
        if (pvars->open_amount >= 1.0f) {
            pvars->open_amount = 1.0f;
            moby_set_state(moby, 3, -1);
        }
        moby->fF4 = cosine_ease(0.0f, phoenix_hinged_cover_open_degrees * 0.017453292f, pvars->open_amount);
        if (point_in_cuboid(hero_position, pvars->cuboid, 0) == 0) {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 3:
        if (point_in_cuboid(hero_position, pvars->cuboid, 0) == 0) {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        pvars->open_amount = pvars->open_amount - phoenix_hinged_cover_open_rate * 1.2f;
        if (pvars->open_amount <= 0.0f) {
            pvars->open_amount = 0.0f;
            moby_set_state(moby, 5, -1);
        }
        moby->fF4 = cosine_ease(0.0f, phoenix_hinged_cover_open_degrees * 0.017453292f, pvars->open_amount);
        if (point_in_cuboid(hero_position, pvars->cuboid, 0) != 0) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 5:
        if (point_in_cuboid(hero_position, pvars->cuboid, 0) != 0) {
            moby_set_state(moby, 2, -1);
        }
        break;
    }
}
/* localdecomp:end func_L03_003A20E0 */
