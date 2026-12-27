#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/variants/levels/03_starship_phoenix/gameplay/challenge_enemy_think.h"
#include "pvars/starship_phoenix.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/starship_phoenix_records.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"

typedef struct S_0032FD50 {
    f32 unk_00;
    s16 unk_04;
    u8 pad06;
    u8 unk_07;
    u8 unk_08;
    u8 unk_09;
    u8 pad0A[0x34 - 0x0A];
    u16 unk_34;
    s16 pad36;
    s16 unk_38;
    u8 pad3A[0x7F - 0x3A];
    u8 unk_7F;
    u8 pad80[0x98 - 0x80];
    s32 unk_98;
    u8 pad9C[0xD8 - 0x9C];
    s32 unk_D8;
} S_0032FD50;

typedef struct ChallengeOpeningFxVars {
    u8 pad[0xF8];
    f32 unk_F8;
} ChallengeOpeningFxVars;

/* localdecomp:start func_L03_0032FBA8 */
/* Returns the console's word at pvars+0xC8, or -1 while it is in state 9. Enemies pass it to
   their target search. */
int challenge_target_zone(struct Moby *console) {
    struct ChallengeTargetZoneVars *pvars = console->pvar;
    if (console->state == 9)
        return -1;
    return pvars->unk_C8;
}
/* localdecomp:end func_L03_0032FBA8 */

/* localdecomp:start func_L03_0032FBC8 */
typedef struct ChallengeTargetInfo {
    /* 0x00 */ u8 pad00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s16 unk_14;
} ChallengeTargetInfo;
typedef struct ChallengeThinkDamage {
    /* 0x00 */ u8 pad00[0x2F];
    /* 0x2F */ u8 unk_2F;
} ChallengeThinkDamage;
typedef struct ChallengeEnemyThinkChallengeEnemyRecord {
    /* 0x00 */ s32 controller;
    /* 0x04 */ u8 pad04[8];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u8 pad10[0xC];
    /* 0x1C */ u8 unk_1C;
} ChallengeEnemyThinkChallengeEnemyRecord;
extern void *moby_target_info(void *);
extern void *moby_damage_record(void *);
extern void *challenge_enemy_record();
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_group_token_give_back(s32, void *);
extern void draw_callback_add(void *, s32);
extern void enemy_find_target(void *, s32, f32, f32, s32, s32, s32, s32, f32, s32, s32, s32, s32);
extern s32 challenge_target_zone_0032FBC8(s32);
extern s32 level_frame_count;
/* Per-frame targeting of a challenge enemy: updates infection, registers a draw callback and
   searches for a target. An infected enemy also gives back its attack token and goes to record
   state 3. */
void challenge_enemy_think(struct Moby *moby) {
    ChallengeTargetInfo *target_info;
    ChallengeThinkDamage *damage;
    ChallengeEnemyThinkChallengeEnemyRecord *record;

    target_info = moby_target_info(moby);
    damage = moby_damage_record(moby);
    record = challenge_enemy_record(moby);
    if (damage->unk_2F == 0 && target_info->unk_14 == 1 && (level_frame_count & 7) != 0) return;
    enemy_infection_update(moby, damage, 0);
    if (damage->unk_2F != 0) {
        if (record->unk_1C == 1) enemy_group_token_give_back(record->controller, moby);
        record->unk_1C = 3;
        draw_callback_add(moby, 5);
        enemy_find_target(moby, challenge_target_zone_0032FBC8(record->controller), 0, 0, 0, 1, 0, 0, 1.0f, 3, 0, 0, 0);
    } else {
        draw_callback_add(moby, 3);
        enemy_find_target(moby, challenge_target_zone_0032FBC8(record->controller), 0, 0, 0, 1, 0, 0, 1.0f, 1, 0, 0, 0);
    }
    if (target_info->unk_14 == 1) record->unk_0C = target_info->unk_10; else record->unk_0C = 0;
}
/* localdecomp:end func_L03_0032FBC8 */

/* localdecomp:start func_L03_0032FD50 */
extern void *moby_get_walker(void *);
extern void *moby_reaction_vars(void *);
extern void moby_sounds_stop(void *, s32);
extern void moby_sound_slots_release(void *);
extern void *challenge_enemy_record(void *);
extern void enemy_group_attack_order_release(void *);

