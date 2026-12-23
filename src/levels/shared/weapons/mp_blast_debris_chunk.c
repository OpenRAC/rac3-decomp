#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0051EB38 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0051EB38;
typedef struct { s32 x, y, z, w; } DebrisChunkTint;
typedef struct { u8 pad[0x24]; f32 f24; } DebrisChunkClass;
typedef struct { u8 pad[0x24]; DebrisChunkClass *f24; u8 pad28[4]; f32 f2C; } DebrisChunk;

extern f32 mp_blast_debris_max_speed;
__asm__(".extern D_L39_0024A8D4, 4");
extern f32 mp_blast_debris_speed_scale;
__asm__(".extern D_L39_0024A8AC, 4");
extern f32 D_L39_0024A8D0;
__asm__(".extern D_L39_0024A8D0, 4");
extern f32 mp_blast_debris_scale_min;
__asm__(".extern D_L39_0024A8B0, 4");
extern f32 mp_blast_debris_scale_max;
__asm__(".extern D_L39_0024A8B4, 4");
extern s32 mp_blast_debris_color_rare;
__asm__(".extern D_L39_0024A8C8, 4");
extern s32 mp_blast_debris_color_common;
__asm__(".extern D_L39_0024A8CC, 4");
extern s32 D_L39_0024A8B8;
__asm__(".extern D_L39_0024A8B8, 4");
extern s32 D_L39_0024A8BC;
__asm__(".extern D_L39_0024A8BC, 4");
extern s32 D_L39_0024A8C0;
__asm__(".extern D_L39_0024A8C0, 4");
extern s32 D_L39_0024A8C4;
__asm__(".extern D_L39_0024A8C4, 4");
extern s32 current_level_mp;

extern f32 rand_range_mp(f32, f32);
extern f32 rand_angle_mp(void);
extern s32 rand_below_mp(s32);
extern s32 rand_int_mp(s32, s32);
extern void dir_from_angles(V4_0051EB38 *, f32, f32, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern DebrisChunk *debris_spawn(V4_0051EB38 *a, V4_0051EB38 *b, s32 c, s32 d, s32 e, s32 f, DebrisChunkTint *g, s32 h, s32 i, s32 j, f32 k, f32 l);

/* Throws one tumbling chunk of debris from a1, launched upwards in a0's local frame and colored
   to suit the current level. */
void mp_blast_debris_chunk(u8 *moby, V4_0051EB38 *pos) {
    V4_0051EB38 velocity;
    V4_0051EB38 start;
    DebrisChunkTint tint;
    f32 speed, yaw, pitch;
    s32 color, flag;
    DebrisChunk *piece;

    start = *pos;
    speed = rand_range_mp(mp_blast_debris_max_speed * 0.4f, mp_blast_debris_max_speed);
    speed = speed * 0.0200000014156f;
    speed = speed * mp_blast_debris_speed_scale;
    yaw = rand_angle_mp();
    pitch = rand_range_mp(0.43633232f, 0.78539819f);
    dir_from_angles(&velocity, speed, yaw, pitch);
    vec_rotate_by_matrix(&velocity, &velocity, moby + 0xC0);
    color = 0;
    switch (current_level_mp) {
    case 0x20:
        color = 0x699A9C;
        if (rand_below_mp(3)) color = 0x96B3B4;
        break;
    case 0x29:
        color = 0x5A523E;
        if (rand_below_mp(3)) color = 0x605129;
        break;
    case 0x2A:
        if (rand_below_mp(3)) {
            color = mp_blast_debris_color_common;
        } else {
            color = mp_blast_debris_color_rare;
        }
        break;
    }
    tint = (DebrisChunkTint){D_L39_0024A8B8, D_L39_0024A8BC, D_L39_0024A8C0, D_L39_0024A8C4};
    flag = rand_below_mp(3) == 0;
    piece = debris_spawn(&start, &velocity, rand_int_mp(100, 125), flag, 1, color, &tint, 0, 0x28, 0x3C, 1.0f, D_L39_0024A8D0);
    if (piece != 0) {
        piece->f2C = piece->f24->f24 * rand_range_mp(mp_blast_debris_scale_min, mp_blast_debris_scale_max);
    }
}
/* localdecomp:end func_L39_0051EB38 */

/* localdecomp:start func_L39_0051ED58 */
/* log: first draft 124 diff; matches only with --mode S --as ps2as (inline lui/ori/mtc1 float constants): 4 other levers found by hand:
 * g = `particle_texture_table` set before the loop (hoisted base), ternary for the colour, for (i = 0; i < 5; i++) (reversed by gcc), and `particle_spawn_sprite` declared as in L32_0034A2D0.c (f32 at position 3, f32 f32 s32 at 8..10) which orders the argument moves like retail. */
__asm__(".extern D_L39_002412DC, 16");
extern u8 particle_texture_table[];
extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* Throws five dirt sprites from a1, launched in a0's local frame, with a color chosen by the
   current level. */
void mp_blast_dirt_spray(u8 *moby, void *pos) {
    f32 velocity[4];
    f32 speed, yaw, size;
    u32 color;
    u8 *sprite;
    s32 i;
    u8 *globals = particle_texture_table;

    for (i = 0; i < 5; i++) {
        speed = rand_range_mp(7.5f, 15.0f) * 0.020000001f;
        yaw = rand_angle_mp();
        dir_from_angles((V4_0051EB38 *)velocity, speed, yaw, rand_range_mp(0.43633232f, 1.3962634f));
        vec_rotate_by_matrix(velocity, velocity, moby + 0xC0);
        size = rand_range_mp(0.06f, 0.22f);
        color = rand_below_mp(3) != 0 ? 0x605129 : 0x5A523E;
        switch (current_level_mp) {
        case 0x20:
            color = rand_below_mp(3) != 0 ? 0x364E4E : 0x688383;
            break;
        case 0x29:
            color = rand_below_mp(3) != 0 ? 0x605129 : 0x5A523E;
            break;
        case 0x2A:
            color = rand_below_mp(3) != 0 ? 0x263438 : 0x273538;
            break;
        }
        sprite = particle_spawn_sprite(pos, velocity, (rand_int_mp(0x5A, 0x96) * 5 + 2) / 6, color, -2, 0x7F, 0x7F, size * 210000.0f, size * 210000.0f, 0.0062400005f, 0);
        if (sprite != 0) {
            sprite[2] = (*(u8 **)(globals + 0x184))[rand_below_mp(3) + 0xA];
            sprite[3] = 0x44;
        }
    }
}
/* localdecomp:end func_L39_0051ED58 */
