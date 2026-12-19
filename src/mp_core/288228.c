#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00288228 */
extern s32 D_001A43E8[];
extern s32 D_002403F8_00288228;
extern s32 D_002403FC_00288228;
void func_00288228(void) {
    if (D_001A43E8[0] != 2) {
        D_002403F8_00288228 = 4;
        return;
    }
    if (D_002403FC_00288228 & 0x12) D_002403F8_00288228 = 15;
}
/* localdecomp:end func_00288228 */

/* localdecomp:start func_00288268 */
extern s32 D_001A43E8[];
extern s32 D_002403FC_00288268;
extern s32 D_002403F8_00288268;
extern u8 D_00241DAC;
void func_00288268(void) {
    s32 f;
    if (D_001A43E8[0] != 2) { D_002403F8_00288268 = 4; return; }
    f = D_002403FC_00288268;
    if (f & 0x20) {
        D_002403FC_00288268 = f ^ 0x20;
        if (D_00241DAC != 0) { D_002403F8_00288268 = 0x1B; } else { D_002403F8_00288268 = 0xE; }
        return;
    }
    if (f & 0x2000) { D_002403F8_00288268 = 0x10; }
}
/* localdecomp:end func_00288268 */

/* localdecomp:start func_002882D8 */
typedef struct { u8 pad[0x15C]; s32 x15C; s32 x160; s32 x164; s32 x168; s32 x16C; } S_396830;
extern S_396830 D_001A43E0_002882D8[];
extern s32 D_002403FC_002882D8;
extern s32 D_002403F8_002882D8;
void func_002882D8(void) {
    S_396830 *p = D_001A43E0_002882D8;
    if (p->x15C == 2 && p->x164 < 0) {
        p->x164 = 9;
        D_002403FC_002882D8 &= ~2;
        D_002403FC_002882D8 &= ~0x10;
        p->x168 = 0;
        D_002403F8_002882D8 = 0x11;
    }
}
/* localdecomp:end func_002882D8 */

/* localdecomp:start func_00288338 */
typedef struct { u8 pad[0x18]; s16 f18; u8 padA[0x12E]; s32 f148; u8 padB[0x10]; s32 f15C; u8 pad2[4]; s32 f164; u8 pad3[4]; s32 f16C; } S_396890;
extern S_396890 D_001A43E0_00288338;
extern s32 D_002403FC_00288338;
extern s32 D_002403F8_00288338;
void func_00288338(void) {
    S_396890 *s = &D_001A43E0_00288338;
    if (s->f15C == 2 && s->f164 < 0) {
        if (s->f16C != 0) {
            D_002403F8_00288338 = 0x14;
            D_002403FC_00288338 |= 0x40;
        } else {
            s->f148 = 0;
            s->f18 = 0;
            D_002403F8_00288338 = 0x1F;
        }
    }
}
/* localdecomp:end func_00288338 */

/* localdecomp:start func_002883A0 */
__asm__(".extern D_00242378, 2");
__asm__(".extern D_00242364_002883A0, 4");
typedef struct { u8 pad[0x18]; u16 h18; u8 pad2[0x15C - 0x1A]; s32 x15C; s32 pad4; s32 x164; } S_3968F8;
extern S_3968F8 D_001A43E0_002883A0[];
extern void (*D_00242364_002883A0)(void);
extern u16 D_00242378;
extern s32 D_002403F8_002883A0;
extern s32 D_002403FC_002883A0;
extern void func_00288AC8(void);
void func_002883A0(void) {
    S_3968F8 *p = D_001A43E0_002883A0;
    if (p->x15C == 2 && p->x164 < 0) {
        if (*(s32 *)((u8 *)p + *(s32 *)&D_00242378 * 0x1C + 0x30) == -1 || (D_002403FC_002883A0 & 0x6000) != 0) {
            func_00288AC8();
            D_002403FC_002883A0 &= ~0x4000;
            if (D_00242364_002883A0) {
                D_00242364_002883A0();
                D_00242364_002883A0 = 0;
            }
            p->h18 = D_00242378;
            D_002403F8_002883A0 = 0x19;
        } else {
            D_002403F8_002883A0 = 0x21;
        }
    }
}
/* localdecomp:end func_002883A0 */

/* localdecomp:start func_00288460 */
__asm__(".extern D_00242378, 2");
/* Ps2EeAs only uses $gp for these if it knows they are small before the use. */
__asm__(".extern D_0024236C, 4");
__asm__(".extern D_00242378, 2");
typedef struct { u8 pad[0x18]; u16 h18; u8 pad2[0x148 - 0x1A]; s32 x148; u8 pad3[0x10]; s32 x15C; s32 pad4; s32 x164; } S_3969B8;
extern S_3969B8 D_001A43E0_00288460[];
extern void (*D_0024236C)(void);
extern u16 D_00242378;
extern s32 D_002403F8_00288460;
void func_00288460(void) {
    S_3969B8 *p = D_001A43E0_00288460;
    if (p->x15C == 2 && p->x164 < 0) {
        if (D_0024236C) {
            D_0024236C();
            D_0024236C = 0;
        }
        p->h18 = D_00242378;
        p->x148 = 0;
        D_002403F8_00288460 = 0x17;
    }
}
/* localdecomp:end func_00288460 */
