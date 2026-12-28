#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `debris_throw_towards_camera`: 60 Hz timing, scale 1/60 instead of 0.02 and no
 * (n * 5 + 2) / 6 conversion.
 */
#include "vu0.h"
#include "structs/vector.h"
#include "structs/globals_camera.h"
#include "structs/effects_types.h"

/* localdecomp:start func_L01_003E1568 */

extern s32 current_view_index_us;
__asm__(".extern D_001D52F0, 16");
extern struct CameraTransform camera_transform_us[];
extern Vec4f debris_chunk_tint_us;
extern f32 frame_load_veldin_us;
extern f32 D_001DF638_sda_003E1568;
__asm__(".extern D_001DF638_sda_003E1568, 4");
extern f32 D_001DF63C_sda_003E1568;
__asm__(".extern D_001DF63C_sda_003E1568, 4");
extern f32 D_001DF640_sda_003E1568;
__asm__(".extern D_001DF640_sda_003E1568, 4");

extern f32 fast_atan2_us(f32 a, f32 b);
extern f32 angle_add_us(f32 a, f32 b);
extern f32 rand_range_us(f32 a, f32 b);
extern f32 rand_range_signed_us(f32 a, f32 b);
extern void dir_from_angles_us(vu0_v4 *v, f32 a, f32 b, f32 c);
extern s32 rand_below_us(s32 a);
extern s32 rand_int_us(s32 a, s32 b);
extern void debris_spawn_us(vu0_v4 *a, vu0_v4 *b, s32 c, s32 d, s32 e, s32 f, Vec4f *g, s32 h, s32 i, s32 j, f32 k, f32 l);

/* Spawns a debris_spawn burst at a position, flying with random speed and angles away from the
 * current entry's x/y, with a randomly chosen colour and lifetime. */
void debris_throw_towards_camera_us(DebrisThrowTowardsCameraView *a0, vu0_v4 *a1) {
    vu0_v4 v1;
    vu0_v4 v2;
    Vec4f v3;
    f32 a, b, c, d;
    s32 col, flag, n, t;

    struct CameraTransform *e;
    e = &camera_transform_us[current_view_index_us];
    v2 = *a1;
    a = fast_atan2_us(e->pos - a0->x, e->y - a0->y);
    b = rand_range_us(D_001DF638_sda_003E1568 * 0.300000011921f, D_001DF638_sda_003E1568);
    b = b * NTSC_FRAME_TIME;
    c = rand_range_signed_us(0.0f, DEG_TO_RAD(80.0f));
    d = rand_range_signed_us(0.0f, DEG_TO_RAD(90.0f));
    dir_from_angles_us(&v1, b, angle_add_us(a, d), c);
    col = 0x7F3F81A3;
    if (rand_below_us(3)) col = 0x7F519DC5;
    v3 = debris_chunk_tint_us;
    if (frame_load_veldin_us < 0.800000011920929f && rand_below_us(4) == 0) {
        flag = 1;
    } else {
        flag = 0;
    }
    n = rand_int_us(100, 250);
    t = (s16)rand_int_us(250, 300);
    debris_spawn_us(&v2, &v1, n, flag, 0, col, &v3, 0, t, 400, D_001DF640_sda_003E1568, D_001DF63C_sda_003E1568);
}
/* localdecomp:end func_L01_003E1568 */
