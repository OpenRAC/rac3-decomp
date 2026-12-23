#include "common.h"

/* localdecomp:start func_L08_00431BE8 */
extern void func_L03_0043BE98(int, void *, int, int, int);
/* Runs the look-at update of two joint layers, with the split argument set when the word at look
   +0x12C is non-zero. */
void func_L08_00431BE8(int moby, int *look, int first_joint, int second_joint)
{
    func_L03_0043BE98(moby, look, first_joint, second_joint, look[0x12c / 4] != 0);
}
/* localdecomp:end func_L08_00431BE8 */