/* Takes a challenge enemy out of play: restores its health, hides it, stops its sounds and gives
   up its place in line and its token. */
void challenge_enemy_retire(S_0032FD50 *moby) {
    void *record;
    S_0032FD50 *damage;
    S_0032FD50 *target_info;

    moby->unk_7F = 0;
    ((S_0032FD50 *)moby_get_walker(moby))->unk_D8 = -1;
    damage = moby_damage_record(moby);
    damage->unk_00 = (f32)damage->unk_04;
    target_info = moby_reaction_vars(moby);
    target_info->unk_38 = 0;
    target_info->unk_07 = 0;
    target_info->unk_09 = 0;
    target_info->unk_08 = 0;
    moby->unk_98 = 0;
    moby->unk_34 = (moby->unk_34 | 0x41) & 0xEFFF;
    moby_sounds_stop(moby, 1);
    moby->unk_34 = moby->unk_34 | 6;
    moby_sound_slots_release(moby);
    record = challenge_enemy_record(moby);
    enemy_group_attack_order_release(moby);
    enemy_group_token_give_back(((s32 *)record)[0], moby);
}
/* localdecomp:end func_L03_0032FD50 */

/* localdecomp:start func_L03_0032FE10 */
#include "vu0.h"
typedef struct ChallengeReviveClass {
    u8 pad00[0x10];
    s32 collision;
    u8 pad14[0x10];
    f32 scale;
} ChallengeReviveClass;
typedef struct ChallengeReviveDamage {
    u8 pad00[0xE];
    u8 unk_0E;
    u8 pad0F[0x1F];
    u8 unk_2E;
    u8 unk_2F;
    u8 unk_30;
} ChallengeReviveDamage;
/* Brings a hidden challenge enemy back into play: clears its damage flags and hiding mode bits
   and restores collision and scale from its class. */
void challenge_enemy_revive(struct Moby *moby) {
    ChallengeReviveDamage *damage = moby_damage_record(moby);
    damage->unk_2E = 0;
    damage->unk_30 = 0;
    damage->unk_2F = 0;
    damage->unk_0E = 1;
    moby->mode_flags &= 0xBFB8;
    moby->collision = moby->pclass->collision;
    qzero((u8 *)&moby->rotation);
    moby->scale = moby->pclass->scale;
}
/* localdecomp:end func_L03_0032FE10 */

/* localdecomp:start func_L03_0032FE70 */
extern struct Pad *hero_pad;
extern u8 *challenge_menu_moby;
__asm__(".extern D_L03_001DD104, 4");
extern u8 challenge_menu_scroll;
__asm__(".extern D_L03_001DD108, 1");
extern u8 challenge_menu_cursor;
__asm__(".extern D_L03_001DD109, 1");
extern s32 D_L03_001DF514;
extern void moby_set_state(void *, s32, s32);
extern void pad_reset_input(void *);
extern s32 level_sound_play(s32, s32, s32);
extern void challenge_menu_refresh(struct Moby *);
extern void vr_course_begin(void *, s32);
extern void gui_element_get_position(s32, f32 *, f32 *);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 colour_lerp(s32, s32, f32);
extern s32 gui_element_set_colour(s32, s32);

/* Handles input for the challenge menu: up and down move the cursor and scroll the five visible
   rows, cross starts the chosen challenge and triangle (probably) leaves. Also pulses the
   cursor's color. Returns 1 when the menu closes. */
