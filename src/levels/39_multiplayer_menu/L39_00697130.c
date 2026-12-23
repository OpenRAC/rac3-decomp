#include "common.h"

/* localdecomp:start func_L39_00697130 */
/*
 * mp_clan_lobby_screen_input: Handles one menu event for %s (msg is the event code) and returns
 * 1 when used. It is the largest of the clan pages: Cross (7) acts on the highlighted widget,
 * opening the member's details (screen 27), the clan's chat and invitation operations
 * (func_L39_006CF0A0, func_L39_006CF238, func_L39_006D0228), or, for the leader, the question
 * boxes (mp_menu_message_box, the titled list func_L39_00687800 to pick a new leader and the
 * two-choice popup func_L39_006878A0) before kick, leave and disband calls. The helpers
 * func_L39_006979B0, func_L39_00697B28, func_L39_00697B80, func_L39_00697E10, func_L39_006980F8
 * and func_L39_006983B8 handle the highlight moves, the clan checks and the list refreshes.
 */
typedef struct W_00697130 W_00697130;
typedef struct V_00697130 {
    char pad0[0x1C];
    void (*f1C)(W_00697130 *, s32, s32);
    char pad20[0x10];
    void (*f30)(W_00697130 *, f32 *, f32 *);
    char pad34[0x58];
    s32 (*f8C)(W_00697130 *);
    char pad90[0x8];
    s32 (*f98)(W_00697130 *);
    s32 (*f9C)(W_00697130 *, f32 *, f32 *);
    char padA0[0x18];
    void (*fB8)(W_00697130 *, void *);
} V_00697130;
struct W_00697130 {
    s32 f0;
    s32 f4;
    char pad8[0x58];
    V_00697130 *f60;
};
typedef struct O_00697130 {
    char pad0[0x110];
    W_00697130 *f110[17];
    char pad154[0x290 - 0x154];
    s32 focus;
    char pad294[0x2A8 - 0x294];
    u8 f2A8;
    char pad2A9[0x2B0 - 0x2A9];
    s32 member_count;
    s32 member_ids[66];
    s32 member_names[65];
    s32 member_id;
} O_00697130;
typedef struct M_00697130 {
    s32 clan_id;
} M_00697130;
typedef struct G_00697130 {
    char pad0[0x30];
    s32 *f30;
    char pad34[4];
    M_00697130 *f38;
    char pad3C[0xC];
    void *f48;
    void *f4C;
    char pad50[4];
    void *f54;
} G_00697130;
typedef struct St_00697130 {
    char pad0[0x284];
    s32 f284;
    s32 f288;
} St_00697130;
typedef struct S204_00697130 {
    char pad0[0xD0];
    void *fD0;
    char padD4[0xC];
    void *fE0;
    void *fE4;
} S204_00697130;
typedef struct P_00697130 {
    char pad0[0x34];
    s32 f34;
    char pad38[0x80 - 0x38];
    u8 f80;
} P_00697130;

extern G_00697130 *D_L39_0024D760;
__asm__(".extern D_L39_0024D760, 16");
extern St_00697130 *D_L39_00247914;
__asm__(".extern D_L39_00247914, 16");
extern S204_00697130 *D_001DC204_sda;
extern G_00697130 *D_001E2050_sda;
extern P_00697130 D_001A5CD0;
extern u8 D_001A5D50[];
extern char D_L39_00248030[];
extern char D_L39_00248038[];

extern void func_L39_00697E10(O_00697130 *);
extern void func_L39_00697B80(O_00697130 *);
extern void func_L39_006980F8(O_00697130 *);
extern s32 func_L39_00697B28(O_00697130 *);
extern void func_L39_0068A4A8(O_00697130 *, s32, s32, f32, f32, f32, f32, s32);
extern s32 func_L39_006979B0(O_00697130 *, s32);
extern s32 func_L39_0068AEF8(O_00697130 *, s32);
extern s32 func_L39_00688340(s32, s32, s32);
extern void func_L39_006B5288(void *, s32, s32);
extern s32 func_L39_006DC308(void *, s32, s32 *);
extern void func_L39_006BD408(void *, s32);
extern char *func_00381FF0(s32);
extern void *func_001206F4(void *, void *);
extern void *func_00120D28(void *, void *, s32);
extern s32 func_00120048(u8 *, char *, ...);
extern s32 func_L39_00687450(St_00697130 *, char *, u8 *, s32, s32, s32, s32);
extern s32 func_L39_006DD608(void *, u8 *, s32);
extern void func_L39_006D2EB8(M_00697130 *, u8 *);
extern void func_L39_006983B8(O_00697130 *);
extern s32 func_L39_006D2F18(M_00697130 *, s32 *, s32 *);
extern void func_L39_006D9E68(void *, s32, u8 *, s32);
extern s32 func_L39_006D2EF0(M_00697130 *, s32, s32);
extern void func_L39_0068B2F8(O_00697130 *, s32, s32);
extern s32 func_L39_006DC228(void *, s32, s32, s32 *);
extern s32 func_L39_006878A0(St_00697130 *, char *, char *, s32);
extern s32 func_L39_006872E8(St_00697130 *, void *, char *, s32, s32, f32);
extern void func_L39_006CF0A0(M_00697130 *);
extern void func_L39_006CEA18(M_00697130 *, s32);
extern s32 func_L39_00687800(St_00697130 *, char *, s32 *, s32, s32);
extern s32 func_L39_006CF238(M_00697130 *, s32, s32);
extern void func_L39_006D0228(M_00697130 *, s32);
extern void func_L39_00689F00(O_00697130 *, s32, s32, s32, f32, f32, f32, f32, f32, f32);

