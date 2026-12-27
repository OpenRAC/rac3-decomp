#include "common.h"
#include "names/us/levels/level_33.h"
#include "names/us/levels/shared.h"
#include "structs/vidcomic_2_records.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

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


extern SpitterGravity vidcomic_spitter_gravity_us __attribute__((section(".sdata")));
extern SpitterEmitter D_L33_001E1830_0034DE80 __attribute__((section(".sdata")));
extern SpitterEmitter vidcomic_spitter_charge_emitter_us __attribute__((section(".sdata")));
extern SpitterEmitter vidcomic_spitter_streak_emitter_us __attribute__((section(".sdata")));

/* Sets up the vid-comic spitter's pvars (3 health if none was set, motion record, default
   activation ranges) and, the first time only, its three particle emitters. */
void vidcomic_spitter_init_us(struct Moby *p) {
    struct VidcomicSpitterRecord *s = p->pvar;
    f32 lim;

    if (s->unk_14 == 0) {
        s->unk_14 = 3;
        s->unk_10 = 3.0f;
    }
    if (s->unk_24 == 0) {
        s->unk_24 = 0x14;
    }
    s->unk_20 = 1.5f;
    vidcomic_motion_reset(p, s->motion);
    s->lim = 0;
    qzero(&s->unk_80);
    s->unk_A4 = 0;
    s->unk_A8 = 0;
    s->unk_AC = 0;
    lim = *(f32 *)&s->lim;
    if (s->unk_B4 < lim) {
        s->unk_B4 = D_L33_001DD678;
    }
    if (s->unk_B8 < lim) {
        s->unk_B8 = vidcomic_spitter_default_range_x_us;
    }
    if (s->unk_BC < lim) {
        s->unk_BC = vidcomic_spitter_default_range_z_us;
    }
    s->unk_C4 = -1;
    s->unk_C0 = 0;
    if (vidcomic_spitter_emitters_ready_us == 0) {
        vidcomic_spitter_emitters_ready_us = 1;
        particle_emitter_init(vidcomic_spitter_charge_emitter_us.obj, vidcomic_spitter_charge_max_life_us, vidcomic_spitter_charge_min_life_us, vidcomic_spitter_charge_rate_us, D_L33_001DD73C_0034DE80, vidcomic_spitter_charge_particle_update);
        vidcomic_spitter_charge_emitter_us.val = vidcomic_spitter_charge_blend_us;
        particle_emitter_init(D_L33_001E1830_0034DE80.obj, vidcomic_spitter_droplet_max_life_us, vidcomic_spitter_droplet_min_life_us, D_L33_001DD6E0_0034DE80, vidcomic_spitter_droplet_texture_us, vidcomic_spitter_spray_particle_update);
        D_L33_001E1830_0034DE80.val = vidcomic_spitter_droplet_blend_us;
        particle_emitter_init(vidcomic_spitter_streak_emitter_us.obj, vidcomic_spitter_streak_max_life_us, D_L33_001DD77C_0034DE80, D_L33_001DD780_0034DE80, D_L33_001DD78C_0034DE80, vidcomic_spitter_streak_particle_update);
        qzero(&vidcomic_spitter_gravity_us);
        vidcomic_spitter_streak_emitter_us.val = D_L33_001DD76C_0034DE80;
        vidcomic_spitter_gravity_us.unk_08 = D_L33_001DD618_0034DE80;
    }
}
/* localdecomp:end func_L33_0034DE80 */
