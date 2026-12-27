#include "common.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_weapons.h"
#include "structs/particle.h"

/* localdecomp:start func_L04_003E1B88 */

extern struct ParticleTypeTextures particle_type_textures;
__asm__(".extern D_L04_0021FC18, 16");
extern f32 raycast_down_height_front(void *, s32, void *, f32);
extern f32 rand_angle(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 rand_below(s32);
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* If the ground is less than 12 units below the position, spawns count smoke particles on it,
   fainter from 6 up: probably dust kicked up by a jet. */
void galactic_ranger_ground_smoke_spawn(s32 unused_moby, s32 unused_vars, vu0_v4 *position, s32 count) {
    vu0_v4 probe;
    vu0_v4 ground_point;
    vu0_v4 velocity;
    vu0_v4 *pp;
    vu0_v4 *qq;
    f32 height;
    f32 fade;
    f32 ground_z;
    s32 strength;
    struct Particle *particle;

    probe = *position;
    ground_point = *position;
    ground_z = raycast_down_height_front(&probe, 0, 0, 0.5f);
    height = probe.z - ground_z;
    ground_point.z = ground_z;
    if (height > 0.0f && height < 12.0f) {
        fade = (height - 6.0f) / 6.0f;
        if (fade > 1.0f) {
            fade = 1.0f;
        } else if (fade < 0.0f) {
            fade = 0.0f;
        }
        strength = 127 - (s32)(fade * 127.0f);
        if (strength >= 15 && count > 0) {
            pp = &ground_point;
            qq = &velocity;
            do {
                velocity.x = fast_cos(rand_angle()) * 0.040000003f;
                velocity.y = fast_sin(rand_angle()) * 0.040000003f;
                velocity.z = 0.0060000005f;
                particle = particle_spawn_flame(pp, qq, 0x32, 0x303234, rand_below(3), strength, 7, 0, 63000.004f, 105000.0f, 0.0f);
                if (particle != 0) {
                    particle->texture = *particle_type_textures.id;
                    particle->blend = 0x48;
                }
                count--;
            } while (count != 0);
        }
    }
}
/* localdecomp:end func_L04_003E1B88 */

/* localdecomp:start func_L04_003E1D80 */
extern s32 frame_counter;
extern void vec_scale(f32 *, void *, f32);
extern void moby_point_position(void *, s32, void *);
extern void galactic_ranger_ground_smoke_spawn(s32, s32, vu0_v4 *, s32);

/* Every other frame (staggered by the moby's id), spawns ground smoke below each of the moby's
   two jet points. */
void galactic_ranger_jet_smoke_update(struct Moby *moby, s32 pvars) {
    vu0_v4 nozzle;
    vu0_v4 offset;
    s32 i;

    if ((((s16)moby->uid + frame_counter) & 1) == 0) {
        vec_scale(&offset.x, moby->matrix, -0.1f);
        offset.z -= 0.15f;
        for (i = 0; i < 2; i++) {
            moby_point_position(moby, i + 1, &nozzle);
            vec_add_ab(&nozzle, &nozzle, &offset);
            galactic_ranger_ground_smoke_spawn((s32)moby, pvars, &nozzle, 1);
        }
    }
}
/* localdecomp:end func_L04_003E1D80 */
