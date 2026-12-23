#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U version of func_L01_003E32F8 (src/levels/01_veldin/L01_003E32F8.c): 60 Hz timing, scale 1/60 instead of 0.02 and no (n * 5 + 2) / 6 conversion */
#include "vu0.h"

/* localdecomp:start func_L01_003E1568 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
typedef struct { f32 x, y, z, w; } W4;
typedef struct { char p0[0x10]; f32 x; f32 y; } H;
typedef struct { f32 x, y; char p[0x460 - 8]; } E;

extern s32 current_view_index_us;
__asm__(".extern D_001D52F0, 16");
extern E camera_transform_us[];
extern W4 debris_chunk_tint_us;
extern f32 frame_load_veldin_us;
extern f32 D_001DF638_sda_003E1568;
__asm__(".extern D_001DF638_sda_003E1568, 4");
extern f32 D_001DF63C_sda_003E1568;
__asm__(".extern D_001DF63C_sda_003E1568, 4");
extern f32 D_001DF640_sda_003E1568;
__asm__(".extern D_001DF640_sda_003E1568, 4");

extern f32 func_00388A28(f32 a, f32 b);
extern f32 func_00389380(f32 a, f32 b);
extern f32 func_0037E250(f32 a, f32 b);
extern f32 rand_range_signed(f32 a, f32 b);
extern void func_0037E4B8(V4 *v, f32 a, f32 b, f32 c);
extern s32 func_0037E1D8(s32 a);
extern s32 func_0037E208(s32 a, s32 b);
extern void debris_spawn_us(V4 *a, V4 *b, s32 c, s32 d, s32 e, s32 f, W4 *g, s32 h, s32 i, s32 j, f32 k, f32 l);

/* Spawns a debris_spawn burst at a position, flying with random speed and angles away from the
 * current entry's x/y, with a randomly chosen colour and lifetime. */
void debris_throw_towards_camera_us(H *a0, V4 *a1) {
    V4 v1;
    V4 v2;
    W4 v3;
    f32 a, b, c, d;
    s32 col, flag, n, t;

    E *e;
    e = &camera_transform_us[current_view_index_us];
    v2 = *a1;
    a = func_00388A28(e->x - a0->x, e->y - a0->y);
    b = func_0037E250(D_001DF638_sda_003E1568 * 0.300000011921f, D_001DF638_sda_003E1568);
    b = b * 0.0166666675f;
    c = rand_range_signed(0.0f, 1.39626336098f);
    d = rand_range_signed(0.0f, 1.57079637051f);
    func_0037E4B8(&v1, b, func_00389380(a, d), c);
    col = 0x7F3F81A3;
    if (func_0037E1D8(3)) col = 0x7F519DC5;
    v3 = debris_chunk_tint_us;
    if (frame_load_veldin_us < 0.800000011920929f && func_0037E1D8(4) == 0) {
        flag = 1;
    } else {
        flag = 0;
    }
    n = func_0037E208(100, 250);
    t = (s16)func_0037E208(250, 300);
    debris_spawn_us(&v2, &v1, n, flag, 0, col, &v3, 0, t, 400, D_001DF640_sda_003E1568, D_001DF63C_sda_003E1568);
}
/* localdecomp:end func_L01_003E1568 */
