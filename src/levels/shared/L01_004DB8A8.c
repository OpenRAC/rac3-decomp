#include "common.h"

/* localdecomp:start func_L01_004DB8A8 */
extern void func_L01_00404808_004DB8A8(void (*)(), s32);
extern void func_L01_004DB8A8();

extern void func_003C12A8_004DB8A8();

/* Queues func_003C12A8 as a draw callback for the moby. */
void func_L01_004DB8A8(s32 moby) {
    func_L01_00404808_004DB8A8(func_003C12A8_004DB8A8, moby);
}
/* localdecomp:end func_L01_004DB8A8 */
