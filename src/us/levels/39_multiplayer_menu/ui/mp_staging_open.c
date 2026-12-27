#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/mp_widgets.h"

/* NTSC-U version of `mp_staging_open`. Constants changed from PAL to NTSC-U: 500 -> 600. */
/* localdecomp:start func_L39_006BE420 */
typedef struct StagingScreen {
    u8 pad0[0x110];
    struct MpWidget *unk_110;
    struct MpWidget *unk_114;
    struct MpWidget *unk_118;
    u8 pad11C[0x120 - 0x11C];
    struct MpWidget *unk_120;
    u8 pad124[0x12C - 0x124];
    struct MpWidget *unk_12C;
    struct MpWidget *unk_130;
    u8 pad134[0x138 - 0x134];
    struct MpWidget *unk_138;
    struct MpWidget *unk_13C;
    struct MpWidget *unk_140;
    struct MpWidget *unk_144;
    struct MpWidget *unk_148;
    struct MpWidget *grid[10][8];
    u8 pad28C[0x2A8 - 0x28C];
    u8 unk_2A8;
    u8 pad2A9[0x2B5 - 0x2A9];
    u8 unk_2B5;
    u8 unk_2B6;
    u8 pad2B7;
    s32 unk_2B8;
    u8 pad2BC[0x2C4 - 0x2BC];
    s32 unk_2C4;
    u8 unk_2C8;
    u8 unk_2C9;
    u8 pad2CA[0x2F8 - 0x2CA];
    s32 max_players;
    s32 unk_2FC;
} StagingScreen;

extern f32 mp_staging_name_text_offset_us;
extern f32 mp_staging_column_title_offset_us;
extern f32 mp_staging_header_left_offset_us;
extern f32 mp_staging_header_right_offset_us;
extern f32 mp_staging_header_end_offset_us;
extern u8 mp_staging_mode_initial_text_us[];
extern struct MpNetworkState mp_network_state_us;
extern void **mp_lobby_context_us;
extern void net_reset_player_slots_us(void);
extern void mp_menu_slot_push(s32);
extern void mp_menu_frame_reset(s32);
extern s32 text_get_us(s32);
extern s32 colour_lerp_us(s32, s32, f32);
extern void mp_menu_set_title(void *, s32);
extern void mp_menu_set_footer_left(void *, s32);
extern void mp_menu_set_footer_right(void *, s32);
extern void mp_menu_footer_centre_set(void *, s32, u32, f32, f32);
extern void mp_menu_scroll_arrow_set(void *, s32, f32, f32, f32, f32, u32);
extern void mp_menu_row_bars_set(void *, s32, s32, u32, f32, f32, f32, f32);
extern void mp_menu_enter(void *);
extern void mp_panel_set_float(void *, f32);
extern s32 mp_staging_local_player_us(void *, s32, s32 *);
extern void mp_local_profile_reapply(s32);
extern void mp_staging_update_actions_us(void *);
extern void mp_staging_refresh_match_us(void *);
extern void mp_staging_fill_rows_us(void *);
extern s32 mp_clan_request_members_us(void *);
extern s32 mp_buddies_request_us(u8 *);
extern void music_play_random_mp(s32, s32, s32);

/* Builds a multiplayer menu screen: sets texts and panel rectangles, hides and styles the widgets
 * in an 8-column grid and the side widgets, sets state fields (counter 600), then runs
 * `mp_staging_update_actions_us`, `mp_staging_refresh_match_us` and `mp_staging_fill_rows_us` and a sound. */
