#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_menu_manager_draw.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);

typedef struct {
    u8 pad0[0x60];
    void *f60;
    s32 f64;
    s32 f68;
    s32 f6C;
    s32 f70;
    s32 f74;
} MpButtonWidget;
typedef struct {
    u8 pad0[0x48];
    s32 f48;
} T_00683550;

typedef struct Vt_00685D48 {
    u8 pad_00[0x30];
    s32 (*f30)(void *, void *, void *);
    s32 (*f34)(void *, void *, void *);
} Vt_00685D48;

typedef void (*Fn_00686768)(void *);
typedef struct S_00686768 {
    u8 pad[0x110];
    u8 *screens[1];
} S_00686768;

/* declared by functions of L39_00681758.c, which this file was cut from */
s32 level_sound_play_now(s32, s32, s32);

/* localdecomp:start func_L39_00686768 */
/*
 * mp_menu_manager_draw: Draws the lobby's screens: first the current screen (+0x270) through
 * its draw method (vtable +0x18), then every screen above it, up to the topmost popup (+0x274).
 * The port hooks this function.
 */
void mp_menu_manager_draw(void *self_ptr) {
    S_00686768 *manager = self_ptr;
    u8 *manager_bytes = self_ptr;
    s32 i;
    s32 current = *(s32 *)(manager_bytes + 0x270);
    if (current >= 0) {
        u8 *screen = manager->screens[current];
        u8 *vt = *(u8 **)(screen + 0x60);
        Fn_00686768 draw = *(Fn_00686768 *)(vt + 0x18);
        draw(screen);
    }
    for (i = *(s32 *)(manager_bytes + 0x270) + 1; i <= *(s32 *)(manager_bytes + 0x274); i++) {
        u8 *screen = ((u8 **)(manager_bytes + 0x110))[i];
        u8 *vt = *(u8 **)(screen + 0x60);
        Fn_00686768 draw = *(Fn_00686768 *)(vt + 0x18);
        draw(screen);
    }
}
/* localdecomp:end func_L39_00686768 */

/* localdecomp:start func_L39_00686810 */
/*
 * mp_menu_screen_create: Builds the screen object for a screen id (0 to 42) out of the arena
 * (D_001DC208_sda): allocates its size with `placement_new`, runs the screen's constructor
 * (the table in docs/port/MULTIPLAYER_UI.md lists them) and records the id in the object
 * (+0x108). The arena then moves on to the end of the object (+0x294) and shrinks by its size
 * (+0x298). Returns the object, or 0 for an unknown id.
 */
typedef struct S_00686810 {
    u8 pad0[0x108];
    s32 screen_id;
    u8 pad10C[0x294 - 0x10C];
    s32 arena_next;
    s32 object_size;
} S_00686810;

extern s32 placement_new(s32, s32);
extern S_00686810 *mp_profiles_screen_init(s32);
extern S_00686810 *mp_rules_screen_init(s32);
extern S_00686810 *mp_announcements_screen_init(s32);
extern S_00686810 *mp_ignore_list_screen_init(s32);
extern S_00686810 *mp_buddies_screen_init(s32);
extern S_00686810 *mp_challenges_screen_init(s32);
extern S_00686810 *mp_clan_screen_init(s32);
extern S_00686810 *mp_clan_message_screen_init(s32);
extern S_00686810 *mp_clan_join_screen_init(s32);
extern S_00686810 *mp_clan_lobby_screen_init(s32);
extern S_00686810 *mp_message_box_screen_init(s32);
extern S_00686810 *mp_create_init(s32);
extern S_00686810 *mp_rules_init(s32);
extern S_00686810 *mp_controls_init(s32);
extern S_00686810 *mp_two_choice_init(s32);
extern S_00686810 *mp_weapons_init(s32);
extern S_00686810 *mp_match_rules_init(s32);
extern S_00686810 *mp_error_dialog_init(s32);
extern S_00686810 *mp_find_game_init(s32);
extern S_00686810 *mp_game_info_init(s32);
extern S_00686810 *mp_invite_init(s32);
extern S_00686810 *mp_results_init(s32);
extern S_00686810 *mp_keyboard_init(s32);
extern S_00686810 *mp_local_create_init(s32);
extern S_00686810 *mp_local_players_init(s32);
extern S_00686810 *mp_license_init(s32);
extern S_00686810 *mp_split_setup_init(s32);
extern S_00686810 *mp_main_menu_init(s32);
extern S_00686810 *mp_online_init(s32);
extern S_00686810 *mp_password_init(s32);
extern S_00686810 *mp_player_details_init(s32);
extern S_00686810 *mp_private_message_init(s32);
extern S_00686810 *mp_profile_editor_init(s32);
extern S_00686810 *mp_recent_init(s32);
extern S_00686810 *mp_city_init(s32);
extern S_00686810 *func_L39_006BE7E0(s32);
extern S_00686810 *mp_stats_init(s32);
extern S_00686810 *mp_city_select_init(s32);
extern S_00686810 *mp_clan_invites_init(s32);
extern S_00686810 *mp_titled_list_init(s32);
extern S_00686810 *mp_tips_init(s32);
extern S_00686810 *mp_team_skin_init(s32);
__asm__(".extern D_001DC208_sda, 4");
extern s32 D_001DC208_sda;
__asm__(".extern D_001DC20C_sda, 4");
extern s32 D_001DC20C_sda;

