#include "common.h"

/* localdecomp:start func_L39_00508FD0 */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} A_00508FD0;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    A_00508FD0 *fC;
} B_00508FD0;

extern void func_L39_004F74E8(void *, s32, s32);
extern void *func_L39_0050DA38(void *, s32, B_00508FD0 *, s32);
extern void func_L39_0050D890(void *);
extern s32 D_L39_0046F0B8[];

/* key_store_update: Sends an update to the key store (func_L39_0050DA38 with D_L39_0046F0B8) built from the two words of arg3 and the given values.
 * Parameters: arg0 the target, arg1 and arg2 the values, arg3 a two-word key. */
void func_L39_00508FD0(s32 target, s32 value_a, s32 value_b, A_00508FD0 *key) {
    A_00508FD0 a;
    B_00508FD0 b;

    func_L39_004F74E8(&b, 0, sizeof(b));
    b.f4 = value_a;
    b.f8 = value_b;
    a.f0 = key->f0;
    a.f4 = key->f4;
    a.f8 = 0;
    b.fC = &a;
    func_L39_0050D890(func_L39_0050DA38(D_L39_0046F0B8, 0, &b, target));
}
/* localdecomp:end func_L39_00508FD0 */
