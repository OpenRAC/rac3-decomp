#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00152DA0(void);
/* --- end of declarations from other files --- */

extern u8 D_001A27C4;
extern u8 *D_001A27C8;
extern ReceiveHandler *D_001A27CC;
extern u32 *D_001A27D0;
extern u32 *D_001A27D4;
extern s32 func_001521C0(void *);

/* localdecomp:start func_00152DA0 */
s32 func_00152DA0(void) {
    if (D_001A27D0) {
        func_001521C0(&D_001A27D0);
    }
    if (D_001A27CC) {
        func_001521C0(&D_001A27CC);
    }
    if (D_001A27C8) {
        func_001521C0(&D_001A27C8);
    }
    if (D_001A27D4) {
        func_001521C0(&D_001A27D4);
    }
    D_001A27C4 = 0;
    return 0;
}
/* localdecomp:end func_00152DA0 */