/* Handles one menu event for the clan lobby screen (screen 9), the leader's page, and returns 1
   when used. Cross (7) acts on the highlighted widget: member details, clan channel, edit the
   clan tag, open pages 10 and 7, issue or withdraw a challenge, join the challenge channel, or
   disband the clan or pass on leadership. Event 8 on a member other than the player asks before
   removing them. */
s32 func_L39_00697130(O_00697130 *menu, s32 event)
{
    u8 name[16];
    u8 tag_label[16];
    u8 withdraw_message[128];
    u8 disband_message[256];
    s32 clan_world_id;
    s32 opponent_clan_id, opponent_leader_id;
    s32 join_opponent_clan_id, join_opponent_leader_id;
    s32 challenge_world_id;
    f32 list_x, list_y;
    f32 button_x, button_y;
    M_00697130 *clan = D_L39_0024D760->f38;
    s32 row_count;
    s32 focus;
    s32 arrow_flags;
    s32 button_arrow_flags;
    s32 row;
    s32 i;
    s32 first_enabled;
    s32 last_enabled;
    s32 widget_state;

    func_L39_00697E10(menu);
    func_L39_00697B80(menu);
    func_L39_006980F8(menu);
    if (func_L39_00697B28(menu)) {
        return 1;
    }
    row_count = menu->member_count;
    if (row_count > 12) {
        row_count = 12;
    }
    if (row_count < 1) {
        row_count = 1;
    }
    func_L39_0068A4A8(menu, 0, row_count, 0.274f, 0.244999975f, 0.048f, 0.325000018f, 0x331465B7);
    if (func_L39_006979B0(menu, event)) {
        return 1;
    }
    if (func_L39_0068AEF8(menu, event)) {
        return 1;
    }
    if (event == 7) {
        func_L39_00688340(4, 0, 0);
        switch (menu->focus) {
        case 1:
            if (menu->member_id >= 0) {
                func_L39_006B5288(D_001DC204_sda->fD0, menu->member_id, 1);
                D_L39_00247914->f284 = 0x1B;
            }
            return 1;
        case 9:
            if (clan->clan_id != -1) {
                if (func_L39_006DC308(D_001E2050_sda->f4C, clan->clan_id, &clan_world_id)) {
                    func_L39_006BD408(D_001DC204_sda->fE4, clan_world_id);
                    D_L39_00247914->f284 = 0x20;
                }
            }
            return 1;
        case 15: {
            u8 *stored_tag = D_001A5D50;
            s32 tag_ok;

            St_00697130 *g;

            func_001206F4(name, stored_tag);
            g = D_L39_00247914;
            func_L39_00687450(g, func_00381FF0(0x168F), name, 0, 5, 0, 0);
            tag_ok = 1;
            if (name[0] != 0) {
                tag_ok = func_L39_006DD608(D_L39_0024D760->f54, name, 0);
            }
            if (tag_ok) {
                func_L39_006D2EB8(clan, name);
                func_00120D28(stored_tag, name, 5);
                stored_tag[5] = 0;
                func_00120048(tag_label, D_L39_00248030, name);
                menu->f110[7]->f60->fB8(menu->f110[7], tag_label);
            }
            return 1;
        }
        case 10:
            D_L39_00247914->f284 = 10;
            return 1;
        case 11:
            D_L39_00247914->f284 = 7;
            return 1;
        case 12:
            func_L39_006983B8(menu);
            return 1;
        case 13:
            opponent_leader_id = -1;
            opponent_clan_id = -1;
            if (func_L39_006D2F18(clan, &opponent_clan_id, &opponent_leader_id)) {
                func_00120048(withdraw_message, D_L39_00248038, 0x4D, func_00381FF0(0x1733));
                func_L39_006D9E68(D_L39_0024D760->f48, opponent_leader_id, withdraw_message, 0);
            }
            func_L39_006D2EF0(clan, -1, -1);
            menu->f110[12]->f60->f1C(menu->f110[12], 3, 0);
            menu->f110[13]->f60->f1C(menu->f110[13], 0, 0);
            menu->f110[14]->f60->f1C(menu->f110[14], 2, 0);
            menu->f110[8]->f60->fB8(menu->f110[8], func_00381FF0(0x1328));
            func_L39_0068B2F8(menu, 12, 0);
            return 1;
        case 14:
            if (func_L39_006D2F18(clan, &join_opponent_clan_id, &join_opponent_leader_id)) {
                if (func_L39_006DC228(D_001E2050_sda->f4C, join_opponent_clan_id, clan->clan_id, &challenge_world_id)) {
                    func_L39_006BD408(D_001DC204_sda->fE0, challenge_world_id);
                    D_L39_00247914->f284 = 0x1F;
                }
            }
            return 1;
        case 16: {
            s32 choice = 0;
            s32 j;

            if (menu->member_count >= 2) {
                St_00697130 *g = D_L39_00247914;
                char *t0 = func_00381FF0(0xFD2);
                char *t1 = func_00381FF0(0x1706);
                choice = func_L39_006878A0(g, t0, t1, 0);
            }
            if (choice == 0) {
                St_00697130 *g = D_L39_00247914;
                char *t0 = func_00381FF0(0x1037);
                char *t1 = func_00381FF0(0x1031);
                if (func_L39_006872E8(g, t0, t1, 3, 0, 0.6f) == 1) {
                    func_00120048(disband_message, D_L39_00248038, 0x4D, func_00381FF0(0x1732));
                    for (j = 0; j < menu->member_count; j++) {
                        if (menu->member_ids[j] != D_001A5CD0.f34) {
                            func_L39_006D9E68(D_001E2050_sda->f48, menu->member_ids[j], disband_message, 1);
                        }
                    }
                    func_L39_006D2EF0(clan, -1, -1);
                    func_L39_006CF0A0(clan);
                    func_L39_006CEA18(clan, 0);
                    D_L39_00247914->f288 = 8;
                }
            } else if (choice == 1) {
                St_00697130 *g = D_L39_00247914;
                s32 new_leader_row = func_L39_00687800(g, func_00381FF0(0x1707), menu->member_names, menu->member_count, 0);
                if (new_leader_row >= 0) {
                    func_L39_006D2EF0(clan, -1, -1);
                    func_L39_006CF238(clan, menu->member_ids[new_leader_row], menu->member_names[new_leader_row]);
                    func_L39_006CEA18(clan, 0);
                    D_L39_00247914->f288 = 6;
                }
            }
            D_001A5CD0.f80 = 0;
            return 1;
        }
        }
    }
    focus = menu->focus;
    if (event == 8 && focus == 1 && menu->member_id >= 0 && menu->member_id != *D_001E2050_sda->f30) {
        char *fmt = func_00381FF0(0x1038);
        St_00697130 *g;
        char *t1;

        func_00120048(name, fmt, menu->f110[1]->f60->f98(menu->f110[1]));
        g = D_L39_00247914;
        t1 = func_00381FF0(0x1031);
        if (func_L39_006872E8(g, name, t1, 3, 0, 0.6f) == 1) {
            func_L39_006D0228(D_L39_0024D760->f38, menu->member_id);
            menu->f2A8 = 1;
        }
        return 1;
    }
    if (focus == 1) {
        W_00697130 **p = menu->f110;

        menu->f110[1]->f60->f9C(menu->f110[1], &list_x, &list_y);
        p += menu->focus;
        row = (*p)->f60->f8C(*p);
        arrow_flags = 0;
        if (row > 0) {
            arrow_flags = focus;
        }
        if (row < menu->member_count - 1) {
            arrow_flags |= 2;
        }
        func_L39_00689F00(menu, arrow_flags, 3, 3, 0.274f, list_y + -0.001f, 0.325000018f, 0.032f, 0.04f, 1.0f);
    } else {
        menu->f110[menu->focus]->f60->f30(menu->f110[menu->focus], &button_x, &button_y);
        first_enabled = -1;
        last_enabled = -1;
        for (i = 9; i < 17; i++) {
            if ((widget_state = menu->f110[i]->f4) == 3 || widget_state == 4 || widget_state == 5) {
                if (first_enabled == -1) {
                    first_enabled = i;
                }
                last_enabled = i;
            }
        }
        button_arrow_flags = menu->focus != first_enabled;
        if (menu->focus != last_enabled) {
            button_arrow_flags |= 2;
        }
        func_L39_00689F00(menu, button_arrow_flags, 3, 3, button_x, button_y + 0.0005f, 0.405f, 0.032f, 0.041f, 1.0f);
    }
    return 0;
}
/* localdecomp:end func_L39_00697130 */
