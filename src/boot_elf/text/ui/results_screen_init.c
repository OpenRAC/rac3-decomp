#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/results_screen_init.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void screen_mobys_remove();
extern void func_003BE2F8();
extern void message_screen_particle_pool_init();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003C1848 */
/* PAL candidate for func_003C1848 (frontbin). The US draft called func_003A26D0;
   in PAL that callee is `draw_ship_glass` (src/frontbin/3A53E8.c). */

extern void emit_thruster_flame_pair(void *);
extern void draw_ship_glass(void *);
extern void draw_particles();
/* Once the byte at +0x95 of the argument reaches 11, runs `emit_thruster_flame_pair` and `draw_ship_glass` on it
   and then `draw_particles`. */
void func_003C1848(u8 *moby) {
    if (moby[0x95] < 11) return;
    emit_thruster_flame_pair(moby);
    draw_ship_glass(moby);
    draw_particles();
}
/* localdecomp:end func_003C1848 */

/* localdecomp:start func_003C1890 */
typedef struct { u8 p0[0x34]; s32 f34; u8 p38[8]; s16 h40; } SceneFrameState;
extern u8 scene_caption_state[];
extern SceneFrameState moby_display_holder;
extern void screen_render_default();
extern void font_select(s32);
extern void begin_dma_section();
extern void dma_close_draw_section();
extern void font_draw_string(f32, f32, s32, u8 *, s32, f32, f32, s32, s32, unsigned long, f32, f32);
/* While the `scene_caption_state` record is active (+0x51), draws its contents at +0x10 with an alpha that
   fades as `moby_display_holder`'s counter at +0x40 moves past its value at +0x34. */
void message_screen_text_draw(void) {
    s32 alpha;
    u8 *record;
    SceneFrameState *state;
    screen_render_default();
    record = scene_caption_state;
    if (record[0x51] != 0) {
        font_select(1);
        begin_dma_section(1);
        state = &moby_display_holder;
        alpha = 0xE0 - (state->h40 - state->f34) * 3;
        if (alpha < 0) alpha = 0;
        if (alpha > 0xC0) alpha = 0xC0;
        if (alpha > 0) {
            font_draw_string(70.0f, (f32)(*(s32 *)0x1D4BC4 - 0x5A), (alpha << 24) | 0xC37A33, record + 0x10, -1, 1.5f, 1.5f, 0, 1, (unsigned long)(s32)0x80000000, 2.0f, 2.0f);
        }
        dma_close_draw_section();
    }
}
/* localdecomp:end func_003C1890 */

/* localdecomp:start func_003C1980 */
extern s16 D_0016C5AC[];
 
/* Calls func_003BE2F8, `screen_mobys_remove` and `message_screen_particle_pool_init` in turn, then sets the flag D_0016C5AC to
   1. */
