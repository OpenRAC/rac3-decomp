#include "common.h"

/* localdecomp:start func_L22_00466190 */
extern f32 D_L22_001D7CAC;

/* Stores the value, capped at 1.0, in D_L22_001D7CAC. */
void func_L22_00466190(f32 value) {
#ifdef VERSION_KR
    D_L22_001D7CAC = value < 1.0f ? value : 1.0f;
#else
    f32 capped;

    capped = 1.0f;
    if (value < 1.0f) {
        capped = value;
    }
    D_L22_001D7CAC = capped;
#endif
}
/* localdecomp:end func_L22_00466190 */
