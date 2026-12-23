#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005D1AB8 */
/* LOG func_L39_005D1AB8: body matches retail's instructions (only prologue/epilogue differ).
 * 49 diff with the file's flags: retail saves $s0-$fp/$ra with sq in ascending 16-byte slots (frame 0xB0) =
 * the sq_ra layout (asm_filter.py sq_ra_funcs) built without -fopt-stack; and the float constant 0x39D1B718 is
 * built inline (lui/ori/mtc1) which needs @ps2as (without it: lwc1 from $gp). With --as ps2as --flags=-fno-opt-stack:
 * 20 diff, all of them the sq slot order ($ra lowest in gcc, highest in retail), which the sq_ra rewrite fixes.
 * Source order that matters: q+0xC store after the quad copy; a7 != -1 arm first.
 */
typedef int u128_t __attribute__((mode(TI)));

extern u8 *func_L39_005C4390(s32);
extern int mp_rand(void);
extern unsigned char *glow_particle_textures[];

/* from this file's neighbour `particle_spawn_type_21_mp` (same effect-spawn shape) */
/* Spawns a type 91 particle with a position, velocity, color, lifetime, size and pull (`g` times
   0.0004); a texture or blend of -1 takes the default. Returns the particle, or 0 if the
   lifetime is 0 or none is free. */
void *func_L39_005D1AB8(void *position, void *velocity, int color, int a3, int life, int a5, int texture, int blend, float size, float gravity, int h)
{
    char *particle;
    char *data;

    if (life == 0)
        return 0;
    particle = (char *)func_L39_005C4390(0x5B);
    if (particle != 0) {
        *(u128_t *)(particle + 0x10) = *(u128_t *)position;
        *(int *)(particle + 4) = color;
        *(float *)(particle + 0x1C) = h;
        *(unsigned char *)(particle + 9) = 0xA4;
        if (blend != -1)
            *(unsigned char *)(particle + 3) = blend;
        else
            *(unsigned char *)(particle + 3) = 0x48;
        *(unsigned char *)(particle + 1) = 0;
        *(float *)(particle + 0xC) = size;
        *(unsigned char *)(particle + 8) = mp_rand();
        if (texture == -1)
            *(unsigned char *)(particle + 2) = (*glow_particle_textures)[0];
        else
            *(unsigned char *)(particle + 2) = (*glow_particle_textures)[texture];
        *(short *)(particle + 0xA) = life;
        data = particle + 0x20;
        *(short *)(data + 0x18) = life;
        *(float *)(data + 0x1C) = size;
        *(int *)(data + 0x10) = color;
        *(int *)(data + 0x14) = a3;
        *(short *)(data + 0x1A) = a5;
        *(u128_t *)data = *(u128_t *)velocity;
        *(float *)(data + 0xC) = gravity * 0.000400000019f;
    }
    return particle;
}
/* localdecomp:end func_L39_005D1AB8 */
