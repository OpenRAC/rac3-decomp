#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/pad.h"

/* localdecomp:start func_L39_005C32A0 */
extern struct Pad mp_controllers_l39[];
extern struct Pad *mp_active_pad;
extern struct Pad *mp_second_port_pad_level;
extern struct Pad *D_L39_0024116C;

__asm__(".extern D_L39_00241164, 16");
__asm__(".extern D_L39_00241168, 16");
__asm__(".extern D_L39_0024116C, 16");

extern void multitap_init(void);
extern void pad_init(s32);
extern void multitap_open_port(s32);
extern s32 multitap_port_status(s32);
extern s32 pad_port_open(s32, s32, struct Pad *);
extern void pad_reset_input(struct Pad *);

/* Initializes the controllers: multitap and pad libraries, then the 8 pad records (two ports of
   four slots) and the active pad pointers. */
void controllers_init_mp(void) {
    s32 i;
    s32 port;
    s32 slot;
    s32 multitap_status[2];

    multitap_init();
    pad_init(0);
    multitap_open_port(0);
    multitap_status[0] = multitap_port_status(0);
    multitap_open_port(1);
    multitap_status[1] = multitap_port_status(1);
    i = 0;
    do {
        port = i > 3;
        slot = i % 4;
        pad_reset_input(&mp_controllers_l39[i]);
        pad_port_open(port, slot, &mp_controllers_l39[i]);
        mp_controllers_l39[i].slot = slot;
        mp_controllers_l39[i].port = port;
        mp_controllers_l39[i].setup_step = 0;
        mp_controllers_l39[i].multitap = multitap_status[port];
        mp_controllers_l39[i].input_filter = 0;
        mp_controllers_l39[i].input_filter_arg = 0;
        i++;
    } while (i < 8);
    mp_active_pad = mp_controllers_l39;
    D_L39_0024116C = mp_second_port_pad_level = mp_controllers_l39 + 4;
}
/* localdecomp:end func_L39_005C32A0 */
