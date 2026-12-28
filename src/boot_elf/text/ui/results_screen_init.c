#include "common.h"
#include "version.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/results_screen_init.h"
#include "structs/system_types.h"
#include "structs/boot_elf_records.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"
#include "structs/cutscene.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void screen_mobys_remove();
extern void level_load_words_reset();
extern void message_screen_particle_pool_init();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003C1848 */
extern void emit_thruster_flame_pair(void *);
extern void draw_ship_glass(void *);
extern void draw_particles();
/*
 * Once the byte of the argument reaches 11, runs `emit_thruster_flame_pair` and `draw_ship_glass`
 * on it and then `draw_particles`.
 */
void results_ship_draw(struct Moby *moby) {
    if (moby->behavior < 11) return;
    emit_thruster_flame_pair(moby);
    draw_ship_glass(moby);
    draw_particles();
}
/* localdecomp:end func_003C1848 */

/* localdecomp:start func_003C1890 */
extern u8 scene_caption_state[];
extern CutscenePlayback cutscene_playback;
extern void screen_render_default();
extern void font_select(s32);
extern void begin_dma_section();
extern void dma_close_draw_section();
extern void font_draw_string(f32, f32, s32, u8 *, s32, f32, f32, s32, s32, unsigned long, f32, f32);
/*
 * While the `scene_caption_state` record is active, draws its contents with an alpha that fades as
 * `cutscene_playback`'s counter moves past its value.
 */
void message_screen_text_draw(void) {
    s32 alpha;
    struct SceneCaptionState *record;
    CutscenePlayback *state;
    screen_render_default();
    record = scene_caption_state;
    if (record->unk_51 != 0) {
        font_select(1);
        begin_dma_section(1);
        state = &cutscene_playback;
        alpha = 0xE0 - (state->length - state->frame) * 3;
        if (alpha < 0) alpha = 0;
        if (alpha > 0xC0) alpha = 0xC0;
        if (alpha > 0) {
            font_draw_string(70.0f, (f32)(*(s32 *)CORE_ADDRESS(0x1D4BC4) - 0x5A), (alpha << 24) | 0xC37A33, record->scale_y, -1, 1.5f, 1.5f, 0, 1, (unsigned long)(s32)0x80000000, 2.0f, 2.0f);
        }
        dma_close_draw_section();
    }
}
/* localdecomp:end func_003C1890 */

/* localdecomp:start func_003C1980 */
extern s16 D_0016C5AC[];
 
/* Calls `level_load_words_reset`, `screen_mobys_remove` and `message_screen_particle_pool_init` in turn, then sets the flag D_0016C5AC to
   1. */
void message_screen_finish(void) {
    level_load_words_reset();
    screen_mobys_remove();
    message_screen_particle_pool_init();
    D_0016C5AC[0] = 1;
}
/* localdecomp:end func_003C1980 */

extern s32 text_get(s32);
extern void screen_chunk_load(s32, s32);
extern void screen_sound_banks_load(s32, s32);
extern s32 libc_strcpy(void *, s32);
extern u8 results_sound_bank_list;
extern struct ResultsScreenState results_screen_state[];
extern struct Hero hero;
/* localdecomp:start func_003C19B8 */
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
} TransitionLoadWords;
__asm__(".extern D_001D4B48_003C19B8, 16");
extern TransitionLoadWords transition_load_progress;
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
        transition_load_progress.unk_04 = 0;
    } else {
        results_screen_state->timer = 0;
        results_screen_state->duration = 0x32;
        screen_sound_banks_load(3, (s32)&results_sound_bank_list);
    }
    return 1;
}
/* localdecomp:end func_003C19B8 */

/* localdecomp:start func_003C1AE0 */
extern s32 results_tally_sound_interval;
extern f32 results_panel_angle_step;
extern struct Pad *hero_pad;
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
            if ((((ResultsPanelFloatView *)results_screen_state)->unk_34 * 3 - ((ResultsPanelFloatView *)results_screen_state)->unk_4C) % results_tally_sound_interval == 0) {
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
            if (hero_pad->menu_pressed & 0x40) {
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
        ((ResultsPanelFloatView *)results_screen_state)->angle = angle_add(((ResultsPanelFloatView *)results_screen_state)->angle, results_panel_angle_step);
    }
    return done;
}
/* localdecomp:end func_003C1AE0 */
INCLUDE_RODATA("asm/boot_elf/nonmatchings/text/rodata", D_0031C9E8);
