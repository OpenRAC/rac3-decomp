#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0051EB38 (src/levels/shared/L39_0051EB38.c): 0.02 -> 0.0166667; 100 -> 120; 125 -> 150 */
/* localdecomp:start func_L39_0051E710 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0051EB38;
typedef struct { s32 x, y, z, w; } DebrisChunkTint;
typedef struct { u8 pad[0x24]; f32 f24; } DebrisChunkClass;
typedef struct { u8 pad[0x24]; DebrisChunkClass *f24; u8 pad28[4]; f32 f2C; } DebrisChunk;

extern f32 mp_blast_debris_max_speed_us;
__asm__(".extern D_L39_0024A9E4, 4");
extern f32 mp_blast_debris_speed_scale_us;
__asm__(".extern D_L39_0024A9BC, 4");
extern f32 D_L39_0024A9E0_0051E710;
__asm__(".extern D_L39_0024A9E0_0051E710, 4");
extern f32 mp_blast_debris_scale_min_us;
__asm__(".extern D_L39_0024A9C0, 4");
extern f32 mp_blast_debris_scale_max_us;
__asm__(".extern D_L39_0024A9C4, 4");
extern s32 mp_blast_debris_color_rare_us;
__asm__(".extern D_L39_0024A9D8, 4");
extern s32 mp_blast_debris_color_common_us;
__asm__(".extern D_L39_0024A9DC, 4");
extern s32 lava_stream_lod_far_dist_mp;
__asm__(".extern D_L39_0024A9C8, 4");
extern s32 lava_stream_view_dist_mp;
__asm__(".extern D_L39_0024A9CC, 4");
extern s32 lava_stream_aim_lift_scale_mp;
__asm__(".extern D_L39_0024A9D0, 4");
extern s32 lava_stream_wobble_y_mp;
__asm__(".extern D_L39_0024A9D4, 4");
extern s32 current_level_mp_us;

extern f32 rand_range_mp_us(f32, f32);
extern f32 func_L39_005B25C8_0051E710(void);
extern s32 rand_below_mp_us(s32);
extern s32 rand_int_mp_us(s32, s32);
extern void func_0037E4B8(V4_0051EB38 *, f32, f32, f32);
extern void func_003888C8(void *, void *, void *);
extern DebrisChunk *debris_spawn_us(V4_0051EB38 *a, V4_0051EB38 *b, s32 c, s32 d, s32 e, s32 f, DebrisChunkTint *g, s32 h, s32 i, s32 j, f32 k, f32 l);

/* Spawns one debris piece with debris_spawn at the given place, with random launch velocity rotated
 * by the moby's matrix and a colour chosen by the current level or material (0x20, 0x29, 0x2A). */
void mp_blast_debris_chunk(u8 *a0, V4_0051EB38 *a1) {
    V4_0051EB38 v1;
    V4_0051EB38 v2;
    DebrisChunkTint v3;
    f32 b, c, d;
    s32 col, flag;
    DebrisChunk *o;

    v2 = *a1;
    b = rand_range_mp_us(mp_blast_debris_max_speed_us * 0.4f, mp_blast_debris_max_speed_us);
    b = b * 0.0166666675f;
    b = b * mp_blast_debris_speed_scale_us;
    c = func_L39_005B25C8_0051E710();
    d = rand_range_mp_us(0.43633232f, 0.78539819f);
    func_0037E4B8(&v1, b, c, d);
    func_003888C8(&v1, &v1, a0 + 0xC0);
    col = 0;
    switch (current_level_mp_us) {
    case 0x20:
        col = 0x699A9C;
        if (rand_below_mp_us(3)) col = 0x96B3B4;
        break;
    case 0x29:
        col = 0x5A523E;
        if (rand_below_mp_us(3)) col = 0x605129;
        break;
    case 0x2A:
        if (rand_below_mp_us(3)) {
            col = mp_blast_debris_color_common_us;
        } else {
            col = mp_blast_debris_color_rare_us;
        }
        break;
    }
    v3 = (DebrisChunkTint){lava_stream_lod_far_dist_mp, lava_stream_view_dist_mp, lava_stream_aim_lift_scale_mp, lava_stream_wobble_y_mp};
    flag = rand_below_mp_us(3) == 0;
    o = debris_spawn_us(&v2, &v1, rand_int_mp_us(120, 150), flag, 1, col, &v3, 0, 0x28, 0x3C, 1.0f, D_L39_0024A9E0_0051E710);
    if (o != 0) {
        o->f2C = o->f24->f24 * rand_range_mp_us(mp_blast_debris_scale_min_us, mp_blast_debris_scale_max_us);
    }
}
/* localdecomp:end func_L39_0051E710 */
