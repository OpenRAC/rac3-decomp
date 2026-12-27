#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/particles/add_pool_particle.h"
#include "structs/boot_elf_records.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/hero.h"
#include "structs/particles_types.h"
#include "structs/effects_types.h"
#include "structs/moby_types.h"
#include "structs/cutscene.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3BE710.c's earlier functions (tools/port_from_us.py) */
extern void screen_chunk_load(s32, s32);
extern void screen_sound_banks_load();
extern void scene_pool_set(s32, s32 *, s32);
extern s32 scene_pool_pick_random();
extern void scene_start();
extern void scene_for_each_moby();
u8 scene_update(void);
extern void screen_mobys_remove();
extern s32 scene_get_finished_count();
extern s32 level_load_past_step_2();
extern void play_queued_cutscene();
extern void screen_sound_banks_unload();
extern void scene_switch();
extern void level_load_words_reset();
extern void reset_draw_queues();
extern void screen_fade_update();
extern u8 streak_screen_scene_ended;
extern s32 streak_screen_exit_scene;
extern s32 scene_pool_pick_random(void);
extern void scene_start(s32);
extern void front_scene_moby_setup_mode_bits();
extern void scene_for_each_moby(void *);

/* localdecomp:start func_003BF968 */
extern s32 scene_get_current(void);
extern void emit_streaks_over_moby(void *a);
/* Emits the streak particles over a moby unless `scene_get_current` returns 2 or 3. */
void streak_screen_moby_emit(void *moby) {
    if (scene_get_current() == 2) return;
    if (scene_get_current() == 3) return;
    emit_streaks_over_moby(moby);
}
/* localdecomp:end func_003BF968 */


/* localdecomp:start func_003BF9B8 */
/*
 * The flag pair at 0x1DA310: retail reaches the second byte with `lui` (the assembler's
 * expansion), so the pair is declared sized (gcc leaves the accesses to the assembler as macros)
 * with an `.extern X, 16` hint before its first use (docs/wiki/Matching-Patterns.md).
 */
extern u8 streak_screen_scene_ended_003BF9B8[2];
__asm__(".extern D_001DA310_003BF9B8, 16");
extern CutscenePlayback cutscene_playback[];
extern u32 moby_table_start;
extern u32 moby_dynamic_start;
extern void refresh_moby_spatial_bounds_from_basis();
extern void streak_screen_moby_emit();
__asm__(".extern D_001DA49C, 16");
__asm__(".extern D_001DA4A0, 16");
/* Per-frame update of a front-end screen that plays background scenes: updates the mobys,
   advances the scene and moves on to a random or the closing scene when it ends, emits streaks
   from the first scene moby and sets the fade. Returns 1 once a leave request has been taken and
   the scene playing then has ended. */
s32 streak_screen_update(s32 leave_requested) {
    u32 moby;
    s32 done;
    u8 leaving;
    CutscenePlayback *scene;
    done = 0;
    for (moby = moby_table_start; moby < moby_dynamic_start; moby += 0x100) {
        refresh_moby_spatial_bounds_from_basis(moby);
    }
    streak_screen_scene_ended = scene_update();
    if (streak_screen_scene_ended != 0) {
        screen_mobys_remove();
        if (scene_get_finished_count() == 1) {
            play_queued_cutscene();
        }
        if (scene_get_finished_count() > 0 && level_load_past_step_2() != 0) {
            screen_sound_banks_unload();
        }
        leaving = streak_screen_scene_ended_003BF9B8[1];
        if (leave_requested != 0) { if (leaving != 0) done = 1; }
        if (leaving == 0) {
            s32 next_scene;
            if (scene_get_finished_count() > 0 && leave_requested != 0) {
                next_scene = streak_screen_exit_scene;
                streak_screen_scene_ended_003BF9B8[1] = 1;
            } else {
                next_scene = scene_pool_pick_random();
            }
            scene_switch(next_scene);
            scene_for_each_moby(front_scene_moby_setup_mode_bits);
            level_load_words_reset();
            reset_draw_queues();
        }
    }
    scene = cutscene_playback;
    if (scene->actors[0] != 0) streak_screen_moby_emit(scene->actors[0]);
    screen_fade_update(scene->frame, scene->length, 12, 12);
    return done;
}
/* localdecomp:end func_003BF9B8 */

/* localdecomp:start func_003BFB30 */
 
/* Leaves a front-end screen: resets the state cleared by `level_load_words_reset` and removes the scene's
   mobys. */
void streak_screen_exit(void) {
    level_load_words_reset();
    screen_mobys_remove();
}
/* localdecomp:end func_003BFB30 */

