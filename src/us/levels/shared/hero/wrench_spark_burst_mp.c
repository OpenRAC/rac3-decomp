#include "common.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U version of `wrench_spark_burst_mp`. Constants changed from PAL to NTSC-U: 25 -> 30. */

/* localdecomp:start func_L39_0055A510 */
extern f32 rand_range_mp_us(f32, f32);
extern s32 rand_below_mp_us(s32);
extern f32 func_L39_005B25C8_0055A510(void);
extern f32 rand_range_signed_mp_us(f32, f32);
extern void func_00382760_0055A510(f32 *, f32, f32, f32);
extern void particle_spawn_sparkle(f32 *, s32, s32, s32, s32, f32 *, f32, f32, f32, s32);

/* Spawns count pairs of sparkle particles at position with random speed, spin sign and direction,
 * jittering position slightly before each pair. */
void wrench_spark_burst_mp_us(f32 *position, s32 count) {
    f32 dir[4];
    f32 save[4];
    f32 f20;
    f32 f21;
    f32 f22;
    s32 sign;
    s32 i;

    if (count > 0) {
        i = count;
        do {
            f22 = rand_range_mp_us(0.1f, 2.0f);
            sign = rand_below_mp_us(2);
            if (sign == 0)
                sign = sign - 1;
            f21 = func_L39_005B25C8_0055A510();
            f20 = rand_range_mp_us(DEG_TO_RAD(20.0f), DEG_TO_RAD(88.0f));
            func_00382760_0055A510(dir, rand_range_mp_us(0.05f, 0.1f), f21, f20);
            *(vu0_q *)save = *(vu0_q *)position;
            position[0] = position[0] + rand_range_signed_mp_us(0.0f, 0.15f);
            position[1] = position[1] + rand_range_signed_mp_us(0.0f, 0.15f);
            position[2] = position[2] + rand_range_signed_mp_us(0.0f, 0.15f);
            particle_spawn_sparkle(position, 0x1E, 0x7F207F7F, 0, sign, dir, f22 * 0.1f, f22, 0.003f, 0);
            particle_spawn_sparkle(position, 0x1E, 0x7F7F7F7F, 1, -sign, dir, f22 * 0.07f, f22 * 0.7f, 0.003f, 0);
        } while (--i != 0);
    }
}
/* localdecomp:end func_L39_0055A510 */
