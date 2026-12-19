#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0015FA68();
/* --- end of declarations from other files --- */

extern s32 D_001A2A50;
extern void func_00161098(void);

/* localdecomp:start func_0015FA68 */
void func_0015FA68(void) {
    if (D_001A2A50 > 0 && --D_001A2A50 == 0) {
        func_00161098();
    }
}
/* localdecomp:end func_0015FA68 */
