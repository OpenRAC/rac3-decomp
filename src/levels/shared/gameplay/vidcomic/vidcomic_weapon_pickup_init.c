#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_0034E710 */
#include "vu0.h"
extern s32 vidcomic_pickup_emitters_ready; __asm__(".extern D_L30_001DD58C, 4");
extern s32 vidcomic_pickup_sparkle_max_life; __asm__(".extern D_L30_001DD530, 4");
extern s32 vidcomic_pickup_sparkle_min_life; __asm__(".extern D_L30_001DD534, 4");
extern f32 vidcomic_pickup_sparkle_rate; __asm__(".extern D_L30_001DD54C, 4");
extern s32 vidcomic_pickup_sparkle_texture; __asm__(".extern D_L30_001DD550, 4");
extern s32 vidcomic_pickup_streak_max_life; __asm__(".extern D_L30_001DD568, 4");
extern s32 vidcomic_pickup_streak_min_life; __asm__(".extern D_L30_001DD56C, 4");
extern f32 vidcomic_pickup_streak_rate; __asm__(".extern D_L30_001DD574, 4");
extern s32 vidcomic_pickup_streak_texture; __asm__(".extern D_L30_001DD578, 4");
extern f32 vidcomic_pickup_rotation_x; __asm__(".extern D_L30_001DD5C8, 4");
extern f32 vidcomic_pickup_rotation_y; __asm__(".extern D_L30_001DD5CC, 4");
extern f32 vidcomic_pickup_rotation_z; __asm__(".extern D_L30_001DD5D0, 4");
extern f32 vidcomic_pickup_scale_type_1; __asm__(".extern D_L30_001DD5D4, 4");
extern f32 vidcomic_pickup_scale_type_2; __asm__(".extern D_L30_001DD5D8, 4");
extern f32 vidcomic_pickup_scale_type_3; __asm__(".extern D_L30_001DD5DC, 4");
extern f32 vidcomic_pickup_scale_type_4; __asm__(".extern D_L30_001DD5E0, 4");
typedef struct { s16 a, b; f32 c; s32 d, e, f; void *g; } ParticleEmitter;
extern ParticleEmitter vidcomic_pickup_sparkle_emitter __attribute__((section(".sdata")));
extern ParticleEmitter vidcomic_pickup_streak_emitter __attribute__((section(".sdata")));
extern void vidcomic_pickup_sparkle_update(void *, void *);
extern void vidcomic_pickup_streak_update(void *, void *);
extern void particle_emitter_init(void *, s32, s32, f32, s32, void *);
extern void moby_remove(void *);
extern s32 moby_set_class(u8 *, s32);
extern void refresh_moby_spatial_bounds_from_basis(void *);
/* Initialises a weapon pickup: sets up the two particle emitters once, sets model and scale from
   its type (removing it for a bad type or no ammo), scales the respawn time by 5/6 and sets its
   angles. */
void vidcomic_weapon_pickup_init(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 type;
    f32 x, y, z;
    if (vidcomic_pickup_emitters_ready == 0) {
        vidcomic_pickup_emitters_ready = 1;
        particle_emitter_init(&vidcomic_pickup_sparkle_emitter, vidcomic_pickup_sparkle_max_life, vidcomic_pickup_sparkle_min_life, vidcomic_pickup_sparkle_rate, vidcomic_pickup_sparkle_texture, vidcomic_pickup_sparkle_update);
        particle_emitter_init(&vidcomic_pickup_streak_emitter, vidcomic_pickup_streak_max_life, vidcomic_pickup_streak_min_life, vidcomic_pickup_streak_rate, vidcomic_pickup_streak_texture, vidcomic_pickup_streak_update);
    }
    qzero(pvars);
    type = *(s32 *)(pvars + 0x14);
    if (type < 1 || type > 5 || *(s32 *)(pvars + 0x18) <= 0) {
        moby_remove(moby);
        return;
    }
    if (type == 1) {
        moby_set_class(moby, 0x15D5);
        *(f32 *)(moby + 0x2C) = vidcomic_pickup_scale_type_1 * *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    } else if (type == 2) {
        moby_set_class(moby, 0x1C7C);
        *(f32 *)(moby + 0x2C) = vidcomic_pickup_scale_type_2 * *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    } else if (type == 3) {
        moby_set_class(moby, 0x1C7D);
        *(f32 *)(moby + 0x2C) = vidcomic_pickup_scale_type_3 * *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    } else if (type == 4) {
        moby_set_class(moby, 0x1C7E);
        *(f32 *)(moby + 0x2C) = vidcomic_pickup_scale_type_4 * *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    }
    refresh_moby_spatial_bounds_from_basis(moby);
    moby[0x40] = 0;
    moby[0x41] = 0;
    *(u16 *)(moby + 0x34) &= 0xFFFA;
    if (*(s32 *)(pvars + 0x24) >= 0) {
        *(s32 *)(pvars + 0x24) = (*(s32 *)(pvars + 0x24) * 5 + 2) / 6;
    }
    x = vidcomic_pickup_rotation_x;
    y = vidcomic_pickup_rotation_y;
    z = vidcomic_pickup_rotation_z;
    *(f32 *)(moby + 0xF0) = x;
    *(f32 *)(moby + 0xF4) = y;
    *(f32 *)(moby + 0xF8) = z;
}
/* localdecomp:end func_L30_0034E710 */