s32 mp_menu_screen_create(void *manager, s32 id) {
    S_00686810 *screen = 0;

    if (id == 0) {
        screen = mp_profiles_screen_init(placement_new(0x33C, D_001DC208_sda));
    } else if (id == 1) {
        screen = mp_rules_screen_init(placement_new(0x2C4, D_001DC208_sda));
    } else if (id == 2) {
        screen = mp_announcements_screen_init(placement_new(0x778, D_001DC208_sda));
    } else if (id == 38) {
        screen = mp_tips_init(placement_new(0x2B8, D_001DC208_sda));
    } else if (id == 3) {
        screen = mp_ignore_list_screen_init(placement_new(0x3BC, D_001DC208_sda));
    } else if (id == 4) {
        screen = mp_buddies_screen_init(placement_new(0x27C8, D_001DC208_sda));
    } else if (id == 5) {
        screen = mp_challenges_screen_init(placement_new(0x169C, D_001DC208_sda));
    } else if (id == 6) {
        screen = mp_clan_screen_init(placement_new(0x3D8, D_001DC208_sda));
    } else if (id == 7) {
        screen = mp_clan_message_screen_init(placement_new(0x2BC, D_001DC208_sda));
    } else if (id == 8) {
        screen = mp_clan_join_screen_init(placement_new(0x408, D_001DC208_sda));
    } else if (id == 9) {
        screen = mp_clan_lobby_screen_init(placement_new(0x4C4, D_001DC208_sda));
    } else if (id == 10) {
        screen = mp_clan_invites_init(placement_new(0x4C0, D_001DC208_sda));
    } else if (id == 11) {
        screen = mp_message_box_screen_init(placement_new(0x2B8, D_001DC208_sda));
    } else if (id == 12) {
        screen = mp_create_init(placement_new(0x62C, D_001DC208_sda));
    } else if (id == 13) {
        screen = mp_rules_init(placement_new(0x2E0, D_001DC208_sda));
    } else if (id == 42) {
        screen = mp_controls_init(placement_new(0x2CC, D_001DC208_sda));
    } else if (id == 41) {
        screen = mp_two_choice_init(placement_new(0x2B0, D_001DC208_sda));
    } else if (id == 14) {
        screen = mp_error_dialog_init(placement_new(0x2D0, D_001DC208_sda));
    } else if (id == 15) {
        screen = mp_find_game_init(placement_new(0x1644, D_001DC208_sda));
    } else if (id == 16) {
        screen = mp_game_info_init(placement_new(0x340, D_001DC208_sda));
    } else if (id == 17) {
        screen = mp_invite_init(placement_new(0x1728, D_001DC208_sda));
    } else if (id == 18) {
        screen = mp_results_init(placement_new(0x494, D_001DC208_sda));
    } else if (id == 19) {
        screen = mp_keyboard_init(placement_new(0x3C0, D_001DC208_sda));
    } else if (id == 20) {
        screen = mp_license_init(placement_new(0x2AC, D_001DC208_sda));
    } else if (id == 21) {
        screen = mp_local_create_init(placement_new(0x2E8, D_001DC208_sda));
    } else if (id == 23) {
        screen = mp_local_players_init(placement_new(0x3C4, D_001DC208_sda));
    } else if (id == 22) {
        screen = mp_split_setup_init(placement_new(0x2A8, D_001DC208_sda));
    } else if (id == 24) {
        screen = mp_main_menu_init(placement_new(0x2B0, D_001DC208_sda));
    } else if (id == 25) {
        screen = mp_online_init(placement_new(0x2898, D_001DC208_sda));
    } else if (id == 26) {
        screen = mp_password_init(placement_new(0x2B0, D_001DC208_sda));
    } else if (id == 27) {
        screen = mp_player_details_init(placement_new(0x2F4, D_001DC208_sda));
    } else if (id == 28) {
        screen = mp_private_message_init(placement_new(0x320, D_001DC208_sda));
    } else if (id == 29) {
        screen = mp_profile_editor_init(placement_new(0x2C8, D_001DC208_sda));
    } else if (id == 30) {
        screen = mp_recent_init(placement_new(0x2B4, D_001DC208_sda));
    } else if (id == 31) {
        screen = mp_city_init(placement_new(0x8768, D_001DC208_sda));
    } else if (id == 33) {
        screen = func_L39_006BE7E0(placement_new(0x304, D_001DC208_sda));
    } else if (id == 34) {
        screen = mp_team_skin_init(placement_new(0x2C4, D_001DC208_sda));
    } else if (id == 39) {
        screen = mp_match_rules_init(placement_new(0x2CC, D_001DC208_sda));
    } else if (id == 35) {
        screen = mp_stats_init(placement_new(0xD54, D_001DC208_sda));
    } else if (id == 36) {
        screen = mp_city_select_init(placement_new(0x3AC, D_001DC208_sda));
    } else if (id == 40) {
        screen = mp_weapons_init(placement_new(0x2B4, D_001DC208_sda));
    } else if (id == 37) {
        screen = mp_titled_list_init(placement_new(0x6B8, D_001DC208_sda));
    }
    if (screen != 0) {
        s32 size = screen->object_size;
        screen->screen_id = id;
        D_001DC208_sda = screen->arena_next;
        D_001DC20C_sda -= size;
    }
    return (s32)screen;
}
/* localdecomp:end func_L39_00686810 */

