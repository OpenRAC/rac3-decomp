#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"

/* localdecomp:start func_L32_0039F828 */
#include "vu0.h"
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern f32 angle_wrap_front(f32);
extern f32 fast_sin(f32);
extern f32 lerp(f32, f32, f32);
extern f32 D_L32_001DE480;
__asm__(".extern D_L32_001DE480, 4");
extern f32 D_L32_001DE484;
__asm__(".extern D_L32_001DE484, 4");
extern f32 D_L32_001DE488;
__asm__(".extern D_L32_001DE488, 4");
extern f32 D_L32_001DE48C;
__asm__(".extern D_L32_001DE48C, 4");
extern s32 D_L32_001DE4A4;
__asm__(".extern D_L32_001DE4A4, 4");
extern s32 D_L32_001DE4A8;
__asm__(".extern D_L32_001DE4A8, 4");
extern s32 D_L32_001DE4D0;
__asm__(".extern D_L32_001DE4D0, 4");
extern s32 D_L32_001DE4D4;
__asm__(".extern D_L32_001DE4D4, 4");
extern f32 vidcomic4_enemy_scale_max;
__asm__(".extern D_L32_001DE524, 4");
extern f32 vidcomic4_enemy_scale_min;
__asm__(".extern D_L32_001DE528, 4");
extern f32 vidcomic4_enemy_radius_per_scale;
__asm__(".extern D_L32_001DE53C, 4");
extern f32 vidcomic4_enemy_weave_width;
__asm__(".extern D_L32_001DE558, 4");
extern f32 vidcomic4_enemy_weave_min_width;
__asm__(".extern D_L32_001DE55C, 4");
extern f32 vidcomic4_enemy_weave_period_max;
__asm__(".extern D_L32_001DE560, 4");
extern f32 vidcomic4_enemy_weave_period_min;
__asm__(".extern D_L32_001DE564, 4");
extern f32 D_L32_001DE574;
__asm__(".extern D_L32_001DE574, 4");
extern f32 D_L32_001DE578;
__asm__(".extern D_L32_001DE578, 4");
extern f32 D_L32_001DE57C;
__asm__(".extern D_L32_001DE57C, 4");
extern f32 D_L32_001DE580;
__asm__(".extern D_L32_001DE580, 4");

typedef int q_0039F828 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x10];
    f32 v[2][2][32];
} VidcomicEnemyPathShapes;

typedef struct {
    q_0039F828 q0;
    q_0039F828 pos;
    u8 pad20[0x20];
    s32 f40;
    s32 f44;
    VidcomicEnemyPathShapes *shapes;
    s32 f4C;
    s32 f50;
    s32 pad54;
    s32 f58;
    f32 f5C;
    f32 f60;
    s32 fx64;
    s32 f68;
    f32 f6C;
    f32 f70;
    f32 f74;
    f32 f78;
    u8 pad7C[4];
    f32 a[32];
    f32 b[32];
    s32 f180;
} VidcomicEnemyVars;

typedef struct {
    u8 pad0[0x24];
    f32 f24;
} VidcomicEnemyClass;

typedef struct {
    u8 pad0[0x10];
    q_0039F828 pos;
    u8 pad20[4];
    VidcomicEnemyClass *f24;
    u8 pad28[4];
    f32 f2C;
    u8 pad30[0x38];
    VidcomicEnemyVars *f68;
} VidcomicEnemyMoby;

/* Initializes the variables of a vid-comic enemy: random speeds, timers and size, and, when a
   pair of path shapes is given, 32 points blended between the two by a random wave. */
void vidcomic_enemy_1946_init_vars(VidcomicEnemyMoby *moby, VidcomicEnemyPathShapes *shapes) {
    VidcomicEnemyVars *pvars = moby->f68;
    s32 i;
    f32 amplitude;
    f32 wave_period;
    f32 phase;
    f32 blend;

    qzero(&pvars->q0);
    *(q_0039F828 *)&pvars->pos = moby->pos;
    pvars->f40 = 0;
    pvars->f44 = 0;
    pvars->f50 = 0;
    pvars->f4C = 0;
    pvars->f58 = 0;
    pvars->f5C = rand_range(D_L32_001DE484, D_L32_001DE480);
    pvars->f60 = rand_range(D_L32_001DE48C, D_L32_001DE488);
    pvars->fx64 = rand_int(D_L32_001DE4A8, D_L32_001DE4A4);
    pvars->f68 = rand_int(D_L32_001DE4D4, D_L32_001DE4D0);
    pvars->f70 = rand_range(vidcomic4_enemy_scale_min, vidcomic4_enemy_scale_max);
    moby->f2C = moby->f24->f24 * pvars->f70;
    pvars->f6C = vidcomic4_enemy_radius_per_scale * pvars->f70;
    pvars->f74 = rand_range(D_L32_001DE578, D_L32_001DE574);
    pvars->f78 = rand_range(D_L32_001DE580, D_L32_001DE57C);
    pvars->shapes = shapes;
    if (shapes != 0) {
        amplitude = rand_range(vidcomic4_enemy_weave_min_width / vidcomic4_enemy_weave_width, 1.0f);
        wave_period = rand_range(vidcomic4_enemy_weave_period_min, vidcomic4_enemy_weave_period_max) * 32.0f;
        for (i = 0; i < 32; i++) {
            phase = (f32)i / wave_period;
            phase = phase - cvtsw_asm(cvtws_asm(phase));
            blend = amplitude * 0.5f * fast_sin(angle_wrap_front(phase * 6.2831855f)) + 0.5f;
            pvars->a[i] = lerp(shapes->v[0][0][i], shapes->v[1][0][i], blend);
            pvars->b[i] = lerp(shapes->v[0][1][i], shapes->v[1][1][i], blend);
        }
    }
    pvars->f180 = 0;
}
/* localdecomp:end func_L32_0039F828 */
