#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L24_003B87F0 */
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_00456160(u8 *, u8 *);
extern void func_L01_004450F0(u8 *, s32, s32);

/* Spawns a bomb (class 0x1B9B) at the owner's position, with the given blast size, and starts it
   in state 2. Returns it, or 0 if no moby slot is free. */
u8 *func_L24_003B87F0(u8 *owner, float blast_size) {
    u8 *bomb = func_003C24B0(0x1B9B, 0x80);
    float *pvars;

    if (bomb != 0) {
        pvars = *(float **)(bomb + 0x68);
        func_L01_00456160(bomb, owner);
        *(u128_t *)(bomb + 0x10) = *(u128_t *)(owner + 0x10);
        pvars[2] = blast_size;
        *(u8 **)(bomb + 0xB8) = owner;
        func_L01_004450F0(bomb, 2, -1);
    }
    return bomb;
}
/* localdecomp:end func_L24_003B87F0 */
