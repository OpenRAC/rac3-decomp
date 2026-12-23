#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006C0F38 (src/levels/39_multiplayer_menu/L39_006C0F38.c): 500 -> 600 */
/* localdecomp:start func_L39_006BE420 */
typedef struct StagingWidgetMethods StagingWidgetMethods;
typedef struct StagingWidget {
    u8 pad[0x60];
    StagingWidgetMethods *vt;
} StagingWidget;
struct StagingWidgetMethods {
    u8 pad0[0x1C];
    void (*f1C)(StagingWidget *, s32, s32);
    u8 pad20[0x24 - 0x20];
    void (*f24)(StagingWidget *, void *);
    u8 pad28[0x40 - 0x28];
    void (*f40)(StagingWidget *, s32);
    void (*f44)(StagingWidget *, s32, f32, f32);
    void (*f48)(StagingWidget *, s32, s32);
    u8 pad4C[0x50 - 0x4C];
    void (*f50)(StagingWidget *, s32);
};
typedef struct StagingScreen {
    u8 pad0[0x110];
    StagingWidget *w110;
    StagingWidget *w114;
    StagingWidget *w118;
    u8 pad11C[0x120 - 0x11C];
    StagingWidget *w120;
    u8 pad124[0x12C - 0x124];
    StagingWidget *w12C;
    StagingWidget *w130;
    u8 pad134[0x138 - 0x134];
    StagingWidget *w138;
    StagingWidget *w13C;
    StagingWidget *w140;
    StagingWidget *w144;
    StagingWidget *w148;
    StagingWidget *grid[10][8];
    u8 pad28C[0x2A8 - 0x28C];
    u8 b2A8;
    u8 pad2A9[0x2B5 - 0x2A9];
    u8 b2B5;
    u8 b2B6;
    u8 pad2B7;
    s32 s2B8;
    u8 pad2BC[0x2C4 - 0x2BC];
    s32 s2C4;
    u8 b2C8;
    u8 b2C9;
    u8 pad2CA[0x2F8 - 0x2CA];
    s32 s2F8;
    s32 s2FC;
} StagingScreen;

