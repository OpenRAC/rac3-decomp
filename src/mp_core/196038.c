#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    char key[20];
    s32 world;
    s32 players;
    char name[0x40];
    u8 stats[0x100];
    s32 options[8];
    s32 status;
} WorldReport;

typedef struct {
    s32 uid;
    void *connection;
    s32 client;
    u8 pad0C[0x120 - 0xC];
    s32 state;
    u8 pad124[8];
    s32 count;
    s32 playerCount;
    u8 pad134[0x168 - 0x134];
    u8 host;
    u8 changed;
    u8 pad16A[0x47C - 0x16A];
    u8 reportPlayer;
    u8 pad47D[3];
    s32 playerTime;
    u8 reportWorld;
    u8 pad485[3];
    s32 worldTime;
    WorldReport report;
} ReportSession;

extern ReportSession D_001A5CD0;


typedef struct {
    char key[20];
    s32 world;
    char name[64];
    char password[32];
    s32 reason;
} LeaveReport;

extern s32 func_0019B788(void);
extern void func_00196338(void);
extern s32 func_0017F010(WorldReport *);
extern s32 func_0017F070(u8 *);
extern s32 func_0017DF20(char *);
extern s32 func_0019B5C8(void);
extern void func_0019BF20(void);
extern s32 func_0014B1B8(void *);
extern s32 func_0014B218(void *);
extern s32 func_00197548(void);
extern void func_001990D8(void);
extern void func_00197508(void);
extern void func_001961E8(s32);
extern s32 func_001961F8(void);

/* localdecomp:start func_00196038 */
void func_00196038(void)
{
    LeaveReport leave;

    if (func_0019B788()) {
        func_00196338();
        D_001A5CD0.report.status = 3;
        func_001961E8(func_0017F010(&D_001A5CD0.report));
        func_001961F8();
        leave.reason = 0;
        leave.password[0] = 0;
        leave.name[0] = 0;
        func_0017DF20(leave.key);
        leave.world = func_0019B5C8();
        func_001961E8(func_0017F070((u8 *)&leave));
        func_001961F8();
    }
    func_0019BF20();
    if (D_001A5CD0.state == 10) {
        func_0014B1B8(D_001A5CD0.connection);
        func_0014B218(D_001A5CD0.connection);
        D_001A5CD0.host = 0;
        D_001A5CD0.state = 5;
        D_001A5CD0.changed = 0;
        if (!func_00197548()) {
            D_001A5CD0.client = -1;
        }
        D_001A5CD0.connection = 0;
        D_001A5CD0.uid = 1;
        D_001A5CD0.count = 0;
        D_001A5CD0.playerCount = 0;
        if (!func_00197548()) {
            func_001990D8();
        }
        func_00197508();
    }
}
/* localdecomp:end func_00196038 */
