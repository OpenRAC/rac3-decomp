#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_0061A800 */
typedef struct {
    u8 pad_0[0x12C];
    s32 count;                  /* 0x12C */
    u8 pad_130[0x148 - 0x130];
    s32 list[1];                /* 0x148 */
} S;

extern S mp_network_state_us;

/* Returns 1 when the value is in the global list (`mp_network_state_us`.list, count entries), else 0. */
s32 mp_client_present(s32 value) {
    s32 i;
    for (i = 0; i < mp_network_state_us.count; i++) {
        if (mp_network_state_us.list[i] == value) return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_0061A800 */
