#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_network.h"
#include "structs/hero.h"
#include "structs/network_types.h"

/* localdecomp:start func_L39_006A12A0 */
typedef struct S_006A3AB0_Obj S_006A3AB0_Obj;
typedef struct S_006A3AB0_Vt {
    u8 pad0[0x20];
    void (*unk_20)(S_006A3AB0_Obj *, s32, s32);
    void (*unk_24)(S_006A3AB0_Obj *, void *);
    u8 pad28[0x18];
    void (*unk_40)(S_006A3AB0_Obj *, s32);
    u8 pad44[0x34];
    s32 (*unk_78)(S_006A3AB0_Obj *);
    u8 pad7C[4];
    void (*unk_80)(S_006A3AB0_Obj *, s32);
    void (*unk_84)(S_006A3AB0_Obj *, s32);
    void (*unk_88)(S_006A3AB0_Obj *, s32);
    s32 (*unk_8C)(S_006A3AB0_Obj *);
    u8 pad90[0xC];
    s32 (*unk_9C)(S_006A3AB0_Obj *, f32 *, f32 *);
    void (*unk_A0)(S_006A3AB0_Obj *, f32 *, f32 *);
    u8 padA4[4];
    void (*unk_A8)(S_006A3AB0_Obj *, s32);
    s32 (*unk_AC)(S_006A3AB0_Obj *);
} S_006A3AB0_Vt;
struct S_006A3AB0_Obj {
    /* 0x00 */ u8 pad[0x60];
    /* 0x60 */ S_006A3AB0_Vt *vt;
};
typedef struct S_006A3AB0_Cfg {
    /* 0x00 */ u8 pad[0x30];
    /* 0x30 */ s32 unk_30;
} S_006A3AB0_Cfg;
typedef struct GameInfoScreen {
    u8 pad0[0x110];
    S_006A3AB0_Obj *items[21];
    S_006A3AB0_Obj *unk_164;
    S_006A3AB0_Obj *unk_168;
    S_006A3AB0_Obj *unk_16C;
    u8 pad170[0x290 - 0x170];
    s32 state;
    u8 pad294[0x2A8 - 0x294];
    s32 world_id;
    s32 unk_2AC;
    s32 unk_2B0;
    s32 join_option;
    S_006A3AB0_Cfg *unk_2B8;
    s32 unk_2BC;
    s32 unk_2C0;
    u8 pad2C4[0xC];
    s32 unk_2D0[8];
    u8 pad2F0[0x24];
    s32 state2;
    u8 weapons[8];
    s32 mode;
    s32 minutes;
    s32 kill_limit;
    s32 captures;
    u8 nodes;
    u8 pad331[3];
    s32 style;
    s32 unk_338;
    u8 charge_boots;
    u8 spawn_with_weapons;
    u8 base_defenses;
    u8 unlimited_ammo;
} GameInfoScreen;
typedef struct S_006A3AB0_Ply {
    /* 0x00 */ s32 unk_00;
} S_006A3AB0_Ply;

