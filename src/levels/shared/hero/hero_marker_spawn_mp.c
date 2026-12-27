#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_hero_records.h"

/* localdecomp:start func_L39_0055D598 */
extern s32 mp_last_local_player_index[];
extern u8 *mp_moby_instances __attribute__((section(".data")));
extern u8 *mp_moby_instances_last __attribute__((section(".data")));
extern f32 hero_marker_cached_height;
__asm__(".extern D_L39_0024B3C0, 4");
extern u8 hero_marker_team_colors[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B3B8, 8");
extern u8 *moby_spawn(s32, s32);
extern void moby_update_bounds(void *);


/* Spawns a marker moby (class 0x1935) for a hero, colored by his team, and returns it; returns 0
   for a local hero when `mp_last_local_player_index` is 0, or when no moby is free. It also caches, once, a
   height 10 above the first moby of class 0x1C57. */
struct Moby *hero_marker_spawn_mp(struct HeroMarkerSpawnHero *hero) {
    struct Moby *marker;
    if (mp_last_local_player_index[0] == 0 && hero->unk_1A14 != 0) {
        return 0;
    }
    marker = (struct Moby *)moby_spawn(0x1935, 0x80);
    if (marker != 0) {
        u8 **owner_slot = marker->pvar;
        if (hero_marker_cached_height == 0.0f) {
            struct Moby *moby;
            for (moby = mp_moby_instances; moby < mp_moby_instances_last; moby++) {
                if (moby->oclass == 0x1C57) {
                    hero_marker_cached_height = moby->position.z + 10.0f;
                    break;
                }
            }
        }
        marker->update_dist = 0xFF;
        marker->in_view = 1;
        marker->mode_flags |= 0x110;
        marker->draw_dist = 0;
        marker->state = 0;
        marker->glow_color = ((s32 *)hero_marker_team_colors)[hero->unk_2548];
        *owner_slot = hero;
        marker->mode_flags |= 0x41;
        moby_update_bounds(marker);
    }
    return marker;
}
/* localdecomp:end func_L39_0055D598 */
