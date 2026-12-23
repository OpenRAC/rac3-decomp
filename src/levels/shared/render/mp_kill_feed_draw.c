#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/render/mp_kill_feed_draw.h"

/* localdecomp:start func_L39_0066FC08 */
typedef struct { s32 a, b, c, d, e; } S_0066FC08_E;
typedef struct { char pad[0x1AC]; S_0066FC08_E e[3]; } S_0066FC08_G;

extern s32 hud_gui_update_blocked_mp;
extern s32 *mp_local_player_count;
extern s32 font_index_mp;
extern S_0066FC08_G mp_score_table;
extern s32 mp_kill_feed_kinds[];
extern u8 *mp_match_settings_ptr;
extern u8 mp_kill_message_format[];
__asm__(".extern D_L39_002463C8, 8");
__asm__(".extern D_L39_00246408, 8");
extern s32 mp_kill_verb_text_ids[2];
extern s32 mp_kill_source_name_text_ids[2];
extern void font_select(s32);
extern void font_textures_invalidate(void);
extern void packet_set_gs_register(s32, unsigned long);
extern u8 *text_get(s32);
extern s32 mp_sprintf(u8 *, u8 *, ...);
extern s32 mp_strlen(void *);
extern void font_print_scaled_no_shadow(unsigned long, u8 *, f32, f32, s32, f32);
extern s32 kill_source_index(s32);

/* Draws the kill messages (killer, verb and victim) that are due, two lines when three or more
   share the screen and three otherwise. Returns 0. */
s32 mp_kill_feed_draw(void) {
    u8 text[0x200];
    s32 y, line_height, saved_context, i, source_index, killer, victim;
    f32 scale, fy;
    if (hud_gui_update_blocked_mp == 0) {
        y = 0x186;
        scale = 1.0f;
        line_height = 15;
        switch (*mp_local_player_count) {
        case 1: y = 0x168; break;
        case 2: y = 0xA2; scale = 0.68f; line_height = 12; break;
        case 3:
        case 4: y = 0xB8; scale = 0.6f; line_height = 8; break;
        }
        saved_context = font_index_mp;
        if (*mp_local_player_count >= 2) font_select(1);
        for (i = 0; i < (*mp_local_player_count >= 3 ? 2 : 3); i++) {
            if (mp_score_table.e[i].e > 0) continue;
            if (mp_score_table.e[i].d == 0) continue;
            victim = mp_score_table.e[i].b;
            killer = mp_score_table.e[i].a;
            if (victim >= 0 && killer >= 0) {
                fy = (f32)y;
                y += line_height;
                mp_sprintf(text, mp_kill_message_format, mp_match_settings_ptr + killer * 16, text_get(mp_kill_verb_text_ids[mp_kill_feed_kinds[i * 5]]), mp_match_settings_ptr + victim * 16);
                font_print_scaled_no_shadow((s32)0x90FFFFFF, text, 15.0f, fy, mp_strlen(text), scale);
            } else if (killer < -1) {
                u8 *source_name;
                source_index = kill_source_index(killer);
                if (source_index < 0) return 0;
                fy = (f32)y;
                y += line_height;
                source_name = text_get(mp_kill_source_name_text_ids[source_index]);
                mp_sprintf(text, mp_kill_message_format, source_name, text_get(mp_kill_verb_text_ids[mp_kill_feed_kinds[i * 5]]), mp_match_settings_ptr + victim * 16);
                font_print_scaled_no_shadow((s32)0x90FFFFFF, text, 15.0f, fy, mp_strlen(text), scale);
            }
        }
        font_select(saved_context);
        font_textures_invalidate();
        packet_set_gs_register(0x47, 0x5340B);
    }
    return 0;
}
/* localdecomp:end func_L39_0066FC08 */

/* localdecomp:start func_L39_0066FF08 */
typedef struct { char pad[0x1A8]; s32 f1A8; } MpMatchResultView;

