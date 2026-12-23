#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

typedef struct { int a, b, c; } T;

/* localdecomp:start func_L39_0067C8E8 */
/*
 * A menu start-of-frame step: runs `mp_keyboard_polling_stop`, passes the three words at +0x25C of
 * `mp_view_context` to `gfx_set_fill_color`, then calls `mp_image_buffers_free`, `mp_menu_manager_stop` and
 * `mp_lobby_detach`, and finally `net_set_wait_begin`(0) and `net_set_wait_update`(0).
 */
typedef struct { u8 pad[0x25C]; T t; } MpViewContextBackground;
extern MpViewContextBackground mp_view_context;
extern void mp_keyboard_polling_stop(void);
extern void mp_menu_manager_stop(void);
extern void mp_lobby_detach(void);
extern void gfx_set_fill_color(s32, s32, s32);

void mp_front_end_shutdown(void) {
    mp_keyboard_polling_stop();
    gfx_set_fill_color(mp_view_context.t.a, mp_view_context.t.b, mp_view_context.t.c);
    mp_image_buffers_free();
    mp_menu_manager_stop();
    mp_lobby_detach();
    net_set_wait_begin(0);
    net_set_wait_update(0);
}
/* localdecomp:end func_L39_0067C8E8 */
