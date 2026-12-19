#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad0[0x2C9];
    u8 ready;
} ModuleSession;

extern ModuleSession D_001A5CD0;
extern char D_00241530[];
extern char D_00241548[];
extern s32 func_0012C528(char *, s32, void *);
extern s32 func_0012C220(char *);
extern void func_00195280(void);

/* localdecomp:start func_001981D8 */
s32 func_001981D8(void)
{
    while (func_0012C528(D_00241530, 0, 0) < 0) {
    }
    if (func_0012C220(D_00241548) >= 0) {
        D_001A5CD0.ready = 1;
        func_00195280();
    } else {
        D_001A5CD0.ready = 0;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_001981D8 */
