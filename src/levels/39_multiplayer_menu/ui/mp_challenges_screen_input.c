#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_challenges_screen_input.h"
#include "structs/globals_network.h"
#include "structs/globals_ui.h"

/* declared by functions of L39_006921B8.c, which this file was cut from */
extern struct MpLobbyContext *mp_lobby_context;

/* localdecomp:start func_L39_00692420 */
extern char mp_challenges_empty_text[];
extern char mp_challenge_send_message[];
extern char mp_challenge_accept_message[];
extern char mp_challenge_leader_offline_format[];
extern char mp_challenge_leader_must_start_format[];
extern char mp_challenge_leader_must_start_text[];
extern char mp_challenge_decline_message[];
extern u8 mp_challenge_leaders_offline_text[];
__asm__(".extern D_L39_00247914, 16");

typedef struct S_00692420_obj S_00692420_obj;

typedef struct S_00692420_vt {
    char pad0[0x1C];
    void (*unk_1C)(S_00692420_obj *, s32, s32);
    char pad20[0x6C];
    s32 (*unk_8C)(S_00692420_obj *);
    char pad90[8];
    char *(*unk_98)(S_00692420_obj *);
    char pad9C[0x18];
    char padB4[4];
    void (*unk_B8)(S_00692420_obj *, char *);
    char padBC[8];
    s32 (*unk_C4)(S_00692420_obj *);
} S_00692420_vt;

struct S_00692420_obj {
    s32 unk_00;
    s32 unk_04;
    char pad8[0x58];
    S_00692420_vt *unk_60;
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
    u8 unk_140C[16];
    s32 unk_141C[16];
    s32 unk_145C[16];
    char unk_149C[16][0x20];
} S_00692420_self;



typedef struct S_00692420_rec {
    char pad0[0x18];
    s32 unk_18;
    s32 clan_id;
} S_00692420_rec;

extern struct MpMenuManager *mp_menu_manager_sda;
extern s32 *mp_menu_manager;

extern s32 mp_sprintf(char *, char *, ...);
extern s32 mp_strcmp(s32, char *);
extern s32 mp_challenges_screen_go_back(void);
extern void mp_challenges_list_a_refresh(void *);
extern void mp_challenges_list_b_refresh(void *);
extern void mp_challenges_list_c_refresh(void *);
extern s32 mp_menu_input(void *, s32);
extern S_00692420_rec *mp_clan_find_by_name(void *, s32);
extern s32 mp_clan_challenge(void *, s32, char *);
extern void mp_clan_answer_challenge(void *, s32, s32, char *);
extern void *mp_player_lookup_find_by_id(void *, s32);
extern s32 mp_menu_message_box(s32 *, char *, u8 *, s32, s32, f32);
extern void mp_create_prepare(s32, s32, s32, s32, s32);
extern void mp_clan_revoke_challenge(void *, s32);

/*
 * Input of the challenges: accepts, refuses or takes back a challenge. Returns 1 if used. The
 * screen has three tabs (state 0 to 2) over lists of challenges.
 */
