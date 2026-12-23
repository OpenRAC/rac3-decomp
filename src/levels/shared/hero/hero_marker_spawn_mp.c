#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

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

typedef struct HeroMarkerMoby {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0xF];
    u8 f30;
    u8 f31;
    s16 f32;
    u16 f34;
    u8 pad36[0x32];
    u8 **f68;
    u8 pad6C[0xC];
    s32 f78;
} HeroMarkerMoby;

/* Spawns a marker moby (class 0x1935) for a hero, colored by his team, and returns it; returns 0
   for a local hero when `mp_last_local_player_index` is 0, or when no moby is free. It also caches, once, a
   height 10 above the first moby of class 0x1C57. */
HeroMarkerMoby *hero_marker_spawn_mp(u8 *hero) {
    HeroMarkerMoby *marker;
    if (mp_last_local_player_index[0] == 0 && hero[0x1A14] != 0) {
        return 0;
    }
    marker = (HeroMarkerMoby *)moby_spawn(0x1935, 0x80);
    if (marker != 0) {
        u8 **owner_slot = marker->f68;
        if (hero_marker_cached_height == 0.0f) {
            u8 *moby;
            for (moby = mp_moby_instances; moby < mp_moby_instances_last; moby += 0x100) {
                if (*(s16 *)(moby + 0xAA) == 0x1C57) {
                    hero_marker_cached_height = *(f32 *)(moby + 0x18) + 10.0f;
                    break;
                }
            }
        }
        marker->f30 = 0xFF;
        marker->f31 = 1;
        marker->f34 |= 0x110;
        marker->f32 = 0;
        marker->f20 = 0;
        marker->f78 = ((s32 *)hero_marker_team_colors)[*(s32 *)(hero + 0x2548)];
        *owner_slot = hero;
        marker->f34 |= 0x41;
        moby_update_bounds(marker);
    }
    return marker;
}
/* localdecomp:end func_L39_0055D598 */
