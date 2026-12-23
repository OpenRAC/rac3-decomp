#include "common.h"
#include "names/us/levels/level_39.h"

/* NTSC-U counterpart of func_L39_0067C8E8 (src/levels/39_multiplayer_menu/L39_0067BC58.c) */
typedef struct { int a, b, c; } T;

/* localdecomp:start func_L39_00679E30 */
typedef struct { u8 pad[0x25C]; T t; } MpViewContextBackground;
extern MpViewContextBackground mp_view_context_us;
extern void mp_keyboard_polling_stop_us(void);
extern void mp_menu_manager_stop(void);
extern void mp_lobby_detach(void);
extern void func_00392260(s32, s32, s32);

/* Runs a fixed sequence of setup calls (`mp_keyboard_polling_stop_us`, func_00392260 with a global triple,
 * `mp_image_buffers_free`, `mp_menu_manager_stop`, `mp_lobby_detach`, then func_001954A8 and func_001954C0
 * with 0). */
void mp_menu_scene_teardown_us(void) {
    mp_keyboard_polling_stop_us();
    func_00392260(mp_view_context_us.t.a, mp_view_context_us.t.b, mp_view_context_us.t.c);
    mp_image_buffers_free();
    mp_menu_manager_stop();
    mp_lobby_detach();
    func_001954A8(0);
    func_001954C0(0);
}
/* localdecomp:end func_L39_00679E30 */