/* localdecomp:start func_L39_00686E40 */
/*
 * mp_menu_apply_requests: Applies the screen change requests the screens wrote into the
 * manager. +0x284 asks for a screen (0x2C means back one screen, 0x2D nothing): the current
 * screen is closed (vtable +0xF0) and the new one opened (+0xEC); when the table `mp_menu_screen_parent_table`
 * gives it a fixed parent it restarts the stack at depth 0, otherwise it is pushed, or the
 * stack is cut back to an earlier occurrence of the same id. +0x288 replaces the current
 * screen. +0x28C opens a popup above the current screen (the top index +0x274 grows; the popup
 * flag +0x29C is set). Back on a popup removes it. All three requests are cleared afterwards,
 * and a change resets +0x278.
 */
typedef struct MpMenuScreenVtable {
    u8 pad0[0xEC];
    void (*open)(void *);
    void (*close)(void *);
} MpMenuScreenVtable;

typedef struct MpMenuScreen {
    u8 pad0[0x60];
    MpMenuScreenVtable *vt;
    u8 pad64[0x29C - 0x64];
    u8 is_popup;
} MpMenuScreen;

typedef struct MpMenuManager {
    u8 pad0[0x64];
    MpMenuScreen *screens[(0x110 - 0x64) / 4];
    MpMenuScreen *stack[(0x1C0 - 0x110) / 4];
    s32 ids[(0x270 - 0x1C0) / 4];
    s32 current;
    s32 popup_top;
    s32 changed;
    u8 pad27C[8];
    s32 goto_id;
    s32 replace_id;
    s32 popup_id;
} MpMenuManager;

extern s32 mp_menu_screen_parent_table[];

void mp_menu_apply_requests(void *self_ptr) {
    MpMenuManager *manager = self_ptr;
    s32 i;
    s32 parent;

    if (manager->goto_id == 0x2C) {
        if (manager->popup_top > manager->current) {
            manager->stack[manager->popup_top]->vt->close(manager->stack[manager->popup_top]);
            manager->stack[manager->popup_top] = 0;
            manager->ids[manager->popup_top] = 0x2D;
            manager->popup_top--;
        } else if (manager->current >= 0) {
            parent = mp_menu_screen_parent_table[manager->ids[manager->current]];
            manager->stack[manager->current]->vt->close(manager->stack[manager->current]);
            manager->stack[manager->current] = 0;
            manager->ids[manager->current] = 0x2D;
            if (parent != 0x2C) {
                manager->current = 0;
                manager->stack[0] = manager->screens[parent];
                manager->ids[0] = parent;
            } else {
                manager->current--;
            }
            if (manager->current >= 0) {
                manager->stack[manager->current]->is_popup = 0;
                manager->stack[manager->current]->vt->open(manager->stack[manager->current]);
            }
        }
        if (manager->popup_top <= manager->current) {
            manager->popup_top = -1;
        }
    } else if (manager->goto_id != 0x2D) {
        if (manager->current >= 0) {
            manager->stack[manager->current]->vt->close(manager->stack[manager->current]);
        }
        if (mp_menu_screen_parent_table[manager->goto_id] != 0x2C) {
            manager->current = 0;
        } else {
            manager->current++;
            for (i = 0; i < manager->current - 1; i++) {
                if (manager->ids[i] == manager->goto_id) {
                    manager->current = i;
                    break;
                }
            }
        }
        manager->stack[manager->current] = manager->screens[manager->goto_id];
        manager->ids[manager->current] = manager->goto_id;
        manager->stack[manager->current]->is_popup = 0;
        manager->stack[manager->current]->vt->open(manager->stack[manager->current]);
    } else if (manager->replace_id != 0x2D) {
        if (manager->current >= 0) {
            manager->stack[manager->current]->vt->close(manager->stack[manager->current]);
        }
        if (mp_menu_screen_parent_table[manager->replace_id] != 0x2C) {
            manager->current = 0;
        }
        manager->stack[manager->current] = manager->screens[manager->replace_id];
        manager->ids[manager->current] = manager->replace_id;
        manager->stack[manager->current]->is_popup = 0;
        manager->stack[manager->current]->vt->open(manager->stack[manager->current]);
    } else if (manager->popup_id != 0x2D) {
        if (manager->popup_top < manager->current) {
            manager->popup_top = manager->current;
        }
        manager->popup_top++;
        manager->stack[manager->popup_top] = manager->screens[manager->popup_id];
        manager->ids[manager->popup_top] = manager->popup_id;
        manager->stack[manager->popup_top]->is_popup = 1;
        manager->stack[manager->popup_top]->vt->open(manager->stack[manager->popup_top]);
    }
    if (manager->goto_id != 0x2D || manager->replace_id != manager->goto_id || manager->popup_id != manager->replace_id) {
        manager->changed = 0;
    }
    manager->goto_id = 0x2D;
    manager->replace_id = 0x2D;
    manager->popup_id = 0x2D;
}
/* localdecomp:end func_L39_00686E40 */

