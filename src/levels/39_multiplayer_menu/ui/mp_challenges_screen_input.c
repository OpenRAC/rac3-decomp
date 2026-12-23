#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_challenges_screen_input.h"

/* declared by functions of L39_006921B8.c, which this file was cut from */
typedef struct {
    u8 pad[0x34];
    u8 on;
} ChallengesClanService;
typedef struct {
    u8 pad[0x38];
    ChallengesClanService *mgr;
} ChallengesLobbyContext;
extern ChallengesLobbyContext *mp_lobby_context;

/* localdecomp:start func_L39_00692420 */
/*
 * mp_challenges_screen_input: Handles one menu event for the CHALLENGES screen (screen 5,
 * vtable `mp_challenges_screen_vtable`) (msg is the event code) and returns 1 when used. The screen has three
 * tabs (state 0 to 2) over lists of challenges. Cross (7) acts on the selected entry according
 * to the tab: state 4 and 1 accept or decline through the challenge calls (`mp_clan_challenge`,
 * `mp_clan_answer_challenge`, `mp_clan_revoke_challenge`), after a confirmation box, while state 2 cancels one of
 * the player's own (`mp_clan_find_by_name`). Event 8 (Square) switches between the tabs. The helpers
 * `mp_challenges_list_a_refresh`, `mp_challenges_list_b_refresh` and `mp_challenges_list_c_refresh` refresh the three lists.
 */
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

extern S_00692420_sda204 *mp_menu_manager_sda;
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

s32 mp_challenges_screen_input(S_00692420_self *menu, s32 event)
{
    char message[64];
    ChallengesClanService *clan;

    if (mp_challenges_screen_go_back() != 0) {
        return 1;
    }
    mp_challenges_list_a_refresh(menu);
    mp_challenges_list_b_refresh(menu);
    mp_challenges_list_c_refresh(menu);
    clan = mp_lobby_context->mgr;

    if (clan->on != 0 && menu->sent_count < 16) {
        if (menu->name_field->f4 < 3) {
            menu->name_field->f60->f1C(menu->name_field, 3, 0);
        }
        if (mp_strcmp(menu->name_field->f60->fC4(menu->name_field), mp_challenges_empty_text) != 0) {
            if (menu->send_button->f4 < 3) {
                menu->send_button->f60->f1C(menu->send_button, 3, 0);
            }
        } else {
            if (menu->send_button->f4 >= 3) {
                menu->send_button->f60->f1C(menu->send_button, 2, 0);
            }
        }
    } else {
        menu->name_field->f60->fB8(menu->name_field, mp_challenges_empty_text);
        if (menu->name_field->f4 >= 3) {
            menu->name_field->f60->f1C(menu->name_field, 2, 0);
        }
        if (menu->send_button->f4 >= 3) {
            menu->send_button->f60->f1C(menu->send_button, 2, 0);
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
            s32 clan_name = menu->name_field->f60->fC4(menu->name_field);
            if (mp_strcmp(clan_name, mp_challenges_empty_text) != 0) {
                S_00692420_rec *other_clan = mp_clan_find_by_name(clan, clan_name);
                if (other_clan != 0 && other_clan->f18 == 0 && mp_clan_challenge(clan, other_clan->f1C, mp_challenge_send_message) != 0) {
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
                mp_clan_answer_challenge(clan, challenge_id, 1, mp_challenge_accept_message);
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
                    if (mp_player_lookup_find_by_id(((S_00692420_glob *)mp_lobby_context)->f48, contact_id) == 0) {
                        mp_sprintf(message, mp_challenge_leader_offline_format, menu->f149C[row]);
                        mp_menu_message_box(mp_menu_manager, message, mp_challenge_leaders_offline_text, 4, 0, 0.6f);
                    } else {
                        mp_create_prepare(mp_menu_manager_sda->f94, 3, challenge_id, menu->f141C[row], contact_id);
                        mp_menu_manager[0x284 / 4] = 12;
                    }
                }
            } else {
                mp_sprintf(message, mp_challenge_leader_must_start_format, menu->f149C[row]);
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
            row = menu->sent_list->f60->f8C(menu->sent_list);
            challenge_id = -1;
            if (row >= 0) {
                challenge_id = menu->sent_ids[row];
            }
            if (challenge_id >= 0) {
                mp_clan_revoke_challenge(clan, challenge_id);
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
                mp_clan_answer_challenge(clan, challenge_id, 3, mp_challenge_decline_message);
            }
            menu->received_dirty = widget_index;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_00692420 */
