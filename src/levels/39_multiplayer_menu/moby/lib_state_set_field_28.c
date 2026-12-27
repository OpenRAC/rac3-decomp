#include "common.h"
#include "names/levels/level_39.h"
#include "structs/moby_types.h"


/* declared by functions of L39_00504410.c, which this file was cut from */
extern LibStateRecord *crypto_get_globals(void);

/* localdecomp:start func_L39_00504460 */
/* Stores a value in the word of the library state record. Parameter arg0 the value. */
void lib_state_set_field_28(s32 value) {
    LibStateRecord *state = crypto_get_globals();
    state->unk_28 = value;
}
/* localdecomp:end func_L39_00504460 */