void message_screen_finish(void) {
    func_003BE2F8();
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
extern volatile s32 transition_load_started;
typedef struct { u8 n0[0x10]; u8 n1[0x10]; u8 n2[0x10]; s32 f30, f34, f38, f3C, f40, f44, f48, f4C, f50; u8 p54[0xC]; s8 f60; } ResultsScreenPanel;
extern ResultsScreenPanel results_screen_state[];
typedef struct { u8 pad[0x1AF8]; s32 f1AF8; u8 p2[0x1B14-0x1AFC]; s32 f1B14, f1B18, f1B1C; } ResultsHeroTotals;
extern ResultsHeroTotals hero[];
/* localdecomp:start func_003C19B8 */
typedef struct { s32 f0; s32 f4; } TransitionLoadWords;
__asm__(".extern D_001D4B48_003C19B8, 16");
extern TransitionLoadWords transition_load_progress;
/* Sets up the panel state at `results_screen_state`, probably an end-of-challenge results screen: loads its
   three label strings and copies the time and two totals from the hero data. title is the panel
   image index; show_tally selects the full results panel rather than the emblem animation.
   Returns 1. */
s32 results_screen_init(s32 title, s32 show_tally) {
    ResultsScreenPanel *screen = results_screen_state;
    ResultsHeroTotals *hero_data;
    libc_strcpy(screen->n0, text_get(0x1645));
    libc_strcpy(screen->n1, text_get(0x1646));
    libc_strcpy(screen->n2, text_get(0xF07));
    screen->f30 = 0;
    hero_data = hero;
    screen->f34 = hero_data->f1B14;
    screen->f38 = hero_data->f1B1C;
    screen->f3C = hero_data->f1B18;
    screen->f40 = show_tally;
    if (show_tally != 0 && hero_data->f1AF8 != 0) {
        screen->f40 = 0;
    }
    results_screen_state->f44 = title;
    results_screen_state->f60 = 0;
    screen_chunk_load(0, 0);
    if (results_screen_state->f40 == 0) {
        results_screen_state->f48 = 0;
        results_screen_state->f4C = 0x32;
        results_screen_state->f50 = 0;
        transition_load_progress.f4 = 0;
    } else {
        results_screen_state->f48 = 0;
        results_screen_state->f4C = 0x32;
        screen_sound_banks_load(3, (s32)&results_sound_bank_list);
    }
    return 1;
}
/* localdecomp:end func_003C19B8 */

/* localdecomp:start func_003C1AE0 */
/* `results_screen_state` (S_BC0F0, above) seen with its float fields as floats: f30 and f50 are written with swc1. */
typedef struct { u8 n[0x30]; f32 f30; s32 f34, f38, f3C, f40, f44, f48, f4C; f32 f50; u8 p54[0xC]; u8 f60; } ResultsPanelFloatView;
extern s32 results_tally_sound_interval;
extern f32 results_panel_angle_step;
extern u8 *hero_pad;
__asm__(".extern D_001D52FC, 16");
extern void screen_sound_play(s32);
extern s32 timer_tick(void *);
extern s32 level_load_past_step_2();
extern void screen_sound_banks_unload();
extern s32 level_load_is_done(void);
extern void screen_sound_set_volume(s32, f32);
extern f32 angle_add(f32, f32);
/* Advances the panel at `results_screen_state` by one tick through its fade-in, hold, counting and fade-out
   phases (the phase is at +0x48, its countdown at +0x4C). Returns 1 when the panel has finished. */
s32 results_screen_update(void) {
    s32 done = 0;

    if (((ResultsPanelFloatView *)results_screen_state)->f60 == 0) {
        screen_sound_play(2);
        ((ResultsPanelFloatView *)results_screen_state)->f60 = 1;
    }
    if (((ResultsPanelFloatView *)results_screen_state)->f40) {
        switch (((ResultsPanelFloatView *)results_screen_state)->f48) {
        case 0:
            ((ResultsPanelFloatView *)results_screen_state)->f30 = 1.0f - (f32)((ResultsPanelFloatView *)results_screen_state)->f4C / 50.0f;
            if (timer_tick(&((ResultsPanelFloatView *)results_screen_state)->f4C)) {
                ((ResultsPanelFloatView *)results_screen_state)->f48 = 1;
                ((ResultsPanelFloatView *)results_screen_state)->f4C = 75;
            }
            break;
        case 1:
            if (timer_tick(&((ResultsPanelFloatView *)results_screen_state)->f4C)) {
                ((ResultsPanelFloatView *)results_screen_state)->f48 = 2;
                ((ResultsPanelFloatView *)results_screen_state)->f4C = ((ResultsPanelFloatView *)results_screen_state)->f34 * 3;
            }
            break;
        case 2:
            ((ResultsPanelFloatView *)results_screen_state)->f30 = 1.0f;
            if ((((ResultsPanelFloatView *)results_screen_state)->f34 * 3 - ((ResultsPanelFloatView *)results_screen_state)->f4C) % results_tally_sound_interval == 0) {
                screen_sound_play(0);
            }
            if (timer_tick(&((ResultsPanelFloatView *)results_screen_state)->f4C)) {
                ((ResultsPanelFloatView *)results_screen_state)->f48 = 3;
                ((ResultsPanelFloatView *)results_screen_state)->f4C = 75;
                screen_sound_play(1);
            }
            break;
        case 3:
            ((ResultsPanelFloatView *)results_screen_state)->f30 = 1.0f;
            if (timer_tick(&((ResultsPanelFloatView *)results_screen_state)->f4C)) {
                ((ResultsPanelFloatView *)results_screen_state)->f48 = 4;
                ((ResultsPanelFloatView *)results_screen_state)->f4C = 100;
            }
            /* Probably a button press that cuts the wait short. */
            if (*(u32 *)(hero_pad + 0x1C4) & 0x40) {
                ((ResultsPanelFloatView *)results_screen_state)->f4C = 0;
            }
            break;
        case 4:
            if (level_load_past_step_2()) {
                screen_sound_banks_unload();
            }
            if (level_load_is_done()) {
                if (timer_tick(&((ResultsPanelFloatView *)results_screen_state)->f4C)) {
                    ((ResultsPanelFloatView *)results_screen_state)->f48 = 5;
                    ((ResultsPanelFloatView *)results_screen_state)->f4C = 50;
                }
            }
            break;
        case 5:
            done = (timer_tick(&((ResultsPanelFloatView *)results_screen_state)->f4C) == 1);
            ((ResultsPanelFloatView *)results_screen_state)->f30 = (f32)((ResultsPanelFloatView *)results_screen_state)->f4C / 50.0f;
            screen_sound_set_volume(2, ((ResultsPanelFloatView *)results_screen_state)->f30);
            break;
        }
    } else {
        switch (((ResultsPanelFloatView *)results_screen_state)->f48) {
        case 0:
            ((ResultsPanelFloatView *)results_screen_state)->f30 = 1.0f - (f32)((ResultsPanelFloatView *)results_screen_state)->f4C / 50.0f;
            if (timer_tick(&((ResultsPanelFloatView *)results_screen_state)->f4C)) {
                ((ResultsPanelFloatView *)results_screen_state)->f48 = 1;
                ((ResultsPanelFloatView *)results_screen_state)->f4C = 100;
            }
            break;
        case 1:
            ((ResultsPanelFloatView *)results_screen_state)->f30 = 1.0f;
            if (level_load_is_done()) {
                if (timer_tick(&((ResultsPanelFloatView *)results_screen_state)->f4C)) {
                    ((ResultsPanelFloatView *)results_screen_state)->f48 = 2;
                    ((ResultsPanelFloatView *)results_screen_state)->f4C = 50;
                }
            }
            break;
        case 2:
            if (timer_tick(&((ResultsPanelFloatView *)results_screen_state)->f4C) == 1) {
                done = 1;
            }
            ((ResultsPanelFloatView *)results_screen_state)->f30 = (f32)((ResultsPanelFloatView *)results_screen_state)->f4C / 50.0f;
            break;
        }
        ((ResultsPanelFloatView *)results_screen_state)->f50 = angle_add(((ResultsPanelFloatView *)results_screen_state)->f50, results_panel_angle_step);
    }
    return done;
}
/* localdecomp:end func_003C1AE0 */
INCLUDE_RODATA("asm/boot_elf/nonmatchings/text/rodata", D_0031C9E8);
