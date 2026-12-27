#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_match.h"
#include "structs/globals_network.h"
#include "structs/globals_ui.h"
#include "structs/hero.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L39_006986E0 */
typedef struct {
    char name[0x12];
    char score[8];
    char extra[0x126];
    char team[0x20];
    s32 stamp;
    s32 unk_164;
    s32 unk_168;
    s32 unk_16C[6];
    s32 unk_184;
    s32 unk_188;
} CreateListing;


typedef struct CreateWidget CreateWidget;
typedef struct {
    u8 pad0[0x64];
    s32 (*unk_64)(CreateWidget *);
    u8 pad68[0x8C - 0x68];
    s32 (*unk_8C)(CreateWidget *);
    u8 pad90[0xAC - 0x90];
    s32 (*unk_AC)(CreateWidget *);
} CreateWidgetMethods;
struct CreateWidget {
    u8 pad[0x60];
    CreateWidgetMethods *vt;
};

typedef struct {
    u8 pad0[0x114];
    CreateWidget *unk_114;
    u8 pad118[4];
    CreateWidget *unk_11C;
    CreateWidget *unk_120;
    CreateWidget *unk_124;
    CreateWidget *unk_128;
    u8 pad12C[4];
    CreateWidget *unk_130;
    u8 *unk_134;
    u8 pad138[0x2A8 - 0x138];
    u32 unk_2A8;
    s32 unk_2AC;
    u8 pad2B0[4];
    s32 unk_2B4;
    s32 teams;
    s32 unk_2BC;
    s32 unk_2C0;
    s32 base_defenses;
    s32 unlimited_ammo;
    s32 spawn_with_weapons;
    s32 charge_boots;
    u8 unk_2D4[8];
    s32 unk_2DC;
    s32 kill_limit;
    s32 capture_limit;
    s32 nodes;
    s32 unk_2EC;
    s32 unk_2F0;
    s32 unk_2F4;
    u8 pad2F8[8];
    s32 unk_300;
    char unk_304[0x80];
    u8 settings[1];
} CreateScreen;


typedef struct {
    u8 pad0[0x2AC];
    s32 unk_2AC;
    s32 unk_2B0;
    u8 unk_2B4;
} CreateStaging;


extern struct MpLobbyContext *mp_lobby_context_us;
extern struct MpMenuManager *D_L39_00247A74_006986E0;
extern struct MpMatchSettingsPtr mp_match_settings_ptr_us __attribute__((section(".sdata")));
extern s32 *mp_local_player_count_us;
extern char mp_hex8_format_us[];
extern char mp_hex8_pair_format_us[];
extern char mp_create_empty_text_us[];
extern char mp_string_pair_format_us[];
extern char mp_clan_game_name_prefix_us[];
extern char D_L39_002483B8[];
extern char D_L39_002483C0[];
extern char mp_guest_name_truncated_format_us[];

extern struct MpNetworkState mp_network_state_us;

extern s32 medius_get_application_id_us(void);
extern s32 sceTtyHandler(char *, char *, ...);
extern s32 mp_sprintf_us(char *, char *, ...);
extern s32 mp_strcpy_us(char *, char *);
extern u32 mp_strlen_us(char *);
extern void net_request_player_report_us(void);
extern char *text_get_us(s32);
extern void mp_game_settings_create(void *);
extern u8 *mp_channel_get_info_us(s32 *, s32);
extern s32 mp_game_settings_get(void *, s32);
extern void mp_game_settings_set(void *, s32, s32);
extern void mp_clan_refresh_us(s32 *, s32);
extern s32 mp_menu_message_box(void *, char *, char *, s32, f32, s32);
extern void mp_game_settings_pack(void *, void *);
extern s32 mp_channel_join_challenge(s32 *, s32, s32, s32 *);
extern s32 mp_game_create_us(s32, void *, s32, s32);
extern void mp_channel_join_game_chat_us(s32 *, s32 *);
extern void mp_room_slot_update_us(s32, s32, char *, s32, s32, s32, s32);

