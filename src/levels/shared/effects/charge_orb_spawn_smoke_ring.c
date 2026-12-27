#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/effects_types.h"

/* localdecomp:start func_L01_0033F1F0 */


extern vu0_v4 camera_position[];
extern u8 *particle_spawn_smoke(f32, f32, f32, f32, void *, s32, void *, u32, s32);
extern f32 charge_orb_smoke_radius;
extern s32 charge_orb_ring_puff_count;
extern u16 charge_orb_ring_puff_frames;
extern f32 charge_orb_ring_puff_speed;
extern f32 charge_orb_ring_puff_size;
extern s32 charge_orb_ring_puff_color;
extern u8 charge_orb_ring_puff_alpha;
extern f32 charge_orb_ring_puff_grow_max;
__asm__(".extern D_L01_001DD068, 4");
__asm__(".extern D_L01_001DD078, 4");
__asm__(".extern D_L01_001DD07C, 2");
__asm__(".extern D_L01_001DD080, 4");
__asm__(".extern D_L01_001DD084, 4");
__asm__(".extern D_L01_001DD088, 4");
__asm__(".extern D_L01_001DD08C, 1");
__asm__(".extern D_L01_001DD090, 4");
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 rand_below(s32);

/* Spawns a ring of smoke particles around the moby, in the plane facing the camera, all moving
   outward. */
void charge_orb_spawn_smoke_ring(struct Moby *moby) {
    f32 radius_vec[4] __attribute__((aligned(16)));
    f32 to_camera[4] __attribute__((aligned(16)));
    f32 offset[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    f32 angle_step;
    s32 i;
    s32 spin;
    s32 flip;
    u32 color;
    Part *particle;
    Inner *particle_vars;

    *(vu0_q *)radius_vec = 0;
    radius_vec[2] = charge_orb_smoke_radius;
    vec_sub_ab(to_camera, camera_position, &moby->position);
    angle_step = 6.2831855f / (f32)charge_orb_ring_puff_count;
    for (i = 0; i < charge_orb_ring_puff_count; i++) {
        vec_rotate_axis(offset, radius_vec, to_camera, (f32)i * angle_step);
        vec_set_length(velocity, offset, charge_orb_ring_puff_speed * 0.020000001f);
        spin = rand_below(0x10);
        flip = rand_below(2);
        color = charge_orb_ring_puff_color;
        particle = (Part *)particle_spawn_smoke(0.5f, 1.0f, charge_orb_ring_puff_grow_max, charge_orb_ring_puff_size * 210000.0f, &moby->position, flip == 0 ? spin : -spin, velocity, color, 0);
        if (particle != 0) {
            particle_vars = &particle->particle_vars;
            particle->unk_0A = charge_orb_ring_puff_frames;
            particle_vars->unk_04 = 2;
            particle_vars->unk_0A = charge_orb_ring_puff_alpha;
            particle_vars->unk_0B = particle->unk_0A;
        }
    }
}
/* localdecomp:end func_L01_0033F1F0 */
