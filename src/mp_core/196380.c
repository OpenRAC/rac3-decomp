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
extern char *func_001206F4(char *, const char *);
extern s32 func_0019B5C8(void);
extern s32 func_0019B5F8(void);

/* localdecomp:start func_00196380 */
void func_00196380(char *name, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h)
{
    func_0011D534(&D_001A5CD0.report, 0, sizeof(D_001A5CD0.report));
    D_001A5CD0.report.world = func_0019B5C8();
    D_001A5CD0.report.players = 1;
    func_001206F4(D_001A5CD0.report.name, name);
    D_001A5CD0.report.options[0] = a;
    D_001A5CD0.report.options[1] = b;
    D_001A5CD0.report.options[2] = c;
    D_001A5CD0.report.options[3] = d;
    D_001A5CD0.report.options[4] = e;
    D_001A5CD0.report.options[5] = f;
    D_001A5CD0.report.options[6] = g;
    D_001A5CD0.report.options[7] = h;
    D_001A5CD0.report.status = func_0019B5F8();
}
/* localdecomp:end func_00196380 */
