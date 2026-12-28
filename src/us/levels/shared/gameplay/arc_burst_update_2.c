#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "structs/particle.h"
extern void arc_burst_spawn_effects_us(struct Moby *);

/* localdecomp:start func_L05_0036A0D0 */

extern u8 *particle_texture_lists_l05_us[];
extern void gravity_direction_us(void *, void *, s32);
extern f32 rand_range_us(f32, f32);
extern f32 rand_angle_us(void);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern struct Particle *particle_spawn_glow_us(void *, void *, s32, s32, f32, s32, s32, f32, s32, s32, s32);
extern void rand_direction_us(void *, f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void particle_spawn_ray_us(void *, void *, s32, f32);

/* Emits the burst's per-frame effects: three rising puffs and a ray. pvars+8 selects the
   alternate color and sprite. */
void arc_burst_spawn_effects_us(struct Moby *self) {
    struct ArcBurstSpawnEffectsVars *s3;
    vu0_v4 tmp;
    vu0_v4 vel;
    vu0_v4 pos;
    s32 i;
    s32 col;
    f32 el;
    f32 ang;
    f32 sz;
    struct Particle *o;

    s3 = self->pvar;
    gravity_direction_us(&self->position, &tmp, 1);
    for (i = 2; i >= 0; i--) {
        col = 0x4F808080;
        el = rand_range_us(-DEG_TO_RAD(55.0f), -DEG_TO_RAD(80.0f));
        ang = rand_angle_us();
        dir_from_angles_us(&vel, rand_range_us(0.0f, 0.5f) * NTSC_FRAME_TIME, ang, el);
        sz = rand_range_us(0.65f, 0.85f) * 210000.0f;
        pos.x = self->position.x + rand_range_signed_us(0.0f, 0.3f);
        pos.y = self->position.y + rand_range_signed_us(0.0f, 0.3f);
        pos.z = self->position.z + rand_range_signed_us(0.0f, 0.3f);
        if (s3->unk_08 != 0) {
            col = 0x4F202080;
        }
        o = particle_spawn_glow_us(&pos, &vel, col, 0x08101010, sz, rand_int_us(20, 35), 1, 0.5f, 1, -1, 1);
        if (o != 0) {
            if (s3->unk_08 != 0) {
                o->texture = particle_texture_lists_l05_us[0x16C / 4][0];
            } else {
                o->texture = particle_texture_lists_l05_us[0x16C / 4][1];
            }
        }
    }
    rand_direction_us(&vel, 0.0f, 0.025f);
    vec_add_ba(&vel, &vel, &self->position);
    vec_sub_ba(&pos, &self->position, &vel);
    vec_set_length_us(&pos, &pos, -0.0125000011f);
    particle_spawn_ray_us(&vel, &pos, 0x14, 5.0f);
}
/* localdecomp:end func_L05_0036A0D0 */
