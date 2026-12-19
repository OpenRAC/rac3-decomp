#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00197508(void);
extern s32 func_00197548(void);
extern s32 func_00197520(void);
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad0[0x480];
    s32 playerTime;
    u8 pad484[4];
    s32 worldTime;
} ReportTimers;

extern ReportTimers D_001A5CD0;
extern s32 (*D_0024150C)(s32);
extern u8 D_0024151A;
extern s32 D_0024151C;

/* localdecomp:start func_001974D8 */
void func_001974D8(s32 (*callback)(s32))
{
    D_0024150C = callback;
}
/* localdecomp:end func_001974D8 */

/* localdecomp:start func_001974E0 */
s32 func_001974E0(s32 value)
{
    s32 result = 0;

    if (D_0024150C) {
        result = D_0024150C(value);
    }
    return result;
}
/* localdecomp:end func_001974E0 */

/* localdecomp:start func_00197508 */
void func_00197508(void)
{
    D_001A5CD0.worldTime = 0;
    D_001A5CD0.playerTime = 0;
}
/* localdecomp:end func_00197508 */

/* localdecomp:start func_00197520 */
s32 func_00197520(void)
{
    return D_0024151C;
}
/* localdecomp:end func_00197520 */

/* localdecomp:start func_00197528 */
void func_00197528(s32 client)
{
    D_0024151C = client;
    D_0024151A = 1;
}
/* localdecomp:end func_00197528 */

/* localdecomp:start func_00197538 */
void func_00197538(void)
{
    D_0024151A = 0;
    D_0024151C = -1;
}
/* localdecomp:end func_00197538 */

/* localdecomp:start func_00197548 */
s32 func_00197548(void)
{
    return D_0024151A;
}
/* localdecomp:end func_00197548 */

/* localdecomp:start func_00197550 */
s32 func_00197550(s32 mode)
{
    s32 index = 0;

    switch (mode) {
    case 0:
        index = 0;
        break;
    case 1:
        index = 2;
        break;
    case 2:
        index = 1;
        break;
    }
    return index;
}
/* localdecomp:end func_00197550 */
