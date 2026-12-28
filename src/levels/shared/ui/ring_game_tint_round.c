#include "common.h"
#include "version.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001df99c.h"
#include "names/variants/levels/shared/ui/ring_game_tint_round.h"
#include "pvars/shared_ui.h"
#include "structs/moby.h"

typedef struct {
    /* 0x00 */ u8 unk_00[0x2C];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 unk_30[0x20];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
} RingGameRoundState;

/* localdecomp:start func_L03_003AD8C8 */
extern void moby_pack_render_fields(struct Moby *, s32, s32, s32, s32);
__asm__(".extern D_L03_001DE720, 8");
extern s32 ring_game_round_colours[2];

/* Shows the moby (clears bit 0x80 of its flags) and tints it with the entry of the color table
   `ring_game_round_colours` for the given round. */
void ring_game_tint_round(struct Moby *moby, s32 round_index) {
    moby->mode_flags &= ~0x80;
    moby_pack_render_fields(moby, ring_game_round_colours[round_index], 14, 14, 14);
}
/* localdecomp:end func_L03_003AD8C8 */

/* localdecomp:start func_L03_003AD910 */
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern void ring_projectile_spawn(void *, s32, s32, f32);
extern void *ring_blocker_spawn(void *, s32, f32);

/* Spawns a wave of count things on distinct random lanes of the ring: each is a pickup with
   probability pickup_percent, a hazard with probability hazard_percent (which assist may turn
   into a pickup), otherwise a blocker. Returns count. */
s32 ring_game_spawn_wave(struct Moby *moby, s32 count, s32 pickup_percent, s32 hazard_percent) {
    struct RingProjectileVars *vars = moby->pvar;
    f32 *speed = (f32 *)((u8 *)vars + (vars->unk_2C * 32 + 0x1F0));
    s32 used_lanes = 0;
    s32 i;
    for (i = 0; i < count; i++) {
        s32 joint = rand_below(8) * 4;
        s32 kind;
        while ((used_lanes >> joint) & 1) {
            if (joint < 28) {
                joint += 4;
            } else if (joint == 28) {
                joint = 0;
            }
        }
        used_lanes |= 1 << joint;
        kind = rand_int(0, 100);
        if (kind < pickup_percent) {
            kind = 1;
        } else if (kind < pickup_percent + hazard_percent) {
            kind = 0;
        } else {
            kind = 2;
        }
        if (kind < 2u) {
            if (kind == 0 && vars->unk_838 == 1) {
                if (vars->unk_834 >= rand_int(0, 100)) {
                    kind = 1;
                }
            }
            ring_projectile_spawn(moby, joint, kind, *speed);
        } else {
            ring_blocker_spawn(moby, joint, *speed);
        }
    }
    return count;
}
/* localdecomp:end func_L03_003AD910 */

/* localdecomp:start func_L03_003ADA98 */
extern void moby_set_triggered(void *, s32);
extern void moby_group_set_triggered(s32, s32);
extern u8 *moby_array;

/* Sets the triggered flag on the moby and on the two mobys named in its pvars (+8, +0xC), and
   calls `moby_group_set_triggered` on its group, if it has one. */
void ring_game_signal_won(struct Moby *moby) {
    struct RingGame2Vars *vars = moby->pvar;
    s32 *linked;
    s32 i;
    s32 index;
    moby_set_triggered(moby, 1);
    linked = (s32 *)&vars->unk_00[8];
    for (i = 0; i < 2; i++) {
        index = linked[i];
        if (index != -1) {
            moby_set_triggered(moby_array + (index << 8), 1);
        }
        if (moby->group != 0xFF) {
            moby_group_set_triggered(moby->group, 1);
        }
    }
}
/* localdecomp:end func_L03_003ADA98 */

/* localdecomp:start func_L03_003ADB38 */
extern void ring_game_update_hit_text(struct Moby *);
/* Counts one hit towards the current round, capped at the number the round needs, and refreshes
   the hit counter text. */
