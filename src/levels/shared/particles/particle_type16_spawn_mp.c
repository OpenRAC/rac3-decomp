#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005C7F38 */
typedef int s128 __attribute__((mode(TI)));

typedef struct {
    s128 v;
    s32 w16;
    s32 w20;
    s16 h24;
    s16 h26;
    f32 f28;
} FallingDropVars;

extern f32 frame_time_fraction_mp;
extern u8 *particle_type16_textures_mp[];
extern s32 rand_below(s32);
extern u8 *func_L39_005C4390(s32);
extern u8 mp_rand(void);

/* Spawns a type 16 particle with a position, velocity, color, lifetime, texture variant and
   size, and records a height 0.5 below the start. Returns 0 if the lifetime is 0 or none is
   free; when the frame time runs high it also skips spawns at random. */
u8 *particle_type16_spawn_mp(s128 *position, s128 *velocity, s32 color, s32 a3, s32 life, s32 variant, f32 size) {
    u8 *particle;
    FallingDropVars *data;
    u8 *texture_ptr;

    if (life == 0) {
        return 0;
    }
    {
        if (0.9f < frame_time_fraction_mp) {
            if (rand_below(3) == 0) {
                return 0;
            }
        }
        if (0.95f < frame_time_fraction_mp) {
            if (rand_below(2) == 0) {
                return 0;
            }
        }
        if (1.0f < frame_time_fraction_mp) {
            if (rand_below(1) == 0) {
                return 0;
            }
        }
    }
    particle = func_L39_005C4390(16);
    if (particle != 0) {
        *(s128 *)(particle + 16) = *position;
        *(s32 *)(particle + 4) = color;
        particle[1] = 0;
        *(f32 *)(particle + 12) = size;
        particle[9] = 68;
        particle[3] = 68;
        particle[8] = mp_rand();
        texture_ptr = particle_type16_textures_mp[0] + variant;
        if (variant == 3) {
            texture_ptr = particle_type16_textures_mp[0];
        }
        data = (FallingDropVars *)(particle + 32);
        particle[2] = *texture_ptr;
        *(s16 *)(particle + 10) = life;
        data->h24 = life;
        data->f28 = size;
        data->w16 = color;
        data->w20 = a3;
        data->h26 = variant;
        data->v = *velocity;
        ((f32 *)data)[3] = ((f32 *)position)[2] - 0.5f;
    }
    return particle;
}
/* localdecomp:end func_L39_005C7F38 */
