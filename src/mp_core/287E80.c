#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00287E80 */
extern s32 D_001A43E0_00287E80[];
extern s32 D_002403F8_00287E80;
extern s32 D_002403FC_00287E80;
extern u8 D_00241DAC;
extern void func_00288AC8(void);
void func_00287E80(void) {
    s32 v;
    if (D_001A43E0_00287E80[2] != 2) {
        D_002403F8_00287E80 = 4;
        return;
    }
    v = D_002403FC_00287E80;
    if (v & 0x20) {
        func_00288AC8();
        if (D_00241DAC) D_002403F8_00287E80 = 0x1A;
        else D_002403F8_00287E80 = 7;
    } else if (v & 8) {
        D_002403FC_00287E80 = v ^ 8;
        D_002403F8_00287E80 = 9;
    }
}
/* localdecomp:end func_00287E80 */

/* localdecomp:start func_00287F10 */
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
extern s32 D_002403F8_00287F10;
void func_00287F10(void) {
    S_142430x *p = &D_001A43E0;
    p->f10 = 0;
    if (p->f164 < 0) {
        p->f168 = 0;
        p->f164 = 3;
    }
    D_002403F8_00287F10 = 10;
}
/* localdecomp:end func_00287F10 */

/* localdecomp:start func_00287F40 */
typedef struct { u8 pad[0x15C]; s32 x15C; s32 x160; s32 x164; s32 x168; s32 x16C; } S_396488;
extern S_396488 D_001A43E0_00287F40[];
extern s32 D_002403FC_00287F40;
extern s32 D_002403F8_00287F40;
void func_00287F40(void) {
    S_396488 *p = D_001A43E0_00287F40;
    if (p->x15C == 2 && p->x164 < 0) {
        if (p->x16C) {
            D_002403F8_00287F40 = 0x13;
            D_002403FC_00287F40 |= 0x40;
        } else {
            D_002403F8_00287F40 = 0x10;
        }
    }
}
/* localdecomp:end func_00287F40 */