s32 challenge_menu_update(void) {
    s32 closed;
    struct Moby *console;
    struct ChallengeMenuVars *pvars;
    s32 buttons;
    s32 element;
    f32 phase;
    f32 blend;
    f32 next_phase;
    f32 buf[2];

    closed = 0;
    console = challenge_menu_moby;
    pvars = console->pvar;
    if (hero_pad->menu_pressed & 0x10) {
        D_L03_001DF514 = 2;
        moby_set_state(console, 12, -1);
        closed = 1;
        pad_reset_input(hero_pad);
    }
    buttons = hero_pad->menu_pressed;
    if (buttons & 0x1000) {
        if (challenge_menu_cursor != 0) {
            level_sound_play(3, 0, 0);
            challenge_menu_cursor = challenge_menu_cursor - 1;
            if (challenge_menu_cursor < challenge_menu_scroll) {
                challenge_menu_scroll = challenge_menu_scroll - 1;
            }
            challenge_menu_refresh(console);
            pad_reset_input(hero_pad);
        }
    } else if (buttons & 0x4000) {
        if (challenge_menu_cursor < pvars->unk_112 - 1) {
            level_sound_play(3, 0, 0);
            challenge_menu_cursor = challenge_menu_cursor + 1;
            if (challenge_menu_cursor - challenge_menu_scroll >= 5) {
                challenge_menu_scroll = challenge_menu_scroll + 1;
            }
            challenge_menu_refresh(console);
            pad_reset_input(hero_pad);
        }
    } else if (buttons & 0x40) {
        D_L03_001DF514 = 2;
        level_sound_play(4, 0, 0);
        vr_course_begin(console, pvars->challenge);
        pad_reset_input(hero_pad);
        closed = 1;
    }
    next_phase = pvars->next_phase + 0.060000002f;
    pvars->next_phase = next_phase;
    if (2.0f < next_phase) {
        pvars->next_phase = next_phase - 2.0f;
    }
    element = 0x470024 + (challenge_menu_cursor - challenge_menu_scroll);
    gui_element_get_position(element, &buf[0], &buf[1]);
    gui_element_set_position(0x470023, buf[0], buf[1]);
    phase = pvars->next_phase;
    blend = (phase <= 1.0f) ? phase : 2.0f - phase;
    gui_element_set_colour(element, colour_lerp(0x66D6EEFA, 0x80FFFFFF, blend));
    return closed;
}
/* localdecomp:end func_L03_0032FE70 */

/* localdecomp:start func_L03_003300A0 */
typedef struct {
    /* 0x000 */ char pad[0x10E];
    /* 0x10E */ s16 a;
    /* 0x110 */ s16 b;
    /* 0x112 */ s16 unlocked_count;
} ChallengeMenuMasks;
extern struct Moby *challenge_menu_moby_sda;
__asm__(".extern D_001DD104_sda, 4");
extern u8 challenge_menu_scroll_sda;
__asm__(".extern D_001DD108_sda, 1");
extern u8 challenge_menu_cursor_sda;
__asm__(".extern D_001DD109_sda, 1");
extern int challenge_menu_prize_text;
extern int challenge_menu_win_count_text;
extern void gui_element_set_text(int, void *);
extern int text_get(int);
extern void gui_element_set_flags(int, int, int);
extern void challenge_menu_masks(void *, void *, void *);

/* Opens the challenge menu: sets the fixed texts, computes which challenges are won and open,
   puts the cursor at the top and fills the list. */
void challenge_menu_open(void) {
    struct Moby *console = challenge_menu_moby_sda;
    ChallengeMenuMasks *pvars = *(ChallengeMenuMasks **)&console->pvar;
    gui_element_set_text(0x47001E, &challenge_menu_prize_text);
    gui_element_set_text(0x47001A, &challenge_menu_win_count_text);
    gui_element_set_text(0x470007, (void *)text_get(0xC44));
    gui_element_set_flags(0x470014, 1, 0);
    challenge_menu_masks(&pvars->a, &pvars->b, &pvars->unlocked_count);
    challenge_menu_scroll_sda = 0;
    challenge_menu_cursor_sda = 0;
    challenge_menu_refresh(console);
}
/* localdecomp:end func_L03_003300A0 */

/* localdecomp:start func_L03_00330140 */
typedef struct ChallengeMenuVarsLocal {
    /* 0x000 */ u8 pad00[0xFF];
    /* 0x0FF */ u8 unk_FF;
    /* 0x100 */ u8 pad100[0x10E - 0x100];
    /* 0x10E */ s16 unk_10E;
    /* 0x110 */ s16 unk_110;
} ChallengeMenuVars;
extern u8 challenge_table[];
extern int challenge_menu_number_format[];
__asm__(".extern D_L03_001DD148, 16");
extern void challenge_menu_list_rows_00330140(void *, int, int *, int);
extern void gui_element_set_sprite(int, int);
extern int challenge_win_count(int);
extern int challenge_prize(int);
extern void challenge_rule_icons(int, int *, int *);
extern void libc_sprintf();

