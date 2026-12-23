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

/* localdecomp:start func_L39_00504488 */
/* lib_state_set_field_30: Stores a value in the word at +0x30 of the library state record.
 * Parameter arg0 the value. */
void lib_state_set_field_30(s32 value) {
    crypto_get_globals()->f30 = value;
}
/* localdecomp:end func_L39_00504488 */

/* localdecomp:start func_L39_005044B0 */
extern LibStateRecord *crypto_get_globals(void);

/* lib_state_set_field_2C: Stores a value in the word at +0x2C of the library state record.
 * Parameter arg0 the value. */
void lib_state_set_field_2C(s32 value) {
    crypto_get_globals()->f2C = value;
}
/* localdecomp:end func_L39_005044B0 */

/* localdecomp:start func_L39_005044D8 */
/* lib_state_set_field_34: Stores a value in the word at +0x34 of the library state record.
 * Parameter arg0 the value. */
void lib_state_set_field_34(s32 value) {
    crypto_get_globals()->f34 = value;
}
/* localdecomp:end func_L39_005044D8 */

/* localdecomp:start func_L39_00504500 */
/* lib_state_set_field_38: Stores a value in the word at +0x38 of the library state record.
 * Parameter arg0 the value. */
void lib_state_set_field_38(s32 value) {
    crypto_get_globals()->f38 = value;
}
/* localdecomp:end func_L39_00504500 */
