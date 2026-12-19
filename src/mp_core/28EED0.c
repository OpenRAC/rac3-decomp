#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void func_0028EED0(void);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0028EED0 */
typedef struct P_3A3A00 {
    u8 pad[0x188]; u8 f188; u8 f189; u8 pad18A[0x198 - 0x18A];
    s32 f198; s32 f19C; s32 f1A0; u8 pad1A4[8]; s32 f1AC; s32 f1B0; u8 pad1B4[8]; s32 f1BC;
    u8 pad1C0[0x1DC - 0x1C0]; s32 f1DC; u8 pad1E0[0x348 - 0x1E0]; s32 f348;
    u8 pad34C[0x54C - 0x34C]; u8 f54C; u8 pad54D[3]; u8 f550; u8 f551[6]; u8 f557; u8 f558; u8 pad559[3];
    s32 f55C; s32 f560; s32 f564; u8 pad568[4];
    void (*f56C)(struct P_3A3A00 *, u8 *, s32, s32); s32 f570; u8 f574; u8 f575;
} P_3A3A00;
typedef struct { u8 pad[0x5C0]; } S_39E8E0;
extern S_39E8E0 D_00225780[];
void func_0028EED0(void) {
    s32 i;
    for (i = 0; i < 8; i++) func_0028EAD0((P_3A3A00 *)&D_00225780[i]);
}
/* localdecomp:end func_0028EED0 */
