#include "common.h"

LINKER_REMNANT("asm/levels", func_L01_004601F8);

/* localdecomp:start func_L01_00460200 */
extern float D_L01_001D7DEC;

/* Stores the value, capped at 1, in D_L01_001D7DEC. */
void func_L01_00460200(float value)
{
#ifdef VERSION_KR
    D_L01_001D7DEC = value < 1.0f ? value : 1.0f;
#else
    float capped = 1.0f;
    if (value < capped) capped = value;
    D_L01_001D7DEC = capped;
#endif
}
/* localdecomp:end func_L01_00460200 */

/* localdecomp:start func_L01_00460228 */
extern s32 D_L01_001D7E20;
/* Sets the flag D_L01_001D7E20 and returns 1 if it was clear; returns 0 if it was already set. */
s32 func_L01_00460228(void) {
    if (D_L01_001D7E20 == 0) {
        D_L01_001D7E20 = 1;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00460228 */

/* localdecomp:start func_L01_00460248 */

/* Clears the flag D_L01_001D7E20. */
void func_L01_00460248(void) { D_L01_001D7E20 = 0; }
/* localdecomp:end func_L01_00460248 */
