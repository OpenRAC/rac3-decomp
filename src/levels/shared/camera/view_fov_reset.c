#include "common.h"

/* declared by functions of L24_00402798.c, which this file was cut from */
extern f32 D_L24_001E6DF0[];
extern float D_L24_001E6DF0[];
extern void func_003873C0(void);

/* localdecomp:start func_L24_00402808 */
extern f32 D_L24_001E6DF0[];
extern void func_003873C0(void);

/* Sets the view's horizontal half-angle tangent back to the standard 0.62 and rebuilds the
   projection. */
void func_L24_00402808(void) {
    D_L24_001E6DF0[0] = 0.62f;
    func_003873C0();
}
/* localdecomp:end func_L24_00402808 */

LINKER_REMNANT("asm/levels", func_L24_00402838);
