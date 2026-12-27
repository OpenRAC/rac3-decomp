#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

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
extern ParticleEmitter vidcomic_pickup_sparkle_emitter __attribute__((section(".sdata")));
extern ParticleEmitter vidcomic_pickup_streak_emitter __attribute__((section(".sdata")));
extern void vidcomic_pickup_sparkle_update(void *, void *);
extern void vidcomic_pickup_streak_update(void *, void *);
extern void particle_emitter_init(void *, s32, s32, f32, s32, void *);
extern void moby_remove(void *);
extern s32 moby_set_class(struct Moby *, s32);
extern void refresh_moby_spatial_bounds_from_basis(void *);
/* Initialises a weapon pickup: sets up the two particle emitters once, sets model and scale from
   its type (removing it for a bad type or no ammo), scales the respawn time by 5/6 and sets its
   angles. */
void vidcomic_weapon_pickup_init(struct Moby *moby) {
    struct VidcomicWeaponPickupVars *pvars = moby->pvar;
    s32 type;
    f32 x, y, z;
    if (vidcomic_pickup_emitters_ready == 0) {
        vidcomic_pickup_emitters_ready = 1;
        particle_emitter_init(&vidcomic_pickup_sparkle_emitter, vidcomic_pickup_sparkle_max_life, vidcomic_pickup_sparkle_min_life, vidcomic_pickup_sparkle_rate, vidcomic_pickup_sparkle_texture, vidcomic_pickup_sparkle_update);
        particle_emitter_init(&vidcomic_pickup_streak_emitter, vidcomic_pickup_streak_max_life, vidcomic_pickup_streak_min_life, vidcomic_pickup_streak_rate, vidcomic_pickup_streak_texture, vidcomic_pickup_streak_update);
    }
    qzero(pvars);
    type = pvars->type;
    if (type < 1 || type > 5 || pvars->vidcomic_ammo <= 0) {
        moby_remove(moby);
        return;
    }
    if (type == 1) {
        moby_set_class(moby, 0x15D5);
        moby->scale = vidcomic_pickup_scale_type_1 * moby->pclass->scale;
    } else if (type == 2) {
        moby_set_class(moby, 0x1C7C);
        moby->scale = vidcomic_pickup_scale_type_2 * moby->pclass->scale;
    } else if (type == 3) {
        moby_set_class(moby, 0x1C7D);
        moby->scale = vidcomic_pickup_scale_type_3 * moby->pclass->scale;
    } else if (type == 4) {
        moby_set_class(moby, 0x1C7E);
        moby->scale = vidcomic_pickup_scale_type_4 * moby->pclass->scale;
    }
    refresh_moby_spatial_bounds_from_basis(moby);
    moby->prev_key = 0;
    moby->cur_key = 0;
    moby->mode_flags &= 0xFFFA;
    if (pvars->timer2 >= 0) {
        pvars->timer2 = (pvars->timer2 * 5 + 2) / 6;
    }
    x = vidcomic_pickup_rotation_x;
    y = vidcomic_pickup_rotation_y;
    z = vidcomic_pickup_rotation_z;
    moby->rotation.x = x;
    moby->rotation.y = y;
    moby->rotation.z = z;
}
/* localdecomp:end func_L30_0034E710 */