extern f32 mp_staging_name_text_offset_us;
extern f32 mp_staging_column_title_offset_us;
extern f32 mp_staging_header_left_offset_us;
extern f32 mp_staging_header_right_offset_us;
extern f32 mp_staging_header_end_offset_us;
extern u8 mp_staging_mode_initial_text_us[];
typedef struct StagingOptionData {
    u8 pad[0x134];
    s32 f134;
} StagingOptionData;
extern StagingOptionData mp_network_state_us;
extern void **mp_lobby_context_us;
extern void func_00199218(void);
extern void mp_menu_slot_push(s32);
extern void mp_menu_frame_reset(s32);
extern s32 func_0037DF98(s32);
extern s32 func_003894A0(s32, s32, f32);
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
    StagingWidget **g;

    func_00199218();
    mp_menu_slot_push(0x410000);
    mp_menu_frame_reset(0);
    mp_menu_set_title(self, func_0037DF98(0xFF4));
    mp_menu_set_footer_left(self, func_0037DF98(0x124));
    mp_menu_footer_centre_set(self, func_0037DF98(0x1102), 0x706EC8FF, 1.0f, 1.0f);
    mp_menu_set_footer_right(self, func_0037DF98(0xCD5));
    mp_menu_scroll_arrow_set(self, 0, 0.5f, 0.163f, 0.825f, 0.05f, 0x332299DE);
    mp_menu_scroll_arrow_set(self, 1, 0.287f, 0.248f, 0.4f, 0.104f, 0x332299DE);
    mp_menu_scroll_arrow_set(self, 2, 0.287f, 0.366f, 0.4f, 0.118f, 0x332299DE);
    mp_menu_scroll_arrow_set(self, 3, 0.704f, 0.31f, 0.42f, 0.23f, 0x332299DE);
    mp_menu_scroll_arrow_set(self, 4, 0.5f, 0.648f, 0.825f, 0.432f, 0x332299DE);
    mp_menu_row_bars_set(self, 0, 1, 0x332299DE, 0.287f, 0.365f, 0.048999995f, 0.38f);
    mp_menu_enter(self);

    g = self->grid[9];
    for (i = 0; i < 8; i++) {
        g[-72]->vt->f1C(g[-72], 0, 0);
        g[-64]->vt->f1C(g[-64], 0, 0);
        g[-56]->vt->f1C(g[-56], 0, 0);
        g[-48]->vt->f1C(g[-48], 0, 0);
        g[-40]->vt->f1C(g[-40], 0, 0);
        g[-32]->vt->f1C(g[-32], 0, 0);
        g[-16]->vt->f1C(g[-16], 0, 0);
        g[-24]->vt->f1C(g[-24], 0, 0);
        g[-8]->vt->f1C(g[-8], 0, 0);
        g[0]->vt->f1C(g[0], 0, 0);
        g[-72]->vt->f48(g[-72], 1, 3);
        g[-8]->vt->f48(g[-8], 3, 3);
        g[-72]->vt->f44(g[-72], 1, mp_staging_name_text_offset_us, 0.0f);
        g[-8]->vt->f44(g[-8], 1, mp_staging_header_right_offset_us, 0.0f);
        g[-72]->vt->f40(g[-72], 1);
        g[-8]->vt->f40(g[-8], 1);
        g[0]->vt->f50(g[0], func_003894A0(0x8066CCFF, 0x8000FF00, 0.5f));
        g++;
    }
    self->w144->vt->f1C(self->w144, 0, 0);
    self->w148->vt->f1C(self->w148, 0, 0);
    self->w110->vt->f1C(self->w110, 1, 0);
    self->w114->vt->f1C(self->w114, 1, 0);
    self->w114->vt->f40(self->w114, 1);
    self->w118->vt->f1C(self->w118, 1, 0);
    self->w118->vt->f40(self->w118, 1);
    self->w118->vt->f24(self->w118, mp_staging_mode_initial_text_us);
    self->w120->vt->f24(self->w120, (void *)func_0037DF98(0xFF9));
    self->w120->vt->f40(self->w120, 0);
    mp_panel_set_float(self->w144, -1.5707964f);
    mp_panel_set_float(self->w148, -1.5707964f);
    self->w12C->vt->f48(self->w12C, 1, 3);
    self->w12C->vt->f1C(self->w12C, 1, 0);
    self->w12C->vt->f40(self->w12C, 1);
    self->w12C->vt->f44(self->w12C, 1, mp_staging_name_text_offset_us, 0.0f);
    self->w130->vt->f1C(self->w130, 1, 0);
    self->w130->vt->f40(self->w130, 1);
    self->w130->vt->f44(self->w130, 1, mp_staging_column_title_offset_us * 5.0f, 0.0f);
    self->w138->vt->f1C(self->w138, 1, 0);
    self->w138->vt->f40(self->w138, 1);
    self->w138->vt->f44(self->w138, 1, mp_staging_header_left_offset_us, 0.0f);
    self->w13C->vt->f1C(self->w13C, 1, 0);
    self->w13C->vt->f40(self->w13C, 1);
    self->w13C->vt->f44(self->w13C, 1, mp_staging_header_right_offset_us, 0.0f);
    self->w140->vt->f1C(self->w140, 1, 0);
    self->w140->vt->f40(self->w140, 1);
    self->w140->vt->f44(self->w140, 1, mp_staging_header_end_offset_us, 0.0f);

    self->b2B6 = 1;
    self->b2B5 = 1;
    self->s2B8 = 0;
    self->b2A8 = 0;
    self->s2F8 = mp_network_state_us.f134;
    self->b2C8 = 0;
    self->b2C9 = 0;
    self->s2C4 = 600;
    self->s2FC = 1;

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
