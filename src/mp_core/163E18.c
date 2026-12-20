#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00163E18();
/* --- end of declarations from other files --- */

typedef void (*DmeEventHandler)(DmeService *, DmeRemote *, s32);

extern void func_00163EE0(DmeService *ctx, DmeRemote *peer);
extern void func_00163F78(DmeService *ctx, DmeRemote *item);
extern void func_00163FF8(DmeService *, DmeRemote *, s32);
extern void func_001641A8(void);
extern void func_001641B0(DmeService *, DmeRemote *, s32);
extern void func_00164408(DmeService *ctx, s32 unused, s32 status);
extern void func_00164478(DmeService *ctx, DmeRemote *peer, s32 arg);
extern void func_001645B0(DmeService *service, DmeRemote *remote, s32 value);

/* localdecomp:start func_00163E18 */
void func_00163E18(void *unused, DmeRemote *remote, u32 event, s32 value, DmeService *svc)
{
    DmeEventHandler handler = 0;

    switch (event) {
    case 0:
        handler = (DmeEventHandler)func_00163EE0;
        break;
    case 1:
        handler = (DmeEventHandler)func_00163F78;
        break;
    case 2:
        handler = func_00163FF8;
        break;
    case 3:
        handler = (DmeEventHandler)func_001641A8;
        break;
    case 4:
        handler = func_001641B0;
        break;
    case 5:
        handler = (DmeEventHandler)func_00164408;
        break;
    case 6:
    case 7:
    case 8:
        handler = func_00164478;
        break;
    case 9:
        handler = func_001645B0;
        break;
    }
    if (handler != 0) {
        handler(svc, remote, value);
    }
}
/* localdecomp:end func_00163E18 */
