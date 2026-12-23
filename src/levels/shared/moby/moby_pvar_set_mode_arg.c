#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_0041B028 */
typedef struct { u8 pad[12]; s16 a; s16 b; } MobyModeArgRecord;
typedef struct { u8 pad[104]; MobyModeArgRecord *p; } MobyWithModeRecord;
/* moby_pvar_set_mode_arg: Sets two shorts in a record the pVar points to (+0xC = 4, +0xE = the argument).
 * @param t the moby.
 * @param v the value for +0xE.
 */
void moby_pvar_set_mode_arg(MobyWithModeRecord *moby, int arg) {
    MobyModeArgRecord *rec = moby->p;
    rec->a = 4;
    rec->b = arg;
}
/* localdecomp:end func_L40_0041B028 */

/* localdecomp:start func_L40_0041B040 */
extern char class_interface_data_key_4027571[8];
extern char class_interface_data_key_4027572[8];
/* from rac4-decomp's func_L41_00411728 */
/* class_interface_data_0x4027571: Class interface lookup for the keys 0x4027571 and 0x4027572: returns a pointer to a 4-byte constant (`class_interface_data_key_4027571` or `class_interface_data_key_4027572`) and its size 4; other keys give 0.
 * @param arg0 the moby (not used).
 * @param arg1 the key.
 * @param arg2 receives the size.
 */
s32 class_interface_data_0x4027571(s32 moby, s32 key, s32 *size_out) {
    s32 data = 0;
    switch (key) {
    case 0x4027571:
        data = (s32)class_interface_data_key_4027571;
        *size_out = 4;
        break;
    case 0x4027572:
        data = (s32)class_interface_data_key_4027572;
        *size_out = 4;
        break;
    }
    return data;
}
/* localdecomp:end func_L40_0041B040 */