extern s32 hud_gui_update_blocked_mp;
extern MpMatchResultView mp_match_result;
extern s32 D_L39_00352B2C[];
extern u8 D_L39_00246428_0066FF08[];
extern s32 *mp_local_player_count;
extern s32 font_index_mp;
extern s32 mp_last_local_player_index;
typedef struct { s32 w; s32 h; } MpScreenSize;
extern MpScreenSize screen_width_l39;
extern void font_select(s32);
extern u8 *text_get(s32);
extern char *mp_team_name_get(s32);
extern s32 mp_sprintf(u8 *, u8 *, ...);
extern void font_string_width_unscaled(void);
extern void draw_rounded_box(s32, s32, s32, s32, s32, s32);
extern void hud_box_frame_draw(s32, s32, f32, f32, f32, f32);
extern void font_draw_string(f32, f32, unsigned long, char *, s32, f32, f32, s32, s32, unsigned long, f32, f32);

/* a text draw at scale 1.0 with a shadow offset */
static __inline__ void text_0066FF08(f32 x, f32 y, unsigned long color, char *text, f32 shadow) {
    font_draw_string(x, y, color, text, -1, 1.0f, 1.0f, 1, 1, 0x80000000UL, shadow, shadow);
}

/* Draws the end of match banner: the winning team, or a general message when there is no winner
   or the match ended on time. Returns 0. */
s32 mp_match_result_banner_draw(void) {
    char text[0x40];
    u32 color;
    s32 saved_context, width;
    if (hud_gui_update_blocked_mp != 0) {
        return 0;
    }
    color = 0x8066CCFF;
    if (mp_match_result.f1A8 != -1 && D_L39_00352B2C[0] != 1) {
        mp_sprintf((u8 *)text, text_get(0x1B9F), mp_team_name_get(mp_match_result.f1A8));
    } else {
        mp_sprintf((u8 *)text, D_L39_00246428_0066FF08, text_get(0x185E));
    }
    saved_context = font_index_mp;
    if (*mp_local_player_count >= 2) font_select(1);
    width = ((s32 (*)(char *, s32))font_string_width_unscaled)(text, -1) + 10;
    if (mp_last_local_player_index == 0) {
        s32 hw = width / 2;
        f32 shadow;
        draw_rounded_box(screen_width_l39.h / 2 - 0x78, screen_width_l39.h / 2 - 0x64, screen_width_l39.w / 2 - hw, screen_width_l39.w / 2 + hw, 0x33, 0x331465B7);
        hud_box_frame_draw(0x33, 0x332299DE, (f32)(screen_width_l39.h / 2 - 0x78), (f32)(screen_width_l39.h / 2 - 0x64), (f32)(screen_width_l39.w / 2 - hw), (f32)(screen_width_l39.w / 2 + hw));
        shadow = 2.0f;
        text_0066FF08((f32)(screen_width_l39.w / 2), (f32)(screen_width_l39.h / 2 - 0x76), color, text, shadow);
    } else {
        s32 hw = width / 2;
        f32 shadow;
        draw_rounded_box(screen_width_l39.h / 2 - 0x3C, screen_width_l39.h / 2 - 0x28, screen_width_l39.w / 2 - hw, screen_width_l39.w / 2 + hw, 0x33, 0x331465B7);
        hud_box_frame_draw(0x33, 0x332299DE, (f32)(screen_width_l39.h / 2 - 0x3C), (f32)(screen_width_l39.h / 2 - 0x28), (f32)(screen_width_l39.w / 2 - hw), (f32)(screen_width_l39.w / 2 + hw));
        shadow = 2.0f;
        text_0066FF08((f32)(screen_width_l39.w / 2), (f32)(screen_width_l39.h / 2 - 0x3A), color, text, shadow);
    }
    font_select(saved_context);
    return 0;
}
/* localdecomp:end func_L39_0066FF08 */
