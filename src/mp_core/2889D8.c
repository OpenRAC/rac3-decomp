#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_002889D8 */
__asm__(".extern D_00242364, 4");
__asm__(".extern D_00242364, 4");
typedef struct { u8 pad0[0x10]; s32 f10; u8 pad14[0x148 - 0x14]; s32 f148; } S_396FD0;
typedef struct { u32 b0:1, b1:1, b2:1, b3:1, b4:1, b5:1, b6:1, b7:1, b8:1, b9:1, b10:1, b11:1, b12:1, b13:1, b14:1, rest:17; } F_4CEC_396FD0;
extern S_396FD0 D_001A43E0_002889D8[];
__asm__(".extern D_0024236C_002889D8, 4");
__asm__(".extern D_00242370_002889D8, 4");
__asm__(".extern D_00242378_002889D8, 4");
__asm__(".extern D_00242364, 4");
__asm__(".extern D_00242368_002889D8, 4");
__asm__(".extern D_00242374_002889D8, 4");
__asm__(".extern D_002444F8, 1");
extern s32 D_0024236C_002889D8;
extern s32 D_00242370_002889D8;
extern s32 D_00242378_002889D8;
extern s32 D_00242364;
extern s32 D_00242368_002889D8;
extern s32 D_00242374_002889D8;
extern s8 D_002444F8;
extern F_4CEC_396FD0 D_002403FC_002889D8;
extern s8 D_002444F0_002889D8;
extern void func_00288AC8(void);
void func_002889D8(s32 a, s32 b, s32 c) {
    S_396FD0 *p = D_001A43E0_002889D8;
    D_0024236C_002889D8 = a;
    D_00242370_002889D8 = c;
    p->f148 = 0;
    p->f10 = 0;
    D_00242378_002889D8 = b;
    D_00242364 = 0;
    D_00242368_002889D8 = 0;
    D_00242374_002889D8 = 0;
    D_002444F8 = 0;
    func_00288AC8();
    D_002444F0_002889D8 = 1;
    D_002403FC_002889D8.b2 = 1;
    D_002403FC_002889D8.b1 = 0;
    D_002403FC_002889D8.b6 = 0;
    D_002403FC_002889D8.b4 = 0;
    D_002403FC_002889D8.b14 = 0;
}
/* localdecomp:end func_002889D8 */
