#include "common.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u128_t v0, v1, v2;
    u128_t matrix[3];
} Local_51FC18;

typedef struct __attribute__((packed)) { s32 values[2]; } Pair;

/* localdecomp:start func_L39_00520350 */
extern s32 func_L01_00457458(s32, s32);
extern void func_003C2880(char *);
extern s32 func_0038DC20(char *, f32);
extern void func_L39_005203E0(char *);
extern void func_L39_00520630(char *);

/* Draw callback of the dome explosion: removes it if its entity slot is no longer held,
   otherwise draws the two shock domes when the moby is in view. */
void func_L39_00520350(char *moby)
{
    char local[16];
    s32 result;

    if (*(s32 *)(moby + 0x68) == 0)
        return;
    result = func_L01_00457458(*(s16 *)(moby + 0xAA), *(s32 *)(*(s32 *)(moby + 0x68) + 0x28));
    if (result == 0) {
        func_003C2880(moby);
        return;
    }
    *(u128_t *)local = *(u128_t *)(moby + 0x10);
    *(f32 *)(local + 0xC) = 2.0f;
    result = func_0038DC20(local, 100.0f);
    if (result == -1)
        return;
    func_L39_005203E0(moby);
    func_L39_00520630(moby);
}
/* localdecomp:end func_L39_00520350 */
