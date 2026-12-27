#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_00689A88 */
typedef struct {
    u8 key[0x20];
    char name[0x13];
    u8 flags;
    u8 pad34[0x1BC];
} Entry;



typedef struct {
    u8 pad0[0x2B9];
    u8 connected;
    u8 pad2BA[0x7E];
    s32 pending;
} Menu;

extern Entry D_L39_001FC84D[];
extern struct MpLobbyContext *mp_lobby_context_us;
extern void *D_001DC204_sda;
__asm__(".extern D_001DC204_sda, 4");
extern void *D_L39_00247A74_00689A88;
extern char D_L39_00247C70[];
extern void mp_memset_us(void *, s32, s32);
extern void mp_strncpy_us(void *, const void *, s32);
extern s32 mp_strlen_us(const void *);
extern char *text_get_us(s32);
extern s32 mp_menu_text_input(void *, char *, void *, s32, s32, s32, s32);
extern s32 mp_menu_message_box(void *, char *, char *, s32, f32, s32);
extern void mp_menu_status_line_set_us(void *, char *);
extern s32 mp_account_apply_name_us(void *, void *, void *);
extern s32 mp_news_chat_mode_zero_us(void *);
extern s32 mp_clan_refresh_us(void *, s32);
extern void mp_clan_set_opponent(void *, s32, s32);
extern void mp_local_profile_assign(s32, s32);
extern s32 mp_profiles_send_two_names_us(void *, void *, char *);

/* Logs in with a profile, and offers to make a new account if there is none. */
s32 mp_profiles_login_us(Menu *menu, s32 index)
{
    char name[0x11];
    s32 repeat = 1;
    Entry *entry = &D_L39_001FC84D[index];
    s32 result;
    struct MpHero *player;

    menu->pending++;
    mp_memset_us(name, 0, sizeof(name));
    if (D_L39_001FC84D[index].flags & 1) {
        mp_strncpy_us(name, D_L39_001FC84D[index].name, 0x10);
    } else {
        while (!mp_strlen_us(name)) {
            void *ui = D_001DC204_sda;
            mp_menu_text_input(ui, text_get_us(0x1183), name, 3, 0x11, 0, 0);
            if (!mp_strlen_us(name)) {
                ui = D_001DC204_sda;
                mp_menu_message_box(ui, 0, text_get_us(0x1B9E), 4, 0.6f, 0);
            }
        }
    }

    do {
        mp_menu_status_line_set_us(menu, text_get_us(0xF76));
        result = mp_account_apply_name_us(mp_lobby_context_us->account, entry, name);
        if (result != 0) {
            menu->connected = 1;
            mp_news_chat_mode_zero_us(mp_lobby_context_us->news);
            mp_clan_refresh_us(mp_lobby_context_us->clan, 1);
            player = mp_lobby_context_us->clan;
            if (player->collector_uid >= 0 && *(u8 *)&player->matrix_y.y) {
                mp_clan_set_opponent(player, -1, -1);
            }
            mp_local_profile_assign(index, 0);
            repeat = 0;
            mp_menu_status_line_set_us(menu, text_get_us(0xF77));
        } else {
            switch (mp_lobby_context_us->account->error) {
            case -0x3E6: {
                char *prompt;
                void *ui;

                mp_menu_status_line_set_us(menu, text_get_us(0x12D5));
                prompt = text_get_us(0xF61);
                ui = D_L39_00247A74_00689A88;
                mp_menu_message_box(ui, D_L39_00247C70, text_get_us(0x12D5), 4, 0.6f, 0);
                if (mp_menu_message_box(D_L39_00247A74_00689A88, D_L39_00247C70, prompt, 3, 0.6f, 0) == 2) {
                    repeat = 0;
                    mp_menu_status_line_set_us(menu, text_get_us(0xF78));
                } else if (mp_profiles_send_two_names_us(menu, entry, name) == 0) {
                    repeat = 0;
                    mp_menu_status_line_set_us(menu, text_get_us(0xF78));
                }
                break;
            }
            case -0x3D2:
                repeat = 0;
                mp_menu_status_line_set_us(menu, text_get_us(0x12D0));
                break;
            default:
                mp_menu_status_line_set_us(menu, text_get_us(0xF78));
                repeat = 0;
                break;
            }
        }
    } while (repeat);
    menu->pending--;
    return result;
}
/* localdecomp:end func_L39_00689A88 */
