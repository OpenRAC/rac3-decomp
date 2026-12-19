#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_001961E8(s32);
extern s32 func_001961F8(void);
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad0[0x2D4];
    s32 requestStatus;
    u8 pad2D8[0x47C - 0x2D8];
    u8 reportPlayer;
} RequestSession;

extern RequestSession D_001A5CD0;

/* localdecomp:start func_001961E8 */
void func_001961E8(s32 status)
{
    D_001A5CD0.requestStatus = status;
}
/* localdecomp:end func_001961E8 */

/* localdecomp:start func_001961F8 */
s32 func_001961F8(void)
{
    return D_001A5CD0.requestStatus;
}
/* localdecomp:end func_001961F8 */

/* localdecomp:start func_00196208 */
void func_00196208(void)
{
    D_001A5CD0.reportPlayer = 1;
}
/* localdecomp:end func_00196208 */
