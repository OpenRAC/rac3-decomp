#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

typedef struct {
    u8 reserved[0xE8];
    void (*callback)(void *);
} MenuObjectClass;

typedef struct {
    u8 reserved[0x60];
    MenuObjectClass *state;
} MenuObject;

extern MenuObject *D_001DC1E4_sda;
extern void func_00195AE8(void);
extern void mp_card_poll_us(void);
extern void gui_sources_update(void);
extern void front_gui_update_context_us(s32);
extern void sound_update_mp_us(void);
extern void mp_lobby_update_us(void *);

/* localdecomp:start func_L39_00679E90 */
/* Runs a fixed sequence of per-frame calls (func_00195AE8, `mp_card_poll_us`, `gui_sources_update`,
 * `front_gui_update_context_us`, `sound_update_mp_us`), calls `mp_lobby_update_us` on the current global object if any,
 * and then invokes the callback in the chosen object's state. */
void mp_menu_update_step_us(void) {
    MenuObject *object;
    func_00195AE8();
    mp_card_poll_us();
    gui_sources_update();
    front_gui_update_context_us(0);
    sound_update_mp_us();
    object = *(MenuObject **)BY_VERSION(0x0024D860, 0x253CE0, 0x294060);
    if (object != 0) {
        mp_lobby_update_us(object);
        object = *(MenuObject **)BY_VERSION(0x00247A74, 0x24DEFC, 0x28E234);
    } else {
        object = D_001DC1E4_sda;
    }
    if (object != 0) {
        object->state->callback(object);
    }
}
/* localdecomp:end func_L39_00679E90 */
