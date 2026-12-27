#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_00689D88 */
typedef struct {
    u8 pad0[0x338];
    s32 pending;
} Menu;

typedef struct {
    u8 pad0[0x30];
    void *connection;
    u8 pad34[0x20];
    void *status;
} Network;

extern struct MpLobbyContext *mp_lobby_context_us;
extern Network *D_001E1FD0_sda;
__asm__(".extern D_001E1FD0_sda, 4");
extern char *text_get_us(s32);
extern void mp_menu_status_line_set_us(void *, char *);
extern s32 mp_account_send_two_names_us(void *, void *, void *);
extern void mp_news_reset(void *);
extern void mp_account_reset(void *);

/*
 * Asks the server about two account names and shows the state in the menu's status line. Returns
 * the request's result.
 */
s32 mp_profiles_send_two_names_us(Menu *menu, void *entry, char *name)
{
    s32 result;

    menu->pending++;
    mp_menu_status_line_set_us(menu, text_get_us(0xF70));
    result = mp_account_send_two_names_us(mp_lobby_context_us->account, entry, name);
    if (result != 0) {
        mp_menu_status_line_set_us(menu, text_get_us(0xF71));
    } else {
        mp_news_reset(D_001E1FD0_sda->status);
        mp_account_reset(mp_lobby_context_us->account);
        mp_menu_status_line_set_us(menu, text_get_us(0xF72));
    }
    menu->pending--;
    return result;
}
/* localdecomp:end func_L39_00689D88 */
