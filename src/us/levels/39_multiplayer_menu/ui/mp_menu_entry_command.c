#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_00689E60 */
typedef struct {
    u8 pad0[0x18];
    s32 unk_18;
} Rec;
typedef struct {
    u8 pad0[0x30];
    struct MpLobbyContextAccount *unk_30;
    u8 pad34[0x14];
    void *unk_48;
    u8 pad4C[8];
    void *service;
} G_L39_00689E60;
typedef struct {
    u8 pad0[0x338];
    s32 timer;
} Menu;

extern struct MpLobbyContext *mp_lobby_context_us;
extern G_L39_00689E60 *D_001E1FD0_sda;
__asm__(".extern D_L39_0024D860, 16");
__asm__(".extern D_L39_00247A74_00689E60, 16");
__asm__(".extern D_001E1FD0_sda, 4");
extern u8 D_L39_001FC84D[];
extern void *D_L39_00247A74_00689E60;
extern Rec *func_L39_006D7138_00689E60(void *, u8 *);
extern void mp_memset_us(void *, s32, s32);
extern void mp_strncpy_us(void *, void *, s32);
extern char *text_get_us(s32);
extern void mp_menu_text_input(void *, char *, void *, s32, s32, s32, s32);
extern void mp_menu_status_line_set_us(void *, char *);
extern s32 mp_account_request_blocking_us(void *, u8 *, void *);
extern void mp_news_reset(void *);
extern void mp_account_reset(void *);

/* Probably handles one entry of a menu: looks up a record for entry idx, builds a name, and runs a
 * command whose outcome prints messages from text_get strings; returns 1 early when the record is
 * missing or has a negative value. */
s32 mp_menu_entry_command_us(Menu *obj, s32 idx) {
    u8 local[0x20];
    s32 off = idx * 0x1F0;
    u8 *entry = D_L39_001FC84D + off;
    Rec *rec;
    s32 ok;
    s32 ret;

    obj->timer++;
    rec = func_L39_006D7138_00689E60(mp_lobby_context_us->accounts, entry);
    ok = 0;
    if (rec != 0) {
        ok = rec->unk_18 >= 0;
    }
    if ((u8)ok == 0) {
        return 1;
    }
    mp_memset_us(local, 0, 0x11);
    if (*(D_L39_001FC84D + 0x33 + off) & 1) {
        mp_strncpy_us(local, D_L39_001FC84D + 0x20 + off, 0x10);
    } else {
        void *p = D_L39_00247A74_00689E60;

        mp_menu_text_input(p, text_get_us(0x1183), local, 3, 0x11, 0, 0);
    }
    mp_menu_status_line_set_us(obj, text_get_us(0xF73));
    ret = mp_account_request_blocking_us(mp_lobby_context_us->account, entry, local);
    if (ret == 0) {
        if (D_001E1FD0_sda->unk_30->unk_130 == -0x3D2) {
            mp_menu_status_line_set_us(obj, text_get_us(0x12D0));
            mp_news_reset(mp_lobby_context_us->news);
            mp_account_reset(mp_lobby_context_us->account);
        } else {
            mp_menu_status_line_set_us(obj, text_get_us(0xF75));
        }
    } else {
        mp_menu_status_line_set_us(obj, text_get_us(0xF74));
    }
    obj->timer--;
    return ret;
}
/* localdecomp:end func_L39_00689E60 */