/* Refreshes the challenge menu: lists the open challenges and then the won ones, and shows the
   selected one's texts, win count, prize and rule icons. */
void challenge_menu_refresh(struct Moby *console) {
    struct ChallengeMenuVars *pvars = console->pvar;
    int row;
    int v[3];
    int *p;
    int i, id;

    row = 0;
    challenge_menu_list_rows_00330140(console, pvars->unk_110, &row, 0x8066CCFF);
    challenge_menu_list_rows_00330140(console, pvars->unk_10E, &row, 0x80808080);
    {
        struct ChallengeMenuRefreshRecord *e = challenge_table + pvars->challenge * 0x28;
        gui_element_set_text(0x47000F, (void *)text_get(e->unk_20));
        gui_element_set_text(0x470012, (void *)text_get(e->unk_24));
    }
    gui_element_set_text(0x470019, (void *)text_get(0xC45));
    libc_sprintf(&challenge_menu_win_count_text, challenge_menu_number_format, challenge_win_count(pvars->challenge));
    libc_sprintf(&challenge_menu_prize_text, challenge_menu_number_format, challenge_prize(pvars->challenge));
    gui_element_set_sprite(0x47001C, pvars->challenge + 1);
    p = &v[1];
    challenge_rule_icons(pvars->challenge, p, &v[2]);
    id = 0x470015;
    for (i = 1; i >= 0; i--, p++) {
        if (*p == 0) {
            gui_element_set_flags(id, 1, 0);
        } else {
            gui_element_set_flags(id, 1, 1);
            gui_element_set_sprite(id, *p);
        }
        id++;
    }
}
/* localdecomp:end func_L03_00330140 */

/* localdecomp:start func_L03_003302D0 */
typedef struct {
    /* 0x00 */ u8 pad00[0xF1];
    /* 0xF1 */ u8 unk_F1;
} ChallengeHudVars;
extern u8 challenge_table_003302D0[];
extern u8 challenge_hud_round_text[4];
extern u8 challenge_hud_time_text[4];
extern void segment_gauge_create();
extern void gui_element_set_text(s32, void *);
extern void gui_element_set_sprite(s32, s32);
extern void segment_gauge_set(s32);
extern void challenge_l03_hud_update(struct Moby *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ s32 unk_14;
} ChallengeEnemyThinkRow;

/* Sets up the in-challenge HUD: texts, the clock icon for a timed challenge, and the first round
   and time values. */
void challenge_hud_open(struct Moby *console) {
    s32 timed = 0;
    ChallengeEnemyThinkRow *row;
    struct ChallengeHudVars *pvars = console->pvar;
    segment_gauge_create();
    gui_element_set_text(0x150006, challenge_hud_round_text);
    gui_element_set_text(0x150007, challenge_hud_time_text);
    row = challenge_table_003302D0 + pvars->unk_F1 * 0x28;
    if (row->unk_14 != -1) {
        gui_element_set_sprite(0x150008, 0xEC5A);
        timed = 1;
    }
    segment_gauge_set(timed);
    challenge_l03_hud_update(console);
}
/* localdecomp:end func_L03_003302D0 */

/* localdecomp:start func_L03_00330380 */
extern u8 challenge_hud_round_format[];
extern u8 challenge_hud_time_format[];
extern s32 text_get(s32);
extern void frames_to_minutes_seconds(s32, s32 *, s32 *);

/* Updates the HUD's round counter (current of total) and, for a timed challenge, the time left. */
void challenge_l03_hud_update(struct Moby *console) {
    s32 first;
    s32 second;
    struct ChallengeHudVars *pvars;
    ChallengeEnemyThinkRow *row;

    pvars = console->pvar;
    row = challenge_table + pvars->unk_F1 * 0x28;
    libc_sprintf(challenge_hud_round_text, challenge_hud_round_format, pvars->unk_F0 + 1, *(s16 *)row);
    if (row->unk_14 != -1) {
        frames_to_minutes_seconds(pvars->frames, &first, &second);
        libc_sprintf(challenge_hud_time_text, challenge_hud_time_format, first, second);
    } else {
        libc_sprintf(challenge_hud_time_text, text_get(0x1921));
    }
}
/* localdecomp:end func_L03_00330380 */

