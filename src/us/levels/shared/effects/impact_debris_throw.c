#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/effects_types.h"

/*
 * NTSC-U version of `impact_debris_throw` in src/levels/shared/effects/impact_dust_spray.c: 60 Hz
 * speed scale (1/60), lifetime 120-150 frames.
 */
/* localdecomp:start func_L07_003CA188 */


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

extern f32 rand_range_us(f32, f32);
extern f32 rand_angle_us(void);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern struct Moby *debris_spawn_us(void *, Vec4f *, s32, s32, s32, u32, DebrisSmokeShades *, s32, s32, s32, f32, f32);

/* Throws one piece of debris from the bolt's hit point with a random velocity, colored from the
   bolt's color list when it has one. */
void impact_debris_throw_us(struct Moby *obj) {
    LaserBoltImpactVars *src = obj->pvar;
    Vec4f vel;
    DebrisSmokeShades cols;
    DebrisSmokeShades tmp;
    f32 speed;
    f32 yaw;
    u32 raw;
    s32 b;
    s32 a;
    s32 i;
    struct Moby *part;

    raw = 0;
    speed = rand_range_us(10.0f, 20.0f) * NTSC_FRAME_TIME * impact_debris_speed_scale_us;
    yaw = rand_angle_us();
    dir_from_angles_us(&vel, speed, yaw, rand_range_us(DEG_TO_RAD(25.0f), DEG_TO_RAD(45.0f)));

    tmp.c[0] = ((s32)(f32)D_L07_001DE6F0_003CA188 << 24) | ((s32)(f32)impact_debris_blue_us << 16) | ((s32)(f32)impact_debris_green_us << 8) | (s32)(f32)impact_debris_red_us;
    tmp.c[1] = ((s32)((f32)D_L07_001DE6F0_003CA188 * 0.75f) << 24) | ((s32)((f32)impact_debris_blue_us * 0.75f) << 16) | ((s32)((f32)impact_debris_green_us * 0.75f) << 8) | (s32)((f32)impact_debris_red_us * 0.75f);
    tmp.c[2] = ((s32)((f32)D_L07_001DE6F0_003CA188 * 0.5f) << 24) | ((s32)((f32)impact_debris_blue_us * 0.5f) << 16) | ((s32)((f32)impact_debris_green_us * 0.5f) << 8) | (s32)((f32)impact_debris_red_us * 0.5f);
    tmp.c[3] = ((s32)((f32)D_L07_001DE6F0_003CA188 * 0.25f) << 24) | ((s32)((f32)impact_debris_blue_us * 0.25f) << 16) | ((s32)((f32)impact_debris_green_us * 0.25f) << 8) | (s32)((f32)impact_debris_red_us * 0.25f);
    cols = tmp;

    if (src->cols != 0) {
        i = rand_below_us(src->count);
        raw = (src->cols[i].a << 24) | (src->cols[i].b << 16) | (src->cols[i].g << 8) | src->cols[i].r;
        cols.c[0] = ((s32)(f32)D_L07_001DE6F0_003CA188 << 24) | ((s32)(f32)src->cols[i].b << 16) | ((s32)(f32)src->cols[i].g << 8) | (s32)(f32)src->cols[i].r;
        cols.c[1] = ((s32)((f32)D_L07_001DE6F0_003CA188 * 0.75f) << 24) | ((s32)(src->cols[i].b * 0.75f) << 16) | ((s32)(src->cols[i].g * 0.75f) << 8) | (s32)(src->cols[i].r * 0.75f);
        cols.c[2] = ((s32)((f32)D_L07_001DE6F0_003CA188 * 0.5f) << 24) | ((s32)(src->cols[i].b * 0.5f) << 16) | ((s32)(src->cols[i].g * 0.5f) << 8) | (s32)(src->cols[i].r * 0.5f);
        cols.c[3] = ((s32)((f32)D_L07_001DE6F0_003CA188 * 0.25f) << 24) | ((s32)(src->cols[i].b * 0.25f) << 16) | ((s32)(src->cols[i].g * 0.25f) << 8) | (s32)(src->cols[i].r * 0.25f);
    }
    b = 0;
    a = 0;
    if (rand_below_us(3) != 0 && D_L07_001DEF50 < 0.8f) {
        b = 1;
        a = 2;
    }
    part = debris_spawn_us(src->pos, &vel, rand_int_us(120, 150), a, b, raw, &cols, 0, 50, 120, 1.0f, 14.6f);
    if (part != 0) {
        part->scale = ((DebrisClassView *)part->pclass)->unk_24 * rand_range_us(impact_debris_scale_min_us, impact_debris_scale_max_us);
    }
}
/* localdecomp:end func_L07_003CA188 */
