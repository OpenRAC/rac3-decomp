#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0028CF30 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x24];
    s32 f24;
    s32 f28;
    u8 pad1[0x24];
    u16 f50;
    u8 pad2[0x78 - 0x52];
    u16 f78;
    u8 pad3[0xc8 - 0x7a];
    u16 fc8;
} S_1CCFD0;
// Apply a single-zero address suffix identity here
extern S_1CCFD0 D_00225660_0028CF30;

void func_0028CF30(void) {
    // Route assignments to point directly to the single-zero alias target
    D_00225660_0028CF30.f50 = 4;
    D_00225660_0028CF30.fc8 = 4;
    D_00225660_0028CF30.f78 = 4;
}
/* localdecomp:end func_0028CF30 */
