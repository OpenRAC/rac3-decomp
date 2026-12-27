#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_006CA580 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ u8 unk_04[0x20];
    /* 0x24 */ u8 unk_24;
    /* 0x25 */ u8 unk_25[0x30 - 0x25];
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u8 unk_32[0x6C - 0x32];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ u8 unk_70[0xC];
    /* 0x7C */ u8 unk_7C[0x10];
} M_L39_006CA580;

extern struct MpLobbyContext *mp_lobby_context_us;
__asm__(".extern D_L39_0024D860, 16");
extern u8 mp_network_state_us[];
extern void mp_strncpy_us(void *, void *, s32);
extern s32 mp_account_login_us(void *, void *, void *);
extern s32 mp_account_logout_us(void *, s32);
extern s32 mp_session_disconnect_us(s32);
extern s32 mp_session_connect_world_us(s32, void *);
extern void mp_news_clear_licence(s32);

/* Copies a 32-byte name, tries to apply it through `mp_account_login_us` (retrying after
 * `mp_account_logout_us` on specific error codes), and on success stores it in the object and the global
 * save block, returning 1; returns 0 on failure. */
s32 mp_account_apply_name_us(M_L39_006CA580 *a0, void *a1, void *a2) {
    u8 buf[0x21];
    struct MpLobbyContext *g = mp_lobby_context_us;
    s32 h = (s32)g->connection;
    void *sel;

    mp_strncpy_us(buf, a1, 0x20);
    buf[0x20] = 0;
    if (mp_account_login_us(a0, buf, a2) == 0) {
        if (a0->unk_6C == -0x3DF) {
            mp_account_logout_us(a0, 0);
        reset:
            g->error = 1;
            if (g->first_error == 0) {
                g->first_error = 1;
            }
            return 0;
        }
        if (a0->unk_6C != -0x3E5) {
            return 0;
        }
        if (mp_account_logout_us(a0, 0) == 0) {
            goto reset;
        }
        if (mp_account_login_us(a0, buf, a2) == 0) {
            return 0;
        }
    }
    if (mp_session_disconnect_us(h) == 0) {
        return 0;
    }
    sel = 0;
    if (a0->unk_30 == 0) {
        if (a0->unk_31 == 0) {
            sel = a0->unk_7C;
        }
    }
    if (mp_session_connect_world_us(h, sel) == 0) {
        return 0;
    }
    mp_strncpy_us(a0->unk_04, buf, 0x20);
    a0->unk_24 = 0;
    mp_strncpy_us(mp_network_state_us + 0x5E, buf, 0xE);
    mp_network_state_us[0x6C] = 0;
    mp_network_state_us[0x80] = 0;
    g->error = 0;
    g->first_error = 0;
    mp_news_clear_licence((s32)mp_lobby_context_us->news);
    return 1;
}
/* localdecomp:end func_L39_006CA580 */
