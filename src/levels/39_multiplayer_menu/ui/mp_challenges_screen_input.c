#include "common.h"

/* declared by functions of L39_006921B8.c, which this file was cut from */
typedef struct {
    u8 pad[0x34];
    u8 on;
} M_006921E0;
typedef struct {
    u8 pad[0x38];
    M_006921E0 *mgr;
} G_006921E0;
extern G_006921E0 *D_L39_0024D760;

/* localdecomp:start func_L39_00692420 */
/*
 * mp_challenges_screen_input: Handles one menu event for the CHALLENGES screen (screen 5,
 * vtable D_L39_0047C968) (msg is the event code) and returns 1 when used. The screen has three
 * tabs (state 0 to 2) over lists of challenges. Cross (7) acts on the selected entry according
 * to the tab: state 4 and 1 accept or decline through the challenge calls (func_L39_006CF920,
 * func_L39_006CFAF0, func_L39_006CFCD0), after a confirmation box, while state 2 cancels one of
 * the player's own (func_L39_006D2FA0). Event 8 (Square) switches between the tabs. The helpers
 * func_L39_00692918, func_L39_00692C38 and func_L39_00692F20 refresh the three lists.
 */
extern char D_L39_00247DD8[];
extern char D_L39_00247DE0[];
extern char D_L39_00247DF8[];
extern char D_L39_00247E08[];
extern char D_L39_00247E20[];
extern char D_L39_00247E38[];
extern char D_L39_00247E78[];
extern u8 D_L39_0047C920[];
__asm__(".extern D_L39_00247914, 16");

typedef struct S_00692420_obj S_00692420_obj;

typedef struct S_00692420_vt {
    char pad0[0x1C];
    void (*f1C)(S_00692420_obj *, s32, s32);
    char pad20[0x6C];
    s32 (*f8C)(S_00692420_obj *);
    char pad90[8];
    char *(*f98)(S_00692420_obj *);
    char pad9C[0x18];
    char padB4[4];
    void (*fB8)(S_00692420_obj *, char *);
    char padBC[8];
    s32 (*fC4)(S_00692420_obj *);
} S_00692420_vt;

struct S_00692420_obj {
    s32 f0;
    s32 f4;
    char pad8[0x58];
    S_00692420_vt *f60;
};

typedef struct S_00692420_self {
    char pad0[0x110];
    S_00692420_obj *sent_list;
    S_00692420_obj *received_list;
    S_00692420_obj *accepted_list;
    S_00692420_obj *name_field;
    S_00692420_obj *send_button;
    char pad124[0x16C];
    s32 highlighted_widget;
    char pad294[0x18];
    u8 sent_dirty;
    char pad2AD[3];
    s32 sent_count;
    s32 sent_ids[16];
    char pad2F4[0x204];
    u8 received_dirty;
    char pad4F9[7];
    s32 received_ids[16];
    char pad540[0x20C];
    s32 accepted_ids[16];
    char pad78C[0xC80];
    u8 f140C[16];
    s32 f141C[16];
    s32 f145C[16];
    char f149C[16][0x20];
} S_00692420_self;

typedef struct S_00692420_glob {
    char pad0[0x48];
    void *f48;
} S_00692420_glob;

typedef struct S_00692420_sda204 {
    char pad0[0x94];
    s32 f94;
} S_00692420_sda204;

typedef struct S_00692420_rec {
    char pad0[0x18];
    s32 f18;
    s32 f1C;
} S_00692420_rec;

extern S_00692420_sda204 *D_001DC204_sda;
extern s32 *D_L39_00247914;

extern s32 func_00120048(char *, char *, ...);
extern s32 func_001205B0(s32, char *);
extern s32 func_L39_006928D0(void);
extern void func_L39_00692918(void *);
extern void func_L39_00692C38(void *);
extern void func_L39_00692F20(void *);
extern s32 func_L39_0068AEF8(void *, s32);
extern S_00692420_rec *func_L39_006D2FA0(void *, s32);
extern s32 func_L39_006CF920(void *, s32, char *);
extern void func_L39_006CFAF0(void *, s32, s32, char *);
extern void *func_L39_006D98C8(void *, s32);
extern s32 func_L39_006872E8(s32 *, char *, u8 *, s32, s32, f32);
extern void func_L39_0069B960(s32, s32, s32, s32, s32);
extern void func_L39_006CFCD0(void *, s32);

