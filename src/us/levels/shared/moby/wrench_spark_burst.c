#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/sound.h"

/*
 * NTSC-U version of `wrench_spark_burst` in src/levels/shared/moby/order_start_chase_moby.c.
 * Constants changed from PAL to NTSC-U: 25 -> 30.
 */
extern struct Hero hero_us;

/* localdecomp:start func_L01_003378E0 */

extern s32 explosion_spawn_us(f32 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 rand_range_us(f32, f32);
extern s32 func_00382468(s32);
extern f32 rand_angle_us(void);
extern void func_00382760(vu0_v4 *out, f32 length, f32 yaw, f32 pitch);
extern f32 rand_range_signed_us(f32, f32);
extern u8 *particle_spawn_sparkle(f32 *position, s32 life, s32 colour, s32 roll_kind, s32 spin, vu0_v4 *velocity,
                             f32 size, f32 start_size, f32 unk, s32 delay);

/*
 * A burst of count flashes at position (wrench_sparks adds it in the jump attack); with Giant
 * Clank in a wrench attack state, an explosion instead.
 */
void wrench_spark_burst_us(f32 *position, s32 count)
{
    vu0_v4 velocity;
    vu0_v4 at;       /* unread */
    f32 size;
    f32 yaw;
    f32 pitch;
    s32 spin;
    s32 state;
    s32 i;
    struct Hero *hero = &hero_us;

    if (hero->giant_clank != 0) { /* Giant Clank */
        state = hero->state;
        /* the combo, 0x20, the grind attack, 0x72 and the jump attack: an explosion at struct SoundSlot 0.5 */
        if (state == 0x13 || state == 0x20 || state == 0x2A || state == 0x72 || state == 0x14) {
            explosion_spawn_us(position, 0, 10, 10, 10, 20, 0, 1, 0.5f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            return;
        }
    }
    for (i = 0; i < count; i++) {
        size = rand_range_us(0.1f, 2.0f);
        spin = func_00382468(2);
        if (spin == 0) {
            spin--;
        }
        yaw = rand_angle_us();
        pitch = rand_range_us(0.34906584f, 1.5358897f); /* 20 to 88 degrees up */
        func_00382760(&velocity, rand_range_us(0.05f, 0.1f), yaw, pitch);
        at = *(vu0_v4 *)position; /* a copy retail makes and never reads */
        position[0] += rand_range_signed_us(0.0f, 0.15f);
        position[1] += rand_range_signed_us(0.0f, 0.15f);
        position[2] += rand_range_signed_us(0.0f, 0.15f);
        particle_spawn_sparkle(position, 30, 0x7F207F7F, 0, spin, &velocity, size * 0.1f, size, 0.003f, 0);
        particle_spawn_sparkle(position, 30, 0x7F7F7F7F, 1, -spin, &velocity, size * 0.07f, size * 0.7f, 0.003f, 0);
    }
}
/* localdecomp:end func_L01_003378E0 */
