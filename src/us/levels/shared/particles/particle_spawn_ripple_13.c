#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005CCB70 (src/levels/shared/L39_005CC9B0.c) */
typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L39_005CA760 */
extern u8 *func_003CD108_005CA760(s32);
extern s32 rand_below_mp_us(s32);
extern f32 func_L39_005B25C8_005CA760(void);
extern f32 rand_range_mp_us(f32, f32);
extern f32 func_0038D098_005CA760(f32);
extern f32 func_0038D0B0_005CA760(f32);
extern s32 func_0019D650(void);
extern u8 *ripple_textures_mp_us[];

/* Allocates a particle (class 0x2D) at the position with the given colour (or a random-alpha grey
 * when -1), a size scaled by length and a small random 2D drift, and returns it (or 0). */
u8 *func_L39_005CA760(void *position, s32 a1, s32 color, f32 length, f32 f13) {
    u8 *particle = func_003CD108_005CA760(0x2D);
    u8 *data;
    f32 angle, mag;
    s32 c;
    if (particle) {
        *(u128_t *)(particle + 0x10) = *(u128_t *)position;
        if (color == -1) {
            c = ((rand_below_mp_us(6) + 0x14) << 24) | 0x808080;
        } else {
            c = color;
        }
        *(s32 *)(particle + 4) = c;
        particle[9] = 0x21;
        data = particle + 0x20;
        particle[3] = 0x48;
        particle[1] = 1;
        particle[2] = *ripple_textures_mp_us[0];
        particle[8] = func_0019D650();
        *(s16 *)(particle + 0xA) = 4;
        *(f32 *)(particle + 0xC) = length * 210000.0f;
        angle = func_L39_005B25C8_005CA760();
        mag = rand_range_mp_us(0.0015f, 0.0025f);
        *(f32 *)(particle + 0x20) = func_0038D098_005CA760(angle) * mag;
        *(f32 *)(data + 4) = func_0038D0B0_005CA760(angle) * mag;
        *(s32 *)(data + 0x14) = a1;
        *(f32 *)(data + 0x10) = f13;
        *(s32 *)(data + 8) = 0;
    }
    return particle;
}
/* localdecomp:end func_L39_005CA760 */