void ring_game_add_hit(struct Moby *moby) {
    struct RingGame3Vars *vars = moby->pvar;
    s32 hits = vars->hits_50 + 1;
    s32 hits_needed;
    vars->hits_50 = hits;
    hits_needed = ((u8 *)vars)[vars->unk_2C * 32 + 522];
    if (hits_needed < hits) {
        vars->hits_50 = hits_needed;
    }
    ring_game_update_hit_text(moby);
}
/* localdecomp:end func_L03_003ADB38 */

/* localdecomp:start func_L03_003ADB80 */
/* Resets the aim: if the ring (class 0x1C01) is alive, sets its target angle to 0 and the aimed
   lane joint back to 0x20. */
void ring_game_reset_aim(struct Moby *moby) {
    struct RingGameVars *vars = moby->pvar;
    struct Moby *ring = vars->ring;
    if (ring != 0) {
        if (ring->oclass == 0x1C01) {
            if (ring->state != 0xFE) {
                if (ring->state != 0xFD) {
                    struct RingGameVars *ring_vars = ring->pvar;
                    vars->unk_04 = 0x20;
                    ring_vars->ring = 0;
                }
            }
        }
    }
}
/* localdecomp:end func_L03_003ADB80 */

/* localdecomp:start func_L03_003ADBC8 */
extern void ring_game_reset_aim(struct Moby *);
/* Restarts the current round: zeroes the hit count and round timer, refreshes the hit counter
   and resets the aim. */
void ring_game_restart_round(struct Moby *moby) {
    struct RingGameVars *vars = moby->pvar;
    vars->unk_54 = 0;
    vars->hits = 0;
    ((void (*)(void))ring_game_update_hit_text)();
    ring_game_reset_aim(moby);
}
/* localdecomp:end func_L03_003ADBC8 */

/* localdecomp:start func_L03_003ADC00 */
extern void ring_game_update_round_text(struct Moby *);

/* Restarts the whole game: zeroes the round, hit count and round timer, refreshes both counters
   and resets the aim. */
void ring_game_reset(struct Moby *moby) {
    RingGameRoundState *vars = moby->pvar;
    vars->unk_54 = 0;
    vars->unk_50 = 0;
    vars->unk_2C = 0;
    ring_game_update_round_text(moby);
    ((void (*)(struct Moby *))ring_game_update_hit_text)(moby);
    ((void (*)(struct Moby *))ring_game_reset_aim)(moby);
}
/* localdecomp:end func_L03_003ADC00 */

/* localdecomp:start func_L03_003ADC48 */
extern u8 *D_L03_001DF9A0;
extern u8 *D_L03_001DF9A4;

typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ s32 unk_24;
} RingGameFreezeProjectilesVars;


/* Freezes every live projectile (classes 0x1C04 and 0x1C06) by putting it in state 1, and adds 3
   to the kind of each 0x1C04. */
void ring_game_freeze_projectiles(void) {
    struct Moby *moby;
    for (moby = D_L03_001DF9A0; moby <= D_L03_001DF9A4; moby++) {
        if (moby != 0 && moby->state != 0xFE && moby->state != 0xFF) {
            s32 class_id = moby->oclass;
            if (class_id == 0x1C04 || class_id == 0x1C06) {
                moby->state = 1;
                if (class_id == 0x1C04) {
                    ((RingGameFreezeProjectilesVars *)moby->pvar)->unk_24 += 3;
                }
            }
        }
    }
}
/* localdecomp:end func_L03_003ADC48 */

/* localdecomp:start func_L03_003ADCD8 */
extern f32 screen_dim_level_l03;
extern void ring_game_hud_show_pause_prompt(s32);
extern void moby_set_state(void *, s32, s32);

/* Pauses the game: hides the projectiles, dims the view, shows the pause prompt and puts the
   controller in state 18. */
