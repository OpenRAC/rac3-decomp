#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00140118();
/* --- end of declarations from other files --- */

/* localdecomp:start func_00140118 */
typedef struct {
    u8 pad0[0x82C];
    int f82C;
    u8 pad830[0x868 - 0x830];
    int f868;
    u8 pad86C[0x878 - 0x86C];
    int f878;
} S_1325A0;
void func_00140118(S_1325A0 *s) {
    if ((*(volatile u32 *)0x10002010 & 0x80004000) == 0x80000000) {
        func_0013FC20(s);
    }
}
/* localdecomp:end func_00140118 */

/* localdecomp:start func_00140150 */
typedef struct {
    u8 pad0[0x12C];
    s32 x12C;
    u8 pad130[0x828 - 0x130];
    s32 x828;
    s32 x82C;
    u8 pad830[0x848 - 0x830];
    s32 x848;
    s32 x84C;
    u8 pad850[0x858 - 0x850];
    s32 x858;
} S_132428;
void func_00140150(S_132428 *a, s32 b) {
    func_00140080((u8 *)a, b);
}
/* localdecomp:end func_00140150 */
