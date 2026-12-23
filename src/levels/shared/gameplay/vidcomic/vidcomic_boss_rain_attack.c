#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L31_0034D088 */
#include "vu0.h"

typedef struct {
    u8 pad0[0xD0];
    s32 iD0;
    s32 iD4;
    u8 padD8[0xF4 - 0xD8];
    s32 iF4;
    s32 iF8;
    s32 iFC;
} VidcomicBossRainVars;

typedef struct {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1C[0x68 - 0x1C];
    VidcomicBossRainVars *p68;
} S_0034D088o;

typedef struct {
    u8 pad0[0xD0];
    u8 bD0;
    u8 padD1[0xB];
    void *pDC;
} S_0034D088h;

typedef struct {
    u8 pad0[0x84];
    f32 f84;
    f32 f88;
} S_0034D088k;

typedef struct {
    u8 pad0[0x20];
    f32 f20;
    u8 pad24[4];
    s32 i28;
    s32 i2C;
} S_0034D088g;

extern s32 moby_state_entered(void *);
extern s32 moby_play_sound(s32, s32, void *);
extern f32 progress_ease_in(s32, s32, f32);
extern void cuboid_xz_bounds(void *, f32 *, f32 *, f32 *, f32 *);
extern s32 rand_int(s32, s32);
extern f32 lerp(f32, f32, f32);
extern f32 rand_range(f32, f32);
extern void *vidcomic_debris_spawn(f32 *, f32 *, s32, f32, s32, f32, f32, f32, s32, void *);
extern void vidcomic_debris_set_burst(void *, s32, f32, s32, s32, s32, f32, f32, f32);
extern s32 timer_tick(void *);
extern void sound_stop(s32);
extern void vidcomic_boss_next_path(void *);

extern s32 vidcomic_boss_rain_frames;
extern f32 vidcomic_boss_rain_height_offset;
extern f32 vidcomic_boss_rain_half_width;
extern f32 vidcomic_boss_rain_drop_height;
extern f32 vidcomic_boss_rain_center_offset_x;
extern f32 vidcomic_boss_rain_spin_range;
extern s32 vidcomic_boss_rain_debris_class;
extern s32 vidcomic_boss_rain_damage;
extern f32 vidcomic_boss_rain_scale;
extern f32 vidcomic_boss_rain_gravity;
extern f32 vidcomic_boss_rain_radius;
extern f32 vidcomic_boss_rain_burst_bounce;
extern s32 vidcomic_boss_rain_burst_min_count;
extern s32 vidcomic_boss_rain_burst_max_count;
extern s32 vidcomic_boss_rain_burst_class;
extern f32 vidcomic_boss_rain_burst_radius;
extern f32 vidcomic_boss_rain_burst_scale;
extern f32 vidcomic_boss_rain_burst_spread;
__asm__(".extern D_L31_001DD244, 4");
__asm__(".extern D_L31_001DD1C8, 4");
__asm__(".extern D_L31_001DD1C4, 4");
__asm__(".extern D_L31_001DD1C0, 4");
__asm__(".extern D_L31_001DD318, 4");
__asm__(".extern D_L31_001DD1F4, 4");
__asm__(".extern D_L31_001DD1CC, 4");
__asm__(".extern D_L31_001DD1B4, 4");
__asm__(".extern D_L31_001DD1BC, 4");
__asm__(".extern D_L31_001DD1B8, 4");
__asm__(".extern D_L31_001DD1D0, 4");
__asm__(".extern D_L31_001DD1D4, 4");
__asm__(".extern D_L31_001DD1DC, 4");
__asm__(".extern D_L31_001DD1E0, 4");
__asm__(".extern D_L31_001DD1E4, 4");
__asm__(".extern D_L31_001DD1E8, 4");
__asm__(".extern D_L31_001DD1EC, 4");
__asm__(".extern D_L31_001DD1F0, 4");
extern S_0034D088g D_L31_001E2440;
extern u8 sound_slots_base[];
extern S_0034D088k hero;
typedef struct {
    u8 pad0[0x80];
} VidcomicCuboid;

extern VidcomicCuboid *vidcomic_cuboid_array;

/* The boss's rain attack: over a fixed time it drops projectiles from the top of the arena into
   up to eight randomly ordered columns, more of them as the attack goes on, while a sound plays.
   When the timer ends it moves on to the next path. */
void vidcomic_boss_rain_attack(S_0034D088o *moby) {
    VidcomicBossRainVars *vars = moby->p68;
    f32 ramp;
    f32 center_x;
    f32 column_offset;
    f32 left, right, near_edge, top;
    f32 pos[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    s32 skip;
    s32 column;
    void *projectile;
    S_0034D088h *sound;

    if (moby_state_entered(moby)) {
        vars->iD0 = 0;
        vars->iD4 = vidcomic_boss_rain_frames;
        vars->iF4 = 0;
        D_L31_001E2440.f20 = 0.5f;
        D_L31_001E2440.i28 = vars->iD4;
        D_L31_001E2440.i2C = 0;
        moby->f18 = hero.f88 + vidcomic_boss_rain_height_offset;
        if (vars->iFC == -1 || (sound = (S_0034D088h *)&sound_slots_base[vars->iFC * 0x80])->pDC != moby || !sound->bD0) {
            vars->iFC = moby_play_sound(4, 4, moby);
        }
    }
    ramp = progress_ease_in(vars->iD4, vidcomic_boss_rain_frames, 0.0f);
    cuboid_xz_bounds(&vidcomic_cuboid_array[vars->iF8], &left, &right, &near_edge, &top);
    center_x = (left + right) * 0.5f;
    if (vars->iD0 < (s32)(ramp * 8.0f)) {
        skip = rand_int(0, 7 - vars->iD0);
        column = 0;
        vars->iD0++;
        while (((vars->iF4 >> column) & 1) || skip != 0) {
            skip -= !((vars->iF4 >> column) & 1);
            column++;
        }
        column_offset = lerp(-vidcomic_boss_rain_half_width, vidcomic_boss_rain_half_width, (column + 0.5f) * 0.125f);
        qzero(velocity);
        pos[1] = hero.f84;
        pos[2] = top + vidcomic_boss_rain_drop_height;
        pos[0] = center_x + vidcomic_boss_rain_center_offset_x + column_offset;
        vars->iF4 |= 1 << column;
        projectile = vidcomic_debris_spawn(pos, velocity, vidcomic_boss_rain_debris_class, vidcomic_boss_rain_scale, vidcomic_boss_rain_damage, vidcomic_boss_rain_gravity, vidcomic_boss_rain_radius,
                              rand_range(-vidcomic_boss_rain_spin_range, vidcomic_boss_rain_spin_range), 0, moby);
        if (projectile) {
            vidcomic_debris_set_burst(projectile, 0, vidcomic_boss_rain_burst_bounce, vidcomic_boss_rain_burst_min_count, vidcomic_boss_rain_burst_max_count, vidcomic_boss_rain_burst_class, vidcomic_boss_rain_burst_radius,
                              vidcomic_boss_rain_burst_scale, vidcomic_boss_rain_burst_spread);
        }
    }
    if (timer_tick(&vars->iD4)) {
        vars->iD0 = 0;
        if (vars->iFC != -1 && (sound = (S_0034D088h *)&sound_slots_base[vars->iFC * 0x80])->pDC == moby && sound->bD0) {
            sound_stop(vars->iFC);
        }
        vars->iFC = -1;
        vidcomic_boss_next_path(moby);
    }
}
/* localdecomp:end func_L31_0034D088 */
