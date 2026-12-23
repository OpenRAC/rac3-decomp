#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0069AEF0 (src/levels/39_multiplayer_menu/L39_0069AEF0.c) */
/* localdecomp:start func_L39_006986E0 */
typedef struct {
    char name[0x12];
    char score[8];
    char extra[0x126];
    char team[0x20];
    s32 f160;
    s32 f164;
    s32 f168;
    s32 f16C[6];
    s32 f184;
    s32 f188;
} CreateListing;

typedef struct {
    u8 pad[0x1E0];
} CreateSettings;

typedef struct CreateWidget CreateWidget;
typedef struct {
    u8 pad0[0x64];
    s32 (*f64)(CreateWidget *);
    u8 pad68[0x8C - 0x68];
    s32 (*f8C)(CreateWidget *);
    u8 pad90[0xAC - 0x90];
    s32 (*fAC)(CreateWidget *);
} CreateWidgetMethods;
struct CreateWidget {
    u8 pad[0x60];
    CreateWidgetMethods *vt;
};

typedef struct {
    u8 pad0[0x114];
    CreateWidget *f114;
    u8 pad118[4];
    CreateWidget *f11C;
    CreateWidget *f120;
    CreateWidget *f124;
    CreateWidget *f128;
    u8 pad12C[4];
    CreateWidget *f130;
    u8 *f134;
    u8 pad138[0x2A8 - 0x138];
    u32 f2A8;
    s32 f2AC;
    u8 pad2B0[4];
    s32 f2B4;
    s32 f2B8;
    s32 f2BC;
    s32 f2C0;
    s32 f2C4;
    s32 f2C8;
    s32 f2CC;
    s32 f2D0;
    u8 f2D4[8];
    s32 f2DC;
    s32 f2E0;
    s32 f2E4;
    s32 f2E8;
    s32 f2EC;
    s32 f2F0;
    s32 f2F4;
    u8 pad2F8[8];
    s32 f300;
    char f304[0x80];
    u8 f384[1];
} CreateScreen;

typedef struct {
    u8 pad0[0x28];
    s32 f28;
} CreateCityCodeData;

typedef struct {
    u8 pad0[0x30];
    CreateCityCodeData *f30;
    u8 pad34[4];
    s32 *f38;
    s32 f3C;
    u8 pad40[0xC];
    s32 *f4C;
} CreateAccountData;

typedef struct {
    u8 pad0[0x2AC];
    s32 f2AC;
    s32 f2B0;
    u8 f2B4;
} CreateStaging;

typedef struct {
    u8 pad0[0xE8];
    CreateStaging *fE8;
    u8 padEC[0x284 - 0xEC];
    s32 f284;
} CreateMenuStack;

typedef struct {
    u8 pad0[0xD0];
    s16 fD0[1];
} CreateTeamTable;

extern CreateAccountData *mp_lobby_context_us;
extern CreateMenuStack *D_L39_00247A74_006986E0;
typedef struct {
    CreateTeamTable *tbl;
    u8 pad4[4];
    u8 f8;
    u8 f9;
    u8 fA;
    u8 fB;
    u8 padC[3];
    u8 fF;
    u8 f10;
    u8 pad11[3];
    u8 f14;
    u8 pad15;
    u8 f16;
    u8 f17;
    u8 f18;
    u8 f19;
    u8 f1A;
    u8 f1B;
    u8 f1C;
    u8 f1D;
} CreateOptions;
extern CreateOptions mp_match_settings_ptr_us __attribute__((section(".sdata")));
extern s32 *mp_local_player_count_us;
extern char mp_hex8_format_us[];
extern char mp_hex8_pair_format_us[];
extern char mp_create_empty_text_us[];
extern char mp_string_pair_format_us[];
extern char mp_clan_game_name_prefix_us[];
extern char D_L39_002483B8[];
extern char D_L39_002483C0[];
extern char mp_guest_name_truncated_format_us[];

typedef struct {
    u8 pad0[0xAA];
    u8 fAA;
    u8 padAB[0x17C - 0xAB];
    s32 f17C;
} CreateSplitScreenData;
extern CreateSplitScreenData mp_network_state_us;

