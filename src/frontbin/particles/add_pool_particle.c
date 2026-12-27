#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/particles/add_pool_particle.h"
#include "structs/frontbin_records.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/boot_elf_records.h"
#include "structs/particles_types.h"
#include "structs/cutscene.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
u8 scene_update(void);


/* localdecomp:start func_003BF5B0 */
extern s32 scene_get_current(void);
extern void emit_streaks_over_moby(void *a);
/* Emits the streak particles over a moby unless `scene_get_current` returns 2 or 3. */
void streak_screen_moby_emit(void *moby) {
    if (scene_get_current() == 2) return;
    if (scene_get_current() == 3) return;
    emit_streaks_over_moby(moby);
}
/* localdecomp:end func_003BF5B0 */

/* The last two arguments of `screen_fade_update` are 15 and 15 in NTSC-U. */


/* localdecomp:start func_003BF600 */
/*
 * The flag pair at 0x1DA310: retail reaches the second byte with `lui` (the assembler's
 * expansion), so the pair is declared sized (gcc leaves the accesses to the assembler as macros)
 * with an `.extern X, 16` hint before its first use (docs/wiki/Matching-Patterns.md).
 */
extern u8 streak_screen_scene_ended_003BF600[2];
__asm__(".extern D_001DA310_003BF600, 16");
extern CutscenePlayback cutscene_playback[];
extern u32 moby_array_begin;
extern u32 moby_array_end;
extern u8 streak_screen_scene_ended;
extern s32 streak_screen_exit_scene;
extern void refresh_moby_spatial_bounds_from_basis();
extern void screen_mobys_remove();
extern s32 scene_get_finished_count();
extern s32 level_load_past_step_2();
extern void screen_sound_banks_unload();
extern void play_queued_cutscene();
extern s32 scene_pool_pick_random();
extern void scene_switch();
extern void scene_for_each_moby();
extern void level_load_words_reset();
extern void reset_draw_queues();
extern void front_scene_moby_setup_mode_bits();
extern void screen_fade_update();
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
    for (moby = moby_array_begin; moby < moby_array_end; moby += 0x100) {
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
        leaving = streak_screen_scene_ended_003BF600[1];
        if (leave_requested != 0) { if (leaving != 0) done = 1; }
        if (leaving == 0) {
            s32 next_scene;
            if (scene_get_finished_count() > 0 && leave_requested != 0) {
                next_scene = streak_screen_exit_scene;
                streak_screen_scene_ended_003BF600[1] = 1;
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
/* localdecomp:end func_003BF600 */

/* localdecomp:start func_003BF778 */
 
/* Leaves a front-end screen: resets the state cleared by `level_load_words_reset` and removes the scene's
   mobys. */
void streak_screen_exit(void) {
    level_load_words_reset();
    screen_mobys_remove();
}
/* localdecomp:end func_003BF778 */

extern s32 ship_screen_exit_scene;
extern u8 ship_screen_scene_pool[];
extern void *glow_particle_update_slot[];
extern void screen_chunk_load(s32, s32);
extern void screen_sound_banks_load();
extern s32 scene_pool_pick_random(void);
extern void scene_start(s32);
extern void scene_for_each_moby(void *);
extern void ship_screen_moby_setup();
extern void update_attached_glow_particle();
/* localdecomp:start func_003BF7A0 */
/* from the boot_elf twin `ship_screen_enter` (src/boot_elf/text/3BF968.c); retail reaches the four
   globals with lui, so they go through per-function aliases with a size hint. */
extern f32 ship_distance_fade;
extern s32 ship_screen_frame_count;
extern u8 ship_distance_fade_on;
extern u8 ship_screen_end_flags[2];
__asm__(".extern D_001DA340_003BF7A0, 16");
__asm__(".extern D_001DA338_003BF7A0, 16");
__asm__(".extern D_001DA33C_003BF7A0, 16");
__asm__(".extern D_001DA344_003BF7A0, 16");
extern void scene_pool_set(s32, s32 *, s32);
extern void screen_particle_pool_init(void);
/* Enters the front-end screen with the engine-powered ship: resets its counters, loads its
   scenes, creates the particle pool and installs the glow particle update. Returns 1. */
s32 ship_screen_enter(void) {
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
/* localdecomp:end func_003BF7A0 */

/* localdecomp:start func_003BF848 */
extern s32 scene_current_index[];
/* Returns whether the current scene is number 1. */
s32 ship_screen_scene_has_exhaust(void) {
    return scene_current_index[0] == 1;
}
/* localdecomp:end func_003BF848 */


/* localdecomp:start func_003BF860 */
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
/* localdecomp:end func_003BF860 */

/* localdecomp:start func_003BF8C0 */
extern void init_particle_pool(void *);
extern u8 screen_particle_pool[];
 
/* Initializes the particle pool at `screen_particle_pool`. */
void screen_particle_pool_init(void) {
    init_particle_pool(screen_particle_pool);
}
/* localdecomp:end func_003BF8C0 */

/* localdecomp:start func_003BF8E0 */
extern u8 *particle_pool_slots[];
/* Copies a particle template into the first free slot of the particle pool (350 slots of 0x50
   bytes) and tags it with its owner. Does nothing if there is no pool or no free slot. */
void add_pool_particle(s32 owner, struct ParticlePoolSlot4 *source) {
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
/* localdecomp:end func_003BF8E0 */
