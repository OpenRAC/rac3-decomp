#include "common.h"
#include "version.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/results_screen_init.h"
#include "structs/system_types.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"
#include "structs/cutscene.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void screen_mobys_remove();
extern void level_load_words_reset();
extern void message_screen_particle_pool_init();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003C1490 */
extern void emit_thruster_flame_pair(void *);
extern void draw_ship_glass(void *);
extern void draw_particles();
/*
 * Once the byte of the moby (probably its opacity) reaches 11, runs `emit_thruster_flame_pair` and
 * `draw_ship_glass` on it and then `draw_particles`.
 */
void results_ship_draw(struct Moby *moby) {
    if (moby->behavior < 11) return;
    emit_thruster_flame_pair(moby);
    draw_ship_glass(moby);
    draw_particles();
}
/* localdecomp:end func_003C1490 */

/* localdecomp:start func_003C14D8 */
extern u8 message_screen_state[];
extern CutscenePlayback cutscene_playback;
extern void screen_render_default();
extern void font_select(s32);
extern void begin_dma_section();
extern void dma_close_draw_section();
extern void font_draw_string(f32, f32, s32, u8 *, s32, f32, f32, s32, s32, unsigned long, f32, f32);
/* While the message screen is leaving (+0x51 of `message_screen_state`), draws the message near the bottom
   of the screen, fading it in as the scene nears its end. */
void message_screen_text_draw(void) {
    s32 alpha;
    u8 *screen;
    CutscenePlayback *scene;
    screen_render_default();
    screen = message_screen_state;
    if (screen[0x51] != 0) {
        font_select(1);
        begin_dma_section(1);
        scene = &cutscene_playback;
        alpha = 0xE0 - (scene->length - scene->frame) * 3;
        if (alpha < 0) alpha = 0;
        if (alpha > 0xC0) alpha = 0xC0;
        if (alpha > 0) {
            font_draw_string(70.0f, (f32)(*(s32 *)CORE_ADDRESS(0x1D4BC4) - 0x5A), (alpha << 24) | 0xC37A33, screen + 0x10, -1, 1.5f, 1.5f, 0, 1, (unsigned long)(s32)0x80000000, 2.0f, 2.0f);
        }
        dma_close_draw_section();
    }
}
/* localdecomp:end func_003C14D8 */

/* localdecomp:start func_003C15C8 */
extern s16 D_0016C5AC[];
 
/* Finish callback of the message screen: resets the state cleared by `level_load_words_reset`, removes the
   scene's mobys, reinitializes the particle pool and sets D_0016C5AC to 1. */
void message_screen_finish(void) {
    level_load_words_reset();
    screen_mobys_remove();
    message_screen_particle_pool_init();
    D_0016C5AC[0] = 1;
}
/* localdecomp:end func_003C15C8 */

extern s32 text_get(s32);
extern void screen_chunk_load(s32, s32);
extern void screen_sound_banks_load(s32, s32);
extern s32 libc_strcpy(void *, s32);
extern u8 results_sound_banks;
extern volatile s32 transition_load_started;
extern struct ResultsScreenState results_screen_state[];
extern struct Hero hero;
/* localdecomp:start func_003C1600 */
__asm__(".extern D_001D4B4C, 16");
/* Sets up the panel state at `results_screen_state`, probably an end-of-challenge results screen: loads its
   three label strings and copies the time and two totals from the hero data. title is the panel
   image index; show_tally selects the full results panel rather than the emblem animation.
   Returns 1. */
s32 results_screen_init(s32 title, s32 show_tally) {
    struct ResultsScreenState *screen = results_screen_state;
    struct Hero *hero_data;
    libc_strcpy(screen->text0, text_get(0x1645));
    libc_strcpy(screen->text1, text_get(0x1646));
    libc_strcpy(screen->text2, text_get(0xF07));
    *(s32 *)&screen->state = 0;
    hero_data = (&hero);
    screen->value34 = hero_data->unk_1B14;
    screen->value38 = hero_data->unk_1B1C;
    screen->value3_c = hero_data->unk_1B18;
    screen->enabled = show_tally;
    if (show_tally != 0 && hero_data->unavailable != 0) {
        screen->enabled = 0;
    }
    results_screen_state->argument = title;
    results_screen_state->flag = 0;
    screen_chunk_load(0, 0);
    if (results_screen_state->enabled == 0) {
        results_screen_state->timer = 0;
        results_screen_state->duration = 0x32;
        *(s32 *)&results_screen_state->value50 = 0;
        transition_load_started = 0;
    } else {
        results_screen_state->timer = 0;
        results_screen_state->duration = 0x32;
        screen_sound_banks_load(3, (s32)&results_sound_banks);
    }
    return 1;
}
/* localdecomp:end func_003C1600 */

/* localdecomp:start func_003C1728 */
extern s32 results_count_sound_interval;
extern f32 results_emblem_spin_step;
extern struct PadPlayer *pad_player;
__asm__(".extern D_001D52FC, 16");
extern void screen_sound_play(s32);
extern s32 timer_tick(void *);
extern s32 level_load_past_step_2();
extern void screen_sound_banks_unload();
extern s32 level_load_is_done(void);
extern void screen_sound_set_volume(s32, f32);
extern f32 angle_add(f32, f32);


