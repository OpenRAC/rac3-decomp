#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "pvars/holostar_studios_clank.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `homing_shooter_fire` in
 * src/levels/23_holostar_studios_clank/gameplay/homing_shooter_update.c. Constants changed from
 * PAL to NTSC-U: 0.4 -> 0.333333; 150 -> 180.
 */

/* localdecomp:start func_L23_003A96E8 */
#include "vu0.h"
__asm__(".extern D_L23_001DE210, 4");
extern s32 homing_shooter_cooldown_frames;
extern s32 hero_moby[];
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void vec_set_length_us(void *, void *, f32);
extern void *holostar_projectile_spawn_us(void *, void *, void *, s32, s32, s32);

/*
 * Spawns a projectile from the moby through `holostar_projectile_spawn_us` at a point just above
 * it, offset by 0.1 along the heading, with a velocity along the heading scaled by 1/3, and stores
 * a global in its data.
 */
void homing_shooter_fire(struct Moby *self)
{
    struct HomingShooterVars *s = self->pvar;
    vu0_v4 a, b;

    a.x = fast_cos_us(self->rotation.z) * 0.1f;
    a.y = fast_sin_us(self->rotation.z) * 0.1f;
    a.z = 1.0f;
    vec_add_ba(&a, &a, &self->position);
    b.x = fast_cos_us(self->rotation.z) * 0.5f;
    b.y = fast_sin_us(self->rotation.z) * 0.5f;
    b.z = 0.5f;
    vec_set_length_us(&b, &b, 0.333333343f);
    holostar_projectile_spawn_us(self, &a, &b, hero_moby[0], 0xB4, 1);
    s->unk_00 = homing_shooter_cooldown_frames;
}
/* localdecomp:end func_L23_003A96E8 */
