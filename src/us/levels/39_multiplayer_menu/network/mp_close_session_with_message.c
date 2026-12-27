#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_006899D8 */
typedef struct {
    u8 unk_00[0x2B8];
    u8 unk_2B8;
    u8 unk_2B9[0x338 - 0x2B9];
    s32 timer;
} Menu;

extern struct MpLobbyContext *mp_lobby_context_us;
__asm__(".extern D_L39_0024D860, 16");
extern char *text_get_us(s32);
extern void mp_menu_status_line_set_us(void *, char *);
extern s32 mp_session_close_session_us(s32, s32);

/* Shows a menu message: prints one text, adds 1 to a counter, calls `mp_session_close_session_us`, then prints
 * the success text or the failure text by its result, clears a flag, decrements the counter and
 * returns the result. */
s32 mp_close_session_with_message_us(Menu *obj) {
    s32 r;

    mp_menu_status_line_set_us(obj, text_get_us(0xF6D));
    obj->timer++;
    r = mp_session_close_session_us((s32)mp_lobby_context_us->connection, 0);
    if (r != 0) {
        mp_menu_status_line_set_us(obj, text_get_us(0xF6E));
    } else {
        mp_menu_status_line_set_us(obj, text_get_us(0xF6F));
    }
    obj->unk_2B8 = 0;
    obj->timer--;
    return r;
}
/* localdecomp:end func_L39_006899D8 */
