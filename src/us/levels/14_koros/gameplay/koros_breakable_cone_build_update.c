#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_14.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

#include "vu0.h"


/* localdecomp:start func_L14_003532D0 */
extern u8 D_L14_001D66B0_003532D0;
extern s32 D_L14_001D67B8_003532D0;
__asm__(".extern D_L14_001DD650, 4");
__asm__(".extern D_L14_001DD654, 4");
__asm__(".extern D_L14_001DD658, 4");
extern f32 koros_breakable_burst_height_us;
extern f32 koros_breakable_explosion_scale_us;
extern f32 koros_breakable_reference_scale_us;
extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void crate_debris_spawn_us(void *, s32, u8 *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);
extern s32 explosion_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void bolts_drop_level(void *, s32, f32);
extern void skill_point_award(s32);
extern void moby_remove_us(void *);

/* When `damage_queue_get` reports done, plays a sound, spawns debris and a `moby_particle_spray_us` burst
 * plus a `explosion_spawn_us` effect, counts a global, calls `skill_point_award`(0x11) at 100, then
 * drops bolts and removes the moby. */
void koros_breakable_explode_update_us(struct Moby *a0) {
    vu0_v4 b;
    vu0_v4 a;
    f32 t;
    if (damage_queue_get(a0, -1, 0) != 0) {
        moby_play_sound_us(0, 0, a0);
        crate_debris_spawn_us(a0, 0x7F, &D_L14_001D66B0_003532D0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        t = a0->scale / koros_breakable_reference_scale_us;
        *(vu0_q *)&a = 0;
        a.z = koros_breakable_burst_height_us * t;
        b = a;
        *(vu0_q *)&a = 0;
        a.z = 0.116666675f;
        moby_particle_spray_us(a0, &b, 0.1f, &a, 0x14, 3, 0.15f, 2.5f, 20.0f, 1.0f, 0);
        vec_add_ab(&b, &b, &a0->position);
        explosion_spawn_us(&b, 0, 0, 0, 0, 2, 5, 0, koros_breakable_explosion_scale_us * t, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0xFFA939, 0xFFD092, 0, 0, 0, 0, 0x7FFFA939, 0x28FFD092, 0, 0);
        D_L14_001D67B8_003532D0 = D_L14_001D67B8_003532D0 + 1;
        if (D_L14_001D67B8_003532D0 >= 100) {
            skill_point_award(0x11);
        }
        bolts_drop_level(a0, 1, 0.0f);
        moby_remove_us(a0);
    }
}
/* localdecomp:end func_L14_003532D0 */
