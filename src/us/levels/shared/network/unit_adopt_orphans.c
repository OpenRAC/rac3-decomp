#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0066C5B0 (src/levels/shared/L39_0066C4D8.c) */
typedef struct NetHeirState {
    u8 pad0[8];
    s32 f8;
    u8 pad1[0x11C];
    s32 f128;
} NetHeirState;
extern NetHeirState mp_network_state_us;

/* localdecomp:start func_L39_00669CA8 */
typedef struct {
    s32 f0;
    u8 pad4[0x2C];
    u8 f30;
    u8 f31;
    u8 pad32[10];
    s32 f3C;
    s32 f40;
} NetHeirUnit;

extern NetHeirUnit net_units_us[];
extern s32 net_client_is_heir_us(s32);
extern void unit_send_ownership_us(void *);

/* Loops over the 50 entries of `net_units_us` and, for each one marked 1 whose time check passes,
 * copies the mark, stores the time and calls `unit_send_ownership_us` on its object. */
void unit_adopt_orphans_us(void) {
    s32 i;

    for (i = 0; i < 50; i++) {
        u8 f = net_units_us[i].f31;
        if (f == 1 && net_client_is_heir_us(net_units_us[i].f3C) != 0) {
            net_units_us[i].f30 = f;
            net_units_us[i].f3C = mp_network_state_us.f8;
            unit_send_ownership_us((void *)net_units_us[i].f0);
        }
    }
}
/* localdecomp:end func_L39_00669CA8 */
