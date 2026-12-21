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

/* declared by functions of L39_00504410.c, which this file was cut from */
extern S_00504410 *func_L39_004DBA08(void);

/* localdecomp:start func_L39_00504460 */
/* lib_state_set_field_28: Stores a value in the word at +0x28 of the library state record.
 * Parameter arg0 the value. */
void func_L39_00504460(s32 value) {
    S_00504410 *state = func_L39_004DBA08();
    state->f28 = value;
}
/* localdecomp:end func_L39_00504460 */
