#include "common.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L09_003BFC90 (src/levels/09_tyhrranosis/L09_003BFC90.c) */
#include "vu0.h"

/* localdecomp:start func_L09_003BE400 */
typedef struct { u8 pad0[2]; u8 b2; u8 b3; } BossStepDustParticle;
typedef struct { u8 pad[0x5C]; u8 *p5C; } BossStepDustTextures;
typedef struct { u8 pad[0x20]; f32 f20; u8 pad24[4]; s32 i28; s32 i2C; } BossStepCameraShake;
extern s32 anim_frame_reached_us(void *, f32);
extern f32 func_0037E250(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern void func_003BDA38(void *, s32, void *);
extern s32 func_0037E208(s32, s32);
extern s32 func_0037E1D8(s32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern f32 boss_step_shake_strength_us;
__asm__(".extern D_L09_001DE730, 4");
extern s32 boss_step_shake_ticks_us;
__asm__(".extern D_L09_001DE734, 4");
extern s32 boss_walk_dust_count_us;
__asm__(".extern D_L09_001DE738, 4");
extern s32 boss_run_dust_count_us;
__asm__(".extern D_L09_001DE73C, 4");
extern f32 boss_walk_dust_size_min_us;
__asm__(".extern D_L09_001DE740, 4");
extern f32 boss_run_dust_size_min_us;
__asm__(".extern D_L09_001DE744, 4");
extern f32 D_L09_001DE748_003BE400;
__asm__(".extern D_L09_001DE748_003BE400, 4");
extern f32 boss_run_dust_size_max_us;
__asm__(".extern D_L09_001DE74C, 4");
extern f32 D_L09_001DE750_003BE400;
__asm__(".extern D_L09_001DE750_003BE400, 4");
extern f32 boss_walk_dust_speed_max_us;
__asm__(".extern D_L09_001DE758, 4");
extern s32 boss_step_dust_color_us;
__asm__(".extern D_L09_001DE760, 4");
extern BossStepDustTextures particle_texture_lists_tyhrranosis_us;
extern BossStepCameraShake camera_transform_tyhrranosis_us;

void boss_footstep_dust(u8 *a0, s32 flag, f32 x, f32 y) {
    f32 vel[4];
    f32 pos[4];
    s32 which = 0;
    s32 ok;
    s32 count, i, n;
    f32 lo, hi, sx, sy, a, b, size;
    BossStepDustParticle *s;

    if (anim_frame_reached_us(a0, x)) {
        ok = 1;
        which = 1;
    } else {
        ok = anim_frame_reached_us(a0, y) != 0;
    }
    if (ok) {
        count = flag ? boss_run_dust_count_us : boss_walk_dust_count_us;
        lo = flag ? boss_run_dust_size_min_us : boss_walk_dust_size_min_us;
        hi = flag ? boss_run_dust_size_max_us : D_L09_001DE748_003BE400;
        sx = flag ? boss_run_dust_size_min_us : D_L09_001DE750_003BE400;
        sy = flag ? boss_run_dust_size_max_us : boss_walk_dust_speed_max_us;
        for (i = 0; i < count; i++) {
            size = func_0037E250(lo, hi) * 210000.0f;
            a = sx * 0.01666666753590107f;
            b = sy * 0.01666666753590107f;
            vel[0] = rand_range_signed(a, b);
            vel[1] = rand_range_signed(a, b);
            vel[2] = func_0037E250(0.25f, 0.8f) * 0.01666666753590107f;
            func_003BDA38(a0, which ? 0x34 : 0x35, pos);
            pos[0] += rand_range_signed(0.0f, 0.6f);
            pos[1] += rand_range_signed(0.0f, 0.6f);
            pos[2] += rand_range_signed(0.0f, 0.2f);
            n = func_0037E208(0x23, 0x78);
            s = (BossStepDustParticle *)particle_spawn_flame(pos, vel, n, boss_step_dust_color_us, func_0037E1D8(2) ? 1 : -1, 50, 0, size, size, 0.0f, 0);
            if (s) {
                s->b2 = *particle_texture_lists_tyhrranosis_us.p5C;
                s->b3 = 0x44;
            }
        }
        if (flag) {
            camera_transform_tyhrranosis_us.f20 = boss_step_shake_strength_us;
            camera_transform_tyhrranosis_us.i2C = 0;
            camera_transform_tyhrranosis_us.i28 = boss_step_shake_ticks_us;
        }
    }
}
/* localdecomp:end func_L09_003BE400 */
