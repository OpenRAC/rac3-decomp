#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005C32A0 */
typedef struct {
    u8 pad0[0x198];
    s32 x198;
    u8 pad19C[0x54C - 0x19C];
    u8 port;
    u8 pad54D[3];
    u8 multitap_status;
    u8 pad551[6];
    u8 slot;
    u8 pad558[0x56C - 0x558];
    s32 x56C;
    s32 x570;
    u8 pad574[0x5C0 - 0x574];
} PadPort;

extern PadPort mp_controllers_l39[];
extern PadPort *mp_active_pad;
extern PadPort *mp_second_port_pad_level;
extern PadPort *D_L39_0024116C;

__asm__(".extern D_L39_00241164, 16");
__asm__(".extern D_L39_00241168, 16");
__asm__(".extern D_L39_0024116C, 16");

extern void multitap_init(void);
extern void pad_init(s32);
extern void multitap_open_port(s32);
extern s32 multitap_port_status(s32);
extern s32 pad_port_open(s32, s32, PadPort *);
extern void pad_reset_input(PadPort *);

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
        mp_controllers_l39[i].x198 = 0;
        mp_controllers_l39[i].multitap_status = multitap_status[port];
        mp_controllers_l39[i].x56C = 0;
        mp_controllers_l39[i].x570 = 0;
        i++;
    } while (i < 8);
    mp_active_pad = mp_controllers_l39;
    D_L39_0024116C = mp_second_port_pad_level = mp_controllers_l39 + 4;
}
/* localdecomp:end func_L39_005C32A0 */