s32 func_L39_00692420(S_00692420_self *menu, s32 event)
{
    char message[64];
    M_006921E0 *clan;

    if (func_L39_006928D0() != 0) {
        return 1;
    }
    func_L39_00692918(menu);
    func_L39_00692C38(menu);
    func_L39_00692F20(menu);
    clan = D_L39_0024D760->mgr;

    if (clan->on != 0 && menu->sent_count < 16) {
        if (menu->name_field->f4 < 3) {
            menu->name_field->f60->f1C(menu->name_field, 3, 0);
        }
        if (func_001205B0(menu->name_field->f60->fC4(menu->name_field), D_L39_00247DD8) != 0) {
            if (menu->send_button->f4 < 3) {
                menu->send_button->f60->f1C(menu->send_button, 3, 0);
            }
        } else {
            if (menu->send_button->f4 >= 3) {
                menu->send_button->f60->f1C(menu->send_button, 2, 0);
            }
        }
    } else {
        menu->name_field->f60->fB8(menu->name_field, D_L39_00247DD8);
        if (menu->name_field->f4 >= 3) {
            menu->name_field->f60->f1C(menu->name_field, 2, 0);
        }
        if (menu->send_button->f4 >= 3) {
            menu->send_button->f60->f1C(menu->send_button, 2, 0);
        }
    }

    if (func_L39_0068AEF8(menu, event) == 1) {
        return 1;
    }
    if (event == 7) {
        /* Widget 4 is the send button (challenges the clan named in widget 3), 1 the received
           list (accept) and 2 the accepted list (set up the match). */
        s32 widget_index = menu->highlighted_widget;
        if (widget_index == 4) {
            s32 clan_name = menu->name_field->f60->fC4(menu->name_field);
            if (func_001205B0(clan_name, D_L39_00247DD8) != 0) {
                S_00692420_rec *other_clan = func_L39_006D2FA0(clan, clan_name);
                if (other_clan != 0 && other_clan->f18 == 0 && func_L39_006CF920(clan, other_clan->f1C, D_L39_00247DE0) != 0) {
                    menu->sent_dirty = 1;
                }
            }
            return 1;
        }
        if (widget_index == 1) {
            s32 row;
            s32 challenge_id;
            row = menu->received_list->f60->f8C(menu->received_list);
            challenge_id = -1;
            if (row >= 0) {
                challenge_id = menu->received_ids[row];
            }
            if (challenge_id >= 0) {
                func_L39_006CFAF0(clan, challenge_id, 1, D_L39_00247DF8);
            }
            menu->received_dirty = 1;
            return 1;
        }
        if (widget_index == 2) {
            s32 row;
            s32 challenge_id;
            row = menu->accepted_list->f60->f8C(menu->accepted_list);
            challenge_id = -1;
            if (row >= 0) {
                challenge_id = menu->accepted_ids[row];
            }
            if (menu->f140C[row] == 1) {
                if (challenge_id >= 0) {
                    s32 contact_id = menu->f145C[row];
                    if (func_L39_006D98C8(((S_00692420_glob *)D_L39_0024D760)->f48, contact_id) == 0) {
                        func_00120048(message, D_L39_00247E08, menu->f149C[row]);
                        func_L39_006872E8(D_L39_00247914, message, D_L39_0047C920, 4, 0, 0.6f);
                    } else {
                        func_L39_0069B960(D_001DC204_sda->f94, 3, challenge_id, menu->f141C[row], contact_id);
                        D_L39_00247914[0x284 / 4] = 12;
                    }
                }
            } else {
                func_00120048(message, D_L39_00247E20, menu->f149C[row]);
                func_L39_006872E8(D_L39_00247914, message, D_L39_00247E38, 4, 0, 0.6f);
            }
            return 1;
        }
        return 0;
    }
    /* Square revokes the highlighted sent challenge, or answers the highlighted received one
       with 3 (probably decline). */
    if (event == 8) {
        s32 widget_index = menu->highlighted_widget;
        if (widget_index == 0) {
            s32 row;
            s32 challenge_id;
            row = menu->sent_list->f60->f8C(menu->sent_list);
            challenge_id = -1;
            if (row >= 0) {
                challenge_id = menu->sent_ids[row];
            }
            if (challenge_id >= 0) {
                func_L39_006CFCD0(clan, challenge_id);
                menu->name_field->f60->fB8(menu->name_field, menu->sent_list->f60->f98(menu->sent_list));
            }
            menu->sent_dirty = 1;
            return 1;
        }
        if (widget_index == 1) {
            s32 row;
            s32 challenge_id;
            row = menu->received_list->f60->f8C(menu->received_list);
            challenge_id = -1;
            if (row >= 0) {
                challenge_id = menu->received_ids[row];
            }
            if (challenge_id >= 0) {
                func_L39_006CFAF0(clan, challenge_id, 3, D_L39_00247E78);
            }
            menu->received_dirty = widget_index;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_00692420 */
