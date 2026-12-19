#include "structs/mp_net.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00196218(s32, MpPlayerStats *);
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
    u8 pad0[0x47C];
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
    MpPlayerStats stats;
    u8 pad4C[0x118 - 0x4C];
} PlayerReport;

extern void *func_0011D534(void *, s32, s32);
extern s32 func_0017DF20(char *);
extern s32 func_0019B5C8(void);
extern s32 func_0017EFB0(u8 *);
extern void func_001961E8(s32);
extern s32 func_001961F8(void);

/* localdecomp:start func_00196218 */
s32 func_00196218(s32 time, MpPlayerStats *stats)
{
    PlayerReport report;
    s32 world = func_0019B5C8();
    s32 result = 0;

    if (world >= 0) {
        D_001A5CD0.playerTime = time;
        D_001A5CD0.reportPlayer = 0;
        func_0011D534(&report, 0, sizeof(report));
        func_0017DF20(report.key);
        report.world = world;
        report.stats = *stats;
        func_001961E8(func_0017EFB0((u8 *)&report));
        result = !func_001961F8();
    }
    return result;
}
/* localdecomp:end func_00196218 */