void ring_game_pause(struct Moby *moby) {
    struct Moby *other;
    for (other = D_L03_001DF9A0; other <= D_L03_001DF9A4; other++) {
        if (other != 0 && other->state != 0xFE && other->state != 0xFF) {
            s32 class_id = other->oclass;
            if (class_id == 0x1C04 || class_id == 0x1C06) {
                other->in_view = 0;
                other->mode_flags |= 1;
            }
        }
    }
    screen_dim_level_l03 = 0.5f;
    ring_game_hud_show_pause_prompt(1);
    moby_set_state(moby, 0x12, -1);
}
/* localdecomp:end func_L03_003ADCD8 */

/* localdecomp:start func_L03_003ADDA0 */

typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ s32 kind;
} RingGameResumeVars;


/* Resumes from pause: shows the projectiles again, except the 0x1C04 kinds 0, 3 and 6 that have
   no visible model, removes the dimming and pause prompt and returns to state 4. */
void ring_game_resume(struct Moby *moby) {
    struct Moby *other;
    s32 kind;
    for (other = D_L03_001DF9A0; other <= D_L03_001DF9A4; other++) {
        if (other != 0 && other->state != 0xFE && other->state != 0xFF) {
            s32 class_id = other->oclass;
            if (class_id == 0x1C04 || class_id == 0x1C06) {
                if (class_id == 0x1C06) {
                    other->in_view = 1;
                    other->mode_flags &= ~1;
                } else if (class_id == 0x1C04) {
                    kind = ((RingGameResumeVars *)other->pvar)->kind;
                    if (kind != 0 && kind != 3 && kind != 6) {
                        other->in_view = 1;
                        other->mode_flags &= ~1;
                    }
                }
            }
        }
    }
    screen_dim_level_l03 = 0.0f;
    ring_game_hud_show_pause_prompt(0);
    moby_set_state(moby, 4, -1);
}
/* localdecomp:end func_L03_003ADDA0 */

/* localdecomp:start func_L03_003ADE98 */
extern f32 angle_add(f32, f32);
extern s32 PulseColor(s32, s32, f32);

/* Advances the pulse angle by 7.2 degrees and tints the ring and the cover with a color pulsing
   between the two given. */
void ring_game_pulse_ring(struct Moby *moby, s32 color_a, s32 color_b) {
    struct RingGameVars *vars = moby->pvar;
    f32 phase = angle_add(vars->phase, 0.12566371f);
    vars->phase = phase;
    moby_pack_render_fields((struct Moby *)vars->ring, PulseColor(color_a, color_b, phase), 14, 14, 14);
    moby_pack_render_fields(vars->moby, PulseColor(color_a, color_b, vars->phase), 14, 14, 14);
}
/* localdecomp:end func_L03_003ADE98 */

/* localdecomp:start func_L03_003ADF38 */
__asm__(".extern D_L03_001DE5C0, 4");
extern s32 ring_game_blocker_shot_count;

/* Counts a shot that hit a blocker (class 0x1C06); three of them bring up a hint. */
void ring_game_count_blocker_shot(void) {
    ring_game_blocker_shot_count++;
}
/* localdecomp:end func_L03_003ADF38 */

/* localdecomp:start func_L03_003ADF48 */
__asm__(".extern D_L03_001DE5C4, 4");
extern s32 ring_game_pickup_shot_count;

/* Counts a shot that destroyed a pickup; three of them bring up a hint. */
void ring_game_count_pickup_shot(void) {
    ring_game_pickup_shot_count++;
}
/* localdecomp:end func_L03_003ADF48 */