/* Builds a multiplayer game-setup record from the menu widgets (name, score limit, team, option
 * bytes, mode), sends it with `mp_game_create_us`, and on success creates the remaining player
 * labels; returns whether it succeeded. */
s32 mp_create_submit_us(CreateScreen *p) {
    CreateListing info;
    CreateSettings obj;
    char label[0x20];
    s32 a, b;
    s32 c, d;
    s32 res;
    s32 res2;
    s32 h;
    s32 sel;
    s32 players;
    s32 count;
    s32 limit;
    s32 mode;
    s32 ok;
    struct MpMenuManager *g;
    s32 i;
    u8 *rec;
    u8 mask;
    s32 *q;
    s32 *list;
    s32 first;
    s32 n;
    CreateStaging *e;
    s32 t1, t2;
    s32 stamp;

    h = (s32)mp_lobby_context_us->games;
    stamp = medius_get_application_id_us();
    info.unk_164 = 8;
    info.stamp = stamp;
    info.unk_168 = 1;
    info.unk_16C[0] = 0;
    info.unk_16C[1] = 0;
    info.unk_16C[2] = 0;
    info.unk_16C[3] = 0;
    info.unk_16C[4] = 0;
    info.unk_16C[5] = 0;
    info.unk_184 = 0;
    info.unk_188 = 0;
    info.name[0] = 0;
    info.team[0] = 0;
    mp_game_settings_create(&obj);
    sel = p->unk_11C->vt->unk_AC(p->unk_11C);
    players = p->unk_114->vt->unk_8C(p->unk_114) + 1;
    count = p->unk_128->vt->unk_AC(p->unk_128);
    limit = mp_lobby_context_us->account->location;
    list = (s32 *)mp_lobby_context_us->channels;
    first = *list;
    if (p->unk_2A8 == 1) {
        rec = mp_channel_get_info_us(list, first);
        if (rec != 0) {
            u8 *tag = rec + 0x1C;
            s32 *pa = &a;
            s32 *pb = &b;
            s32 kind = 8;
            if (tag[0] == 'C') {
                if (tag[1] == 'Y') {
                    kind = 1;
                    sceTtyHandler((char *)rec + 0x1E, mp_hex8_format_us, pa, pb);
                } else if (tag[1] == 'R') {
                    kind = 4;
                    sceTtyHandler((char *)rec + 0x1E, mp_hex8_format_us, pa, pb);
                } else if (tag[1] == 'C') {
                    kind = 2;
                    sceTtyHandler((char *)rec + 0x1E, mp_hex8_pair_format_us, pa, pb);
                }
            } else if (tag[0] == 'H') {
                kind = 6;
                sceTtyHandler((char *)rec + 0x1E, mp_hex8_format_us, pa, pb);
            }
            if (kind == 1) {
                limit = a + 40;
            }
            if (limit == 0 || limit == 99) {
                limit = 40;
            }
        }
    }
    mode = 0;
    if (p->unk_2A8 == 3) {
        mode = 2;
    } else if (p->unk_2A8 == 2) {
        mode = 1;
    } else if (p->unk_2A8 >= 2) {
        if (p->unk_2A8 == 4) {
            mode = mp_game_settings_get(p->settings, 0xC);
        }
    }
    mp_network_state_us.game_flag = 0;
    info.unk_184 = p->unk_120->vt->unk_AC(p->unk_120);
    info.unk_188 = p->unk_124->vt->unk_AC(p->unk_124);
    if (mode == 2) {
        mp_sprintf_us(info.name, mp_string_pair_format_us, mp_clan_game_name_prefix_us, p->unk_304);
    } else {
        mp_strcpy_us(info.name, p->unk_304);
    }
    {
        s32 len;
        for (len = mp_strlen_us(info.name); len < 0x12; len++) {
            info.name[len] = ' ';
        }
    }
    mp_sprintf_us(info.score, mp_hex8_format_us, limit);
    mp_sprintf_us(info.extra, D_L39_002483B8, p->unk_300);
    if (p->unk_130->vt->unk_64(p->unk_130)) {
        mp_strcpy_us(info.team, (char *)p->unk_134 + 0x14);
    } else {
        info.team[0] = 0;
    }
    if (players >= 7) {
        mp_match_settings_ptr_us.options.base_structures = 0;
    }
    mp_match_settings_ptr_us.options.nodes = p->nodes;
    p->teams = p->unk_2A8 == 3 ? 1 : p->teams;
    if (p->unk_2B4 == 0) {
        mp_match_settings_ptr_us.options.vehicles[0] = 1;
        mp_match_settings_ptr_us.options.vehicles[1] = 1;
        mp_match_settings_ptr_us.options.vehicles[2] = 1;
        mp_match_settings_ptr_us.options.vehicles[3] = 1;
    } else {
        mp_match_settings_ptr_us.options.vehicles[0] = 0;
        mp_match_settings_ptr_us.options.vehicles[1] = 0;
        mp_match_settings_ptr_us.options.vehicles[2] = 0;
        mp_match_settings_ptr_us.options.vehicles[3] = 0;
    }
    mp_match_settings_ptr_us.options.variant = 0;
    if (p->unk_2C0 == 1) {
        mp_match_settings_ptr_us.options.variant = 1;
    }
    mp_match_settings_ptr_us.options.frag_limit = p->kill_limit;
    mp_match_settings_ptr_us.options.capture_limit = p->capture_limit;
    if (p->unk_2AC == 2) {
        mp_match_settings_ptr_us.options.base_defenses = 0;
    } else {
        mp_match_settings_ptr_us.options.base_defenses = p->base_defenses;
    }
    mp_match_settings_ptr_us.options.charge_boots = p->charge_boots;
    mp_match_settings_ptr_us.options.unlimited_ammo = p->unlimited_ammo;
    mp_match_settings_ptr_us.options.spawn_with_weapons = p->spawn_with_weapons;
    mp_match_settings_ptr_us.options.team_play = p->teams == 1;
    mask = 0;
    {
        s32 bit;
        for (bit = 0; bit < 8; bit++) {
            if (p->unk_2D4[bit]) {
                mask |= 1 << bit;
            }
        }
    }
    mp_match_settings_ptr_us.options.weapon_mask = mask;
    ok = 1;
    mp_game_settings_set(&obj, 1, sel);
    mp_game_settings_set(&obj, 0x10, players);
    mp_game_settings_set(&obj, 0xF, p->unk_2DC / 5);
    mp_game_settings_set(&obj, 0x11, p->unk_2AC);
    mp_game_settings_set(&obj, 0x14, p->teams);
    mp_game_settings_set(&obj, 0x15, p->kill_limit / 5);
    mp_game_settings_set(&obj, 0x16, p->unk_2BC);
    mp_game_settings_set(&obj, 0x18, p->unk_2C0);
    mp_game_settings_set(&obj, 0x17, p->capture_limit);
    mp_game_settings_set(&obj, 0x17, p->capture_limit);
    mp_game_settings_set(&obj, 0x19, p->base_defenses);
    mp_game_settings_set(&obj, 0x1A, p->charge_boots);
    mp_game_settings_set(&obj, 0x1B, p->spawn_with_weapons);
    mp_game_settings_set(&obj, 0x1C, p->unlimited_ammo);
    mp_game_settings_set(&obj, 0x13, p->unk_2B4);
    mp_game_settings_set(&obj, 4, p->unk_2D4[0] ? 0 : ok);
    mp_game_settings_set(&obj, 5, p->unk_2D4[1] ? 0 : ok);
    mp_game_settings_set(&obj, 6, p->unk_2D4[2] ? 0 : ok);
    mp_game_settings_set(&obj, 7, p->unk_2D4[3] ? 0 : ok);
    mp_game_settings_set(&obj, 8, p->unk_2D4[4] ? 0 : ok);
    mp_game_settings_set(&obj, 9, p->unk_2D4[5] ? 0 : ok);
    mp_game_settings_set(&obj, 0xA, p->unk_2D4[6] ? 0 : ok);
    mp_game_settings_set(&obj, 0xB, p->unk_2D4[7] ? 0 : ok);
    if (p->unk_2A8 == 4) {
        s32 x = mp_game_settings_get(p->settings, 0xC);
        s32 y = mp_game_settings_get(p->settings, 0xD);
        s32 z = mp_game_settings_get(p->settings, 0xE);
        mp_game_settings_set(&obj, 0xC, x);
        mp_game_settings_set(&obj, 0xD, y);
        mp_game_settings_set(&obj, 0xE, z);
        (*(CreateStaging* *)&D_L39_00247A74_006986E0->screens[33])->unk_2B4 = 1;
    } else {
        switch (mode) {
        case 0:
            mp_game_settings_set(&obj, 0xD, limit);
            break;
        case 1:
            q = (s32 *)mp_lobby_context_us->clan;
            mp_clan_refresh_us(q, 0);
            if (*q == -1) {
                g = D_L39_00247A74_006986E0;
                mp_menu_message_box(g, text_get_us(0x116F), mp_create_empty_text_us, 4, 0.6f, 0);
                *(s32 *)&D_L39_00247A74_006986E0->goto_id = 0x19;
            } else {
                mp_game_settings_set(&obj, 0xD, *q);
            }
            break;
        case 2:
            q = (s32 *)mp_lobby_context_us->clan;
            mp_clan_refresh_us(q, 0);
            n = *q;
            if (n == -1) {
                g = D_L39_00247A74_006986E0;
                mp_menu_message_box(g, text_get_us(0x116F), mp_create_empty_text_us, 4, 0.6f, 0);
                *(s32 *)&D_L39_00247A74_006986E0->goto_id = 0x19;
            } else if (n < p->unk_2F0) {
                mp_game_settings_set(&obj, 0xD, n);
                mp_game_settings_set(&obj, 0xE, p->unk_2F0);
            } else {
                mp_game_settings_set(&obj, 0xD, p->unk_2F0);
                mp_game_settings_set(&obj, 0xE, n);
            }
            t1 = p->unk_2EC;
            t2 = p->unk_2F4;
            e = *(CreateStaging* *)&D_L39_00247A74_006986E0->screens[33];
            e->unk_2AC = t1;
            e->unk_2B0 = t2;
            break;
        }
    }
    mp_game_settings_set(&obj, 0xC, mode);
    ok = 1;
    mp_game_settings_set(&obj, 2, *(s32 *)mp_lobby_context_us->channels);
    mp_game_settings_pack(&obj, &info);
    if (p->unk_2A8 == 3) {
        c = mp_game_settings_get(&obj, 0xD);
        d = mp_game_settings_get(&obj, 0xE);
        ok = mp_channel_join_challenge((s32 *)mp_lobby_context_us->channels, c, d, &res);
    }
    if (ok) {
        ok = mp_game_create_us(h, &info, count, 0);
        if (!ok) {
            if (p->unk_2A8 == 3) {
                mp_channel_join_game_chat_us((s32 *)mp_lobby_context_us->channels, &res2);
            }
        } else {
            for (i = 1; i < count; i++) {
                char *nm = mp_lobby_context_us->account->unk_04;
                if (mp_strlen_us(nm) < 10) {
                    mp_sprintf_us(label, D_L39_002483C0, nm, i + 1);
                } else {
                    mp_sprintf_us(label, mp_guest_name_truncated_format_us, nm, i + 1);
                }
                mp_room_slot_update_us(h, i, label, 0, mp_match_settings_ptr_us.settings->teams[i], 0, 0);
            }
            *mp_local_player_count_us = count;
            mp_network_state_us.split_screen = count >= 2;
            net_request_player_report_us();
        }
    }
    mp_game_settings_dispose(&obj, 2);
    return ok;
}
/* localdecomp:end func_L39_006986E0 */
