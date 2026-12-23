#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

typedef struct {
    u8 reserved[0xE8];
    void (*callback)(void *);
} State_L39_00679F90;

typedef struct {
    u8 reserved[0x60];
    State_L39_00679F90 *state;
} T;

extern void *D_001E1FD0_sda;
extern void gui_sources_update(void);
extern void func_003ADAE0(s32);
extern void func_L39_005EF018(void);
extern void func_00195AE8(void);
extern void mp_card_poll(void);
extern void mp_lobby_update_us(void *);
extern void func_L39_00679F08_00679F90(void);

/* localdecomp:start func_L39_00679F90 */
/* Runs a sequence of subsystem reset calls (including `gui_sources_update`, func_L39_005EF018 and
 * `mp_card_poll`), calls the callback of the object at address 0x247A74 if one is set, then
 * func_L39_00679F08_00679F90. */
void mp_menu_net_wait_frame_us(void) {
    void *saved = D_001E1FD0_sda;
    T *object;
    gui_sources_update();
    func_003ADAE0(0);
    func_L39_005EF018();
    func_00195AE8();
    mp_card_poll();
    mp_lobby_update_us(saved);
    object = *(T **)0x00247A74;
    if (object != 0) {
        object->state->callback(object);
    }
    func_L39_00679F08_00679F90();
}
/* localdecomp:end func_L39_00679F90 */
