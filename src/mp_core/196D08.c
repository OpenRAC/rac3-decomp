#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    s32 values[100];
} LadderStats;

typedef struct {
    u8 pad0[0x614];
    u8 pending;
    u8 pad615[3];
    LadderStats *destination;
    s32 status;
} LadderSession;

typedef struct {
    u8 pad0[0x18];
    s32 status;
    s32 field1C;
    LadderStats stats;
} LadderReply;

extern LadderSession D_001A5CD0;

typedef struct {
    u16 messageId;
    u8 pad02[0x18 - 2];
    s32 account;
    s32 type;
} LadderRequest;

extern u16 D_00241518[];
extern void func_00196E38(void *, void *);
extern s32 func_0017FB48(u8 *, void (*)(void *, void *), void *);
extern void func_001961E8(s32);
extern s32 func_001961F8(void);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void func_001953E8(void);
extern void func_00195410(void);

/* localdecomp:start func_00196D08 */
s32 func_00196D08(s32 account, s32 type, LadderStats *destination)
{
    LadderRequest request;
    s32 start;
    s32 success;

    request.messageId = D_00241518[0];
    request.account = account;
    request.type = type;
    D_001A5CD0.pending = 1;
    success = 1;
    start = (s32)func_00130760(func_0012DCB0(), 0x24000);
    D_001A5CD0.destination = destination;
    func_001961E8(func_0017FB48((u8 *)&request, func_00196E38, 0));
    func_001953E8();
    while (D_001A5CD0.pending) {
        if (func_001961F8()) {
            success = 0;
            break;
        }
        func_00195410();
        if ((s32)func_00130760(func_0012DCB0(), 0x24000) - start > 5000) {
            success = 0;
            break;
        }
    }
    D_001A5CD0.pending = 0;
    if (success && D_001A5CD0.status) {
        success = 0;
    }
    return success;
}
/* localdecomp:end func_00196D08 */
