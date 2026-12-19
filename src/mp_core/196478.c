#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00196478(s32);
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

extern void *D_00241640;
extern s32 func_0019B788(void);
extern void func_00196338(void);
extern s32 func_0017F010(WorldReport *);
extern void func_001961E8(s32);
extern s32 func_001961F8(void);

/* localdecomp:start func_00196478 */
s32 func_00196478(s32 time)
{
    s32 i;
    s32 result;

    if (D_00241640) {
        /* PAL visits all eight slots without reading or writing any fields. */
        for (i = 0; i < 8; i++) {
        }
    }
    result = 0;
    if (func_0019B788()) {
        D_001A5CD0.worldTime = time;
        D_001A5CD0.reportWorld = 0;
        func_00196338();
        func_001961E8(func_0017F010(&D_001A5CD0.report));
        result = !func_001961F8();
    }
    return result;
}
/* localdecomp:end func_00196478 */
