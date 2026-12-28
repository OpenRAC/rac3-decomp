#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_006BEC18 */
__asm__(".extern D_L39_00247A74_006BEC18, 16");
__asm__(".extern D_L39_002417C0, 16");
__asm__(".extern D_L39_0024D860, 16");
__asm__(".extern D_001DC1E4_sda, 4");

typedef struct S_006C1730_Z {
    u8 pad[0x1C];
    s32 unk_1C;
} S_006C1730_Z;

typedef struct S_006C1730_I {
    s32 unk_00;
    s32 count;
    S_006C1730_Z **records;
} S_006C1730_I;

typedef struct S_006C1730_Q {
    u8 active;
    u8 pad1[3];
    s32 item_index;
    u8 pad8[0x20];
    S_006C1730_I items[1];
} S_006C1730_Q;


typedef struct S_006C1730_G {
    u8 pad0[0x110];
    s32 unk_110[0x40];
    u8 pad210[0x64];
    s32 popup;
} S_006C1730_G;


typedef struct S_006C1730_VT {
    u8 pad[0x30];
    void (*unk_30)(void *, s32 *, f32 *);
} S_006C1730_VT;

typedef struct S_006C1730_E {
    u8 pad0[4];
    s32 unk_04;
    u8 pad8[0x58];
    S_006C1730_VT *vt;
} S_006C1730_E;

typedef struct S_006C1730_O {
    u8 pad0[0x110];
    S_006C1730_E *e[0x37];
    u8 pad1EC[0xA4];
    s32 focus;
    u8 pad294[0x14];
    u8 can_start;
    u8 pad2A9[0xF];
    s32 pending_action;
    s32 idle_frames;
    u8 pad2C0[0xC];
    s32 rule_set;
    u8 pad2D0[4];
    s32 minutes;
    u8 weapons[8];
    s32 mode;
    u8 nodes;
    u8 teams;
    u8 pad2E6[2];
    s32 kill_limit;
    s32 captures;
    s32 style;
    u8 pad2F4[0xC];
    u8 rule_four;
    u8 rule_two;
    u8 rule_three;
    u8 rule_six;
} S_006C1730_O;

extern S_006C1730_G *D_L39_00247A74_006BEC18;
extern struct MpMatchSettings *mp_match_settings_ptr_us;
extern struct MpLobbyContext *mp_lobby_context_us;
extern S_006C1730_G *D_001DC1E4_sda;
extern struct MpNetworkState mp_network_state_us;
extern s32 net_client_index_us[];
extern u8 mp_staging_empty_text_us[];

