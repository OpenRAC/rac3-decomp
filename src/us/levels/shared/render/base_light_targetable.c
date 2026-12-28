#include "common.h"
#include "version.h"
#include "structs/mp_match.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L40_003F5B50 */
typedef struct {
    u8 reserved0[0x40];
    s32 active;
    u8 reserved44[0x74];
    s32 rank;
} State;

#ifdef VERSION_ASIA
extern struct MpMatchSettings *mp_match_settings_ptr_us;
__asm__(".extern mp_match_settings_ptr_us, 16");
#endif
typedef struct {
    u8 reserved0[0x68];
    State *state;
    u8 reserved6C[0x3E];
    s16 id;
} Owner;

/* Returns 0 when the owner's class is 0xCBE and its state is active or has rank 3 or higher, else
 * returns 1. */
s32 base_light_targetable_us(Owner *owner) {
    s32 result = 1;
    if (owner->id == 0xCBE ASIA_ONLY(&& mp_match_settings_ptr_us->mode != 1)) {
        State *state = owner->state;
        if (state->active != 0 || state->rank >= 3) {
            result = 0;
        }
    }
    return result;
}
/* localdecomp:end func_L40_003F5B50 */
