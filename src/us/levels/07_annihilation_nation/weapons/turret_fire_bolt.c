#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003AE0A8 */
#include "vu0.h"
extern f32 jumping_boss_throw_masks, D_L07_001DE47C, turret_muzzle_flash_scale_us;
extern u8 zero_vector_l07_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L07_001DE478, 4");
__asm__(".extern D_L07_001DE47C, 4");
__asm__(".extern D_L07_001DE480, 4");
/* Fires one bolt from joint 1 along the joint's axis and draws the muzzle flash: four glows and
   three particle bursts. */
void turret_fire_bolt_us(struct Moby *self) {
    extern void moby_joint_matrix_us(void *, s32, void *);
    extern void vec_set_length_us(void *, void *, f32);
    extern void laser_bolt_spawn_us(void *, void *, void *, s32, s32, s32, u32, f32, f32);
    extern void particle_spawn_sparkle(void *, s32, u32, s32, s32, void *, s32, f32, f32, f32);
    extern void particle_spawn_burst(void *, s32, u32, s32, s32, void *, s32, s32, s32, s32, f32, f32);
    vu0_v4 matrix[4], direction, point, sum, position, particle;
    u8 *state = self->pvar;
    moby_joint_matrix_us(self, 1, matrix);
    direction = matrix[1];
    point = matrix[3];
    vec_set_length_us(&direction, &direction, jumping_boss_throw_masks * 0.01666666753590107f);
    position = matrix[3];
    particle = matrix[3];
    vec_add_ab(&sum, &position, &direction);
    laser_bolt_spawn_us(&position, &direction, self, 0, 0, -1, 0xFFFFFFFFu, D_L07_001DE47C, (f32)state[0x64]);
    particle_spawn_sparkle(&particle, 9, 0xBF204080, 2, 1, zero_vector_l07_us, 1, turret_muzzle_flash_scale_us * 7.0f, 0.1f, 0.0f);
    particle_spawn_sparkle(&particle, 9, 0xBF2040A0, 2, -1, zero_vector_l07_us, 1, turret_muzzle_flash_scale_us * 5.0f, 0.1f, 0.0f);
    particle_spawn_sparkle(&particle, 9, 0xC0FFFFFF, 2, 1, zero_vector_l07_us, 1, turret_muzzle_flash_scale_us * 3.5f, 0.1f, 0.0f);
    particle_spawn_sparkle(&particle, 9, 0xB0FFFFFF, 2, -1, zero_vector_l07_us, 1, turret_muzzle_flash_scale_us * 2.5f, 0.1f, 0.0f);
    particle_spawn_burst(&particle, 7, 0x46787878, 2, 2, zero_vector_l07_us, 0, 2, 6, 1, 1.08f, 0.8400000333786011f);
    particle_spawn_burst(&particle, 10, 0x46787878, 2, -1, zero_vector_l07_us, 1, 2, 6, 1, 2.0400002002716064f, 0.8400000333786011f);
    particle_spawn_burst(&particle, 10, 0x2D787878, 2, 1, zero_vector_l07_us, 1, 2, 6, 1, 2.4000000953674316f, 1.8000000715255737f);
}
/* localdecomp:end func_L07_003AE0A8 */
