#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L07_003CBB88 (src/levels/shared/L07_003CB9B8.c): 60 Hz speed scale (1/60), lifetime 120-150 frames */
/* localdecomp:start func_L07_003CA188 */
typedef struct {
    u8 r, g, b, a;
} DebrisSourceColor;

typedef struct {
    u8 pad0[0x10];
    u8 pos[0x28];
    s32 count;
    DebrisSourceColor *cols;
} LaserBoltImpactVars;

typedef struct {
    u8 pad0[0x68];
    LaserBoltImpactVars *src;
} LaserBoltImpactMoby;

typedef struct {
    u32 c[4];
} DebrisSmokeShades;

typedef struct {
    u8 pad0[0x24];
    f32 f24;
} DebrisClassView;

typedef struct {
    u8 pad0[0x24];
    DebrisClassView *info;
    u8 pad28[4];
    f32 f2C;
} DebrisMobyView;

typedef struct {
    f32 x, y, z, w;
} Vec_003CA188;

extern f32 impact_debris_speed_scale_us;
extern f32 impact_debris_scale_min_us;
extern f32 impact_debris_scale_max_us;
extern s32 impact_debris_red_us;
extern s32 impact_debris_green_us;
extern s32 impact_debris_blue_us;
extern s32 D_L07_001DE6F0_003CA188;
extern f32 D_L07_001DEF50;
__asm__(".extern D_L07_001DE6D8, 4");
__asm__(".extern D_L07_001DE6DC, 4");
__asm__(".extern D_L07_001DE6E0, 4");
__asm__(".extern D_L07_001DE6E4, 4");
__asm__(".extern D_L07_001DE6E8, 4");
__asm__(".extern D_L07_001DE6EC, 4");
__asm__(".extern D_L07_001DE6F0_003CA188, 4");
__asm__(".extern D_L07_001DEF50, 4");

extern f32 func_0037E250(f32, f32);
extern f32 func_0037E2A8(void);
extern void func_0037E4B8(void *, f32, f32, f32);
extern s32 func_0037E1D8(s32);
extern s32 func_0037E208(s32, s32);
extern DebrisMobyView *debris_spawn_us(void *, Vec_003CA188 *, s32, s32, s32, u32, DebrisSmokeShades *, s32, s32, s32, f32, f32);

void impact_debris_throw(LaserBoltImpactMoby *obj) {
    LaserBoltImpactVars *src = obj->src;
    Vec_003CA188 vel;
    DebrisSmokeShades cols;
    DebrisSmokeShades tmp;
    f32 speed;
    f32 yaw;
    u32 raw;
    s32 b;
    s32 a;
    s32 i;
    DebrisMobyView *part;

    raw = 0;
    speed = func_0037E250(10.0f, 20.0f) * 0.016666668f * impact_debris_speed_scale_us;
    yaw = func_0037E2A8();
    func_0037E4B8(&vel, speed, yaw, func_0037E250(0.43633232f, 0.7853982f));

    tmp.c[0] = ((s32)(f32)D_L07_001DE6F0_003CA188 << 24) | ((s32)(f32)impact_debris_blue_us << 16) | ((s32)(f32)impact_debris_green_us << 8) | (s32)(f32)impact_debris_red_us;
    tmp.c[1] = ((s32)((f32)D_L07_001DE6F0_003CA188 * 0.75f) << 24) | ((s32)((f32)impact_debris_blue_us * 0.75f) << 16) | ((s32)((f32)impact_debris_green_us * 0.75f) << 8) | (s32)((f32)impact_debris_red_us * 0.75f);
    tmp.c[2] = ((s32)((f32)D_L07_001DE6F0_003CA188 * 0.5f) << 24) | ((s32)((f32)impact_debris_blue_us * 0.5f) << 16) | ((s32)((f32)impact_debris_green_us * 0.5f) << 8) | (s32)((f32)impact_debris_red_us * 0.5f);
    tmp.c[3] = ((s32)((f32)D_L07_001DE6F0_003CA188 * 0.25f) << 24) | ((s32)((f32)impact_debris_blue_us * 0.25f) << 16) | ((s32)((f32)impact_debris_green_us * 0.25f) << 8) | (s32)((f32)impact_debris_red_us * 0.25f);
    cols = tmp;

    if (src->cols != 0) {
        i = func_0037E1D8(src->count);
        raw = (src->cols[i].a << 24) | (src->cols[i].b << 16) | (src->cols[i].g << 8) | src->cols[i].r;
        cols.c[0] = ((s32)(f32)D_L07_001DE6F0_003CA188 << 24) | ((s32)(f32)src->cols[i].b << 16) | ((s32)(f32)src->cols[i].g << 8) | (s32)(f32)src->cols[i].r;
        cols.c[1] = ((s32)((f32)D_L07_001DE6F0_003CA188 * 0.75f) << 24) | ((s32)(src->cols[i].b * 0.75f) << 16) | ((s32)(src->cols[i].g * 0.75f) << 8) | (s32)(src->cols[i].r * 0.75f);
        cols.c[2] = ((s32)((f32)D_L07_001DE6F0_003CA188 * 0.5f) << 24) | ((s32)(src->cols[i].b * 0.5f) << 16) | ((s32)(src->cols[i].g * 0.5f) << 8) | (s32)(src->cols[i].r * 0.5f);
        cols.c[3] = ((s32)((f32)D_L07_001DE6F0_003CA188 * 0.25f) << 24) | ((s32)(src->cols[i].b * 0.25f) << 16) | ((s32)(src->cols[i].g * 0.25f) << 8) | (s32)(src->cols[i].r * 0.25f);
    }
    b = 0;
    a = 0;
    if (func_0037E1D8(3) != 0 && D_L07_001DEF50 < 0.8f) {
        b = 1;
        a = 2;
    }
    part = debris_spawn_us(src->pos, &vel, func_0037E208(120, 150), a, b, raw, &cols, 0, 50, 120, 1.0f, 14.6f);
    if (part != 0) {
        part->f2C = part->info->f24 * func_0037E250(impact_debris_scale_min_us, impact_debris_scale_max_us);
    }
}
/* localdecomp:end func_L07_003CA188 */
