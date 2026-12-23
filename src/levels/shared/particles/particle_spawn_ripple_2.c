#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L39_005CCB70 */
extern u8 *part_alloc(s32);
extern s32 rand_below_mp(s32);
extern f32 rand_angle_mp(void);
extern f32 rand_range_mp(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 mp_rand(void);
extern u8 *ripple_textures[];
/* Spawns a type 45 particle that lasts 4 frames with a small random horizontal velocity; a color
   of -1 picks gray with a random low alpha. Returns the particle, or 0 if none is free. */
u8 *func_L39_005CCB70(void *position, s32 a1, s32 color, f32 size, f32 f13) {
    u8 *particle = part_alloc(0x2D);
    u8 *data;
    f32 angle, speed;
    s32 rgba;
    if (particle) {
        *(u128_t *)(particle + 0x10) = *(u128_t *)position;
        if (color == -1) {
            rgba = ((rand_below_mp(6) + 0x14) << 24) | 0x808080;
        } else {
            rgba = color;
        }
        *(s32 *)(particle + 4) = rgba;
        particle[9] = 0x21;
        data = particle + 0x20;
        particle[3] = 0x48;
        particle[1] = 1;
        particle[2] = *ripple_textures[0];
        particle[8] = mp_rand();
        *(s16 *)(particle + 0xA) = 4;
        *(f32 *)(particle + 0xC) = size * 210000.0f;
        angle = rand_angle_mp();
        speed = rand_range_mp(0.0015f, 0.0025f);
        *(f32 *)(particle + 0x20) = fast_cos(angle) * speed;
        *(f32 *)(data + 4) = fast_sin(angle) * speed;
        *(s32 *)(data + 0x14) = a1;
        *(f32 *)(data + 0x10) = f13;
        *(s32 *)(data + 8) = 0;
    }
    return particle;
}
/* localdecomp:end func_L39_005CCB70 */
