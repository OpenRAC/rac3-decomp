#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
void func_001423E8(void *s);
/* --- end of declarations from other files --- */

/* localdecomp:start func_001423E8 */
extern void func_00142280();
typedef struct {
    u8 pad0[0x828];
    s32 x828;
    u32 x82C;
    u8 pad830[0x850 - 0x830];
    u32 x850;
    u32 x854;
} S_1346E8;
extern void func_00142248_001423E8(S_1346E8 *);
void func_001423E8(void *a) {
    s32 v;
    func_00142248_001423E8(a);
    v = (-(*(volatile s32 *)0x10002020 & 7)) & 7;
    if (v != 0) {
        func_00142280(a, v);
        return;
    }
}
/* localdecomp:end func_001423E8 */
