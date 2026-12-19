#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00196150(void);
/* --- end of declarations from other files --- */

typedef struct {
    s32 uid;
    void *connection;
    s32 client;
    u8 pad0C[0x168 - 0xC];
    u8 host;
    u8 pad169[3];
    s32 hostClient;
    s32 offline;
} HostSession;

extern HostSession D_001A5CD0;
typedef struct {
    void (*onJoin)(void);
    u8 pad04[0x70 - 4];
    s32 client;
} JoinState;

extern JoinState D_00240534 __attribute__((section(".sdata")));
extern s32 func_00199C80(void);
extern s32 func_0016EFB0(s32 *, void *);

/* localdecomp:start func_00196150 */
void func_00196150(void)
{
    D_00240534.client = D_001A5CD0.client;
    if (D_001A5CD0.offline == 1) {
        D_001A5CD0.host = 1;
        func_00199C80();
    } else {
        D_001A5CD0.host = 0;
        func_0016EFB0(&D_001A5CD0.hostClient, D_001A5CD0.connection);
        if (D_001A5CD0.client == D_001A5CD0.hostClient) {
            D_001A5CD0.host = 1;
            func_00199C80();
        }
    }
    if (D_00240534.onJoin) {
        D_00240534.onJoin();
    }
}
/* localdecomp:end func_00196150 */
