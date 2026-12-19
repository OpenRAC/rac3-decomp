#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00287D78 */
typedef struct {
    u8 pad[0x10];
    s32 f10;
    u8 pad2[0x150];
    s32 f164;
    s32 f168;
    u8 pad3[0x10];
    s32 f17C;
} S_142430x;
extern S_142430x D_001A43E0;
extern s32 D_002403F8_00287D78;

void func_00287D78(void) {
    S_142430x *p = &D_001A43E0;
    p->f164 = -1;
    D_002403F8_00287D78 = 6;
    p->f168 = -1;
}
/* localdecomp:end func_00287D78 */

/* localdecomp:start func_00287DA0 */
extern S_142430x D_001A43E0;
extern s32 D_002403F8_00287DA0;
void func_00287DA0(void) {
    S_142430x *p = &D_001A43E0;
    p->f164 = -1;
    D_002403F8_00287DA0 = 6;
    p->f168 = -1;
}
/* localdecomp:end func_00287DA0 */

/* localdecomp:start func_00287DC8 */
extern s32 D_001A43E0_00287DC8[];
extern s32 D_002403F8_00287DC8;
extern s32 D_002403FC_00287DC8;
void func_00287DC8(void) {
    s32 *s = D_001A43E0_00287DC8;
    D_002403FC_00287DC8 &= ~0x20;
    if (s[2] == 2) {
        if (s[5] == 0) {
            D_002403F8_00287DC8 = 7;
            return;
        }
        if (s[4]) {
            s[4] = 0;
            D_002403F8_00287DC8 = 0xB;
            return;
        }
        D_002403F8_00287DC8 = 0xB;
    }
}
/* localdecomp:end func_00287DC8 */

/* localdecomp:start func_00287E30 */
typedef struct { u32 b0:1, b1:1, b2:1, b3:1, b4:1, b5:1, b6:1, b7:1, b8:1, b9:1, b10:1, b11:1, b12:1, b13:1, b14:1, rest:17; } F_4CEC;
extern F_4CEC D_002403FC_00287E30;
extern s32 D_001A43E8[];
extern u8 D_00241DAD;
extern s32 D_002403F8_00287E30;
void func_00287E30(void) {
    if (D_001A43E8[0] != 2) {
        D_002403F8_00287E30 = 4;
        return;
    }
    if (D_00241DAD != 0 || (*(s32 *)&D_002403FC_00287E30 & 0x12)) D_002403F8_00287E30 = 8;
}
/* localdecomp:end func_00287E30 */
