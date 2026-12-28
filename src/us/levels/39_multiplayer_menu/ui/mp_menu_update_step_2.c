#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

typedef struct {
    u8 reserved[0xE8];
    void (*callback)(void *);
} State;

typedef struct {
    u8 reserved[0x60];
    State *state;
} T;

extern void *D_001E1FD0_sda;
extern void gui_sources_update(void);
extern void front_gui_update_context_us(s32);
extern void sound_update_mp_us(void);
extern void func_00195AE8(void);
extern void mp_card_poll_us(void);
extern void mp_lobby_update_us(void *);
extern void func_L39_00679F08_00679F90(void);

/* localdecomp:start func_L39_00679F90 */
/* Runs a sequence of subsystem reset calls (including `gui_sources_update`, `sound_update_mp_us` and
 * `mp_card_poll_us`), calls the callback of the object at address 0x247A74 if one is set, then
 * func_L39_00679F08_00679F90. */
void mp_menu_net_wait_frame_us(void) {
    void *saved = D_001E1FD0_sda;
    T *object;
    gui_sources_update();
    front_gui_update_context_us(0);
    sound_update_mp_us();
    func_00195AE8();
    mp_card_poll_us();
    mp_lobby_update_us(saved);
    object = *(T **)BY_VERSION(0x00247A74, 0x24DEFC, 0x28E234);
    if (object != 0) {
        object->state->callback(object);
    }
    func_L39_00679F08_00679F90();
}
/* localdecomp:end func_L39_00679F90 */
