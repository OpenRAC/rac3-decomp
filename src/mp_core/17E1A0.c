#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s16 D_001A30D8_0017E480;
extern void *D_001A30DC;
extern s32 D_001A3100;
extern s32 D_001A3104;
extern s32 D_001A3108;
extern s32 D_001A310C;
extern s32 func_0014AFD0(s32 *time);
extern s32 func_0014B118(void);
extern s32 func_0017DC48(void);
extern s32 func_0014B218(void *);

/* localdecomp:start func_0017E1A0 */
s32 func_0017E1A0(void) {
    s32 time = 0;
    s32 status;
    s32 message;

    func_0014AFD0(&time);
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    status = func_0017DC48();
    if (status != 0) {
        return status;
    }
    message = func_0014B118();
    if (message == 0) {
        return 0;
    }
    D_001A310C = message;
    return -10;
}
/* localdecomp:end func_0017E1A0 */
/* localdecomp:start func_0017E208 */
s32 func_0017E208(void) {
    s32 time = 0;
    s32 status;
    s32 message;

    func_0014AFD0(&time);
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    status = func_0017DC48();
    if (status != 0) {
        return status;
    }
    message = func_0014B118();
    if (D_001A3108 == 1 && D_001A3100 == D_001A3104) {
        D_001A3108 = 0;
        D_001A3100 = 0;
        D_001A3104 = 0;
        status = func_0014B218(D_001A30DC);
        D_001A30DC = 0;
        return status ? -3 : 0;
    }
    if (message == 0) {
        return 0;
    }
    D_001A310C = message;
    return -10;
}
/* localdecomp:end func_0017E208 */
