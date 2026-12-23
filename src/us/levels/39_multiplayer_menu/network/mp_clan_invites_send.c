#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006CA060 (src/levels/39_multiplayer_menu/L39_006CA060.c) */
extern s32 *mp_lobby_context_us;
extern u8 *D_L39_00247A74_006C7570;

/* localdecomp:start func_L39_006C7570 */
extern s32 mp_local_account_id_us[];
extern u8 D_L39_00249A18_006C7570[];
extern s32 func_0037DF98(s32);
s32 mp_menu_message_box(s32 *, s32, s32, s32, s32, f32);
s32 mp_ladder_read_stats_us(void *, s32, s32, void *);
void mp_clan_invite_us(void *, s32, void *);

typedef struct ClanInvitesHeaderData {
    s32 x0;
    s32 n;
    u8 **items;
} ClanInvitesHeaderData;

/* Checks whether an id can be added to a list: returns 0 when it is already current or shown in a
 * list, shows a message popup via `mp_menu_message_box` with text from text_get, otherwise adds it via
 * `mp_clan_invite_us` and returns 1. */
s32 mp_clan_invites_send_us(u8 *arg0, s32 arg1)
{
    u8 buf[0x190];
    u8 *mgr;
    s32 *cur;
    u8 *t;
    ClanInvitesHeaderData *e;
    s8 found;
    s32 hit;
    s32 dup;
    s32 i;
    s32 j;
    s32 n;
    s32 *m1;
    s32 *m2;
    s32 *m3;

    if (arg1 == mp_local_account_id_us[0]) {
        return 0;
    }
    mgr = (u8 *)mp_lobby_context_us;
    cur = *(s32 **)(mgr + 0x38);
    if (mp_ladder_read_stats_us(*(void **)(mgr + 0x44), arg1, 0, buf)) {
        if (*(s32 *)(buf + 0x30) == *cur) {
            return 0;
        }
        if (*(s32 *)(buf + 0x30) >= 0) {
            m1 = (s32 *)D_L39_00247A74_006C7570;
            mp_menu_message_box(m1, func_0037DF98(0xFA5), func_0037DF98(0x1874), 4, 0, 0.6f);
            return 0;
        }
        t = *(u8 **)(mgr + 0x40);
        hit = 0;
        e = 0;
        if (t[0] != 0 && *(s32 *)(t + 4) >= 0) {
            e = (ClanInvitesHeaderData *)(t + 0x28 + *(s32 *)(t + 4) * 12);
        }
        if (e != 0) {
            for (i = 0; i < e->n; i++) {
                if (*(s32 *)(e->items[i] + 0x1C) == arg1) {
                    hit = 1;
                    break;
                }
            }
        }
        found = hit;
        if (found) {
            m2 = (s32 *)D_L39_00247A74_006C7570;
            mp_menu_message_box(m2, func_0037DF98(0xFA5), func_0037DF98(0x1875), 4, 0, 0.6f);
            return 0;
        }
        n = *(s32 *)(arg0 + 0x2B0);
        dup = 0;
        for (j = 0; j < n; j++) {
            dup |= ((s32 *)(arg0 + 0x2B4))[j] == arg1;
        }
        if (dup) {
            return 1;
        }
        mp_clan_invite_us(cur, arg1, cur + 1);
        arg0[0x2A8] = 1;
        return 1;
    }
    m3 = (s32 *)D_L39_00247A74_006C7570;
    mp_menu_message_box(m3, func_0037DF98(0xFA5), (s32)D_L39_00249A18_006C7570, 4, 0, 0.6f);
    return 0;
}
/* localdecomp:end func_L39_006C7570 */