extern void mp_staging_fill_rows_us(void *);
extern s32 mp_staging_leave(void *, s32, s32, s32);
extern void mp_staging_refresh_match_us(void *);
extern void mp_staging_update_actions_us(void *);
extern void mp_staging_update_skill_us(void *);
extern s32 mp_staging_check_clan_us(void *);
extern s32 mp_staging_update_ready_us(void *);
extern void mp_staging_start_match_us(void *);
extern s32 level_sound_play_now(s32, s32, s32);
extern s32 mp_staging_local_player_us(void *, s32, s32 *);
extern s32 mp_staging_row_to_slot(void *, s32);
extern void mp_staging_request_team_change_us(void *, s32);
extern s32 text_get_us(s32);
extern s32 mp_menu_two_choice_popup(void *, s32, s32, s32);
extern s32 mp_menu_message_box(void *, s32, s32, s32, s32, f32);
extern void mp_menu_run_invite_screen(void *, void *, s32, s32);
extern void mp_menu_select_item_us(void *, s32, s32);
extern void mp_staging_edit_player(void *, s32, s32);
extern void mp_staging_request_slot_change_us(void *, s32, s32);
extern s32 mp_staging_local_row_us(void *, s32);
extern s32 mp_game_settings_extract_option(s32, s32);
extern void mp_game_settings_insert_option(s32, void *, s32);
extern s32 mp_menu_input(void *, s32);
extern void mp_menu_highlight_set(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern void mp_menu_run_ctf_options(void *, s32, s32, s32, u8, s32, s32, u8 *, u8, u8, u8, u8, s32);
extern void int_approach(s32 *, s32, s32);
extern void voice_set_client_muted_us(s32, s32);
extern s32 mp_sprintf_us(char *, char *, ...);
extern void net_set_world_status_us(s32);
extern void net_destroy_game_settings_us(void);


/* Update players, mute ignored accounts and process team, invite, ready and host actions.
   Transition to the map at the scheduled time. Return 1 for a handled event, 0 otherwise. */
s32 mp_staging_input_us(S_006C1730_O *obj, s32 event) {
    s32 ent;
    S_006C1730_G *ctx;
    S_006C1730_G *g;
    S_006C1730_G *g2;
    S_006C1730_Q *q;
    S_006C1730_I *t;
    s32 i;
    s32 k;
    s32 m;
    s32 kk;
    s32 ty;
    s32 w;
    s32 v;
    s32 mm;
    s32 j;
    s32 h;
    s32 idx;
    s32 n;
    s32 r;
    s32 loc;
    s32 first;
    s32 last;
    s32 flags;
    s32 flags2;
    s32 un;
    f32 fl;
    char buf[0x100];

    g = D_L39_00247A74_006BEC18;
    if (g->popup >= 0) {
        ent = g->unk_110[g->popup];
    } else {
        ent = 0;
    }
    if (ent != 0) {
        mp_staging_fill_rows_us(obj);
        return 1;
    }
    if (mp_network_state_us.changed != 0 || mp_network_state_us.leave_flag != 0) {
        mp_staging_leave(obj, 1, 0, -1);
        mp_network_state_us.changed = 0;
        return 1;
    }
    if (event != 0) {
        obj->idle_frames = 0;
    } else {
        obj->idle_frames = obj->idle_frames + 1;
    }
    mp_staging_refresh_match_us(obj);
    mp_staging_update_actions_us(obj);
    mp_staging_fill_rows_us(obj);
    mp_staging_update_skill_us(obj);
    if (mp_staging_check_clan_us(obj) != 0) {
        return 1;
    }
    if (mp_match_settings_ptr_us != 0) {
        if (mp_match_settings_ptr_us->slot_states[0] < 7 && mp_staging_update_ready_us(obj) != 0) {
            return 1;
        }
        if (mp_match_settings_ptr_us->slot_states[0] >= 7
            && (mp_network_state_us.time + 0x1388 < mp_match_settings_ptr_us->start_time
                || (mp_match_settings_ptr_us->slot_states[0] >= 7 && mp_network_state_us.time >= mp_match_settings_ptr_us->start_time))) {
            mp_staging_start_match_us(obj);
            return 1;
        }
        for (k = 0; k < 8; k++) {
            if (mp_match_settings_ptr_us->clients[k] == net_client_index_us[0] && mp_match_settings_ptr_us->slot_states[k] == 5) {
                mp_staging_leave(obj, 1, 0, 0x1600);
                return 1;
            }
        }
    }
    q = (struct S_006C1730_Q *)mp_lobby_context_us->ignore_list;
    t = 0;
    if (q->active != 0 && q->item_index >= 0) {
        t = &q->items[q->item_index];
    }
    do {
        if (t != 0) {
            if (mp_match_settings_ptr_us != 0) {
                for (i = 0; i < 8; i++) {
                    h = mp_match_settings_ptr_us->clients[i];
                    if (h >= 0) {
                        voice_set_client_muted_us(h, 0);
                        do {
                            for (j = 0; j < t->count; j++) {
                                if (mp_match_settings_ptr_us->account_ids[i] == t->records[j]->unk_1C) {
                                    voice_set_client_muted_us(h, 1);
                                    break;
                                }
                            }
                        } while (0);
                    }
                }
            }
        }
    } while (0);
    if (mp_match_settings_ptr_us != 0) {
        if (mp_match_settings_ptr_us->slot_states[0] >= 7) {
            return 1;
        }
    }
    if ((event == 7 ASIA_ONLY(|| event == 6)) && mp_match_settings_ptr_us != 0) {
        level_sound_play_now(4, 0, 0);
        idx = obj->focus - 15;
        if ((u32)idx < 0x28 && obj->pending_action == 0) {
            mp_staging_local_player_us(obj, idx, &loc);
            n = mp_staging_row_to_slot(obj, idx);
            if (mp_network_state_us.host != 0 && n >= 0 && loc < 0) {
                ctx = D_001DC1E4_sda;
                if (obj->mode == 2) {
                    if (obj->teams == 0) {
                        r = 1;
                    } else {
                        ctx = D_L39_00247A74_006BEC18;
                        r = mp_menu_two_choice_popup(ctx, text_get_us(0x16CB), text_get_us(0x15FE), 0);
                    }
                } else {
                    r = mp_menu_two_choice_popup(ctx, text_get_us(0x16CB), text_get_us(0x15FE), 0);
                }
                if (r == 0) {
                    mp_staging_request_team_change_us(obj, idx);
                    g2 = D_L39_00247A74_006BEC18;
                    mp_menu_message_box(g2, text_get_us(0x1720), (s32)mp_staging_empty_text_us, 4, 0, 0.6f);
                    return 1;
                }
                if (r == 1) {
                    mp_sprintf_us(buf, (char *)text_get_us(0x15FF), mp_match_settings_ptr_us->names[n]);
                    g2 = D_L39_00247A74_006BEC18;
                    if (mp_menu_message_box(g2, (s32)buf, text_get_us(0x1031), 3, 0, 0.6f) == 1) {
                        mp_match_settings_ptr_us->slot_states[n] = 5;
                    }
                }
                return 1;
            } else if (mp_network_state_us.host != 0 && n < 0) {
                if (idx - mp_network_state_us.player_count >= mp_network_state_us.reserved_a) {
                    int_approach(&mp_network_state_us.reserved_b, 0, 1);
                } else {
                    int_approach(&mp_network_state_us.reserved_a, 0, 1);
                }
                if (idx >= mp_network_state_us.player_count + mp_network_state_us.reserved_a + mp_network_state_us.reserved_b) {
                    mp_menu_select_item_us(obj, obj->focus - 1, 0);
                }
            } else if (n >= 0 && loc >= 0 && mp_match_settings_ptr_us->slot_states[0] < 7) {
                if (mp_match_settings_ptr_us->slot_states[n] == 0) {
                    mp_staging_edit_player(obj, idx, 1);
                    return 1;
                } else if (mp_match_settings_ptr_us->slot_states[n] == 6) {
                    if (mp_network_state_us.host != 0) {
                        mp_match_settings_ptr_us->slot_states[n] = 0;
                        mp_staging_edit_player(obj, idx, 1);
                        return 1;
                    }
                    if (loc == 0) {
                        v = 1;
                    } else {
                        v = 3;
                    }
                    mp_staging_request_slot_change_us(obj, v, loc);
                }
                return 1;
            }
        }
        if (obj->focus == 3 && obj->pending_action == 0) {
            kk = mp_staging_local_row_us(obj, 0);
            if (kk >= 0) {
                mm = mp_staging_row_to_slot(obj, kk);
                if (mp_network_state_us.host != 0 && mm >= 0) {
                    mp_match_settings_ptr_us->slot_states[mm] = 0;
                }
                if (mp_match_settings_ptr_us->slot_states[mm] == 0 && mm >= 0) {
                    mp_menu_run_invite_screen(D_L39_00247A74_006BEC18, mp_staging_empty_text_us, 3, (u32)(obj->rule_set - 1) < 2);
                    return 1;
                } else {
                    mp_staging_request_slot_change_us(obj, 4, 0);
                    return 1;
                }
            }
        }
        if (obj->focus == 5) {
            S_006C1730_G *g3 = D_L39_00247A74_006BEC18;
            mp_menu_run_ctf_options(g3, obj->mode, obj->minutes, obj->kill_limit, obj->nodes, obj->captures, obj->style, obj->weapons,
                              obj->rule_four, obj->rule_two, obj->rule_three, obj->rule_six, obj->teams);
            return 1;
        }
        if (obj->focus == 4 && mp_network_state_us.host != 0) {
            if (obj->can_start == 0) {
                return 1;
            }
            w = mp_game_settings_extract_option(3, mp_network_state_us.options);
            if (w < 8) {
                mp_game_settings_insert_option(3, &mp_network_state_us.options, w + 8);
            }
            mp_match_settings_ptr_us->slot_states[0] = 7;
            mp_match_settings_ptr_us->start_time = mp_network_state_us.time + 0xFA0;
            net_set_world_status_us(2);
            net_destroy_game_settings_us();
            return 1;
        }
    }
    if (event == BY_VERSION(8, 8, 9)) {
        S_006C1730_G *g3 = D_L39_00247A74_006BEC18;
        mp_menu_run_ctf_options(g3, obj->mode, obj->minutes, obj->kill_limit, obj->nodes, obj->captures, obj->style, obj->weapons,
                          obj->rule_four, obj->rule_two, obj->rule_three, obj->rule_six, obj->teams);
        return 1;
    }
    if (event == 5) {
        level_sound_play_now(0x17, 0, 0);
        mp_staging_leave(obj, 0, 1, -1);
        return 1;
    }
    if (mp_menu_input(obj, event) != 0) {
        return 1;
    }
    if ((u32)(obj->focus - 15) < 0x28) {
        obj->e[obj->focus]->vt->unk_30(obj->e[obj->focus], &un, &fl);
        first = -1;
        last = -1;
        for (m = 15; m < 0x37; m++) {
            if ((ty = obj->e[m]->unk_04) == 3 || ty == 4 || ty == 5) {
                if (first == -1) {
                    first = m;
                }
                last = m;
            }
        }
        flags = obj->focus != first;
        if (obj->focus != last) {
            flags |= 2;
        }
        mp_menu_highlight_set(obj, flags, 3, 3, 0.5f, fl, 0.805f, 0.035f, 0.041f, 1.0f);
    } else {
        obj->e[obj->focus]->vt->unk_30(obj->e[obj->focus], &un, &fl);
        first = -1;
        last = -1;
        for (m = 3; m < 5; m++) {
            if ((ty = obj->e[m]->unk_04) == 3 || ty == 4 || ty == 5) {
                if (first == -1) {
                    first = m;
                }
                last = m;
            }
        }
        flags2 = obj->focus != first;
        if (obj->focus != last) {
            flags2 |= 2;
        }
        mp_menu_highlight_set(obj, flags2, 3, 3, 0.287f, fl, 0.38f, 0.035f, 0.041f, 1.0f);
    }
    return 0;
}
/* localdecomp:end func_L39_006BEC18 */
