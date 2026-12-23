#include "common.h"

/* localdecomp:start func_L03_003B2470 */
void func_L01_00445130(s32, s32, s32);
/* Gesture command: changes the moby to state 3. */
void func_L03_003B2470(s32 moby) {
    func_L01_00445130(moby, 3, -1);
}
/* localdecomp:end func_L03_003B2470 */

/* localdecomp:start func_L03_003B2490 */
void func_L01_00445130(s32, s32, s32);
/* Gesture command: changes the moby to state 4. */
void func_L03_003B2490(s32 moby) {
    func_L01_00445130(moby, 4, -1);
}
/* localdecomp:end func_L03_003B2490 */

/* localdecomp:start func_L03_003B24B0 */
void func_L01_00445130(s32, s32, s32);
/* Gesture command: changes the moby to state 2. */
void func_L03_003B24B0(s32 moby) {
    func_L01_00445130(moby, 2, -1);
}
/* localdecomp:end func_L03_003B24B0 */

/* localdecomp:start func_L03_003B24D0 */
void func_L01_00445130(s32, s32, s32);
/* Gesture command: changes the moby to state 5. */
void func_L03_003B24D0(s32 moby) {
    func_L01_00445130(moby, 5, -1);
}
/* localdecomp:end func_L03_003B24D0 */

/* localdecomp:start func_L03_003B24F0 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    char pad0[0x100];
    u128_t vec;
    char pad1[0x18];
    int flag;
} S_003B24F0;
typedef struct {
    char pad0[0x68];
    S_003B24F0 *p;
} T_003B24F0;
typedef struct {
    char pad0[0x10];
    u128_t vec;
} V_003B24F0;
/* Sets the moby's look target to the position of 'src', or clears it when 'src' is 0. */
void func_L03_003B24F0(T_003B24F0 *moby, V_003B24F0 *target) {
    S_003B24F0 *pvars = moby->p;
    if (target == 0) {
        pvars->flag = 0;
    } else {
        pvars->flag = 1;
        pvars->vec = target->vec;
    }
}
/* localdecomp:end func_L03_003B24F0 */
