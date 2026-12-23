#include "common.h"
#include "names/us/levels/level_39.h"

/* localdecomp:start func_L39_006899D8 */
typedef struct {
    u8 p0[0x2B8];
    u8 f2B8;
    u8 p2B9[0x338 - 0x2B9];
    s32 f338;
} Menu_L39_006899D8;
typedef struct {
    u8 p0[0x50];
    s32 f50;
} G_L39_006899D8;

extern G_L39_006899D8 *mp_lobby_context_us;
__asm__(".extern D_L39_0024D860, 16");
extern char *func_0037DF98(s32);
extern void mp_menu_status_line_set(void *, char *);
extern s32 mp_session_close_session_us(s32, s32);

/* Shows a menu message: prints one text, adds 1 to a counter, calls `mp_session_close_session_us`, then prints
 * the success text or the failure text by its result, clears a flag, decrements the counter and
 * returns the result. */
s32 func_L39_006899D8(Menu_L39_006899D8 *obj) {
    s32 r;

    mp_menu_status_line_set(obj, func_0037DF98(0xF6D));
    obj->f338++;
    r = mp_session_close_session_us(mp_lobby_context_us->f50, 0);
    if (r != 0) {
        mp_menu_status_line_set(obj, func_0037DF98(0xF6E));
    } else {
        mp_menu_status_line_set(obj, func_0037DF98(0xF6F));
    }
    obj->f2B8 = 0;
    obj->f338--;
    return r;
}
/* localdecomp:end func_L39_006899D8 */
