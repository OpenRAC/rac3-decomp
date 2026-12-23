#include "common.h"

/* declared by functions of L30_0034EB98.c, which this file was cut from */
extern void func_L01_004AA7E8(void *, s32);

/* declared by functions of L30_003501B0.c, which this file was cut from */
extern void func_L30_00350970(u8 *);

/* localdecomp:start func_L30_00350970 */
extern void func_L30_0034DAC0(u8 *p);
extern void func_003C2880(u8 *p);

/* Releases the shot's light (the handle at pvars +0x10) and removes the moby. */
void func_L30_00350970(u8 *moby) {
    func_L30_0034DAC0(*(u8 **)(moby + 104) + 16);
    func_003C2880(moby);
}
/* localdecomp:end func_L30_00350970 */