extern void *text_get_us(s32);
extern void *mp_game_settings_create(void *);
extern s32 mp_game_settings_get(GameInfoSCtx *, s32);
extern void mp_game_settings_dispose(GameInfoSCtx *, s32);
__asm__(".extern D_L39_0024D860, 16");
extern struct MpLobbyContext *mp_lobby_context_us;
extern struct MpMenuManager *D_001DC1E4_sda;
__asm__(".extern D_L39_00247A74_006A12A0, 16");
extern struct MpMenuManager *D_L39_00247A74_006A12A0;
extern u8 mp_network_state_us[];
extern u8 mp_game_info_empty_text_us[];
extern u8 mp_game_info_message_empty_line_us[];
extern void mp_game_info_refresh_us(GameInfoScreen *, s32);
extern s32 mp_menu_input(void *, s32);
extern void level_sound_play_now(s32, s32, s32);
extern void mp_menu_select_item_us(void *, s32, s32);
extern void sound_update_mp_us(void);
extern s32 mp_channel_join_us(S_006A3AB0_Ply *, s32, s32);
extern void mp_game_settings_unpack(void *, void *);
extern s32 mp_menu_text_input(void *, void *, u8 *, s32, s32, s32, s32);
extern s32 mp_game_join_us(void *, s32, u8 *, s32, s32, s32);
extern s32 mp_menu_message_box(void *, void *, void *, s32, s32, f32);
extern void mp_player_details_select(void *, s32, s32);
extern void mp_menu_run_ctf_options(void *, s32, s32, s32, u8, s32, s32, u8 *, u8, u8, u8, u8, s32);
extern void mp_menu_highlight_set(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern void mp_menu_highlight_move(void *, s32, s32, s32, f32, f32);
extern s32 mp_active_player_count(void);
extern void mp_game_info_update_focus(GameInfoScreen *);

/* Return success if already in the channel, otherwise return the join result. */
static __inline__ s32 isPlayer_006A3AB0(S_006A3AB0_Ply *ply, s32 id) {
    return ply->unk_00 == id ? 1 : mp_channel_join_us(ply, id, 0);
}

/* Browse players and rules or join the selected world. Ask for a password when required and enter
   staging on success. Return 1 for a handled event, 0 otherwise. */
s32 mp_game_info_input_us(GameInfoScreen *self, s32 ev) {
    u8 text[16];
    u8 name[16];
    GameInfoSCtx info;
    f32 v[4];
    s32 st;
    s32 flag = 0;

    if (ev == 6 || (self->state == 0x17 && ev == 7)) {
        flag = 1;
    }
    mp_game_info_refresh_us(self, flag);
    if (self->unk_2B8 == 0 || self->unk_2B8->unk_30 == 0) {
        if (((struct MpNetworkState *)mp_network_state_us)->errors < 10) {
            struct MpMenuManager *g0 = D_001DC1E4_sda;
            mp_menu_message_box(g0, text_get_us(0x131F), mp_game_info_empty_text_us, 4, 0, 0.6f);
        }
        D_L39_00247A74_006A12A0->goto_id = 0x2C;
        return 1;
    }
    if (mp_menu_input(self, ev) == 1) {
        return 1;
    }
    if (ev == 2) {
        level_sound_play_now(3, 0, 0);
        st = self->state;
        if (st == 0x14) {
            mp_menu_select_item_us(self, 0x16, 0);
        } else if (st == 0x16) {
            mp_menu_select_item_us(self, 0x17, 0);
        } else if (st == 0x17) {
            mp_menu_select_item_us(self, 0x14, 0);
        }
        return 1;
    }
    if (ev == 1) {
        level_sound_play_now(3, 0, 0);
        st = self->state;
        if (st == 0x14) {
            mp_menu_select_item_us(self, 0x17, 0);
        } else if (st == 0x16) {
            mp_menu_select_item_us(self, 0x14, 0);
        } else if (st == 0x17) {
            mp_menu_select_item_us(self, 0x16, 0);
        }
        return 1;
    }
    if (ev == 3 || ev == 4) {
        level_sound_play_now(3, 0, 0);
        if (self->state == 0x13) {
            mp_menu_select_item_us(self, self->state2, 0);
        } else {
            self->state2 = self->state;
            mp_menu_select_item_us(self, 0x13, 0);
        }
        return 1;
    }
    if (ev == 7) {
        level_sound_play_now(4, 0, 0);
        sound_update_mp_us();
        st = self->state;
        if (st == 0x14 && self->unk_2BC != 0) {
            self->unk_164->vt->unk_80(self->unk_164, 1);
            self->unk_164->vt->unk_20(self->unk_164, 3, 0);
            mp_menu_select_item_us(self, 0x15, 0);
            self->unk_164->vt->unk_84(self->unk_164, 1);
            self->unk_164->vt->unk_88(self->unk_164, 0);
            return 1;
        }
        if (st == 0x17) {
            struct MpLobbyContext *mgr = mp_lobby_context_us;
            struct MpGameRecord *a = mgr->games;
            S_006A3AB0_Ply *ply = (struct S_006A3AB0_Ply *)mgr->channels;
            s32 n;
            s32 x;
            struct MpMenuManager *g;

            self->unk_16C->vt->unk_24(self->unk_16C, text_get_us(0x1184));
            self->unk_16C->vt->unk_40(self->unk_16C, 1);
            if (~self->unk_2B0 == 0 || isPlayer_006A3AB0(ply, self->unk_2B0)) {
            x = 0;
            n = self->unk_168->vt->unk_AC(self->unk_168);
            name[0] = 0;
            text[0] = 0;
            if (self->unk_2B8 != 0) {
                mp_game_settings_create(&info);
                mp_game_settings_unpack(&info, self->unk_2B8);
                if (mp_game_settings_get(&info, 0xC) == 2) {
                    x = ((struct S_006A3AB0_Ply *)mgr->clan)->unk_00 != mp_game_settings_get(&info, 0xD);
                }
                mp_game_settings_dispose(&info, 2);
            }
            if (self->unk_2AC == 1) {
                g = D_L39_00247A74_006A12A0;
                mp_menu_text_input(g, text_get_us(0x1183), text, 0, 0x11, 1, 0);
            }
            mp_network_state_us[0xAA] = n >= 2;
            if (mp_game_join_us(a, self->world_id, text, n, x, self->join_option)) {
                D_001DC1E4_sda->goto_id = 0x21;
            } else {
            if (((struct MpNetworkState *)mp_network_state_us)->join_error == 1 || self->unk_2BC == self->unk_2C0) {
                g = ((struct MpNetworkState *)mp_network_state_us)->join_error == 1 ? D_001DC1E4_sda : D_L39_00247A74_006A12A0;
                mp_menu_message_box(g, text_get_us(0x12F5), mp_game_info_empty_text_us, 4, 0, 0.6f);
            } else if (((struct MpNetworkState *)mp_network_state_us)->join_error == 3) {
                g = D_L39_00247A74_006A12A0;
                mp_menu_message_box(g, text_get_us(0x12F6), mp_game_info_empty_text_us, 4, 0, 0.6f);
            } else if (self->unk_2AC == 1) {
                g = D_001DC1E4_sda;
                mp_menu_message_box(g, text_get_us(0x18C3), mp_game_info_empty_text_us, 4, 0, 0.6f);
            } else {
                g = D_001DC1E4_sda;
                mp_menu_message_box(g, text_get_us(0x1FCF), mp_game_info_message_empty_line_us, 4, 0, 0.6f);
            }
            self->unk_16C->vt->unk_24(self->unk_16C, text_get_us(0xF8C));
            self->unk_16C->vt->unk_40(self->unk_16C, 0);
            }
            } else {
                g = D_001DC1E4_sda;
                mp_menu_message_box(g, text_get_us(0x1326), mp_game_info_message_empty_line_us, 4, 0, 0.6f);
                self->unk_16C->vt->unk_24(self->unk_16C, text_get_us(0xF8C));
                self->unk_16C->vt->unk_40(self->unk_16C, 0);
            }
            return 1;
        } else if (st == 0x15) {
            u32 i = self->unk_164->vt->unk_8C(self->unk_164);
            if (i < 8 && D_001DC1E4_sda->screens[27] != 0) {
                mp_player_details_select(D_001DC1E4_sda->screens[27], self->unk_2D0[i], 0);
                D_L39_00247A74_006A12A0->goto_id = 0x1B;
            }
            return 1;
        } else if (st == 0x13) {
            mp_menu_run_ctf_options(D_L39_00247A74_006A12A0, self->mode, self->minutes, self->kill_limit, self->nodes,
                              self->captures, self->style, self->weapons, self->charge_boots, self->spawn_with_weapons,
                              self->base_defenses, self->unlimited_ammo, self->unk_338 != 0);
            return 1;
        }
    }
    if (ev == 5 && self->state == 0x15) {
        self->unk_164->vt->unk_80(self->unk_164, 0);
        self->unk_164->vt->unk_20(self->unk_164, 2, 0);
        mp_menu_select_item_us(self, 0x14, 0);
        return 1;
    }
    if (self->state == 0x15) {
        s32 sel = 3;
        s32 k;
        s32 last;

        self->unk_164->vt->unk_9C(self->unk_164, &v[0], &v[1]);
        self->items[self->state]->vt->unk_A0(self->items[self->state], &v[2], &v[3]);
        mp_menu_highlight_set(self, 0, 3, 3, v[0] + v[2] * 0.5f, v[1], v[2] * 1.228f, v[3], 0.004f, 1.225f);
        k = self->items[self->state]->vt->unk_8C(self->items[self->state]);
        last = self->items[self->state]->vt->unk_78(self->items[self->state]) - 1;
        if (k == 0) {
            sel = last ? 2 : 0;
        } else if (k == self->items[self->state]->vt->unk_78(self->items[self->state]) - 1) {
            sel = 1;
        }
        mp_menu_highlight_move(self, sel, 3, 3, v[0] + v[2] * 0.5f + 0.033f, v[1]);
    } else {
        st = self->state;
        if (st == 0x14) {
            v[0] = 0.489f; v[1] = 0.334f; v[2] = 0.37f; v[3] = 0.04f;
        } else if (st == 0x16) {
            v[2] = 0.37f; v[3] = 0.0378f; v[0] = 0.49f; v[1] = 0.791f;
        } else if (st == 0x17) {
            v[2] = 0.37f; v[3] = 0.035f; v[0] = 0.49f; v[1] = 0.837f;
        } else if (st == 0x13) {
            v[2] = 0.37f; v[3] = 0.0425f; v[0] = 0.076f; v[1] = 0.831f;
        }
        mp_menu_highlight_set(self, 0, 3, 3, v[0], v[1], v[2], v[3], 0.1f, 0.1f);
        mp_menu_highlight_move(self, 0, 1, 3, v[0] + 0.033f, v[1]);
    }
    if (self->unk_168->vt->unk_AC(self->unk_168) == 2 && mp_active_player_count() == 1) {
        self->unk_168->vt->unk_A8(self->unk_168, 1);
    }
    mp_game_info_update_focus(self);
    return 0;
}
/* localdecomp:end func_L39_006A12A0 */
