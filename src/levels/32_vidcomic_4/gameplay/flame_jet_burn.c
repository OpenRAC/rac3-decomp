#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_32.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"

typedef struct FlameJetVars {
    u8 pad00[4];
    u8 f04[8];
    f32 f0C;
    f32 f10;
    u8 pad14[0x28];
    s32 f3C;
} FlameJetVars;
typedef struct S_003BED60_arg {
    u8 pad00[0x68];
    FlameJetVars *f68;
} S_003BED60_arg;

/* declared by functions of L32_003BE008.c, which this file was cut from */
void flame_jet_warmup(void *);
void moby_set_state(void *, s32, s32);

/* localdecomp:start func_L32_003BE960 */
#include "vu0.h"
extern s32 moby_state_entered(void *);
extern void sound_stop(s32);
extern s32 class_sound_play(s32, s32, s32, s32);
extern void particle_emitter_update(void *, void *);
extern f32 cycle_phase_curve(s32, s32, s32, f32, f32, f32);
extern void damage_record_init(void *, void *, void *, s32, s32, f32);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern f32 rand_range(f32, f32);
extern void vec_jitter(void *, f32);
extern s32 rand_int(s32, s32);
extern s32 colour_lerp(s32, s32, f32);
extern void particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern f32 angle_add(f32, f32);
extern s32 timer_tick(void *);
extern void moby_remove(void *);
extern u8 sound_slots_base[];
extern u8 flame_jet_ember_emitter[] __attribute__((section(".sdata")));
extern u8 zero_vector[] __attribute__((section(".sdata")));
__asm__(".extern D_L32_001DF1B4, 4");
extern f32 flame_jet_fire_rate;
__asm__(".extern D_L32_001DF1B8, 4");
extern f32 flame_jet_damage;
__asm__(".extern D_L32_001DF1C0, 4");
extern f32 flame_jet_column_height;
__asm__(".extern D_L32_001DF1C4, 4");
extern f32 flame_jet_column_half_width;
__asm__(".extern D_L32_001DF1C8, 4");
extern s32 flame_jet_burn_frames;
__asm__(".extern D_L32_001DF1CC, 4");
extern s32 flame_jet_damage_frames;
__asm__(".extern D_L32_001DF1D4, 4");
extern s32 flame_jet_flare_frames;
__asm__(".extern D_L32_001DF1E0, 4");
extern f32 flame_jet_base_spin_a;
__asm__(".extern D_L32_001DF1E4, 4");
extern f32 flame_jet_base_spin_b;
__asm__(".extern D_L32_001DF214, 4");
extern s32 D_L32_001DF214;
__asm__(".extern D_L32_001DF218, 4");
extern s32 flame_jet_fire_color_a;
__asm__(".extern D_L32_001DF21C, 4");
extern s32 flame_jet_fire_color_b;
__asm__(".extern D_L32_001DF220, 4");
extern f32 D_L32_001DF220;
__asm__(".extern D_L32_001DF224, 4");
extern s32 D_L32_001DF224;
__asm__(".extern D_L32_001DF228, 4");
extern s32 D_L32_001DF228;
__asm__(".extern D_L32_001DF22C, 4");
extern f32 D_L32_001DF22C;
__asm__(".extern D_L32_001DF230, 4");
extern f32 flame_jet_fire_size_max;
__asm__(".extern D_L32_001DF234, 4");
extern f32 flame_jet_fire_size_min;
__asm__(".extern D_L32_001DF238, 4");
extern f32 flame_jet_fire_end_size_scale;
__asm__(".extern D_L32_001DF23C, 4");
extern f32 flame_jet_fire_speed_x_max;
__asm__(".extern D_L32_001DF240, 4");
extern f32 flame_jet_fire_speed_x_min;
__asm__(".extern D_L32_001DF244, 4");
extern f32 flame_jet_fire_speed_z_max;
__asm__(".extern D_L32_001DF248, 4");
extern f32 flame_jet_fire_speed_z_min;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003BE960;
typedef struct { u8 pad[0x14]; s32 flags; u8 pad2[0x18]; } FlameJetDamage;
typedef struct {
    f32 f00;
    s32 f04;
    s32 f08;
    f32 f0C;
    f32 f10;
    u8 pad14[0x28];
    s32 f3C;
} FlameJetBurnVars;