s32 mp_challenges_screen_input(S_00692420_self *menu, s32 event)
{
    char message[64];
    struct MpLobbyContextClan *clan;

    if (mp_challenges_screen_go_back() != 0) {
        return 1;
    }
    mp_challenges_list_a_refresh(menu);
    mp_challenges_list_b_refresh(menu);
    mp_challenges_list_c_refresh(menu);
    clan = mp_lobby_context->clan;

    if (clan->is_leader != 0 && menu->sent_count < 16) {
        if (menu->name_field->unk_04 < 3) {
            menu->name_field->unk_60->unk_1C(menu->name_field, 3, 0);
        }
        if (mp_strcmp(menu->name_field->unk_60->unk_C4(menu->name_field), mp_challenges_empty_text) != 0) {
            if (menu->send_button->unk_04 < 3) {
                menu->send_button->unk_60->unk_1C(menu->send_button, 3, 0);
            }
        } else {
            if (menu->send_button->unk_04 >= 3) {
                menu->send_button->unk_60->unk_1C(menu->send_button, 2, 0);
            }
        }
    } else {
        menu->name_field->unk_60->unk_B8(menu->name_field, mp_challenges_empty_text);
        if (menu->name_field->unk_04 >= 3) {
            menu->name_field->unk_60->unk_1C(menu->name_field, 2, 0);
        }
        if (menu->send_button->unk_04 >= 3) {
            menu->send_button->unk_60->unk_1C(menu->send_button, 2, 0);
        }
    }

    if (mp_menu_input(menu, event) == 1) {
        return 1;
    }
    if (event == 7) {
        /* Widget 4 is the send button (challenges the clan named in widget 3), 1 the received
           list (accept) and 2 the accepted list (set up the match). */
        s32 widget_index = menu->highlighted_widget;
        if (widget_index == 4) {
            s32 clan_name = menu->name_field->unk_60->unk_C4(menu->name_field);
            if (mp_strcmp(clan_name, mp_challenges_empty_text) != 0) {
                S_00692420_rec *other_clan = mp_clan_find_by_name(clan, clan_name);
                if (other_clan != 0 && other_clan->unk_18 == 0 && mp_clan_challenge(clan, other_clan->clan_id, mp_challenge_send_message) != 0) {
                    menu->sent_dirty = 1;
                }
            }
            return 1;
        }
        if (widget_index == 1) {
            s32 row;
            s32 challenge_id;
            row = menu->received_list->unk_60->unk_8C(menu->received_list);
            challenge_id = -1;
            if (row >= 0) {
                challenge_id = menu->received_ids[row];
            }
            if (challenge_id >= 0) {
                mp_clan_answer_challenge(clan, challenge_id, 1, mp_challenge_accept_message);
            }
            menu->received_dirty = 1;
            return 1;
        }
        if (widget_index == 2) {
            s32 row;
            s32 challenge_id;
            row = menu->accepted_list->unk_60->unk_8C(menu->accepted_list);
            challenge_id = -1;
            if (row >= 0) {
                challenge_id = menu->accepted_ids[row];
            }
            if (menu->unk_140C[row] == 1) {
                if (challenge_id >= 0) {
                    s32 contact_id = menu->unk_145C[row];
                    if (mp_player_lookup_find_by_id(((struct MpLobbyContext *)mp_lobby_context)->accounts, contact_id) == 0) {
                        mp_sprintf(message, mp_challenge_leader_offline_format, menu->unk_149C[row]);
                        mp_menu_message_box(mp_menu_manager, message, mp_challenge_leaders_offline_text, 4, 0, 0.6f);
                    } else {
                        mp_create_prepare((s32)mp_menu_manager_sda->screens[12], 3, challenge_id, menu->unk_141C[row], contact_id);
                        mp_menu_manager[0x284 / 4] = 12;
                    }
                }
            } else {
                mp_sprintf(message, mp_challenge_leader_must_start_format, menu->unk_149C[row]);
                mp_menu_message_box(mp_menu_manager, message, mp_challenge_leader_must_start_text, 4, 0, 0.6f);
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
            row = menu->sent_list->unk_60->unk_8C(menu->sent_list);
            challenge_id = -1;
            if (row >= 0) {
                challenge_id = menu->sent_ids[row];
            }
            if (challenge_id >= 0) {
                mp_clan_revoke_challenge(clan, challenge_id);
                menu->name_field->unk_60->unk_B8(menu->name_field, menu->sent_list->unk_60->unk_98(menu->sent_list));
            }
            menu->sent_dirty = 1;
            return 1;
        }
        if (widget_index == 1) {
            s32 row;
            s32 challenge_id;
            row = menu->received_list->unk_60->unk_8C(menu->received_list);
            challenge_id = -1;
            if (row >= 0) {
                challenge_id = menu->received_ids[row];
            }
            if (challenge_id >= 0) {
                mp_clan_answer_challenge(clan, challenge_id, 3, mp_challenge_decline_message);
            }
            menu->received_dirty = widget_index;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_00692420 */
