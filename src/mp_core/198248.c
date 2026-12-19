#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u32 offset;
    s32 size;
} IopModule;

typedef struct {
    u8 pad0[0x48];
    IopModule modules[14];
} IopPackage;

typedef struct {
    u8 pad0[0x120];
    s32 state;
} ModuleSession;

extern ModuleSession D_001A5CD0;
extern char D_00241550[];
extern char D_00241590[];
extern char D_002415A8[];
extern char D_002415B8[];
extern char D_002415E8[];
extern s32 func_001981D8(void);
extern s32 func_00198100(void *, s32, void *, s32, void *);
extern long func_001981A8(void);
extern void func_00192460(s32);
extern void func_00191448(s32, s32, s32, long (*)(void));
extern void func_00191640(void);

/* localdecomp:start func_00198248 */
s32 func_00198248(IopPackage *package, void *scratch)
{
    s32 result = func_001981D8();

    if (result) {
        return result;
    }
    if (func_00198100((void *)(package->modules[1].offset + (u32)package), package->modules[1].size,
                      scratch, 0x3E, D_00241550) < 0) {
        return 1;
    }
    if (func_00198100((void *)(package->modules[11].offset + (u32)package), package->modules[11].size,
                      scratch, 0, 0) < 0) {
        return 1;
    }
    if (func_00198100((void *)(package->modules[0].offset + (u32)package), package->modules[0].size,
                      scratch, 0, 0) < 0) {
        return 1;
    }
    if (func_00198100((void *)(package->modules[2].offset + (u32)package), package->modules[2].size,
                      scratch, 0x12, D_00241590) < 0) {
        return 1;
    }
    if (func_00198100((void *)(package->modules[7].offset + (u32)package), package->modules[7].size,
                      scratch, 0, 0) < 0) {
        return 1;
    }
    if (func_00198100((void *)(package->modules[8].offset + (u32)package), package->modules[8].size,
                      scratch, 0, 0) < 0) {
        return 1;
    }
    if (func_00198100((void *)(package->modules[3].offset + (u32)package), package->modules[3].size,
                      scratch, 0, 0) < 0) {
        return 1;
    }
    if (func_00198100((void *)(package->modules[6].offset + (u32)package), package->modules[6].size,
                      scratch, 0xE, D_002415A8) < 0) {
        return 1;
    }
    func_00192460(0);
    if (func_00198100((void *)(package->modules[5].offset + (u32)package), package->modules[5].size,
                      scratch, 0, 0) < 0) {
        return 1;
    }
    if (func_00198100((void *)(package->modules[9].offset + (u32)package), package->modules[9].size,
                      scratch, 0x2B, D_002415B8) < 0) {
        return 1;
    }
    if (func_00198100((void *)(package->modules[10].offset + (u32)package), package->modules[10].size,
                      scratch, 0, 0) < 0) {
        return 1;
    }
    if (func_00198100((void *)(package->modules[13].offset + (u32)package), package->modules[13].size,
                      scratch, 0x1C, D_002415E8) < 0) {
        return 1;
    }
    func_00191448(1, 0, 59, func_001981A8);
    func_00191640();
    if (func_00198100((void *)(package->modules[12].offset + (u32)package), package->modules[12].size,
                      scratch, 0, 0) < 0) {
        return 1;
    }
    D_001A5CD0.state = 2;
    return 0;
}
/* localdecomp:end func_00198248 */
