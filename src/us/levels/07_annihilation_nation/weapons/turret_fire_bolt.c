#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L07_003AF920. */
/* localdecomp:start func_L07_003AE0A8 */
#include "vu0.h"
extern f32 jumping_boss_throw_masks, D_L07_001DE47C, turret_muzzle_flash_scale_us;
extern u8 zero_vector_l07_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L07_001DE478, 4");
__asm__(".extern D_L07_001DE47C, 4");
__asm__(".extern D_L07_001DE480, 4");
void turret_fire_bolt_us(u8 *self) {
    extern void func_003BD9A0(void *, s32, void *);
    extern void func_00388830(void *, void *, f32);
    extern void laser_bolt_spawn(void *, void *, void *, s32, s32, s32, u32, f32, f32);
    extern void particle_spawn_sparkle(void *, s32, u32, s32, s32, void *, s32, f32, f32, f32);
    extern void particle_spawn_burst(void *, s32, u32, s32, s32, void *, s32, s32, s32, s32, f32, f32);
    vu0_v4 matrix[4], direction, point, sum, position, particle;
    u8 *state = *(u8 **)(self + 0x68);
    func_003BD9A0(self, 1, matrix);
    *(vu0_q *)&direction = *(vu0_q *)&matrix[1];
    *(vu0_q *)&point = *(vu0_q *)&matrix[3];
    func_00388830(&direction, &direction, jumping_boss_throw_masks * 0.01666666753590107f);
    *(vu0_q *)&position = *(vu0_q *)&matrix[3];
    *(vu0_q *)&particle = *(vu0_q *)&matrix[3];
    vec_add_ab(&sum, &position, &direction);
    laser_bolt_spawn(&position, &direction, self, 0, 0, -1, 0xFFFFFFFFu, D_L07_001DE47C, (f32)state[0x64]);
    particle_spawn_sparkle(&particle, 9, 0xBF204080, 2, 1, zero_vector_l07_us, 1, turret_muzzle_flash_scale_us * 7.0f, 0.1f, 0.0f);
    particle_spawn_sparkle(&particle, 9, 0xBF2040A0, 2, -1, zero_vector_l07_us, 1, turret_muzzle_flash_scale_us * 5.0f, 0.1f, 0.0f);
    particle_spawn_sparkle(&particle, 9, 0xC0FFFFFF, 2, 1, zero_vector_l07_us, 1, turret_muzzle_flash_scale_us * 3.5f, 0.1f, 0.0f);
    particle_spawn_sparkle(&particle, 9, 0xB0FFFFFF, 2, -1, zero_vector_l07_us, 1, turret_muzzle_flash_scale_us * 2.5f, 0.1f, 0.0f);
    particle_spawn_burst(&particle, 7, 0x46787878, 2, 2, zero_vector_l07_us, 0, 2, 6, 1, 1.08f, 0.8400000333786011f);
    particle_spawn_burst(&particle, 10, 0x46787878, 2, -1, zero_vector_l07_us, 1, 2, 6, 1, 2.0400002002716064f, 0.8400000333786011f);
    particle_spawn_burst(&particle, 10, 0x2D787878, 2, 1, zero_vector_l07_us, 1, 2, 6, 1, 2.4000000953674316f, 1.8000000715255737f);
}
/* localdecomp:end func_L07_003AE0A8 */