void mp_staging_open_us(StagingScreen *self)
{
    s32 i;
    s32 j;
    s32 tmp;
    struct MpWidget **g;

    net_reset_player_slots_us();
    mp_menu_slot_push(0x410000);
    mp_menu_frame_reset(0);
    mp_menu_set_title(self, text_get_us(0xFF4));
    mp_menu_set_footer_left(self, text_get_us(0x124));
    mp_menu_footer_centre_set(self, text_get_us(0x1102), 0x706EC8FF, 1.0f, 1.0f);
    mp_menu_set_footer_right(self, text_get_us(0xCD5));
    mp_menu_scroll_arrow_set(self, 0, 0.5f, 0.163f, 0.825f, 0.05f, 0x332299DE);
    mp_menu_scroll_arrow_set(self, 1, 0.287f, 0.248f, 0.4f, 0.104f, 0x332299DE);
    mp_menu_scroll_arrow_set(self, 2, 0.287f, 0.366f, 0.4f, 0.118f, 0x332299DE);
    mp_menu_scroll_arrow_set(self, 3, 0.704f, 0.31f, 0.42f, 0.23f, 0x332299DE);
    mp_menu_scroll_arrow_set(self, 4, 0.5f, 0.648f, 0.825f, 0.432f, 0x332299DE);
    mp_menu_row_bars_set(self, 0, 1, 0x332299DE, 0.287f, 0.365f, 0.048999995f, 0.38f);
    mp_menu_enter(self);

    g = self->grid[9];
    for (i = 0; i < 8; i++) {
        g[-72]->vtable->on_state_change(g[-72], 0, 0);
        g[-64]->vtable->on_state_change(g[-64], 0, 0);
        g[-56]->vtable->on_state_change(g[-56], 0, 0);
        g[-48]->vtable->on_state_change(g[-48], 0, 0);
        g[-40]->vtable->on_state_change(g[-40], 0, 0);
        g[-32]->vtable->on_state_change(g[-32], 0, 0);
        g[-16]->vtable->on_state_change(g[-16], 0, 0);
        g[-24]->vtable->on_state_change(g[-24], 0, 0);
        g[-8]->vtable->on_state_change(g[-8], 0, 0);
        g[0]->vtable->on_state_change(g[0], 0, 0);
        g[-72]->vtable->set_anchor(g[-72], 1, 3);
        g[-8]->vtable->set_anchor(g[-8], 3, 3);
        g[-72]->vtable->set_shrink_to_fit(g[-72], 1, mp_staging_name_text_offset_us, 0.0f);
        g[-8]->vtable->set_shrink_to_fit(g[-8], 1, mp_staging_header_right_offset_us, 0.0f);
        g[-72]->vtable->set_font_mode(g[-72], 1);
        g[-8]->vtable->set_font_mode(g[-8], 1);
        g[0]->vtable->set_colour(g[0], colour_lerp_us(0x8066CCFF, 0x8000FF00, 0.5f));
        g++;
    }
    self->unk_144->vtable->on_state_change(self->unk_144, 0, 0);
    self->unk_148->vtable->on_state_change(self->unk_148, 0, 0);
    self->unk_110->vtable->on_state_change(self->unk_110, 1, 0);
    self->unk_114->vtable->on_state_change(self->unk_114, 1, 0);
    self->unk_114->vtable->set_font_mode(self->unk_114, 1);
    self->unk_118->vtable->on_state_change(self->unk_118, 1, 0);
    self->unk_118->vtable->set_font_mode(self->unk_118, 1);
    self->unk_118->vtable->set_name(self->unk_118, mp_staging_mode_initial_text_us);
    self->unk_120->vtable->set_name(self->unk_120, (void *)text_get_us(0xFF9));
    self->unk_120->vtable->set_font_mode(self->unk_120, 0);
    mp_panel_set_float(self->unk_144, -1.5707964f);
    mp_panel_set_float(self->unk_148, -1.5707964f);
    self->unk_12C->vtable->set_anchor(self->unk_12C, 1, 3);
    self->unk_12C->vtable->on_state_change(self->unk_12C, 1, 0);
    self->unk_12C->vtable->set_font_mode(self->unk_12C, 1);
    self->unk_12C->vtable->set_shrink_to_fit(self->unk_12C, 1, mp_staging_name_text_offset_us, 0.0f);
    self->unk_130->vtable->on_state_change(self->unk_130, 1, 0);
    self->unk_130->vtable->set_font_mode(self->unk_130, 1);
    self->unk_130->vtable->set_shrink_to_fit(self->unk_130, 1, mp_staging_column_title_offset_us * 5.0f, 0.0f);
    self->unk_138->vtable->on_state_change(self->unk_138, 1, 0);
    self->unk_138->vtable->set_font_mode(self->unk_138, 1);
    self->unk_138->vtable->set_shrink_to_fit(self->unk_138, 1, mp_staging_header_left_offset_us, 0.0f);
    self->unk_13C->vtable->on_state_change(self->unk_13C, 1, 0);
    self->unk_13C->vtable->set_font_mode(self->unk_13C, 1);
    self->unk_13C->vtable->set_shrink_to_fit(self->unk_13C, 1, mp_staging_header_right_offset_us, 0.0f);
    self->unk_140->vtable->on_state_change(self->unk_140, 1, 0);
    self->unk_140->vtable->set_font_mode(self->unk_140, 1);
    self->unk_140->vtable->set_shrink_to_fit(self->unk_140, 1, mp_staging_header_end_offset_us, 0.0f);

    self->unk_2B6 = 1;
    self->unk_2B5 = 1;
    self->unk_2B8 = 0;
    self->unk_2A8 = 0;
    self->max_players = mp_network_state_us.max_players;
    self->unk_2C8 = 0;
    self->unk_2C9 = 0;
    self->unk_2C4 = 600;
    self->unk_2FC = 1;

    for (j = 0; j < 8; j++) {
        if (mp_staging_local_player_us(self, j, &tmp)) {
            mp_local_profile_reapply(tmp);
        }
    }
    mp_staging_update_actions_us(self);
    mp_staging_refresh_match_us(self);
    mp_staging_fill_rows_us(self);
    if (*(s32 *)mp_lobby_context_us[0xE] >= 0) {
        mp_clan_request_members_us(mp_lobby_context_us[0xE]);
    }
    mp_buddies_request_us(mp_lobby_context_us[0xD]);
    music_play_random_mp(1, 1, 0x400);
}
/* localdecomp:end func_L39_006BE420 */