extern s32 func_00183CCC(void);
extern s32 sceTtyHandler(char *, char *, ...);
extern s32 func_00120048(char *, char *, ...);
extern s32 func_001206F4(char *, char *);
extern u32 func_00120884(char *);
extern void func_001962F8(void);
extern char *func_0037DF98(s32);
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
    CreateMenuStack *g;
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

    h = mp_lobby_context_us->f3C;
    stamp = func_00183CCC();
    info.f164 = 8;
    info.f160 = stamp;
    info.f168 = 1;
    info.f16C[0] = 0;
    info.f16C[1] = 0;
    info.f16C[2] = 0;
    info.f16C[3] = 0;
    info.f16C[4] = 0;
    info.f16C[5] = 0;
    info.f184 = 0;
    info.f188 = 0;
    info.name[0] = 0;
    info.team[0] = 0;
    mp_game_settings_create(&obj);
    sel = p->f11C->vt->fAC(p->f11C);
    players = p->f114->vt->f8C(p->f114) + 1;
    count = p->f128->vt->fAC(p->f128);
    limit = mp_lobby_context_us->f30->f28;
    list = mp_lobby_context_us->f4C;
    first = *list;
    if (p->f2A8 == 1) {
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
    if (p->f2A8 == 3) {
        mode = 2;
    } else if (p->f2A8 == 2) {
        mode = 1;
    } else if (p->f2A8 >= 2) {
        if (p->f2A8 == 4) {
            mode = mp_game_settings_get(p->f384, 0xC);
        }
    }
    mp_network_state_us.f17C = 0;
    info.f184 = p->f120->vt->fAC(p->f120);
    info.f188 = p->f124->vt->fAC(p->f124);
    if (mode == 2) {
        func_00120048(info.name, mp_string_pair_format_us, mp_clan_game_name_prefix_us, p->f304);
    } else {
        func_001206F4(info.name, p->f304);
    }
    {
        s32 len;
        for (len = func_00120884(info.name); len < 0x12; len++) {
            info.name[len] = ' ';
        }
    }
    func_00120048(info.score, mp_hex8_format_us, limit);
    func_00120048(info.extra, D_L39_002483B8, p->f300);
    if (p->f130->vt->f64(p->f130)) {
        func_001206F4(info.team, (char *)p->f134 + 0x14);
    } else {
        info.team[0] = 0;
    }
    if (players >= 7) {
        mp_match_settings_ptr_us.f10 = 0;
    }
    mp_match_settings_ptr_us.fF = p->f2E8;
    p->f2B8 = p->f2A8 == 3 ? 1 : p->f2B8;
    if (p->f2B4 == 0) {
        mp_match_settings_ptr_us.f8 = 1;
        mp_match_settings_ptr_us.f9 = 1;
        mp_match_settings_ptr_us.fA = 1;
        mp_match_settings_ptr_us.fB = 1;
    } else {
        mp_match_settings_ptr_us.f8 = 0;
        mp_match_settings_ptr_us.f9 = 0;
        mp_match_settings_ptr_us.fA = 0;
        mp_match_settings_ptr_us.fB = 0;
    }
    mp_match_settings_ptr_us.f16 = 0;
    if (p->f2C0 == 1) {
        mp_match_settings_ptr_us.f16 = 1;
    }
    mp_match_settings_ptr_us.f17 = p->f2E0;
    mp_match_settings_ptr_us.f18 = p->f2E4;
    if (p->f2AC == 2) {
        mp_match_settings_ptr_us.f14 = 0;
    } else {
        mp_match_settings_ptr_us.f14 = p->f2C4;
    }
    mp_match_settings_ptr_us.f1A = p->f2D0;
    mp_match_settings_ptr_us.f1B = p->f2C8;
    mp_match_settings_ptr_us.f1C = p->f2CC;
    mp_match_settings_ptr_us.f1D = p->f2B8 == 1;
    mask = 0;
    {
        s32 bit;
        for (bit = 0; bit < 8; bit++) {
            if (p->f2D4[bit]) {
                mask |= 1 << bit;
            }
        }
    }
    mp_match_settings_ptr_us.f19 = mask;
    ok = 1;
    mp_game_settings_set(&obj, 1, sel);
    mp_game_settings_set(&obj, 0x10, players);
    mp_game_settings_set(&obj, 0xF, p->f2DC / 5);
    mp_game_settings_set(&obj, 0x11, p->f2AC);
    mp_game_settings_set(&obj, 0x14, p->f2B8);
    mp_game_settings_set(&obj, 0x15, p->f2E0 / 5);
    mp_game_settings_set(&obj, 0x16, p->f2BC);
    mp_game_settings_set(&obj, 0x18, p->f2C0);
    mp_game_settings_set(&obj, 0x17, p->f2E4);
    mp_game_settings_set(&obj, 0x17, p->f2E4);
    mp_game_settings_set(&obj, 0x19, p->f2C4);
    mp_game_settings_set(&obj, 0x1A, p->f2D0);
    mp_game_settings_set(&obj, 0x1B, p->f2CC);
    mp_game_settings_set(&obj, 0x1C, p->f2C8);
    mp_game_settings_set(&obj, 0x13, p->f2B4);
    mp_game_settings_set(&obj, 4, p->f2D4[0] ? 0 : ok);
    mp_game_settings_set(&obj, 5, p->f2D4[1] ? 0 : ok);
    mp_game_settings_set(&obj, 6, p->f2D4[2] ? 0 : ok);
    mp_game_settings_set(&obj, 7, p->f2D4[3] ? 0 : ok);
    mp_game_settings_set(&obj, 8, p->f2D4[4] ? 0 : ok);
    mp_game_settings_set(&obj, 9, p->f2D4[5] ? 0 : ok);
    mp_game_settings_set(&obj, 0xA, p->f2D4[6] ? 0 : ok);
    mp_game_settings_set(&obj, 0xB, p->f2D4[7] ? 0 : ok);
    if (p->f2A8 == 4) {
        s32 x = mp_game_settings_get(p->f384, 0xC);
        s32 y = mp_game_settings_get(p->f384, 0xD);
        s32 z = mp_game_settings_get(p->f384, 0xE);
        mp_game_settings_set(&obj, 0xC, x);
        mp_game_settings_set(&obj, 0xD, y);
        mp_game_settings_set(&obj, 0xE, z);
        D_L39_00247A74_006986E0->fE8->f2B4 = 1;
    } else {
        switch (mode) {
        case 0:
            mp_game_settings_set(&obj, 0xD, limit);
            break;
        case 1:
            q = mp_lobby_context_us->f38;
            mp_clan_refresh_us(q, 0);
            if (*q == -1) {
                g = D_L39_00247A74_006986E0;
                mp_menu_message_box(g, func_0037DF98(0x116F), mp_create_empty_text_us, 4, 0.6f, 0);
                D_L39_00247A74_006986E0->f284 = 0x19;
            } else {
                mp_game_settings_set(&obj, 0xD, *q);
            }
            break;
        case 2:
            q = mp_lobby_context_us->f38;
            mp_clan_refresh_us(q, 0);
            n = *q;
            if (n == -1) {
                g = D_L39_00247A74_006986E0;
                mp_menu_message_box(g, func_0037DF98(0x116F), mp_create_empty_text_us, 4, 0.6f, 0);
                D_L39_00247A74_006986E0->f284 = 0x19;
            } else if (n < p->f2F0) {
                mp_game_settings_set(&obj, 0xD, n);
                mp_game_settings_set(&obj, 0xE, p->f2F0);
            } else {
                mp_game_settings_set(&obj, 0xD, p->f2F0);
                mp_game_settings_set(&obj, 0xE, n);
            }
            t1 = p->f2EC;
            t2 = p->f2F4;
            e = D_L39_00247A74_006986E0->fE8;
            e->f2AC = t1;
            e->f2B0 = t2;
            break;
        }
    }
    mp_game_settings_set(&obj, 0xC, mode);
    ok = 1;
    mp_game_settings_set(&obj, 2, *mp_lobby_context_us->f4C);
    mp_game_settings_pack(&obj, &info);
    if (p->f2A8 == 3) {
        c = mp_game_settings_get(&obj, 0xD);
        d = mp_game_settings_get(&obj, 0xE);
        ok = mp_channel_join_challenge(mp_lobby_context_us->f4C, c, d, &res);
    }
    if (ok) {
        ok = mp_game_create_us(h, &info, count, 0);
        if (!ok) {
            if (p->f2A8 == 3) {
                mp_channel_join_game_chat_us(mp_lobby_context_us->f4C, &res2);
            }
        } else {
            for (i = 1; i < count; i++) {
                char *nm = (char *)mp_lobby_context_us->f30 + 4;
                if (func_00120884(nm) < 10) {
                    func_00120048(label, D_L39_002483C0, nm, i + 1);
                } else {
                    func_00120048(label, mp_guest_name_truncated_format_us, nm, i + 1);
                }
                mp_room_slot_update_us(h, i, label, 0, mp_match_settings_ptr_us.tbl->fD0[i], 0, 0);
            }
            *mp_local_player_count_us = count;
            mp_network_state_us.fAA = count >= 2;
            func_001962F8();
        }
    }
    mp_game_settings_dispose(&obj, 2);
    return ok;
}
/* localdecomp:end func_L39_006986E0 */
