#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_gameplay.h"


/* localdecomp:start func_L39_00679E30 */
extern struct MpViewContext mp_view_context_us;
extern void mp_keyboard_polling_stop_us(void);
extern void mp_menu_manager_stop(void);
extern void mp_lobby_detach(void);
extern void gfx_set_fill_color_us(s32, s32, s32);

/* Runs a fixed sequence of setup calls (`mp_keyboard_polling_stop_us`, `gfx_set_fill_color` with a global triple,
 * `mp_image_buffers_free`, `mp_menu_manager_stop`, `mp_lobby_detach`, then `net_set_wait_begin_us` and `net_set_wait_update_us`
 * with 0). */
void mp_menu_scene_teardown_us(void) {
    mp_keyboard_polling_stop_us();
    gfx_set_fill_color_us(mp_view_context_us.red, mp_view_context_us.green, mp_view_context_us.blue);
    mp_image_buffers_free();
    mp_menu_manager_stop();
    mp_lobby_detach();
    net_set_wait_begin_us(0);
    net_set_wait_update_us(0);
}
/* localdecomp:end func_L39_00679E30 */
