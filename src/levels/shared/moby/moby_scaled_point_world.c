#include "common.h"

/* localdecomp:start func_L02_00428520 */
#include "vu0.h"
extern void func_0038D000(char *, char *, char *);
extern void func_0038CE20(void *, void *, float);

/* Turns a point in the moby's frame into a world point: rotates (x, y, z) by its matrix, scales
   by its scale (+0x2C) and adds its position. */
void func_L02_00428520(char *moby, char *out, float x, float y, float z) {
    *(float *)(out + 4) = y;
    *(float *)(out + 8) = z;
    *(float *)(out + 0) = x;
    func_0038D000(out, out, moby + 0xC0);
    func_0038CE20(out, out, *(float *)(moby + 0x2C));
    vec_add_ba(out, out, moby + 0x10);
}
/* localdecomp:end func_L02_00428520 */
