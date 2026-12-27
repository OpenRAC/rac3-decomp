#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/mp_match.h"

extern f32 D_001DD5F4_sda;
extern f32 D_001DD5F8_sda;
extern f32 D_001DD5FC_sda;
extern f32 D_001DD600_sda;
extern f32 D_001DD604_sda;
extern f32 D_001DD608_sda;
extern f32 D_001DD60C_sda_006ADA98;
extern f32 D_001DD610_sda_006ADA98;
extern f32 D_001DD614_sda_006ADA98;
extern f32 D_001DD618_sda_006ADA98;
extern f32 D_001DD61C_sda_006ADA98;
extern f32 D_001DD620_sda_006ADA98;
extern f32 D_001DD624_sda_006ADA98;
extern f32 D_001DD628_sda;
extern f32 D_001DD62C_sda_006ADA98;
extern f32 D_001DD630_sda_006ADA98;
extern f32 D_001DD634_sda_006ADA98;
extern f32 D_001DD638_sda_006ADA98;
extern f32 D_001DD63C_sda_006ADA98;
extern f32 D_001DD640_sda_006ADA98;
extern f32 D_001DD644_sda_006ADA98;
extern f32 D_001DD648_sda_006ADA98;
extern f32 D_001DD64C_sda_006ADA98;
extern f32 D_001DD650_sda_006ADA98;
extern f32 D_001DD654_sda_006ADA98;
extern f32 D_001DD658_sda_006ADA98;
extern f32 D_001DD65C_sda_006ADA98;
extern f32 D_001DD660_sda_006ADA98;
extern f32 D_001DD664_sda_006ADA98;
extern f32 D_001DD668_sda_006ADA98;
extern s32 *mp_local_player_count_us;
extern void mp_menu_overlay_arrow_set(s32, s32, f32, f32, f32, f32, f32);

/* localdecomp:start func_L39_006ADA98 */
extern f32 D_001DD578_sda;
extern f32 D_001DD57C_sda;
extern f32 D_001DD580_sda;
extern f32 D_001DD584_sda_006ADA98;
extern f32 D_001DD588_sda_006ADA98;
extern f32 D_001DD5D4_sda;
extern f32 D_001DD5D8_sda_006ADA98;
extern f32 D_001DD5DC_sda;
extern f32 D_001DD5E0_sda;
extern f32 D_001DD5E4_sda;
extern f32 D_001DD5E8_sda;
__asm__(".extern D_L39_002412A0, 16");
extern struct MpMatchSettings *mp_match_settings_ptr_us;
__asm__(".extern D_L39_002417C0, 16");
extern void mp_menu_row_text_set(void *, s32, s32, f32, f32, f32, f32);
extern void mp_menu_row_bars_set(void *, s32, s32, f32, f32, f32, f32, u32);
extern void mp_menu_elements_free(void);
extern s32 net_connect_target_us(s32);
extern s32 net_join_session_us(void);
extern void level_request_mp_us(s32, s32);
extern s32 mp_menu_input(void *, s32);
extern void mp_menu_highlight_set(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);

extern struct MpNetworkState mp_network_state_us;

typedef struct SplitSetupWidget5 {
    u8 pad[0x60];
    void **vt;
} SplitSetupWidget5;

typedef struct SplitSetupTeamItemsData {
    u8 pad[0x11C];
    SplitSetupWidget5 *a[4];
    SplitSetupWidget5 *b[4];
} SplitSetupTeamItemsData;

typedef struct SplitSetupScreen {
    u8 pad[0x110];
    SplitSetupWidget5 *unk_110[(0x290 - 0x110) / 4];
    s32 unk_290;
} SplitSetupScreen;

/* Copy the team and skin selections to the match slots on Start and launch the local map. Return
   1 for a handled event, 0 otherwise. */
