#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_12.h"
#include "names/us/levels/shared.h"
#include "structs/shared_weapons_records.h"
#include "structs/moby.h"
#include "structs/weapons_types.h"

/*
 * NTSC-U version of `turret_explode` in src/levels/shared/weapons/turret_take_hits.c: field 0x28
 * set to 45, not 37; NTSC-U data addresses.
 */
/* localdecomp:start func_L12_003D6AE8 */

extern s32 turret_death_burst_count_us;
__asm__(".extern D_L12_001DF11C, 4");
extern f32 turret_death_burst_spread_us;
__asm__(".extern D_L12_001DF120, 4");
extern u8 camera_transform_rilgar_us[];
extern u8 zero_vector_rilgar_us[8];
__asm__(".extern D_L12_001D6700, 16");
extern void moby_explosions_l07_spawn(void *, f32, f32, f32, f32, s32, s32, s32);
extern void moby_play_sound_us(s32, s32, void *);
extern void crate_debris_spawn_us(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_killed_us(void *, s32, s32);

/* Destroys the turret with effects: debris bursts, a sound, an explosion and the usual rewards
   for a kill. */
void turret_explode_us(struct Moby *a0, TurretHitVars *a1) {
    f32 f;
    s32 i;
    struct CameraTransformRilgar *p;

    f = a0->scale / a0->pclass->scale;
    for (i = 0; i < turret_death_burst_count_us; i++) {
        moby_explosions_l07_spawn(a0, 0.0f, turret_death_burst_spread_us, 1.5f, f, 5, 0x32, 4);
    }
    p = camera_transform_rilgar_us;
    p->unk_2C = 0;
    p->unk_28 = 0x2D;
    p->unk_20 = 1.5f;
    moby_play_sound_us(1, 0, a0);
    crate_debris_spawn_us(a0, 0x1FF, zero_vector_rilgar_us, 3.0f, 7.0f, 3.0f, 7.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
    moby_killed_us(a0, 0, 3);
}
/* localdecomp:end func_L12_003D6AE8 */
