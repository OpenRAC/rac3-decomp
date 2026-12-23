#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/effects/impact_dust_spray.h"

/* localdecomp:start func_L07_003CB9B8 */
/* from rac3-decomp's `whip_wave_rocks` (same shape) */
#include "vu0.h"
extern s32 level_current_impact_fx;
extern s32 impact_chip_color_rare;
extern s32 impact_chip_color_common;
__asm__(".extern D_L07_001DE68C, 4");
__asm__(".extern D_L07_001DE690, 4");
extern u8 *particle_texture_lists_l07[];
extern void vec_random_direction_length(f32 *, f32, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_sprite(void *, f32 *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* Throws two dust or chip particles from the point pos, colored by the level. */
void impact_dust_spray(void *pos) {
    f32 velocity[4];
    s32 i;
    f32 size;
    s32 color;
    u8 *particle;

    for (i = 0; i < 2; i++) {
        vec_random_direction_length(velocity, 0.08000000566244125f, 0.11000000685453415f);
        velocity[2] = fabs_asm(velocity[2]) + rand_range(2.0f, 3.5f) * 0.020000001f;
        size = rand_range(0.06f, 0.22f);
        color = rand_below(3) ? impact_chip_color_common : impact_chip_color_rare;
        switch (level_current_impact_fx) {
        case 41:
        case 45:
        case 47:
            color = rand_below(3) ? 0x605129 : 0x5A523E;
            break;
        case 12:
        case 18:
        case 40:
        case 42:
        case 43:
        case 44:
            color = rand_below(3) ? 0x263438 : 0x273538;
            break;
        }
        particle = particle_spawn_sprite(pos, velocity, (rand_int(90, 150) * 5 + 2) / 6, color, -2, 127, 127,
                                     size * 210000.0f, size * 210000.0f, 0.006240000482648611f, 0);
        if (particle != 0) {
            particle[2] = particle_texture_lists_l07[97][rand_below(3) + 10];
            particle[3] = 0x44;
        }
    }
}
/* localdecomp:end func_L07_003CB9B8 */

/* localdecomp:start func_L07_003CBB88 */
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
} Vec_003CBB88;

extern f32 impact_debris_speed_scale;
extern f32 impact_debris_scale_min;
extern f32 impact_debris_scale_max;
extern s32 impact_debris_red;
extern s32 impact_debris_green;
extern s32 impact_debris_blue;
extern s32 impact_debris_alpha;
extern f32 D_L07_001DEF50;
__asm__(".extern D_L07_001DE698, 4");
__asm__(".extern D_L07_001DE69C, 4");
__asm__(".extern D_L07_001DE6A0, 4");
__asm__(".extern D_L07_001DE6A4, 4");
__asm__(".extern D_L07_001DE6A8, 4");
__asm__(".extern D_L07_001DE6AC, 4");
__asm__(".extern D_L07_001DE6B0, 4");
__asm__(".extern D_L07_001DEF50, 4");

extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern void dir_from_angles(void *, f32, f32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern DebrisMobyView *debris_spawn(void *, Vec_003CBB88 *, s32, s32, s32, u32, DebrisSmokeShades *, s32, s32, s32, f32, f32);

/* Throws one piece of debris from the bolt's hit point with a random velocity, colored from the
   bolt's color list when it has one. */
void impact_debris_throw(LaserBoltImpactMoby *moby) {
    LaserBoltImpactVars *vars = moby->src;
    Vec_003CBB88 velocity;
    DebrisSmokeShades shades;
    DebrisSmokeShades default_shades;
    f32 speed;
    f32 yaw;
    u32 raw;
    s32 b;
    s32 a;
    s32 i;
    DebrisMobyView *debris;

    raw = 0;
    speed = rand_range(10.0f, 20.0f) * 0.020000001f * impact_debris_speed_scale;
    yaw = rand_angle();
    dir_from_angles(&velocity, speed, yaw, rand_range(0.43633232f, 0.7853982f));

    default_shades.c[0] = ((s32)(f32)impact_debris_alpha << 24) | ((s32)(f32)impact_debris_blue << 16) | ((s32)(f32)impact_debris_green << 8) | (s32)(f32)impact_debris_red;
    default_shades.c[1] = ((s32)((f32)impact_debris_alpha * 0.75f) << 24) | ((s32)((f32)impact_debris_blue * 0.75f) << 16) | ((s32)((f32)impact_debris_green * 0.75f) << 8) | (s32)((f32)impact_debris_red * 0.75f);
    default_shades.c[2] = ((s32)((f32)impact_debris_alpha * 0.5f) << 24) | ((s32)((f32)impact_debris_blue * 0.5f) << 16) | ((s32)((f32)impact_debris_green * 0.5f) << 8) | (s32)((f32)impact_debris_red * 0.5f);
    default_shades.c[3] = ((s32)((f32)impact_debris_alpha * 0.25f) << 24) | ((s32)((f32)impact_debris_blue * 0.25f) << 16) | ((s32)((f32)impact_debris_green * 0.25f) << 8) | (s32)((f32)impact_debris_red * 0.25f);
    shades = default_shades;

    if (vars->cols != 0) {
        i = rand_below(vars->count);
        raw = (vars->cols[i].a << 24) | (vars->cols[i].b << 16) | (vars->cols[i].g << 8) | vars->cols[i].r;
        shades.c[0] = ((s32)(f32)impact_debris_alpha << 24) | ((s32)(f32)vars->cols[i].b << 16) | ((s32)(f32)vars->cols[i].g << 8) | (s32)(f32)vars->cols[i].r;
        shades.c[1] = ((s32)((f32)impact_debris_alpha * 0.75f) << 24) | ((s32)(vars->cols[i].b * 0.75f) << 16) | ((s32)(vars->cols[i].g * 0.75f) << 8) | (s32)(vars->cols[i].r * 0.75f);
        shades.c[2] = ((s32)((f32)impact_debris_alpha * 0.5f) << 24) | ((s32)(vars->cols[i].b * 0.5f) << 16) | ((s32)(vars->cols[i].g * 0.5f) << 8) | (s32)(vars->cols[i].r * 0.5f);
        shades.c[3] = ((s32)((f32)impact_debris_alpha * 0.25f) << 24) | ((s32)(vars->cols[i].b * 0.25f) << 16) | ((s32)(vars->cols[i].g * 0.25f) << 8) | (s32)(vars->cols[i].r * 0.25f);
    }
    b = 0;
    a = 0;
    if (rand_below(3) != 0 && D_L07_001DEF50 < 0.8f) {
        b = 1;
        a = 2;
    }
    debris = debris_spawn(vars->pos, &velocity, rand_int(100, 125), a, b, raw, &shades, 0, 50, 120, 1.0f, 14.6f);
    if (debris != 0) {
        debris->f2C = debris->info->f24 * rand_range(impact_debris_scale_min, impact_debris_scale_max);
    }
}
/* localdecomp:end func_L07_003CBB88 */

/* localdecomp:start func_L07_003CC0C0 */
#include "vu0.h"
extern s32 impact_smoke_red;
extern s32 impact_smoke_green;
extern s32 impact_smoke_blue;
extern s32 impact_smoke_alpha;
extern s32 D_L07_001DE6C4;
extern s32 D_L07_001DE6C8;
extern s32 D_L07_001DE6CC;
extern f32 impact_smoke_speed;
extern s32 impact_smoke_count;
extern s32 D_L07_001DE6D8;
extern f32 impact_smoke_velocity_min;
extern f32 impact_smoke_velocity_max;
extern f32 impact_smoke_rise_min;
extern f32 impact_smoke_rise_max;
__asm__(".extern D_L07_001DE6B4, 4");
__asm__(".extern D_L07_001DE6B8, 4");
__asm__(".extern D_L07_001DE6BC, 4");
__asm__(".extern D_L07_001DE6C0, 4");
__asm__(".extern D_L07_001DE6C4, 4");
__asm__(".extern D_L07_001DE6C8, 4");
__asm__(".extern D_L07_001DE6CC, 4");
__asm__(".extern D_L07_001DE6D0, 4");
__asm__(".extern D_L07_001DE6D4, 4");
__asm__(".extern D_L07_001DE6D8, 4");
__asm__(".extern D_L07_001DE6DC, 4");
__asm__(".extern D_L07_001DE6E0, 4");
__asm__(".extern D_L07_001DE6E4, 4");
__asm__(".extern D_L07_001DE6E8, 4");
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern u8 *particle_spawn_smoke_puff(void *, void *, s32, s32, s32, s32, s32, s32);

/* Puts out a tunable number of smoke puffs at pos with random velocities. */
void impact_smoke_puffs(void *pos) {
    vu0_v4 velocity;
    vu0_v4 v;
    s32 i;

    for (i = 0; i < impact_smoke_count; i++) {
        *(vu0_q *)&v = 0;
        v.x = rand_range(impact_smoke_velocity_min, impact_smoke_velocity_max);
        v.y = rand_range(impact_smoke_velocity_min, impact_smoke_velocity_max);
        v.z = rand_range(impact_smoke_rise_min, impact_smoke_rise_max);
        velocity = v;
        vec_set_length(&velocity, &velocity, impact_smoke_speed * 0.020000001f);
        particle_spawn_smoke_puff(pos, &velocity,
                          (impact_smoke_alpha << 24) | (impact_smoke_blue << 16) | (impact_smoke_green << 8) | impact_smoke_red,
                          (impact_smoke_blue << 16) | (impact_smoke_green << 8) | impact_smoke_red,
                          D_L07_001DE6C4, D_L07_001DE6C8, D_L07_001DE6CC, D_L07_001DE6D8);
    }
}
/* localdecomp:end func_L07_003CC0C0 */

/* localdecomp:start func_L07_003CC1C0 */
extern f32 D_L07_001DEF50_003CC1C0;
extern s32 laser_impact_piece_count;
__asm__(".extern D_L07_001DE694, 4");
extern s32 rand_below(s32);
void impact_dust_spray(void *);
extern void impact_debris_throw_003CC1C0(void *);
void impact_smoke_puffs(void *);

/* Impact effects of the bolt: a few dust sprays or debris pieces (fewer when D_L07_001DEF50,
   probably the frame load, is high), then smoke. */
void laser_bolt_impact_fx(void *moby) {
    s32 count = laser_impact_piece_count;
    u8 *vars = *(u8 **)((u8 *)moby + 0x68);
    void *hit_point;
    s32 i;

    if (0.7f < D_L07_001DEF50_003CC1C0 && D_L07_001DEF50_003CC1C0 < 0.85f) {
        count--;
    } else if (0.85f < D_L07_001DEF50_003CC1C0) {
        count -= 2;
    }
    hit_point = vars + 0x10;
    for (i = 0; i < count; i++) {
        if (rand_below(4) != 0) {
            impact_dust_spray(hit_point);
        } else {
            impact_debris_throw_003CC1C0(moby);
        }
    }
    impact_smoke_puffs(hit_point);
}
/* localdecomp:end func_L07_003CC1C0 */
