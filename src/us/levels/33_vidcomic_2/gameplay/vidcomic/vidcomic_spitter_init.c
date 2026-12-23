#include "common.h"
#include "names/us/levels/level_33.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L33_0034EA80 (src/levels/33_vidcomic_2/L33_0034E8C0.c) */
/* localdecomp:start func_L33_0034DE80 */
#include "vu0.h"

extern void vidcomic_motion_reset(void *, void *);
extern void particle_emitter_init(u8 *, s32, s32, f32, s32, void *);
void vidcomic_spitter_charge_particle_update(u8 *, u8 *);
void vidcomic_spitter_spray_particle_update(u8 *, u8 *);
void vidcomic_spitter_streak_particle_update(u8 *, u8 *);
extern f32 D_L33_001DD678;
extern f32 vidcomic_spitter_default_range_x_us;
extern f32 vidcomic_spitter_default_range_z_us;
extern s32 vidcomic_spitter_emitters_ready_us;
extern s32 vidcomic_spitter_charge_max_life_us;
extern s32 vidcomic_spitter_charge_min_life_us;
extern f32 vidcomic_spitter_charge_rate_us;
extern s32 D_L33_001DD73C_0034DE80;
extern s32 vidcomic_spitter_charge_blend_us;
extern s32 vidcomic_spitter_droplet_max_life_us;
extern s32 vidcomic_spitter_droplet_min_life_us;
extern f32 D_L33_001DD6E0_0034DE80;
extern s32 vidcomic_spitter_droplet_texture_us;
extern s32 vidcomic_spitter_droplet_blend_us;
extern s32 vidcomic_spitter_streak_max_life_us;
extern s32 D_L33_001DD77C_0034DE80;
extern f32 D_L33_001DD780_0034DE80;
extern s32 D_L33_001DD78C_0034DE80;
extern s32 D_L33_001DD76C_0034DE80;
extern f32 D_L33_001DD618_0034DE80;

typedef struct {
    u8 pad0[0xC0];
    s32 fC0;
    s32 fC4;
} S_0034EA80;

typedef struct {
    u8 obj[0x10];
    s32 val;
} SpitterEmitter;

typedef struct {
    u8 pad0[8];
    f32 f8;
    u8 padC[4];
} SpitterGravity;

extern SpitterGravity vidcomic_spitter_gravity_us __attribute__((section(".sdata")));
extern SpitterEmitter D_L33_001E1830_0034DE80 __attribute__((section(".sdata")));
extern SpitterEmitter vidcomic_spitter_charge_emitter_us __attribute__((section(".sdata")));
extern SpitterEmitter vidcomic_spitter_streak_emitter_us __attribute__((section(".sdata")));

void vidcomic_spitter_init(u8 *p) {
    u8 *s = *(u8 **)(p + 0x68);
    f32 lim;

    if (*(s16 *)(s + 0x14) == 0) {
        *(s16 *)(s + 0x14) = 3;
        *(f32 *)(s + 0x10) = 3.0f;
    }
    if (s[0x24] == 0) {
        s[0x24] = 0x14;
    }
    *(f32 *)(s + 0x20) = 1.5f;
    vidcomic_motion_reset(p, s + 0x50);
    *(s32 *)(s + 0xA0) = 0;
    qzero(s + 0x80);
    *(s32 *)(s + 0xA4) = 0;
    *(s32 *)(s + 0xA8) = 0;
    *(s32 *)(s + 0xAC) = 0;
    lim = *(f32 *)(s + 0xA0);
    if (*(f32 *)(s + 0xB4) < lim) {
        *(f32 *)(s + 0xB4) = D_L33_001DD678;
    }
    if (*(f32 *)(s + 0xB8) < lim) {
        *(f32 *)(s + 0xB8) = vidcomic_spitter_default_range_x_us;
    }
    if (*(f32 *)(s + 0xBC) < lim) {
        *(f32 *)(s + 0xBC) = vidcomic_spitter_default_range_z_us;
    }
    ((S_0034EA80 *)s)->fC4 = -1;
    ((S_0034EA80 *)s)->fC0 = 0;
    if (vidcomic_spitter_emitters_ready_us == 0) {
        vidcomic_spitter_emitters_ready_us = 1;
        particle_emitter_init(vidcomic_spitter_charge_emitter_us.obj, vidcomic_spitter_charge_max_life_us, vidcomic_spitter_charge_min_life_us, vidcomic_spitter_charge_rate_us, D_L33_001DD73C_0034DE80, (void *)vidcomic_spitter_charge_particle_update);
        vidcomic_spitter_charge_emitter_us.val = vidcomic_spitter_charge_blend_us;
        particle_emitter_init(D_L33_001E1830_0034DE80.obj, vidcomic_spitter_droplet_max_life_us, vidcomic_spitter_droplet_min_life_us, D_L33_001DD6E0_0034DE80, vidcomic_spitter_droplet_texture_us, (void *)vidcomic_spitter_spray_particle_update);
        D_L33_001E1830_0034DE80.val = vidcomic_spitter_droplet_blend_us;
        particle_emitter_init(vidcomic_spitter_streak_emitter_us.obj, vidcomic_spitter_streak_max_life_us, D_L33_001DD77C_0034DE80, D_L33_001DD780_0034DE80, D_L33_001DD78C_0034DE80, (void *)vidcomic_spitter_streak_particle_update);
        qzero(&vidcomic_spitter_gravity_us);
        vidcomic_spitter_streak_emitter_us.val = D_L33_001DD76C_0034DE80;
        vidcomic_spitter_gravity_us.f8 = D_L33_001DD618_0034DE80;
    }
}
/* localdecomp:end func_L33_0034DE80 */
