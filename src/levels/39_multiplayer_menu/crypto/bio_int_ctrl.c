#include "common.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/crypto/bio_int_ctrl.h"

/* localdecomp:start func_L39_004DAE28 */
extern long bio_ctrl(s32 arg0, s32 arg1, s32 arg2, s32 *arg3);

/* from rac4-decomp's func_L00_00516C28, renamed */
/* bio_int_ctrl: Pass number by address with command and value to the control method of bio. */
void bio_int_ctrl(s32 bio, s32 command, s32 value, s32 number) {
    s32 argument = number;
    bio_ctrl(bio, command, value, &argument);
}
/* localdecomp:end func_L39_004DAE28 */
