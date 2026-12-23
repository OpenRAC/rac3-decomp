#include "common.h"

/* declared by functions of L32_003B5828.c, which this file was cut from */
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L32_003B70F8(void *);

/* localdecomp:start func_L32_003B70F8 */
s32 func_003A52A0(s32, s32, void *);
void func_L01_004450F0(void *, s32, s32);
s32 func_L05_00328FF8(void *);
void func_L32_003B5F58();
extern u8 D_001A30B0[];

/* State 5 of the platform: it bobs in place with its idle sound and starts off (state 2) when
   the hero stands on it. */
void func_L32_003B70F8(void *moby) {
    s32 slot;
    void *sound_slot;
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    func_L32_003B5F58();
    slot = *(s32 *)((u8 *)pvars + 0x258);
    if ((slot == -1) || (sound_slot = (slot << 7) + D_001A30B0, ((*(s32 *)((u8 *)sound_slot + 0xDC)) != moby)) || ((*(u8 *)((u8 *)sound_slot + 0xD0)) == 0)) {
        *(s32 *)((u8 *)pvars + 0x258) = func_003A52A0(5, 4, moby);
    }
    if (func_L05_00328FF8(moby) != 0) {
        func_L01_004450F0(moby, 2, -1);
    }
}
/* localdecomp:end func_L32_003B70F8 */
