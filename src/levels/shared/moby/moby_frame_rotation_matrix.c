#include "common.h"

/* localdecomp:start func_L02_003FBE40 */
extern void func_0038DA10(char *, char *);
extern void func_0038D810(char *, void *);
/* Writes to out a rotation matrix made from the data at +0x10 of the moby's current animation
   frame (+0x58): func_0038DA10 unpacks it and func_0038D810 builds the matrix; probably the root
   joint's orientation. */
void func_L02_003FBE40(char *moby, void *out_matrix)
{
    char buf[48];
    func_0038DA10(*(char **)(moby + 88) + 16, buf);
    func_0038D810(buf, out_matrix);
}
/* localdecomp:end func_L02_003FBE40 */
