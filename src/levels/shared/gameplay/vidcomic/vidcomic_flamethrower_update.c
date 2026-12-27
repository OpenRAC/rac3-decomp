#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"

/* declared by functions of L30_0034EB98.c, which this file was cut from */
extern s32 frame_counter;
extern f32 fast_cos(f32);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_sounds_stop(void *, s32);
extern void moby_set_state(void *, s32, s32);

/* localdecomp:start func_L30_00350EF0 */
__asm__(".extern D_L30_001DD86C, 4");
extern s32 D_L30_001DD86C;
extern void vidcomic_flamethrower_emit(void *);
extern void vidcomic_flamethrower_init();
typedef struct {
    /* 0x00 */ u8 pad[0x1C];
    /* 0x1C */ s32 frames_active;
} V_350EF0;
/* Update for the moby that runs the vid-comic flamethrower while it is firing: sets it up on the
   first frame, then counts frames and emits the flames. */
void vidcomic_flamethrower_update(struct Moby *moby) {
    V_350EF0 *vars = moby->pvar;
    fast_cos((f32)(frame_counter % D_L30_001DD86C) / (f32)D_L30_001DD86C * 6.2831855f);
    if (moby->state == 0) {
        vidcomic_flamethrower_init(moby);
        moby_set_state(moby, 1, -1);
    }
    if (moby->state == 1) {
        vars->frames_active = vars->frames_active + 1;
        vidcomic_flamethrower_emit(moby);
    }
}
/* localdecomp:end func_L30_00350EF0 */

/* localdecomp:start func_L30_00350FA8 */
typedef struct {
    /* 0x00 */ s32 unk_00[2];
    /* 0x08 */ u8 pad8[0x1C - 0x8];
    /* 0x1C */ s32 frames_active;
    /* 0x20 */ s32 sound_slot;
} VidcomicFlamethrowerVars;
__asm__(".extern D_L30_001DD870, 4");
__asm__(".extern D_L30_001DD888, 4");
__asm__(".extern D_L30_001DD88C, 4");
__asm__(".extern D_L30_001DD894, 4");
__asm__(".extern D_L30_001DD89C, 4");
__asm__(".extern D_L30_001DD8D4, 4");
__asm__(".extern D_L30_001DD8D8, 4");
__asm__(".extern D_L30_001DD8DC, 4");
__asm__(".extern D_L30_001DD8F0, 4");
__asm__(".extern D_L30_001DD920, 4");
__asm__(".extern D_L30_001DD928, 4");
__asm__(".extern D_L30_001DD92C, 4");
__asm__(".extern D_L30_001DD940, 4");
__asm__(".extern D_L30_001DD948, 4");
extern s32 vidcomic_flame_emitters_ready;
extern s32 vidcomic_flame_particle_max_life;
extern s32 vidcomic_flame_particle_min_life;
extern f32 vidcomic_flame_particle_rate;
extern s32 vidcomic_flame_particle_texture;
extern s32 vidcomic_flame_trail_max_life;
extern s32 vidcomic_flame_trail_min_life;
extern f32 vidcomic_flame_trail_rate;
extern s32 vidcomic_flame_trail_texture;
extern s32 vidcomic_flame_spark_blend;
extern s32 vidcomic_flame_spark_max_life;
extern s32 vidcomic_flame_spark_min_life;
extern f32 vidcomic_flame_spark_rate;
extern s32 vidcomic_flame_spark_texture;
extern u8 vidcomic_flame_particle_emitter;
extern u8 vidcomic_flame_trail_emitter;
extern u8 vidcomic_flame_spark_emitter;
extern s32 D_L30_001E13B0;
extern struct Hero hero;
extern void particle_emitter_init(u8 *, s32, s32, f32, s32, void *);
extern void vidcomic_flame_particle_update(u8 *, u8 *);
extern void vidcomic_flame_trail_particle_update(u8 *, u8 *);
extern void vidcomic_flame_spark_update(u8 *, u8 *);

/* Sets up the flamethrower moby: hides it, creates its three particle emitters on the first use
   and starts its sound on the hero. */
void vidcomic_flamethrower_init(struct Moby *moby) {
    VidcomicFlamethrowerVars *vars = moby->pvar;
    s32 i;
    s32 m = -1;

    for (i = 1; i >= 0; i--) {
        vars->unk_00[i] = m;
    }
    moby->collision = 0;
    moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
    moby_sounds_stop(moby, 1);
    if (vidcomic_flame_emitters_ready == 0) {
        vidcomic_flame_emitters_ready = 1;
        particle_emitter_init(&vidcomic_flame_particle_emitter, vidcomic_flame_particle_max_life, vidcomic_flame_particle_min_life, vidcomic_flame_particle_rate, vidcomic_flame_particle_texture, vidcomic_flame_particle_update);
        particle_emitter_init(&vidcomic_flame_trail_emitter, vidcomic_flame_trail_max_life, vidcomic_flame_trail_min_life, vidcomic_flame_trail_rate, vidcomic_flame_trail_texture, vidcomic_flame_trail_particle_update);
        particle_emitter_init(&vidcomic_flame_spark_emitter, vidcomic_flame_spark_max_life, vidcomic_flame_spark_min_life, vidcomic_flame_spark_rate, vidcomic_flame_spark_texture, vidcomic_flame_spark_update);
        D_L30_001E13B0 = vidcomic_flame_spark_blend;
    }
    vars->frames_active = 0;
    vars->sound_slot = -1;
    vars->sound_slot = moby_play_sound(0x20, 4, hero.body_moby);
}
/* localdecomp:end func_L30_00350FA8 */
