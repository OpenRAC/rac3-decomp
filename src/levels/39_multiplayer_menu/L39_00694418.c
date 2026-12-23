#include "common.h"

/* localdecomp:start func_L39_00694418 */
/*
 * Checks the clan record before a clan screen is used: if it is busy (+0x34) it asks for screen
 * 9 (clan lobby) and returns 1; if the player has no clan (+0 below 0) it shows the message
 * 0x1732 and asks for screen 25 (the Online Play hub) and returns 1; otherwise returns 0.
 */
typedef struct { s32 clan_id; u8 pad[0x30]; u8 is_leader; } S_00694418b;
typedef struct { u8 pad[0x38]; S_00694418b *f38; } S_00694418a;
typedef struct { u8 pad[0x288]; s32 requested_screen; } S_00694418c;
extern S_00694418a *D_L39_0024D760_00694418;
extern S_00694418c *D_L39_00247914;
extern S_00694418c *D_001DC204_sda;
extern char D_L39_00247EE0[];
extern void *func_00381FF0(s32);
extern s32 func_L39_006872E8(S_00694418c *, void *, char *, s32, s32, f32);
/* Sends the player elsewhere when a clan screen does not apply: if the leader flag (+0x34,
   probably) is set it asks for screen 9 (clan lobby) and returns 1; if the player has no clan
   (id below 0) it shows message 0x1732, asks for screen 25 (the Online Play hub) and returns 1;
   otherwise returns 0. */
s32 func_L39_00694418(void)
{
    S_00694418b *clan = D_L39_0024D760_00694418->f38;
    if (clan->is_leader != 0) {
        D_001DC204_sda->requested_screen = 9;
        return 1;
    }
    if (clan->clan_id < 0) {
        S_00694418c *manager = D_L39_00247914;
        func_L39_006872E8(manager, func_00381FF0(0x1732), D_L39_00247EE0, 4, 0, 0.6f);
        D_L39_00247914->requested_screen = 0x19;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_00694418 */

/* localdecomp:start func_L39_006944B0 */
/*
 * Updates the details panel of the highlighted clan member on the CLAN MEMBERS and CLAN STATS
 * screen (screen 6): looks the member up in the lobby tables (func_L39_006D98C8,
 * func_L39_006D9328, func_L39_006D6CF8, func_L39_006D4380) and writes the member's name, rank
 * and level (func_L39_006CC120 to func_L39_006CC158 read the level).
 */
typedef struct W_006944B0 W_006944B0;
typedef struct {
    u8 pad0[0x8C];
    s32 (*get)(W_006944B0 *);
    u8 pad1[0xB4 - 0x90];
    void (*clear)(W_006944B0 *);
    void (*text)(W_006944B0 *, char *);
} WV_006944B0;
struct W_006944B0 {
    u8 pad[0x60];
    WV_006944B0 *vt;
};
typedef struct {
    u8 pad0[0x114];
    W_006944B0 *f114;
    u8 pad1[4];
    W_006944B0 *f11c;
    W_006944B0 *f120;
    u8 pad2[0x290 - 0x124];
    s32 focus;
    u8 pad3[0x2C8 - 0x294];
    s32 f2c8[(0x3D0 - 0x2C8) / 4];
    s32 shown_member_id;
    s32 member_id;
} S_006944B0;
typedef struct {
    u8 pad[0x3BC];
    u8 f3bc;
} M_006944B0;
typedef struct {
    u8 pad[0x40];
    s32 f40;
    s32 f44;
} A_006944B0;
typedef struct {
    u8 pad[0x1C];
    s32 f1c;
} R_006944B0;
typedef struct {
    u8 pad0[0x30];
    s32 *f30;
    u8 pad1[4];
    M_006944B0 *f38;
    void *f3c;
    u8 pad2[4];
    void *f44;
    void *f48;
} G_006944B0;
typedef struct {
    u8 pad[0x1E0];
} B_006944B0;
extern G_006944B0 *D_L39_0024D760;
extern char D_L39_00247EF0[];
extern A_006944B0 *func_L39_006D98C8(void *, s32);
extern A_006944B0 *func_L39_006D9328(void *, s32);
extern R_006944B0 *func_L39_006D6CF8(void *, s32, s32, s32);
extern void *func_L39_006D4380(void *, s32);
extern void *func_L39_006CC120(B_006944B0 *);
extern void func_L39_006CC4F8(B_006944B0 *, void *);
extern s32 func_L39_006CC350(B_006944B0 *, s32);
extern void func_L39_006CC158(B_006944B0 *, s32);
extern void *func_00381FF0(s32);
extern int func_00120048(char *, char *, ...);

void func_L39_006944B0(S_006944B0 *menu)
{
    G_006944B0 *lobby = D_L39_0024D760;
    void *players = lobby->f48;
    A_006944B0 *location;
    A_006944B0 *account;
    s32 member_status;
    s32 world_id;
    s32 game_setting;
    char rank_text[16];
    B_006944B0 settings;

    if (menu->focus == 1 && menu->f114->vt->get(menu->f114) >= 0) {
        menu->member_id = menu->f2c8[menu->f114->vt->get(menu->f114)];
    }
    if (lobby->f38->f3bc) {
        return;
    }
    if (menu->member_id < 0) {
        menu->f11c->vt->clear(menu->f11c);
        menu->f120->vt->clear(menu->f120);
        return;
    }
    if (menu->member_id == menu->shown_member_id) {
        return;
    }
    member_status = 0;
    location = func_L39_006D98C8(players, menu->member_id);
    world_id = -1;
    account = func_L39_006D9328(players, menu->member_id);
    menu->shown_member_id = menu->member_id;
    if (location) {
        world_id = location->f44;
        if (location->f40 == 0) {
            member_status = 3;
        } else {
            member_status = location->f40 == 1 ? 2 : 0;
        }
    } else if (account) {
        member_status = account->f40;
    }
    if (account) {
        R_006944B0 *rank = func_L39_006D6CF8(lobby->f44, menu->member_id, 1, 0);
        if (rank) {
            func_00120048(rank_text, D_L39_00247EF0, rank->f1c);
            menu->f120->vt->text(menu->f120, rank_text);
        } else {
            menu->f120->vt->clear(menu->f120);
        }
    }
    if (*D_L39_0024D760->f30 == menu->member_id) {
        menu->f11c->vt->text(menu->f11c, func_00381FF0(0xFAE));
    } else if (member_status == 0) {
        menu->f11c->vt->text(menu->f11c, func_00381FF0(0xFAD));
    } else if (member_status == 1) {
        menu->f11c->vt->text(menu->f11c, func_00381FF0(0xF76));
    } else if (member_status == 2) {
        menu->f11c->vt->text(menu->f11c, func_00381FF0(0xFAF));
    } else if (member_status == 3) {
        s32 ok = 1;
        if (world_id >= 0) {
            void *game_info = func_L39_006D4380(lobby->f3c, world_id);
            if (game_info) {
                func_L39_006CC120(&settings);
                func_L39_006CC4F8(&settings, game_info);
                game_setting = func_L39_006CC350(&settings, 3);
                ok = ok && game_setting <= 7;
                func_L39_006CC158(&settings, 2);
            }
        }
        if (ok) {
            menu->f11c->vt->text(menu->f11c, func_00381FF0(0xFB0));
        } else {
            menu->f11c->vt->text(menu->f11c, func_00381FF0(0xFB1));
        }
    }
}
/* localdecomp:end func_L39_006944B0 */