extern f32 ship_distance_fade;
extern s32 ship_screen_frame_count;
extern u8 ship_distance_fade_on;
extern u8 ship_screen_end_flags[2];
extern s32 ship_screen_exit_scene;
extern u8 ship_screen_scene_pool[];
extern void *glow_particle_update_slot[];
extern void ship_screen_moby_setup();
extern void update_attached_glow_particle();
/* localdecomp:start func_003BFB58 */
__asm__(".extern D_001DA340, 16");
__asm__(".extern D_001DA338, 16");
__asm__(".extern D_001DA33C, 16");
__asm__(".extern D_001DA344, 16");
/* Enters the front-end screen with the engine-powered ship: resets its counters, loads its
   scenes, creates the particle pool and installs the glow particle update. Returns 1. */
s32 ship_screen_enter(void) {
    extern void screen_chunk_load(s32, s32);
    extern void screen_sound_banks_load();
    extern void scene_pool_set(s32, s32 *, s32);
    extern s32 scene_pool_pick_random(void);
    extern void scene_start(s32);
    extern void scene_for_each_moby(void *);
    extern void ship_screen_moby_setup();
    extern void screen_particle_pool_init(void);
    extern void update_attached_glow_particle();
    ship_distance_fade = 1.0f;
    ship_screen_frame_count = 0;
    ship_distance_fade_on = 0;
    ship_screen_end_flags[0] = 0;
    ship_screen_end_flags[1] = 0;
    screen_chunk_load(0, 0);
    screen_sound_banks_load(4, &ship_screen_exit_scene);
    scene_pool_set(3, (s32 *)ship_screen_scene_pool, ship_screen_exit_scene);
    scene_start(scene_pool_pick_random());
    scene_for_each_moby(ship_screen_moby_setup);
    screen_particle_pool_init();
    glow_particle_update_slot[0] = update_attached_glow_particle;
    return 1;
}
/* localdecomp:end func_003BFB58 */

/* localdecomp:start func_003BFC00 */
extern s32 scene_current_index[];
/* Returns whether the value at `scene_current_index` is 1. */
s32 ship_screen_scene_has_exhaust(void) {
    return scene_current_index[0] == 1;
}
/* localdecomp:end func_003BFC00 */


/* localdecomp:start func_003BFC18 */
extern void ship_moby_update();
extern void spawn_ship_engine_glows(struct Moby *p);
/* Sets up one moby of a newly started scene: class 0x1E01 (probably a ship) gets its update
   function and engine glows and has mode bit 2 cleared; every other moby has it set. */
void ship_screen_moby_setup(struct Moby *moby) {
    s32 keep = 0;
    if (moby->oclass == 0x1E01) {
        moby->update = ship_moby_update;
        spawn_ship_engine_glows(moby);
        keep = 1;
    }
    if (keep) moby->mode_flags &= ~2;
    else moby->mode_flags |= 2;
}
/* localdecomp:end func_003BFC18 */

/* localdecomp:start func_003BFC78 */
extern void init_particle_pool(void *);
extern u8 screen_particle_pool[];
 
/* Initializes the particle pool at `screen_particle_pool`. */
void screen_particle_pool_init(void) {
    init_particle_pool(screen_particle_pool);
}
/* localdecomp:end func_003BFC78 */

/* localdecomp:start func_003BFC98 */
extern u8 *particle_pool_slots[];
/* Copies a particle template into the first free slot of the particle pool (350 slots of 0x50
   bytes) and tags it with its owner. Does nothing if there is no pool or no free slot. */
void add_pool_particle(s32 owner, struct ParticlePoolSlot *source) {
    struct AddPoolParticle *particle;
    s32 i;
    if (particle_pool_slots[0] == 0) return;
    particle = (struct AddPoolParticle *)particle_pool_slots[0];
    i = 0;
    do {
        i++;
        if (particle->owner == 0) {
            particle->unk_38 = source->unk_38;
            particle->unk_3C = source->unk_3C;
            particle->unk_30 = source->unk_30;
            particle->unk_44 = source->unk_44;
            particle->unk_24 = source->unk_24;
            particle->unk_20 = source->unk_20;
            particle->unk_28 = source->unk_28;
            particle->unk_34 = source->unk_34;
            particle->unk_2C = source->unk_2C;
            particle->unk_40 = source->unk_40;
            particle->unk_4C = source->unk_4C;
            particle->unk_00 = source->unk_00;
            particle->unk_10 = source->unk_10;
            particle->owner = owner;
            return;
        }
        particle++;
    } while (i < 0x15E);
}
/* localdecomp:end func_003BFC98 */