/* localdecomp:start func_L03_00330438 */
extern struct ChallengeTable challenge_table_00330438[];
__asm__(".extern D_001DD108_sda, 1");
__asm__(".extern D_001DD109_sda, 1");
extern void gui_element_set_text_00330438(s32, s32);
/* Writes the names of the challenges set in mask into the menu rows that are in view, counting
   rows in c, and stores the one under the cursor in pvars+0xFF. */
void challenge_menu_list_rows(struct Moby *console, s16 mask, s32 *row, s32 color) {
    struct ChallengeMenuVars *pvars = console->pvar;
    s32 i;
    for (i = 0; i < 9; i++) {
        if ((mask >> i) & 1) {
            s32 visible_row = *row - challenge_menu_scroll_sda;
            if ((u32)visible_row < 5) {
                s32 element = visible_row + 0x470024;
                s32 text = text_get(challenge_table_00330438[i].unk_20);
                gui_element_set_text_00330438(element, text);
                gui_element_set_colour(element, color);
                if (*row == challenge_menu_cursor_sda) pvars->challenge = i;
            }
            *row = *row + 1;
        }
    }
}
/* localdecomp:end func_L03_00330438 */

/* localdecomp:start func_L03_00330530 */
/* localdecomp:start func_L03_00330530 */
extern void font_set_window_forward(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void text_box_draw(u16 *, long, char *, s32, unsigned long, f32, f32);
extern void draw_rounded_box(s32, s32, s32, s32, s32, s32);
extern void hud_box_frame_draw(s32, s32, f32, f32, f32, f32);
extern u8 challenge_result_text_format[];
extern u8 challenge_result_prize_format[];
extern f32 screen_y_scale;
extern s32 D_L03_001E0B20;
extern s32 screen_center_x;
__asm__(".extern D_001D4BC8, 16");
extern s32 D_L03_001D64E8;

static __inline__ s32 scale_00330530(f32 v) {
    f32 z0 = 0.0f, z1 = 0.0f;
    return (s32)(v * screen_y_scale + 0.5f + (D_L03_001E0B20 == 1 ? z0 : z1));
}

/* Draws the result message box of a finished challenge: the bolt prize, or another text when
   pvars+0x108 is -2 or 0. Draws nothing when it is -1. */
void challenge_draw_result(struct Moby *console) {
    char buf[0x400];
    u16 m[16];
    s32 *pvars = console->pvar;
    s32 prize = pvars[0x108 / 4];
    s32 h, w;

    if (prize == -1) return;
    if (prize == -2) {
        libc_sprintf(buf, challenge_result_text_format, text_get(0x269));
    } else if (prize == 0) {
        libc_sprintf(buf, challenge_result_text_format, text_get(0x58B));
    } else {
        u8 *fmt = challenge_result_prize_format;
        s32 a = text_get(0x269);
        s32 b = text_get(0x125C);
        s32 c = text_get(0x282);
        libc_sprintf(buf, fmt, a, b, pvars[0x108 / 4], c);
    }
    m[12] = 2;
    m[13] = 2;
    font_set_window_forward(m, scale_00330530(256.0f), scale_00330530(384.0f), screen_center_x - 0x90, screen_center_x + 0x90, screen_center_x, 0x140, 0x10, 0x27);
    text_box_draw(m, 0x8066CCFFL, buf, -1, 0x80000000UL, 1.0f, 1.0f);
    w = ((s16)m[6] >> 1) + 8;
    h = ((s16)m[7] >> 1) + 8;
    draw_rounded_box(((s16)m[5]) - h, ((s16)m[5]) + h, ((s16)m[4]) - w, ((s16)m[4]) + w, 0x33, 0x331465B7);
    hud_box_frame_draw(0x33, 0x332299DE, (s16)m[5] - h, (s16)m[5] + h, (s16)m[4] - w, (s16)m[4] + w);
    m[9] &= 0xFFFB;
    text_box_draw(m, 0x8066CCFFL, buf, -1, 0x80000000UL, 1.0f, 1.0f);
    D_L03_001D64E8 = 1;
}
/* localdecomp:end func_L03_00330530 */
/* localdecomp:end func_L03_00330530 */

/* localdecomp:start func_L03_003307D0 */
#include "vu0.h"
extern f32 D_001DD110_sda[2];
__asm__(".extern D_001DD110_sda, 8");
extern long fx_tex0(s32);
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_quad_draw(void *, s32, s32);

/* corner i of the quad: 0 and 1 on the left, 1 and 3 at the top */
static __inline__ s32 left_003307D0(s32 i) { return i < 2; }
static __inline__ s32 top_003307D0(s32 i) { return i & 1; }

/* Draws a large flat four-cornered surface centered on the moby (corners 75 units out along x
   and y): a still layer and then a scrolling one. */
void challenge_draw_scrolling_plane(void *moby_arg) {
    struct Moby *moby = moby_arg;
    ChallengePlaneVars *pvars = moby->pvar;
    vu0_v4 pos;
    ChallengePlaneQuad quad;
    f32 offset[4];
    s32 i;
    s32 j;
    s32 k;
    s32 m;

    for (i = 0; i < 2; i++) {
        pvars->scroll[i] = pvars->scroll[i] + D_001DD110_sda[i] * 1.2f;
        if (pvars->scroll[i] > 1.0f) pvars->scroll[i] = pvars->scroll[i] - 1.0f;
    }
    pos = moby->position;
    quad.tex0 = fx_tex0(pvars->unk_FC + 0x64);
    quad.unk_80 = 0xFF9000000260L;
    quad.unk_88 = 0x800000006AL;
    quad.unk_70 = 0;
    quad.color[3] = (s32)0xFFFF8040;
    quad.color[2] = (s32)0xFFFF8040;
    quad.color[1] = (s32)0xFFFF8040;
    quad.color[0] = (s32)0xFFFF8040;
    for (j = 0; j < 4; j++) {
        if (left_003307D0(j)) quad.uv[j][0] = -7.0f; else quad.uv[j][0] = 7.0f;
        if (top_003307D0(j)) quad.uv[j][1] = -7.0f; else quad.uv[j][1] = 7.0f;
    }
    for (k = 0; k < 4; k++) {
        qzero(offset);
        {
            s32 axis = (u32)(k - 1) < 2;
            f32 sign = left_003307D0(k) ? 1.0f : -1.0f;
            offset[axis] = sign * 75.0f;
        }
        vec_add_ab(&quad.v[k], &pos, offset);
    }
    packet_set_gs_register(0x47, 0x51001);
    fx_quad_draw(&quad, 0, 0);
    quad.tex0 = fx_tex0(pvars->unk_FC + 0x64);
    quad.unk_88 = 0x8000000058L;
    for (m = 0; m < 4; m++) {
        quad.uv[m][0] = pvars->scroll[0] + (left_003307D0(m) ? -6.0f : 6.0f);
        quad.uv[m][1] = pvars->scroll[1] + (top_003307D0(m) ? -6.0f : 6.0f);
    }
    fx_quad_draw(&quad, 0, 0);
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L03_003307D0 */

/* localdecomp:start func_L03_00330A58 */
extern void challenge_draw_beam_set(void *p, s32 n, f32 a, f32 b);

/* Draw callback for the section-opening effect: draws both beam sets, growing with the effect
   timer and fading during its second half. */
void challenge_draw_opening_fx(struct Moby *console) {
    ChallengeOpeningFxVars *pvars;
    f32 radius;
    f32 alpha;
    f32 t;

    pvars = console->pvar;
    if (1.0f < pvars->unk_F8) {
        radius = 6.0f;
    } else {
        radius = pvars->unk_F8 * 6.0f;
    }
    t = 2.0f - pvars->unk_F8;
    if (1.0f < t) {
        alpha = 1.0f;
    } else {
        alpha = t;
    }
    challenge_draw_beam_set(console, 0, radius, alpha);
    challenge_draw_beam_set(console, 1, radius, alpha);
}
/* localdecomp:end func_L03_00330A58 */

/* localdecomp:start func_L03_00330B18 */
typedef struct ChallengeBeamVars {
    /* 0x00 */ u8 pad00[0xF7];
    /* 0xF7 */ u8 unk_F7;
    /* 0xF8 */ u8 padF8[5];
    /* 0xFD */ u8 unk_FD;
} ChallengeBeamVars;
typedef struct ChallengeBeamQuad {
    /* 0x00 */ u8 pad[0x40];
    /* 0x40 */ s32 color;
    /* 0x44 */ s32 color2;
    /* 0x48 */ s32 c2;
    /* 0x4C */ s32 c3;
    /* 0x50 */ s32 z0;
    /* 0x54 */ s32 z1;
    /* 0x58 */ s32 z2;
    /* 0x5C */ f32 g0;
    /* 0x60 */ f32 g1;
    /* 0x64 */ s32 z3;
    /* 0x68 */ f32 g2;
    /* 0x6C */ f32 g3;
} ChallengeBeamQuad;
extern void fx_quad_setup(void *, s32, s32, s32);
extern void challenge_draw_beam_arch_00330B18(void *a, void *b, s32 n, f32 x, f32 y, f32 z, f32 w);
/* Draws one beam set (n is 0 or 1) over the sections that have just opened. */
void challenge_draw_beam_set(void *console, s32 n, f32 radius, f32 alpha) {
    struct Moby *console_obj = console;
    ChallengeBeamVars *pvars = console_obj->pvar;
    ChallengeBeamQuad quad;
    char buf[32];
    s32 color;
    f32 from, to;
    fx_quad_setup(&quad, pvars->unk_FD + 100, 1, 128);
    color = ((s32)(alpha * 64.0f) << 24) | 0xFF2020;
    quad.color2 = color; quad.color = color;
    quad.c3 = 0xFF2020; quad.c2 = 0xFF2020;
    quad.z0 = 0; quad.z1 = 0; quad.z2 = 0;
    quad.g0 = 1.0f; quad.g1 = 1.0f; quad.z3 = 0; quad.g2 = 1.0f; quad.g3 = 1.0f;
    if (pvars->unk_F7 & 0x10) {
        from = 10.5f; if ((pvars->unk_F7 >> n) & 1) from = 22.83f;
        to = -10.5f; if ((pvars->unk_F7 >> (n + 2)) & 1) to = -22.83f;
        challenge_draw_beam_arch_00330B18(console_obj, &quad, n, radius, alpha, from, to);
    } else {
        if ((pvars->unk_F7 >> n) & 1) challenge_draw_beam_arch_00330B18(console_obj, &quad, n, radius, alpha, 10.5f, 22.83f);
        if ((pvars->unk_F7 >> (n + 2)) & 1) challenge_draw_beam_arch_00330B18(console_obj, &quad, n, radius, alpha, -10.5f, -22.83f);
    }
}
/* localdecomp:end func_L03_00330B18 */

/* localdecomp:start func_L03_00330CD0 */
typedef struct ChallengeBeamEnds {
    /* 0x00 */ f32 a[4];
    /* 0x10 */ f32 b[4];
} ChallengeBeamEnds;
extern void challenge_draw_beam_quad(void *a, s32 i, f32 b, f32 c);
extern f32 angle_sub(f32, f32);
/* Places a beam's two end points at offsets c and d along axis i from the source position and
   draws the arch at angle b times a quarter turn, plus its mirror image while b is not 1. */
void challenge_draw_beam_arch(vu0_q *source, ChallengeBeamEnds *quad, s32 axis, f32 radius, f32 progress, f32 from, f32 to) {
    f32 angle = progress * 1.5707964f;
    *(vu0_q *)quad->a = source[1];
    quad->a[axis] += from;
    *(vu0_q *)quad->b = source[1];
    quad->b[axis] += to;
    challenge_draw_beam_quad(quad, axis, radius, angle);
    if (progress != 1.0f) {
        challenge_draw_beam_quad(quad, axis, radius, angle_sub(3.1415927f, angle));
    }
}
/* localdecomp:end func_L03_00330CD0 */

/* localdecomp:start func_L03_00330DC0 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ f32 f[4];
} __attribute__((aligned(16))) V_00330DC0;
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_set_length(void *, void *, f32);
/* Draws a beam quad twice, with its two edges offset from the end points by a vector at angle c
   around the beam axis: first at radius b, then 0.66 of it. */
void challenge_draw_beam_quad(void *quad, s32 axis, f32 radius, f32 angle) {
    V_00330DC0 offset;
    f32 k;
    f32 *q = &offset.f[1 - axis];
    qzero(&offset);
    k = radius * 0.66f;
    *q = fast_cos(angle);
    offset.f[2] = fast_sin(angle);
    vec_set_length(&offset, &offset, radius);
    vec_add_ba((u8 *)quad + 0x20, quad, &offset);
    vec_add_ba((u8 *)quad + 0x30, (u8 *)quad + 0x10, &offset);
    fx_quad_draw(quad, 0, 0);
    vec_set_length(&offset, &offset, k);
    vec_add_ba((u8 *)quad + 0x20, quad, &offset);
    vec_add_ba((u8 *)quad + 0x30, (u8 *)quad + 0x10, &offset);
    fx_quad_draw(quad, 0, 0);
}
/* localdecomp:end func_L03_00330DC0 */

/* localdecomp:start func_L03_00330EC8 */
#include "vu0.h"
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern void dir_from_angles(void *, f32, f32, f32);
extern void particle_spawn_moving_ray(void *, void *, s32, f32, f32, f32, f32, s32, s32, s32, s32);

/* 0 or 1 at random */
static __inline__ s32 coin_00330EC8(void) {
    return rand_below(2);
}

/* 1 or -1: the sign sg, or a random one when sg is -1 */
static __inline__ s32 rsign_00330EC8(s32 sg) {
    s32 s;

    if (sg == -1 ? coin_00330EC8() : sg) {
        s = 1;
    } else {
        s = -1;
    }
    return s;
}

/* the axis ax, or a random one (x or y) when ax is -1 */
static __inline__ s32 pick_00330EC8(s32 ax) {
    s32 k;

    if (ax == -1) {
        k = coin_00330EC8();
    } else {
        k = ax;
    }
    return k;
}

/* a random length between lo and hi, with sign s */
static __inline__ f32 rand_len_00330EC8(f32 lo, f32 hi, s32 s) {
    f32 d = rand_range(lo, hi);

    return d * (f32)s;
}

/* Throws random sparks along the sections that have just opened: four per door section and eight
   for the ring, fewer in height as the effect ends. */
void challenge_opening_sparks(void *console) {
    struct Moby *moby = console;
    ChallengeSparkVars *pvars = moby->pvar;
    vu0_v4 offset;
    f32 t;
    f32 spread;
    f32 lo;
    f32 hi;
    s32 section;
    s32 spark;
    s32 n;
    s32 axis;
    s32 side;

    t = 2.0f - pvars->unk_F8;
    if (1.0f < t) {
        spread = 1.0f;
    } else {
        spread = t;
    }
    for (section = 0; section < 5; section++) {
        n = 4;
        if (!((pvars->unk_F7 >> section) & 1)) continue;
        if (section == 4) {
            n = 8;
            lo = 0.0f;
            hi = 10.5f;
            axis = -1;
            side = -1;
        } else {
            lo = 10.5f;
            hi = 22.83f;
            axis = section % 2;
            side = 1 - section / 2;
        }
        for (spark = 0; spark < n; spark++) {
            f32 *q;

            {
                s32 k = pick_00330EC8(axis);
                s32 s = rsign_00330EC8(side);

                qzero(&offset);
                q = &(&offset.x)[k];
                *q = rand_len_00330EC8(lo, hi, s);
            }
            {
                vu0_v4 w;

                vec_add_ab(&w, &moby->position, &offset);
                {
                    vu0_v4 u;

                    {
                        f32 r = rand_angle();

                        dir_from_angles(&u, 0.40000004f, r, rand_range(1.0f, spread) * 1.5707964f);
                    }
                    particle_spawn_moving_ray(&w, &u, 0x11, 0.08f, 2.0f, 1.5f, 1.0f, 0x80FF2020, 0x80404040, 10, 0);
                }
            }
        }
    }
}
/* localdecomp:end func_L03_00330EC8 */