s32 mp_split_setup_input_us(SplitSetupScreen *self, s32 level) {
    f32 pos[2];
    SplitSetupWidget5 *o;
    s32 i;
    SplitSetupTeamItemsData *me = (SplitSetupTeamItemsData *)self;

    if (*mp_local_player_count_us < 3) {
    mp_menu_overlay_arrow_set(0, 0x332299DE, D_001DD5F4_sda, D_001DD5F8_sda, D_001DD5FC_sda, D_001DD600_sda, D_001DD604_sda);
    mp_menu_overlay_arrow_set(1, 0x332299DE, D_001DD608_sda, D_001DD60C_sda_006ADA98, D_001DD610_sda_006ADA98, D_001DD614_sda_006ADA98, D_001DD618_sda_006ADA98);
    } else {
    mp_menu_overlay_arrow_set(0, 0x332299DE, D_001DD61C_sda_006ADA98, D_001DD620_sda_006ADA98, D_001DD624_sda_006ADA98, D_001DD628_sda, D_001DD62C_sda_006ADA98);
    mp_menu_overlay_arrow_set(1, 0x332299DE, D_001DD630_sda_006ADA98, D_001DD634_sda_006ADA98, D_001DD638_sda_006ADA98, D_001DD63C_sda_006ADA98, D_001DD640_sda_006ADA98);
    mp_menu_overlay_arrow_set(2, 0x332299DE, D_001DD644_sda_006ADA98, D_001DD648_sda_006ADA98, D_001DD64C_sda_006ADA98, D_001DD650_sda_006ADA98, D_001DD654_sda_006ADA98);
    mp_menu_overlay_arrow_set(3, 0x332299DE, D_001DD658_sda_006ADA98, D_001DD65C_sda_006ADA98, D_001DD660_sda_006ADA98, D_001DD664_sda_006ADA98, D_001DD668_sda_006ADA98);
    }
    mp_menu_row_text_set(self, 2, 0x331465B7, D_001DD578_sda, D_001DD57C_sda, D_001DD580_sda, D_001DD584_sda_006ADA98);
    mp_menu_row_bars_set(self, 0, 1, D_001DD578_sda, D_001DD588_sda_006ADA98, 0.0f, D_001DD584_sda_006ADA98, 0x332299DE);
    if (level == 7 && self->unk_290 == 2) {
        o = (SplitSetupWidget5 *)self;
        ((void (*)(void *))o->vt[0xF0 / 4])(self);
        mp_menu_elements_free();
        mp_network_state_us.offline = 1;
        mp_network_state_us.game_type = 1;
        mp_network_state_us.clients[0] = 0;
        mp_network_state_us.slot_by_client[0] = 0;
        mp_network_state_us.client_count = 1;
        net_connect_target_us(0);
        net_join_session_us();
        for (i = 0; i < *mp_local_player_count_us; i++) {
            o = me->b[i];
            mp_match_settings_ptr_us->skins[i] = ((s32 (*)(void *))o->vt[0x8C / 4])(o);
            o = me->a[i];
            mp_match_settings_ptr_us->teams[i] = ((s32 (*)(void *))o->vt[0x8C / 4])(o);
        }
        level = mp_network_state_us.level;
        if (*mp_local_player_count_us >= 2 && level <= 0x2D) {
            level += 10;
        }
        level_request_mp_us(level, 0);
        return 1;
    }
    if (mp_menu_input(self, level) == 1) {
        return 1;
    }
    o = self->unk_110[self->unk_290];
    ((void (*)(void *, f32 *, f32 *))o->vt[0x30 / 4])(o, &pos[0], &pos[1]);
    mp_menu_highlight_set(self, 0, 3, 3, D_001DD5D4_sda + pos[0], D_001DD5D8_sda_006ADA98 + pos[1], D_001DD5DC_sda, D_001DD5E0_sda, D_001DD5E4_sda, D_001DD5E8_sda);
    return 0;
}
/* localdecomp:end func_L39_006ADA98 */
