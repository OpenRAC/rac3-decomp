#include "common.h"
#include "names/levels/data_41.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/breakable_prop_update.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L41_00435AA0 */
typedef union PropCentreVector {
    vu0_q q;
    f32 f[4];
} PropCentreVector;

extern u8 breakable_prop_draw_distance;
extern f32 D_001DC5FC_sda;
__asm__(".extern D_L41_00242930, 16");
extern u8 zero_vector;
extern s32 moby_state_entered(struct Moby *);
extern struct MobyHit *damage_queue_get(struct Moby *, s32, s32);
extern s32 sphere_in_view_mp(void *, s32, f32);
extern void moby_play_sound_mp(s32, s32, void *);
/* parameter order as `moby_break_apart` (L01_00451A68.c) declares it */
extern void crate_debris_spawn(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32,
                              s32, s32, s32, s32, f32, f32, s32, s32);
extern void *moby_spawn_at_moby(void *, s32, s32);
extern void moby_remove(void *);

/*
 * Update of a small breakable prop: on its first frame sets the draw distance from
 * `breakable_prop_draw_distance`; a hit of at least 5 damage, when it is on screen, plays a sound
 * and throws pieces (crate_debris_spawn), then spawns class 0x1E43 at its place
 * (moby_spawn_at_moby) and removes the prop; other hits are cleared.
 * @param moby the prop.
 */
void breakable_prop_update(struct Moby *moby) {
    struct MobyHit *hit;
    PropCentreVector centre;

    if (moby_state_entered(moby)) {
        moby->update_dist = breakable_prop_draw_distance;
    }
    hit = damage_queue_get(moby, -1, 0);
    if (hit != 0 && 5.0f <= hit->damage) {
        centre.q = *(vu0_q *)&moby->position;
        centre.f[3] = D_001DC5FC_sda;
        if (sphere_in_view_mp(&centre, 0, (f32)breakable_prop_draw_distance) >= 0) {
            moby_play_sound_mp(0, 0, moby);
            crate_debris_spawn(moby, 0x3FFF, &zero_vector, 2.0f, 4.0f, 2.0f, 4.0f, 255, 22.0f, -1.0f,
                              180, 0, 0, 35, 1.0f, 1.0f, 0, 3);
        }
        moby_spawn_at_moby(moby, 0x1E43, 0);
        moby_remove(moby);
    } else {
        moby->hit = 0xFF;
    }
}
/* localdecomp:end func_L41_00435AA0 */
