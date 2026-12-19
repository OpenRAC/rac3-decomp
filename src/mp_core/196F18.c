#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad0[0x620];
    u8 pending;
    u8 pad621[3];
    s32 status;
} StatsSession;

extern StatsSession D_001A5CD0;


typedef struct {
    u8 bytes[256];
} ClanStats;

typedef struct {
    u16 messageId;
    u8 pad02[0x15 - 2];
    char key[17];
    s32 clan;
    ClanStats stats;
} ClanRequest;

extern u16 D_00241518[];
extern s32 func_0017DF20(char *);
extern void func_001970E0(void *, void *);
extern s32 func_0017D880(u8 *, void (*)(void *, void *), void *);
extern void func_001961E8(s32);
extern s32 func_001961F8(void);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void func_001953E8(void);
extern void func_00195410(void);

/* localdecomp:start func_00196F18 */
s32 func_00196F18(s32 clan, ClanStats *stats)
{
    ClanRequest request;
    s32 start;
    s32 success;

    request.messageId = D_00241518[0];
    func_0017DF20(request.key);
    request.clan = clan;
    request.stats = *stats;
    D_001A5CD0.pending = 1;
    start = (s32)func_00130760(func_0012DCB0(), 0x24000);
    func_001961E8(func_0017D880((u8 *)&request, func_001970E0, 0));
    func_001953E8();
    success = 1;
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
/* localdecomp:end func_00196F18 */
