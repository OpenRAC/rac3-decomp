#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0051ED58 (src/levels/shared/L39_0051EB38.c) */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0051EB38;
extern s32 current_level_mp_us;
extern f32 rand_range_mp_us(f32, f32);
extern f32 func_L39_005B25C8_0051E930(void);
extern s32 rand_below_mp_us(s32);
extern s32 rand_int_mp_us(s32, s32);
extern void func_0037E4B8(V4_0051EB38 *, f32, f32, f32);
extern void func_003888C8(void *, void *, void *);

/* localdecomp:start func_L39_0051E930 */
/* log: first draft 124 diff; matches only with --mode S --as ps2as (inline lui/ori/mtc1 float constants): 4 other levers found by hand:
 * g = `particle_texture_table_mp_us` set before the loop (hoisted base), ternary for the colour, for (i = 0; i < 5; i++) (reversed by gcc), and `particle_spawn_sprite` declared as in L32_0034A2D0.c (f32 at position 3, f32 f32 s32 at 8..10) which orders the argument moves like retail. */
__asm__(".extern D_L39_0024145C, 16");
extern u8 particle_texture_table_mp_us[];
extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* Spawns 5 sprite particles with particle_spawn_sprite at the given place, each with random speed,
 * angle and size, rotated by the moby's matrix, with a colour chosen by the current level or
 * material (0x20, 0x29, 0x2A). */
void mp_blast_dirt_spray(u8 *a0, void *a1) {
    f32 v[4];
    f32 speed, yaw, size;
    u32 c;
    u8 *r;
    s32 i;
    u8 *g = particle_texture_table_mp_us;

    for (i = 0; i < 5; i++) {
        speed = rand_range_mp_us(7.5f, 15.0f) * 0.0166666675f;
        yaw = func_L39_005B25C8_0051E930();
        func_0037E4B8((V4_0051EB38 *)v, speed, yaw, rand_range_mp_us(0.43633232f, 1.3962634f));
        func_003888C8(v, v, a0 + 0xC0);
        size = rand_range_mp_us(0.06f, 0.22f);
        c = rand_below_mp_us(3) != 0 ? 0x605129 : 0x5A523E;
        switch (current_level_mp_us) {
        case 0x20:
            c = rand_below_mp_us(3) != 0 ? 0x364E4E : 0x688383;
            break;
        case 0x29:
            c = rand_below_mp_us(3) != 0 ? 0x605129 : 0x5A523E;
            break;
        case 0x2A:
            c = rand_below_mp_us(3) != 0 ? 0x263438 : 0x273538;
            break;
        }
        r = particle_spawn_sprite(a1, v, rand_int_mp_us(0x5A, 0x96), c, -2, 0x7F, 0x7F, size * 210000.0f, size * 210000.0f, 0.00433333357796073f, 0);
        if (r != 0) {
            r[2] = (*(u8 **)(g + 0x184))[rand_below_mp_us(3) + 0xA];
            r[3] = 0x44;
        }
    }
}
/* localdecomp:end func_L39_0051E930 */
