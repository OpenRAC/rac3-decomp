#include "common.h"

/* localdecomp:start func_L05_003DCBF0 */
typedef int u128_003DCBF0 __attribute__((mode(TI)));
extern u8 *func_003C24B0(s32, s32);
extern s32 func_00382468(s32);
extern void func_0038D328(void *, void *);
extern void func_0038D890(void *, void *, void *, f32);
extern void func_003C48A8(void *, void *);
extern void func_003C7C38(void *);

/* Like a plain copy spawn, but half the time the copy is turned 180 degrees about the source's
   third axis. Stores kind at +0x30 and returns the new moby, or 0. */
u8 *func_L05_003DCBF0(u8 *source, s32 moby_class, s32 kind) {
    f32 basis[4][4];
    u8 *copy = func_003C24B0(moby_class, 0x80);
    if (copy != 0) {
        *(s16 *)(copy + 0x32) = 0xFF;
        copy[0x31] = 1;
        *(f32 *)(copy + 0x2C) *= *(f32 *)(source + 0x2C) / *(f32 *)(*(u8 **)(source + 0x24) + 0x24);
        *(u128_003DCBF0 *)(copy + 0x10) = *(u128_003DCBF0 *)(source + 0x10);
        if (func_00382468(2) != 0) {
            func_0038D328(basis, source + 0xF0);
            func_0038D890(basis[0], basis[0], basis[2], 3.1415927f);
            func_0038D890(basis[1], basis[1], basis[2], 3.1415927f);
            func_003C48A8(basis, copy + 0xF0);
        } else {
            *(u128_003DCBF0 *)(copy + 0xF0) = *(u128_003DCBF0 *)(source + 0xF0);
        }
        *(long *)(copy + 0x38) = *(long *)(source + 0x38);
        *(s16 *)(copy + 0x34) = 0;
        copy[0x30] = kind;
        func_003C7C38(copy);
        return copy;
    }
    return 0;
}
/* localdecomp:end func_L05_003DCBF0 */
