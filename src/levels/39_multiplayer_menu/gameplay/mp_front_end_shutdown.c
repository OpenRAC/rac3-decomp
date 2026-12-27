#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "structs/globals_gameplay.h"


/* localdecomp:start func_L39_0067C8E8 */
extern struct MpViewContext mp_view_context;
extern void mp_keyboard_polling_stop(void);
extern void mp_menu_manager_stop(void);
extern void mp_lobby_detach(void);
extern void gfx_set_fill_color(s32, s32, s32);

/*
 * Closes the multiplayer menu: keyboard, images, menu manager and lobby. A menu start-of-frame
 * step: runs `mp_keyboard_polling_stop`, passes the three words of `mp_view_context` to
 * `gfx_set_fill_color`, then calls `mp_image_buffers_free`, `mp_menu_manager_stop` and
 * `mp_lobby_detach`, and finally `net_set_wait_begin`(0) and `net_set_wait_update`(0).
 */
void mp_front_end_shutdown(void) {
    mp_keyboard_polling_stop();
    gfx_set_fill_color(mp_view_context.red, mp_view_context.green, mp_view_context.blue);
    mp_image_buffers_free();
    mp_menu_manager_stop();
    mp_lobby_detach();
    net_set_wait_begin(0);
    net_set_wait_update(0);
}
/* localdecomp:end func_L39_0067C8E8 */