/*
 * Advances the panel at `results_screen_state` by one tick through its fade-in, hold, counting and
 * fade-out phases (the phase is, its countdown). Returns 1 when the panel has finished.
 * `results_screen_state` (`struct ResultsScreenState`) seen with its float fields as floats: f30 and f50 are
 * written with swc1.
 */
s32 results_screen_update(void) {
    s32 done = 0;

    if (((ResultsPanelFloatView *)results_screen_state)->unk_60 == 0) {
        screen_sound_play(2);
        ((ResultsPanelFloatView *)results_screen_state)->unk_60 = 1;
    }
    if (((ResultsPanelFloatView *)results_screen_state)->unk_40) {
        switch (((ResultsPanelFloatView *)results_screen_state)->state) {
        case 0:
            ((ResultsPanelFloatView *)results_screen_state)->unk_30 = 1.0f - (f32)((ResultsPanelFloatView *)results_screen_state)->unk_4C / 50.0f;
            if (timer_tick(&((ResultsPanelFloatView *)results_screen_state)->unk_4C)) {
                ((ResultsPanelFloatView *)results_screen_state)->state = 1;
                ((ResultsPanelFloatView *)results_screen_state)->unk_4C = 75;
            }
            break;
        case 1:
            if (timer_tick(&((ResultsPanelFloatView *)results_screen_state)->unk_4C)) {
                ((ResultsPanelFloatView *)results_screen_state)->state = 2;
                ((ResultsPanelFloatView *)results_screen_state)->unk_4C = ((ResultsPanelFloatView *)results_screen_state)->unk_34 * 3;
            }
            break;
        case 2:
            ((ResultsPanelFloatView *)results_screen_state)->unk_30 = 1.0f;
            if ((((ResultsPanelFloatView *)results_screen_state)->unk_34 * 3 - ((ResultsPanelFloatView *)results_screen_state)->unk_4C) % results_count_sound_interval == 0) {
                screen_sound_play(0);
            }
            if (timer_tick(&((ResultsPanelFloatView *)results_screen_state)->unk_4C)) {
                ((ResultsPanelFloatView *)results_screen_state)->state = 3;
                ((ResultsPanelFloatView *)results_screen_state)->unk_4C = 75;
                screen_sound_play(1);
            }
            break;
        case 3:
            ((ResultsPanelFloatView *)results_screen_state)->unk_30 = 1.0f;
            if (timer_tick(&((ResultsPanelFloatView *)results_screen_state)->unk_4C)) {
                ((ResultsPanelFloatView *)results_screen_state)->state = 4;
                ((ResultsPanelFloatView *)results_screen_state)->unk_4C = 100;
            }
            /* Probably a button press that cuts the wait short. */
            if (pad_player->held & 0x40) {
                ((ResultsPanelFloatView *)results_screen_state)->unk_4C = 0;
            }
            break;
        case 4:
            if (level_load_past_step_2()) {
                screen_sound_banks_unload();
            }
            if (level_load_is_done()) {
                if (timer_tick(&((ResultsPanelFloatView *)results_screen_state)->unk_4C)) {
                    ((ResultsPanelFloatView *)results_screen_state)->state = 5;
                    ((ResultsPanelFloatView *)results_screen_state)->unk_4C = 50;
                }
            }
            break;
        case 5:
            done = (timer_tick(&((ResultsPanelFloatView *)results_screen_state)->unk_4C) == 1);
            ((ResultsPanelFloatView *)results_screen_state)->unk_30 = (f32)((ResultsPanelFloatView *)results_screen_state)->unk_4C / 50.0f;
            screen_sound_set_volume(2, ((ResultsPanelFloatView *)results_screen_state)->unk_30);
            break;
        }
    } else {
        switch (((ResultsPanelFloatView *)results_screen_state)->state) {
        case 0:
            ((ResultsPanelFloatView *)results_screen_state)->unk_30 = 1.0f - (f32)((ResultsPanelFloatView *)results_screen_state)->unk_4C / 50.0f;
            if (timer_tick(&((ResultsPanelFloatView *)results_screen_state)->unk_4C)) {
                ((ResultsPanelFloatView *)results_screen_state)->state = 1;
                ((ResultsPanelFloatView *)results_screen_state)->unk_4C = 100;
            }
            break;
        case 1:
            ((ResultsPanelFloatView *)results_screen_state)->unk_30 = 1.0f;
            if (level_load_is_done()) {
                if (timer_tick(&((ResultsPanelFloatView *)results_screen_state)->unk_4C)) {
                    ((ResultsPanelFloatView *)results_screen_state)->state = 2;
                    ((ResultsPanelFloatView *)results_screen_state)->unk_4C = 50;
                }
            }
            break;
        case 2:
            if (timer_tick(&((ResultsPanelFloatView *)results_screen_state)->unk_4C) == 1) {
                done = 1;
            }
            ((ResultsPanelFloatView *)results_screen_state)->unk_30 = (f32)((ResultsPanelFloatView *)results_screen_state)->unk_4C / 50.0f;
            break;
        }
        ((ResultsPanelFloatView *)results_screen_state)->angle = angle_add(((ResultsPanelFloatView *)results_screen_state)->angle, results_emblem_spin_step);
    }
    return done;
}
/* localdecomp:end func_003C1728 */
INCLUDE_RODATA("asm/nonmatchings/text/rodata", D_0031C9B8);
