#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef void (*SessionCallback)(void);
typedef struct {
    u8 pad0[0x2CC];
    SessionCallback begin;
    SessionCallback update;
} CallbackSession;

extern CallbackSession D_001A5CD0;

/* localdecomp:start func_001953B8 */
SessionCallback func_001953B8(SessionCallback callback)
{
    SessionCallback old = D_001A5CD0.begin;

    D_001A5CD0.begin = callback;
    return old;
}
/* localdecomp:end func_001953B8 */

/* localdecomp:start func_001953D0 */
SessionCallback func_001953D0(SessionCallback callback)
{
    SessionCallback old = D_001A5CD0.update;

    D_001A5CD0.update = callback;
    return old;
}
/* localdecomp:end func_001953D0 */

/* localdecomp:start func_001953E8 */
void func_001953E8(void)
{
    if (D_001A5CD0.begin) {
        D_001A5CD0.begin();
    }
}
/* localdecomp:end func_001953E8 */

/* localdecomp:start func_00195410 */
void func_00195410(void)
{
    if (D_001A5CD0.update) {
        D_001A5CD0.update();
    }
}
/* localdecomp:end func_00195410 */