/* localdecomp:start func_L39_00687268 */
/*
 * mp_menu_run_overlay: Opens the screen menu_id as a popup above the current one (request
 * +0x28C) and runs the menus by itself until it closes: it plays sound 0x15, then each round
 * waits a frame (`mp_net_pump`), runs the manager's update method (vtable +0xE8) and applies
 * the requests (mp_menu_apply_requests), until the popup level (+0x274) is what it was before.
 * It then plays sound 0x14. Callers use it to ask a question and wait for the answer.
 */
extern void mp_menu_apply_requests(void *);
extern s32 level_sound_play_now(s32, s32, s32);
extern void mp_net_pump(void);

void mp_menu_run_overlay(void *manager, s32 menu_id) {
    s32 saved_popup;

    *(s32 *)((u8 *)manager + 0x28C) = menu_id;
    saved_popup = *(s32 *)((u8 *)manager + 0x274);
    mp_menu_apply_requests(manager);
    level_sound_play_now(0x15, 0, 0);
    do {
        mp_net_pump();
        (*(void (**)(void *))(*(u8 **)((u8 *)manager + 0x60) + 0xE8))(manager);
        mp_menu_apply_requests(manager);
    } while (*(s32 *)((u8 *)manager + 0x274) != saved_popup);
    level_sound_play_now(0x14, 0, 0);
}
/* localdecomp:end func_L39_00687268 */

/* localdecomp:start func_L39_006872E8 */
/*
 * mp_menu_message_box: Shows the lobby's message box (screen 11, the object at +0x90) and waits
 * for the player. text1 and text2 are joined with the format `mp_menu_message_box_join_format` when both are not
 * empty, otherwise the one given is used; if both are empty it returns 0. The buttons (Yes, No,
 * OK, Cancel, Retry, Disconnect) come from the bits of the mask arg3, and arg4 and arg5 set the
 * box's two other settings (a byte and a float, for example 1.6 and 0.6 for the box size). It
 * runs the box with mp_menu_run_overlay (screen 11) and returns the button the player chose
 * (`mp_message_box_result`). The port uses it for all its messages.
 */
extern u8 mp_menu_message_box_join_format[];
extern s32 mp_sprintf(u8 *, u8 *, ...);
extern void mp_menu_run_overlay(void *, s32);
extern void mp_message_box_set_text(void *, u8 *);
extern void mp_message_box_configure(void *, s32, f32, s32);
extern s32 mp_message_box_result(void *);

s32 mp_menu_message_box(void *manager, u8 *text1, u8 *text2, s32 buttons, f32 box_size, s32 is_tall) {
    u8 text[0xD0];
    void *box = *(void **)((u8 *)manager + 0x90);

    if (box != 0) {
        if (text1 != 0 && *text1 != 0) {
            if (text2 != 0 && *text2 != 0) {
                mp_sprintf(text, mp_menu_message_box_join_format, text1, text2);
                mp_message_box_set_text(box, text);
            } else {
                mp_message_box_set_text(box, text1);
            }
        } else if (text2 != 0 && *text2 != 0) {
            mp_message_box_set_text(box, text2);
        } else {
            return 0;
        }
        mp_message_box_configure(box, buttons, box_size, is_tall);
        mp_menu_run_overlay(manager, 11);
        return mp_message_box_result(box);
    }
    return 0;
}
/* localdecomp:end func_L39_006872E8 */
