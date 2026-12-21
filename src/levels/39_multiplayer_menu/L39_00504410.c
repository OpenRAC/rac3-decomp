#include "common.h"

typedef struct S_00504410 {
    u8 pad[0x20];
    u8 *f20;
    void (*f24)(void);
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
    s32 f38;
} S_00504410;

/* localdecomp:start func_L39_00504410 */
extern u8 D_L39_0050C0B8[];
extern void func_L39_0050C110(void);
extern S_00504410 *func_L39_004DBA08(void);

/* lib_state_init_defaults: Resets the library state record (from func_L39_004DBA08): sets its table pointer (+0x20) to D_L39_0050C0B8, its hook (+0x24) to func_L39_0050C110 and clears the five words at +0x28 .. +0x38. Returns 1. */
s32 func_L39_00504410(void) {
    S_00504410 *state = func_L39_004DBA08();

    state->f20 = D_L39_0050C0B8;
    state->f24 = func_L39_0050C110;
    state->f28 = 0;
    state->f2C = 0;
    state->f30 = 0;
    state->f34 = 0;
    state->f38 = 0;
    return 1;
}
/* localdecomp:end func_L39_00504410 */