/* localdecomp:start func_L03_003ADF58 */
extern void gui_container_set_flags_l01(s32, s32, s32);
extern void func_L03_00503EB8(s32);
extern s32 gui_container_create(s32);
extern s32 gui_model_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 gui_text_box_create(s32, char *, s32, f32, f32, f32, f32, f32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_slot_assign(s32, s32);
extern char *text_get(s32);
extern s32 libc_sprintf(char *, char *, ...);
extern void ring_game_hud_show_fail_prompt(s32);
__asm__(".extern D_L03_001DE738, 4");
extern f32 ring_game_left_frame_x;
extern f32 ring_game_left_frame_y;
__asm__(".extern D_L03_001DE740, 4");
extern f32 ring_game_right_frame_x;
extern f32 ring_game_right_frame_y;
__asm__(".extern D_L03_001DE748, 4");
extern f32 D_L03_001DE748;
extern f32 D_L03_001DE74C;
__asm__(".extern D_L03_001DE750, 4");
extern f32 D_L03_001DE750;
extern f32 D_L03_001DE754;
__asm__(".extern D_L03_001DE758, 4");
extern f32 ring_game_hit_text_x;
extern f32 ring_game_hit_text_y;
__asm__(".extern D_L03_001DE760, 4");
extern f32 ring_game_round_text_x;
extern f32 ring_game_round_text_y;
__asm__(".extern D_L03_001DE768, 4");
extern f32 D_L03_001DE768;
extern f32 D_L03_001DE76C;
__asm__(".extern D_L03_001DE778, 4");
extern f32 ring_game_fail_icon_x;
extern f32 ring_game_fail_icon_y;
__asm__(".extern D_L03_001DE780, 4");
extern f32 ring_game_fail_icon2_x;
extern f32 ring_game_fail_icon2_y;
__asm__(".extern D_L03_001DE788, 4");
extern f32 ring_game_fail_text_x;
extern f32 ring_game_fail_text_y;
__asm__(".extern D_L03_001DE790, 4");
extern f32 ring_game_pause_icon_x;
extern f32 ring_game_pause_icon_y;
__asm__(".extern D_L03_001DE798, 4");
extern f32 ring_game_pause_text_x;
extern f32 ring_game_pause_text_y;
__asm__(".extern D_L03_001DE7A4, 4");
extern f32 D_L03_001DE7A4;
extern char ring_game_hud_text_format[];
__asm__(".extern D_L03_001E1BD0, 8");
extern char D_L03_001E1BD0[] __attribute__((section(".sdata")));
extern char D_L03_001E1C10[] __attribute__((section(".sdata")));
extern char ring_game_hit_text[] __attribute__((section(".sdata")));
extern char ring_game_round_text[] __attribute__((section(".sdata")));
extern char D_L03_001E1CD0[] __attribute__((section(".sdata")));
extern char ring_game_fail_text[] __attribute__((section(".sdata")));
extern char ring_game_pause_text[] __attribute__((section(".sdata")));

/* Builds the minigame's HUD under element 0x4A0000: the icons, the text labels, the hit and
   round counters and the hidden fail and pause prompts. */
void ring_game_hud_create(struct Moby *moby) {
    func_L03_00503EB8(1);
    gui_container_create(0x4A0000);
    gui_model_create(0x4A0002, 127, 0x331465B7, ring_game_left_frame_x, ring_game_left_frame_y, -1.0f, 1.0f, 0.32f);
    gui_container_add(0x4A0000, 0x4A0002);
    gui_model_create(0x4A0001, 126, 0x332299DE, ring_game_left_frame_x, ring_game_left_frame_y, -1.0f, 1.0f, 0.32f);
    gui_container_add(0x4A0000, 0x4A0001);
    gui_model_create(0x4A0004, 127, 0x331465B7, ring_game_right_frame_x, ring_game_right_frame_y, 1.0f, 1.0f, 0.32f);
    gui_container_add(0x4A0000, 0x4A0004);
    gui_model_create(0x4A0003, 126, 0x332299DE, ring_game_right_frame_x, ring_game_right_frame_y, 1.0f, 1.0f, 0.32f);
    gui_container_add(0x4A0000, 0x4A0003);
    libc_sprintf(D_L03_001E1BD0, ring_game_hud_text_format, text_get(0x10AC));
    gui_text_box_create(0x4A0005, D_L03_001E1BD0, 0x8066CCFF, D_L03_001DE748, D_L03_001DE74C, 0.5f, 1.0f, D_L03_001DE7A4);
    gui_container_add(0x4A0000, 0x4A0005);
    libc_sprintf(D_L03_001E1C10, ring_game_hud_text_format, text_get(0x10AB));
    gui_text_box_create(0x4A0006, D_L03_001E1C10, 0x8066CCFF, D_L03_001DE750, D_L03_001DE754, 0.5f, 1.0f, D_L03_001DE7A4);
    gui_container_add(0x4A0000, 0x4A0006);
    ring_game_update_hit_text(moby);
    gui_text_box_create(0x4A0007, ring_game_hit_text, 0x8066CCFF, ring_game_hit_text_x, ring_game_hit_text_y, 0.5f, 1.0f, D_L03_001DE7A4);
    gui_container_add(0x4A0000, 0x4A0007);
    ring_game_update_round_text(moby);
    gui_text_box_create(0x4A0008, ring_game_round_text, 0x8066CCFF, ring_game_round_text_x, ring_game_round_text_y, 0.5f, 1.0f, D_L03_001DE7A4);
    gui_container_add(0x4A0000, 0x4A0008);
    libc_sprintf(D_L03_001E1CD0, ring_game_hud_text_format, text_get(0x10AA));
    gui_text_box_create(0x4A0009, D_L03_001E1CD0, 0x8066CCFF, D_L03_001DE768, D_L03_001DE76C, 0.5f, 1.0f, D_L03_001DE7A4);
    gui_container_add(0x4A0000, 0x4A0009);
    gui_model_create(0x4A000A, 14, 0x331465B7, ring_game_fail_icon_x, ring_game_fail_icon_y, -1.0f, 1.0f, 0.1f);
    gui_container_add(0x4A0000, 0x4A000A);
    gui_model_create(0x4A000B, 15, 0x332299DE, ring_game_fail_icon2_x, ring_game_fail_icon2_y, -1.0f, 1.0f, 0.1f);
    gui_container_add(0x4A0000, 0x4A000B);
    libc_sprintf(ring_game_fail_text, ring_game_hud_text_format, text_get(BY_VERSION(0x8DE, 0x8DD, 0x8DE)));
    gui_text_box_create(0x4A000C, ring_game_fail_text, 0x8066CCFF, ring_game_fail_text_x, ring_game_fail_text_y, 0.5f, 1.0f, D_L03_001DE7A4);
    gui_container_add(0x4A0000, 0x4A000C);
    ring_game_hud_show_fail_prompt(0);
    gui_model_create(0x4A000F, 14, 0x331465B7, ring_game_pause_icon_x, ring_game_pause_icon_y, -1.0f, 1.0f, 0.1f);
    gui_container_add(0x4A0000, 0x4A000F);
    gui_model_create(0x4A0010, 15, 0x332299DE, ring_game_pause_icon_x, ring_game_pause_icon_y, -1.0f, 1.0f, 0.1f);
    gui_container_add(0x4A0000, 0x4A0010);
    libc_sprintf(ring_game_pause_text, ring_game_hud_text_format, text_get(0x15E8));
    gui_text_box_create(0x4A000E, ring_game_pause_text, 0x8066CCFF, ring_game_pause_text_x, ring_game_pause_text_y, 0.5f, 1.0f, D_L03_001DE7A4);
#ifdef VERSION_ASIA
    gui_container_set_flags_l01(0x4A000E, 1, 1);
#endif
    gui_container_add(0x4A0000, 0x4A000E);
    ring_game_hud_show_pause_prompt(0);
    gui_slot_assign(0, 0x4A0000);
}
/* localdecomp:end func_L03_003ADF58 */

/* localdecomp:start func_L03_003AE480 */
extern void gui_element_set_flags(s32, s32, s32);

/* Shows or hides the whole minigame HUD. */
void ring_game_hud_show(s32 show) {
    if (show) {
        gui_element_set_flags(0x4A0000, 1, 1);
    } else {
        gui_element_set_flags(0x4A0000, 1, 0);
    }
}
/* localdecomp:end func_L03_003AE480 */

/* localdecomp:start func_L03_003AE4C0 */

/* Shows or hides the three elements of the fail prompt. */
void ring_game_hud_show_fail_prompt(s32 show) {
    if (show) {
        gui_element_set_flags(0x4A000A, 1, 1);
        gui_element_set_flags(0x4A000B, 1, 1);
        gui_element_set_flags(0x4A000C, 1, 1);
    } else {
        gui_element_set_flags(0x4A000A, 1, 0);
        gui_element_set_flags(0x4A000B, 1, 0);
        gui_element_set_flags(0x4A000C, 1, 0);
    }
}
/* localdecomp:end func_L03_003AE4C0 */

/* localdecomp:start func_L03_003AE558 */

/* Shows or hides the three elements of the pause prompt. */
void ring_game_hud_show_pause_prompt(s32 show) {
    if (show) {
        gui_element_set_flags(0x4A000F, 1, 1);
        gui_element_set_flags(0x4A0010, 1, 1);
        gui_element_set_flags(0x4A000E, 1, 1);
    } else {
        gui_element_set_flags(0x4A000F, 1, 0);
        gui_element_set_flags(0x4A0010, 1, 0);
        gui_element_set_flags(0x4A000E, 1, 0);
    }
}
/* localdecomp:end func_L03_003AE558 */

/* localdecomp:start func_L03_003AE5F0 */
extern void gui_element_set_flags_003AE5F0(s32, s32, s32);

/* With a nonzero argument, shows the three prompt elements 0x4A000A to 0x4A000C and hides HUD
   elements 1 to 9; with 0 does the reverse. */
void ring_game_hud_swap_prompt(s32 show_prompt) {
    if (show_prompt) {
        gui_element_set_flags_003AE5F0(0x4A000A, 1, 1);
        gui_element_set_flags_003AE5F0(0x4A000B, 1, 1);
        gui_element_set_flags_003AE5F0(0x4A000C, 1, 1);
        gui_element_set_flags_003AE5F0(0x4A0001, 1, 0);
        gui_element_set_flags_003AE5F0(0x4A0002, 1, 0);
        gui_element_set_flags_003AE5F0(0x4A0003, 1, 0);
        gui_element_set_flags_003AE5F0(0x4A0004, 1, 0);
        gui_element_set_flags_003AE5F0(0x4A0005, 1, 0);
        gui_element_set_flags_003AE5F0(0x4A0006, 1, 0);
        gui_element_set_flags_003AE5F0(0x4A0007, 1, 0);
        gui_element_set_flags_003AE5F0(0x4A0008, 1, 0);
        gui_element_set_flags_003AE5F0(0x4A0009, 1, 0);
    } else {
        gui_element_set_flags_003AE5F0(0x4A000A, 1, 0);
        gui_element_set_flags_003AE5F0(0x4A000B, 1, 0);
        gui_element_set_flags_003AE5F0(0x4A000C, 1, 0);
        gui_element_set_flags_003AE5F0(0x4A0001, 1, 1);
        gui_element_set_flags_003AE5F0(0x4A0002, 1, 1);
        gui_element_set_flags_003AE5F0(0x4A0003, 1, 1);
        gui_element_set_flags_003AE5F0(0x4A0004, 1, 1);
        gui_element_set_flags_003AE5F0(0x4A0005, 1, 1);
        gui_element_set_flags_003AE5F0(0x4A0006, 1, 1);
        gui_element_set_flags_003AE5F0(0x4A0007, 1, 1);
        gui_element_set_flags_003AE5F0(0x4A0008, 1, 1);
        gui_element_set_flags_003AE5F0(0x4A0009, 1, 1);
    }
}
/* localdecomp:end func_L03_003AE5F0 */
