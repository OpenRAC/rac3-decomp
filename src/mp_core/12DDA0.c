#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012DDA0 */
#include "cpu.h"
int func_0012CD60(void);
int func_0012CDB0(void);
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
int func_0012DDA0(void) {
    s32 s = func_0012CD60();
    s32 r = func_0012DD30();
    if (s) {
        func_0012CDB0();
    }
    return r;
}
/* localdecomp:end func_0012DDA0 */
