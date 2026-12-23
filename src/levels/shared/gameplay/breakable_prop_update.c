#include "common.h"
#include "names/levels/data_41.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_41.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/breakable_prop_update.h"

/* localdecomp:start func_L41_00435AA0 */
typedef int u128_00435AA0 __attribute__((mode(TI)));
typedef union PropCentreVector {
    u128_00435AA0 q;
    f32 f[4];
} PropCentreVector;

extern u8 breakable_prop_draw_distance;
extern f32 D_001DC5FC_sda;
__asm__(".extern D_L41_00242930, 16");
extern u8 zero_vector;
extern s32 moby_state_entered(u8 *);
extern u8 *damage_queue_get(u8 *, s32, s32);
extern s32 sphere_in_view_mp(void *, s32, f32);
extern void moby_play_sound_mp(s32, s32, void *);
/* parameter order as `moby_break_apart` (L01_00451A68.c) declares it */
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32,
                              s32, s32, s32, s32, f32, f32, s32, s32);
extern void *moby_spawn_at_moby(void *, s32, s32);
extern void moby_remove(void *);

/* breakable_prop_update: update of a small breakable prop: on its first frame sets the draw distance from `breakable_prop_draw_distance`; a hit of at least 5 damage, when it is on screen, plays a sound and throws pieces (crate_debris_spawn), then spawns class 0x1E43 at its place (moby_spawn_at_moby) and removes the prop; other hits are cleared.
 * @param moby the prop */
void breakable_prop_update(u8 *moby) {
    u8 *hit;
    PropCentreVector centre;

    if (moby_state_entered(moby)) {
        moby[0x30] = breakable_prop_draw_distance;
    }
    hit = damage_queue_get(moby, -1, 0);
    if (hit != 0 && 5.0f <= *(f32 *)(hit + 0x2C)) {
        centre.q = *(u128_00435AA0 *)(moby + 0x10);
        centre.f[3] = D_001DC5FC_sda;
        if (sphere_in_view_mp(&centre, 0, (f32)breakable_prop_draw_distance) >= 0) {
            moby_play_sound_mp(0, 0, moby);
            func_L01_00451FE0(moby, 0x3FFF, &zero_vector, 2.0f, 4.0f, 2.0f, 4.0f, 255, 22.0f, -1.0f,
                              180, 0, 0, 35, 1.0f, 1.0f, 0, 3);
        }
        moby_spawn_at_moby(moby, 0x1E43, 0);
        moby_remove(moby);
    } else {
        moby[0xA8] = 0xFF;
    }
}
/* localdecomp:end func_L41_00435AA0 */