/* The burning state of the flame jet: plays its sound, damages along three upward lines, fills
   the column with fire particles, spins the base sprites and removes the moby when the timer
   ends. The column grows in height at the start. */
void flame_jet_burn(u8 *moby) {
    FlameJetBurnVars *pvars = *(FlameJetBurnVars **)(moby + 0x68);
    f32 scale;
    f32 height;
    s32 i;
    V4_003BE960 from;
    V4_003BE960 to;
    FlameJetDamage damage;

    if (moby_state_entered(moby) != 0) {
        pvars->f04 = flame_jet_burn_frames;
        if (pvars->f3C != -1) {
            u8 *t = sound_slots_base + pvars->f3C * 0x80;
            if (*(u8 **)(t + 0xDC) == moby && t[0xD0] != 0) {
                sound_stop(pvars->f3C);
            }
        }
        pvars->f3C = -1;
        class_sound_play(0xC, 0, (s32)moby, 0x19D1);
    }
    if (pvars->f04 >= flame_jet_burn_frames - flame_jet_flare_frames) {
        particle_emitter_update(flame_jet_ember_emitter, moby);
    }
    if (flame_jet_burn_frames - flame_jet_flare_frames < pvars->f04) {
        scale = cycle_phase_curve(1, 0, 4, (f32)(pvars->f04 - flame_jet_burn_frames + flame_jet_flare_frames),
                                  (f32)(flame_jet_flare_frames + 1), 1.0f);
    } else {
        scale = 1.0f;
    }
    height = flame_jet_column_height * scale;
    if (flame_jet_burn_frames - flame_jet_damage_frames < pvars->f04) {
        for (i = 0; i < 3; i++) {
            from = *(V4_003BE960 *)(moby + 0x10);
            from.x += flame_jet_column_half_width * (f32)(i - 1);
            to = from;
            to.z += height;
            damage_record_init(&damage, moby, zero_vector, 1, 0, flame_jet_damage);
            damage.flags |= 0x30000;
            coll_line(&from, &to, 1, moby, &damage);
        }
    }
    pvars->f00 += flame_jet_fire_rate;
    while (pvars->f00 > 1.0f) {
        f32 z;
        f32 w;
        f32 r;
        s32 n1, n2, c;

        pvars->f00 -= 1.0f;
        from = *(V4_003BE960 *)(moby + 0x10);
        z = rand_range(0.0f, height);
        from.z += z;
        if (height - flame_jet_column_half_width < z && flame_jet_column_half_width < z) {
            f32 d = z - height + flame_jet_column_half_width;
            w = flame_jet_column_half_width * flame_jet_column_half_width;
            w -= d * d;
            w = sqrt_asm(w);
            from.x += rand_range(-w, w);
        } else {
            from.x += rand_range(-flame_jet_column_half_width, flame_jet_column_half_width);
        }
        vec_jitter(&from, D_L32_001DF22C);
        to.x = rand_range(flame_jet_fire_speed_x_min, flame_jet_fire_speed_x_max);
        to.y = rand_range(0.0f, 0.020000001f);
        to.z = rand_range(flame_jet_fire_speed_z_min, flame_jet_fire_speed_z_max);
        n2 = rand_int(0, 2) - 1;
        n1 = rand_int(D_L32_001DF228, D_L32_001DF224);
        c = colour_lerp(flame_jet_fire_color_a, flame_jet_fire_color_b, rand_range(0.0f, 1.0f));
        r = rand_range(flame_jet_fire_size_min, flame_jet_fire_size_max);
        particle_spawn_flame(&from, &to, n1, c, n2, D_L32_001DF214, 0, 0, r, flame_jet_fire_end_size_scale * r, D_L32_001DF220);
    }
    pvars->f0C = angle_add(pvars->f0C, flame_jet_base_spin_a);
    pvars->f10 = angle_add(pvars->f10, flame_jet_base_spin_b);
    if (timer_tick(&pvars->f04) != 0) {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L32_003BE960 */
