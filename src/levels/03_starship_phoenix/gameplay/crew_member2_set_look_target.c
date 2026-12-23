#include "common.h"

/* localdecomp:start func_L03_003B2828 */
void func_L01_00445130(s32, s32, s32);
/* Gesture command: changes the moby to state 5. */
void func_L03_003B2828(s32 moby) {
    func_L01_00445130(moby, 5, -1);
}
/* localdecomp:end func_L03_003B2828 */

/* localdecomp:start func_L03_003B2848 */
void func_L01_00445130(s32, s32, s32);
/* Gesture command: changes the moby to state 4. */
void func_L03_003B2848(s32 moby) {
    func_L01_00445130(moby, 4, -1);
}
/* localdecomp:end func_L03_003B2848 */

/* localdecomp:start func_L03_003B2868 */
void func_L01_00445130(s32, s32, s32);
/* Gesture command: changes the moby to state 3. */
void func_L03_003B2868(s32 moby) {
    func_L01_00445130(moby, 3, -1);
}
/* localdecomp:end func_L03_003B2868 */

/* localdecomp:start func_L03_003B2888 */
void func_L01_00445130(s32, s32, s32);
/* Gesture command: changes the moby to state 6. */
void func_L03_003B2888(s32 moby) {
    func_L01_00445130(moby, 6, -1);
}
/* localdecomp:end func_L03_003B2888 */

/* localdecomp:start func_L03_003B28A8 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct { char pad[0x100]; u128_t v; char pad2[0x14]; int flag; } S_003B28A8;
typedef struct { char pad[0x68]; S_003B28A8 *p; } O_003B28A8;
/* Sets the moby's look target to the position of 'src', or clears it when 'src' is 0. */
void func_L03_003B28A8(O_003B28A8 *moby, u128_t *target) {
    S_003B28A8 *pvars = moby->p;
    if (target == 0) { pvars->flag = 0; return; }
    pvars->flag = 1;
    pvars->v = target[1];
}
/* localdecomp:end func_L03_003B28A8 */







