#include "common.h"
#include "names/us/levels/level_39.h"

/* localdecomp:start func_L39_00689D88 */
typedef struct {
    u8 pad0[0x338];
    s32 pending;
} Menu_00689D88;

typedef struct {
    u8 pad0[0x30];
    void *connection;
    u8 pad34[0x20];
    void *status;
} Network_00689D88;

extern Network_00689D88 *mp_lobby_context_us;
extern Network_00689D88 *D_001E1FD0_sda;
__asm__(".extern D_001E1FD0_sda, 4");
extern char *func_0037DF98(s32);
extern void mp_menu_status_line_set(void *, char *);
extern s32 func_L39_006CA210(void *, void *, void *);
extern void mp_news_reset(void *);
extern void mp_account_reset(void *);

s32 func_L39_00689D88(Menu_00689D88 *menu, void *entry, char *name)
{
    s32 result;

    menu->pending++;
    mp_menu_status_line_set(menu, func_0037DF98(0xF70));
    result = func_L39_006CA210(mp_lobby_context_us->connection, entry, name);
    if (result != 0) {
        mp_menu_status_line_set(menu, func_0037DF98(0xF71));
    } else {
        mp_news_reset(D_001E1FD0_sda->status);
        mp_account_reset(mp_lobby_context_us->connection);
        mp_menu_status_line_set(menu, func_0037DF98(0xF72));
    }
    menu->pending--;
    return result;
}
/* localdecomp:end func_L39_00689D88 */
