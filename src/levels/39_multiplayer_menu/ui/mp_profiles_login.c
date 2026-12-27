#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_profiles_login.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L39_0068C4E0 */
typedef struct {
    u8 pad0[0x1D];
    u8 key[0x20];
    u8 name[0x13];
    u8 flags;
    u8 pad51[0x1F0 - 0x51];
} MpProfileRecord;
typedef struct {
    u8 pad0[0x30];
    u8 *unk_30;
    u8 pad34[0x4];
    u8 *clan;
    u8 pad3C[0x18];
    u8 *service;
} MpLobbyContext;

extern MpProfileRecord mp_player_profiles[];
__asm__(".extern D_L39_0024D760, 16");
extern MpLobbyContext *mp_lobby_context;
__asm__(".extern D_001DC204_sda, 4");
extern void *mp_menu_manager;
extern void mp_memset(void *, s32, s32);
void mp_strncpy(s32, s32, s32);
extern s32 mp_strlen(void *);
extern char *text_get(s32);
extern s32 mp_menu_text_input(void *, char *, void *, s32, s32, s32, s32);
extern s32 mp_menu_message_box(void *, s32, char *, s32, s32, f32);
extern void mp_menu_status_line_set(void *, char *);
extern s32 mp_account_sign_in(void *, void *, s32);
extern s32 mp_news_chat_mode_zero(void *);
extern s32 mp_clan_refresh(void *, s32);
extern void mp_clan_set_opponent(void *, s32, s32);
extern void mp_local_profile_assign(s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x6C];
    /* 0x6C */ s32 state;
} MpLobbyContextUnk30;


/*
 * Logs in with a profile, and offers to make a new account if there is none. A profile with a
 * stored name uses it; otherwise the player is asked for a name with the on-screen keyboard (text
 * 0x1183, up to 16 characters) until a non-empty one is entered (an empty one shows text 0x1B9E).
 * While it runs the status text is 0xF76.
 */
s32 mp_profiles_login(struct MpProfilesLoginScreen *screen, s32 profile)
{
    u8 account_name[0x11];
    u8 *key = mp_player_profiles[profile].key;
    struct MpClan *clan;
    s32 signed_in;
    struct MpMenuManager *manager;

    (screen->timer)++;
    mp_memset(account_name, 0, 0x11);
    if (mp_player_profiles[profile].flags & 1) {
        mp_strncpy((s32)account_name, (s32)mp_player_profiles[profile].name, 0x10);
    } else {
        while (!mp_strlen(account_name)) {
            manager = mp_menu_manager;
            mp_menu_text_input(manager, text_get(0x1183), account_name, 3, 0x11, 0, 0);
            if (!mp_strlen(account_name)) {
                manager = mp_menu_manager;
                mp_menu_message_box(manager, 0, text_get(0x1B9E), 4, 0, 0.6f);
            }
        }
    }
    mp_menu_status_line_set(screen, text_get(0xF76));
    signed_in = mp_account_sign_in(mp_lobby_context->unk_30, key, (s32)account_name);
    do {
        if (signed_in) {
            screen->connected = 1;
            mp_news_chat_mode_zero(mp_lobby_context->service);
            mp_clan_refresh(mp_lobby_context->clan, 1);
            clan = mp_lobby_context->clan;
            if (clan->clan_id >= 0 && clan->is_leader) {
                mp_clan_set_opponent(clan, -1, -1);
            }
            mp_local_profile_assign(profile, 0);
            mp_menu_status_line_set(screen, text_get(0xF77));
        } else {
            switch (((MpLobbyContextUnk30 *)mp_lobby_context->unk_30)->state) {
            case -0x3E6:
                mp_menu_status_line_set(screen, text_get(0x12D5));
                break;
            case -0x3D2:
                mp_menu_status_line_set(screen, text_get(0x12D0));
                break;
            default:
                mp_menu_status_line_set(screen, text_get(0xF78));
                break;
            }
        }
    } while (0);
    (screen->timer)--;
    return signed_in;
}
/* localdecomp:end func_L39_0068C4E0 */

LINKER_REMNANT("asm/levels", func_L39_0068C708);
