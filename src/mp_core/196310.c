#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00196338(void);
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

extern void *func_0011D534(void *, s32, s32);
extern s32 func_0017DF20(char *);
extern s32 func_0019B5C8(void);
extern s32 func_0019B5F8(void);

/* localdecomp:start func_00196310 */
void func_00196310(void)
{
    func_0011D534(D_001A5CD0.report.stats, 0, sizeof(D_001A5CD0.report.stats));
}
/* localdecomp:end func_00196310 */

/* localdecomp:start func_00196338 */
void func_00196338(void)
{
    func_0017DF20(D_001A5CD0.report.key);
    D_001A5CD0.report.world = func_0019B5C8();
    D_001A5CD0.report.status = func_0019B5F8();
    func_00196310();
}
/* localdecomp:end func_00196338 */
