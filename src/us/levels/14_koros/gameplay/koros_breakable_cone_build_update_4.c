#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_14.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `koros_breakable_joint_spray_update` in
 * src/levels/14_koros/gameplay/koros_breakable_cone_build_update.c. Constants changed from PAL to
 * NTSC-U: 0.04 -> 0.0333333.
 */
#include "vu0.h"
extern u8 D_L14_001D66B0_00353C08;
extern s32 D_L14_001D67B8_00353C08;
extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void crate_debris_spawn_us(void *, s32, u8 *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);
extern void bolts_drop_level(void *, s32, f32);
extern void skill_point_award(s32);
extern void moby_remove_us(void *);

/* localdecomp:start func_L14_00353C08 */
extern void moby_point_position_us(void *, s32, void *);

/* When `damage_queue_get` says the moby is hit, plays a sound, spawns crate debris, emits effects at
 * its first 7 points, counts the kill (calling `skill_point_award` with 0x11 at 100), drops bolts and
 * removes it. */
void koros_breakable_joint_spray_update_us(void *a0) {
    vu0_v4 v10;
    vu0_v4 v20;
    s32 i;
    if (damage_queue_get(a0, -1, 0) != 0) {
        moby_play_sound_us(0, 0, a0);
        crate_debris_spawn_us(a0, 0xFFF, &D_L14_001D66B0_00353C08, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        qzero(&v10);
        qzero(&v20);
        for (i = 0; i < 7; i++) {
            moby_point_position_us(a0, i, &v20);
            moby_particle_spray_us(a0, &v20, 2.0f, &v10, 10, 0, 0.0333333351f, 1.5f, 3.0f, 2.0f, 0);
        }
        D_L14_001D67B8_00353C08 = D_L14_001D67B8_00353C08 + 1;
        if (D_L14_001D67B8_00353C08 >= 100) {
            skill_point_award(0x11);
        }
        bolts_drop_level(a0, 1, 0.0f);
        moby_remove_us(a0);
    }
}
/* localdecomp:end func_L14_00353C08 */
