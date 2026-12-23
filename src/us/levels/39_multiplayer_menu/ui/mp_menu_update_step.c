#include "common.h"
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
extern void mp_card_poll(void);
extern void gui_sources_update(void);
extern void func_003ADAE0(s32);
extern void func_L39_005EF018(void);
extern void mp_lobby_update_us(void *);

/* localdecomp:start func_L39_00679E90 */
/* Runs a fixed sequence of per-frame calls (func_00195AE8, `mp_card_poll`, `gui_sources_update`,
 * func_003ADAE0, func_L39_005EF018), calls `mp_lobby_update_us` on the current global object if any,
 * and then invokes the callback in the chosen object's state. */
void mp_menu_update_step_us(void) {
    MenuObject *object;
    func_00195AE8();
    mp_card_poll();
    gui_sources_update();
    func_003ADAE0(0);
    func_L39_005EF018();
    object = *(MenuObject **)0x0024D860;
    if (object != 0) {
        mp_lobby_update_us(object);
        object = *(MenuObject **)0x00247A74;
    } else {
        object = D_001DC1E4_sda;
    }
    if (object != 0) {
        object->state->callback(object);
    }
}
/* localdecomp:end func_L39_00679E90 */
