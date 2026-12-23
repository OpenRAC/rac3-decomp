#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L04_00377698 */
extern s32 D_L04_001E1AA4[];
extern s32 D_L04_001E1B80[];
extern s32 D_L04_001E1B50;

/* Returns 1 when the laser gadget is deflecting the beam of this emitter and has been active for
   at least 7 frames. */
s32 func_L04_00377698(s32 emitter) {
    if (emitter != D_L04_001E1AA4[0]) {
        return 0;
    }
    if (D_L04_001E1B80[0] != 1) {
        return 0;
    }
    if (D_L04_001E1B50 < 7) {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L04_00377698 */

/* localdecomp:start func_L04_003776D8 */
extern s32 D_L04_001E1AA4[];
extern s32 D_L04_001E1B44;

/* Returns what the deflected beam is hitting when the gadget's deflection belongs to this
   emitter, and 0 otherwise. */
s32 func_L04_003776D8(s32 emitter) {
    if (emitter != D_L04_001E1AA4[0]) {
        return 0;
    }
    return D_L04_001E1B44;
}
/* localdecomp:end func_L04_003776D8 */

/* localdecomp:start func_L04_003776F8 */
extern s32 D_L04_001E1B80[];
extern s32 D_L04_001E1B40[];
extern s32 D_L04_001E1B84[];
extern s32 D_L04_001E1B50;

/* Clears the gadget's deflection state (active flag and active frame count) and sets the word at
   D_L04_001E1B40 to 30. */
void func_L04_003776F8(void) {
    D_L04_001E1B80[0] = 0;
    D_L04_001E1B40[0] = 30;
    D_L04_001E1B84[0] = 0;
    D_L04_001E1B50 = 0;
}
/* localdecomp:end func_L04_003776F8 */

/* localdecomp:start func_L04_00377720 */
typedef int u128_00376398 __attribute__((mode(TI)));

extern s32 D_L04_001E1B80[];
extern u128_00376398 D_L04_001E1B70[];
extern u128_00376398 D_L04_001E1AC0[];

/* Copies out the far point of the deflected beam and returns 1 while deflecting; otherwise
   copies the gadget's own point and returns 0. */
s32 func_L04_00377720(u128_00376398 *point) {
    if (D_L04_001E1B80[0] != 1) {
        *point = D_L04_001E1AC0[0];
        return 0;
    }
    *point = D_L04_001E1B70[0];
    return 1;
}
/* localdecomp:end func_L04_00377720 */

/* localdecomp:start func_L04_00377760 */
extern void func_0038CF68(void *, void *, f32);
extern s32 D_L04_001E1B80[];
extern u128_00376398 D_L04_001E1B70[];
extern u128_00376398 D_L04_001E1B60[];
extern u128_00376398 D_L04_001E1AD0[];

/* Writes the unit direction of the deflected beam and returns 1 while deflecting; otherwise
   copies the gadget's facing and returns 0. */
s32 func_L04_00377760(u128_00376398 *direction) {
    if (D_L04_001E1B80[0] != 1) {
        *direction = D_L04_001E1AD0[0];
        return 0;
    }
    vec_sub_ab(direction, D_L04_001E1B70, D_L04_001E1B60);
    func_0038CF68(direction, direction, 1.0f);
    return 1;
}
/* localdecomp:end func_L04_00377760 */
