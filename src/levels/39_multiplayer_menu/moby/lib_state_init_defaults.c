#include "common.h"
#include "names/levels/level_39.h"
#include "structs/moby_types.h"


/* localdecomp:start func_L39_00504410 */
extern u8 lib_state_default_table[];
extern void RSA_free(void);
extern LibStateRecord *crypto_get_globals(void);

/*
 * Resets the library state record (from `crypto_get_globals`): sets its table pointer to
 * `lib_state_default_table`, its hook to `RSA_free` and clears the five words .. +0x38. Returns 1.
 */
s32 lib_state_init_defaults(void) {
    LibStateRecord *state = crypto_get_globals();

    state->unk_20 = lib_state_default_table;
    state->unk_24 = RSA_free;
    state->unk_28 = 0;
    state->unk_2C = 0;
    state->unk_30 = 0;
    state->unk_34 = 0;
    state->unk_38 = 0;
    return 1;
}
/* localdecomp:end func_L39_00504410 */
