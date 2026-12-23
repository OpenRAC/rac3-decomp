#include "common.h"
#include "names/levels/level_39.h"

typedef struct LibStateRecord {
    u8 pad[0x20];
    u8 *f20;
    void (*f24)(void);
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
    s32 f38;
} LibStateRecord;

/* localdecomp:start func_L39_00504410 */
extern u8 lib_state_default_table[];
extern void RSA_free(void);
extern LibStateRecord *crypto_get_globals(void);

/* lib_state_init_defaults: Resets the library state record (from `crypto_get_globals`): sets its table pointer (+0x20) to `lib_state_default_table`, its hook (+0x24) to `RSA_free` and clears the five words at +0x28 .. +0x38. Returns 1. */
s32 lib_state_init_defaults(void) {
    LibStateRecord *state = crypto_get_globals();

    state->f20 = lib_state_default_table;
    state->f24 = RSA_free;
    state->f28 = 0;
    state->f2C = 0;
    state->f30 = 0;
    state->f34 = 0;
    state->f38 = 0;
    return 1;
}
/* localdecomp:end func_L39_00504410 */
