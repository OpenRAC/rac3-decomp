#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

#include "vu0.h"
#include "structs/globals_camera.h"
#include "structs/globals_gameplay.h"
#include "structs/enemies_types.h"

/* localdecomp:start func_L09_003BE400 */
extern s32 anim_frame_reached_us(void *, f32);
extern f32 rand_range_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern void moby_point_position_us(void *, s32, void *);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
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
extern struct ParticleTextureLists particle_texture_lists_tyhrranosis_us;
extern struct CameraTransform camera_transform_tyhrranosis_us;

/* When the animation passes either of the two footfall frames, throws particles from joint 0x34
   or 0x35 (probably dust under a foot). The flag picks the second set of tunables and adds a
   camera shake. */
void boss_footstep_dust_us(u8 *a0, s32 flag, f32 x, f32 y) {
    f32 vel[4];
    f32 pos[4];
    s32 which = 0;
    s32 ok;
    s32 count, i, n;
    f32 lo, hi, sx, sy, a, b, size;
    struct Particle *s;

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
            size = rand_range_us(lo, hi) * 210000.0f;
            a = sx * 0.01666666753590107f;
            b = sy * 0.01666666753590107f;
            vel[0] = rand_range_signed_us(a, b);
            vel[1] = rand_range_signed_us(a, b);
            vel[2] = rand_range_us(0.25f, 0.8f) * 0.01666666753590107f;
            moby_point_position_us(a0, which ? 0x34 : 0x35, pos);
            pos[0] += rand_range_signed_us(0.0f, 0.6f);
            pos[1] += rand_range_signed_us(0.0f, 0.6f);
            pos[2] += rand_range_signed_us(0.0f, 0.2f);
            n = rand_int_us(0x23, 0x78);
            s = particle_spawn_flame(pos, vel, n, boss_step_dust_color_us, rand_below_us(2) ? 1 : -1, 50, 0, size, size, 0.0f, 0);
            if (s) {
                s->texture = *particle_texture_lists_tyhrranosis_us.unk_5C;
                s->blend = 0x44;
            }
        }
        if (flag) {
            camera_transform_tyhrranosis_us.shake = boss_step_shake_strength_us;
            camera_transform_tyhrranosis_us.timer_2C = 0;
            camera_transform_tyhrranosis_us.timer = boss_step_shake_ticks_us;
        }
    }
}
/* localdecomp:end func_L09_003BE400 */
