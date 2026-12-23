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

/* declared by functions of L39_00504410.c, which this file was cut from */
extern LibStateRecord *crypto_get_globals(void);

/* localdecomp:start func_L39_00504460 */
/* lib_state_set_field_28: Stores a value in the word at +0x28 of the library state record.
 * Parameter arg0 the value. */
void lib_state_set_field_28(s32 value) {
    LibStateRecord *state = crypto_get_globals();
    state->f28 = value;
}
/* localdecomp:end func_L39_00504460 */
