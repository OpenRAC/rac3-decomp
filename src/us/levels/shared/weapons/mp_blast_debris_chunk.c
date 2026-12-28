#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/weapons_types.h"

/*
 * NTSC-U version of `mp_blast_debris_chunk`. Constants changed from PAL to NTSC-U: 0.02 ->
 * 0.0166667; 100 -> 120; 125 -> 150.
 */
/* localdecomp:start func_L39_0051E710 */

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
extern void dir_from_angles_us(vu0_v4 *, f32, f32, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern DebrisChunk *debris_spawn_us(vu0_v4 *a, vu0_v4 *b, s32 c, s32 d, s32 e, s32 f, DebrisChunkTint *g, s32 h, s32 i, s32 j, f32 k, f32 l);

/* Spawns one debris piece with debris_spawn at the given place, with random launch velocity rotated
 * by the moby's matrix and a colour chosen by the current level or material (0x20, 0x29, 0x2A). */
void mp_blast_debris_chunk_us(u8 *a0, vu0_v4 *a1) {
    vu0_v4 v1;
    vu0_v4 v2;
    DebrisChunkTint v3;
    f32 b, c, d;
#ifdef VERSION_KR
    f32 speed, part;
#endif
    s32 col, flag;
    DebrisChunk *o;

    v2 = *a1;
    b = rand_range_mp_us(mp_blast_debris_max_speed_us * 0.4f, mp_blast_debris_max_speed_us);
#ifdef VERSION_KR
    part = mp_blast_debris_speed_scale_us * NTSC_FRAME_TIME;
    speed = b * part;
#else
    b = b * NTSC_FRAME_TIME;
    b = b * mp_blast_debris_speed_scale_us;
#endif
    c = func_L39_005B25C8_0051E710();
    d = rand_range_mp_us(DEG_TO_RAD(25.0f), DEG_TO_RAD(45.0f));
    dir_from_angles_us(&v1, BY_VERSION(b, b, speed), c, d);
    vec_rotate_by_matrix_us(&v1, &v1, a0 + 0xC0);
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
        o->unk_2C = o->unk_24->unk_24 * rand_range_mp_us(mp_blast_debris_scale_min_us, mp_blast_debris_scale_max_us);
    }
}
/* localdecomp:end func_L39_0051E710 */
