#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    s32 uid;
    void *connection;
    s32 client;
    u8 pad0C[0x5E - 0xC];
    char name[16];
    u8 pad6E[0x120 - 0x6E];
    s32 state;
    u8 pad124[0x48];
    s32 hostClient;
    s32 offline;
    u8 pad174[8];
    s32 localWorld;
    u8 pad180;
    u8 noTimeout;
    u8 pad182[0x68C - 0x182];
    s32 lastReceive[8];
    u8 hostSilent;
    u8 pad6AD[0x7B0 - 0x6AD];
    s32 lastState[8];
    s32 lastStream;
    u8 reliable;
} NetSession;

extern NetSession D_001A5CD0;
extern void func_001953E8(void);
extern void func_00195410(void);
extern s32 func_00127108(s32);
extern s32 func_0014B118(void);

typedef struct {
    s32 version;
    void *connection;
    char name[12];
    s32 field14;
    s32 field18;
    s32 type;
    void (*onJoin)(s32 *);
    u8 pad24[4];
    void (*onClient)(void *);
    u8 pad2C[4];
    void (*onHost)(void *);
    u8 pad34[0x48 - 0x34];
} JoinOptions;

extern u8 D_00241510;
extern void func_00196150(void);
extern s32 func_0014B270(void *, s32);
extern s32 func_0014AE30(JoinOptions *);
extern char *func_00120D28(char *, const char *, u32);
extern void func_00195F98(s32 *);
extern void func_001970F8(void *);
extern void func_00197460(void *);
extern s32 func_0014B448(JoinOptions *, void *);
extern s32 func_00198578(void);
extern s32 func_0014AAB0(void *, s32, s32);

/* localdecomp:start func_00195810 */
s32 func_00195810(void)
{
    JoinOptions options;
    u8 result[16];
    s32 i;
    s32 rc;
    s32 sendTimeout;
    s32 receiveTimeout;

    D_001A5CD0.reliable = 0;
    D_001A5CD0.hostSilent = 0;
    for (i = 0; i < 8; i++) {
        D_001A5CD0.lastReceive[i] = 0;
        D_001A5CD0.lastState[i] = 0;
    }
    D_00241510 = 0;
    D_001A5CD0.lastStream = 0;
    if (D_001A5CD0.state >= 10) {
        return 0;
    }
    if (D_001A5CD0.offline == 1) {
        D_001A5CD0.client = 0;
        D_001A5CD0.state = 10;
        D_001A5CD0.hostClient = 0;
        func_00196150();
        return 0;
    }
    func_0014B270(D_001A5CD0.connection, 0);
    D_001A5CD0.state = 9;
    if (func_0014AE30(&options)) {
        return 1;
    }
    options.connection = D_001A5CD0.connection;
    func_00120D28(options.name, D_001A5CD0.name, 12);
    options.field14 = 3;
    options.type = 2;
    options.field18 = 0;
    options.onJoin = func_00195F98;
    options.onClient = func_001970F8;
    options.onHost = func_00197460;
    if (func_0014B448(&options, result)) {
        return 1;
    }
    func_001953E8();
    do {
        func_00127108(1000);
        func_00195410();
        rc = func_0014B118();
        if (rc && rc != 12) {
            func_00198578();
            return 1;
        }
    } while (D_001A5CD0.state == 9);
    if (D_001A5CD0.state != 10) {
        return 1;
    }
    func_00196150();
    if (D_001A5CD0.noTimeout) {
        sendTimeout = 0;
        receiveTimeout = 0;
    } else if (D_001A5CD0.localWorld) {
        sendTimeout = 90;
        receiveTimeout = 90;
    } else {
        sendTimeout = 30;
        receiveTimeout = 30;
    }
    return func_0014AAB0(D_001A5CD0.connection, sendTimeout, receiveTimeout) != 0;
}
/* localdecomp:end func_00195810 */
