#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L19_003556B0 */
/* Returns the number of hits still needed (pvars +0x10) while the moby is in state 2, and 0
   otherwise. */
s32 func_L19_003556B0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 104);
    if (moby[32] == 2) {
        return *(s32 *)(pvars + 16);
    }
    return 0;
}
/* localdecomp:end func_L19_003556B0 */

/* localdecomp:start func_L19_003556D0 */
extern void func_0038CF68(void *, void *, f32);

/* Writes to out the point one unit along the moby's local x axis from its position. */
void func_L19_003556D0(u8 *moby, u8 *out) {
    func_0038CF68(out, moby + 0xC0, 1.0f);
    vec_add_ba(out, out, moby + 0x10);
}
/* localdecomp:end func_L19_003556D0 */

/* localdecomp:start func_L19_00355720 */
typedef struct {
    char pad0[0x10];
    int hits_left;
    char pad14[0x1C - 0x14];
    int hitter;
} Vars;

typedef struct {
    char pad0[0x68];
    Vars *vars;
} Obj;

extern void func_003A52A0(int, int, Obj *);
extern void func_L01_004450F0(Obj *, int, int);

/* Counts one hit: remembers the moby that made it, decrements the hits left and plays sound 0, 1
   or 2 as 2, 1 or 0 remain. The last hit also moves the object to state 3. */
void func_L19_00355720(Obj *moby, int hitter) {
    Vars *pvars = moby->vars;
    int hits_left;

    pvars->hitter = hitter;
    hits_left = pvars->hits_left - 1;
    pvars->hits_left = hits_left;
    if (hits_left == 2) {
        func_003A52A0(0, 0, moby);
    } else if (hits_left == 1) {
        func_003A52A0(1, 0, moby);
    } else if (hits_left == 0) {
        func_003A52A0(2, 0, moby);
        func_L01_004450F0(moby, 3, -1);
    }
}
/* localdecomp:end func_L19_00355720 */
