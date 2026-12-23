#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad[0x18];
    s32 f20;
    s32 f24;
} S_0041A528;

/* localdecomp:start func_L01_0041A4C0 */
extern s32 D_L01_001D6674;

/* Returns whether D_L01_001D6674 is nonzero. */
s32 func_L01_0041A4C0(void) {
    return D_L01_001D6674 != 0;
}
/* localdecomp:end func_L01_0041A4C0 */

LINKER_REMNANT("asm/levels", func_L01_0041A4D0);

/* localdecomp:start func_L01_0041A4F0 */
extern u8 D_00142692[];

/* Returns whether challenge mode is active. */
s32 func_L01_0041A4F0(void) {
    return D_00142692[0] != 0;
}
/* localdecomp:end func_L01_0041A4F0 */

LINKER_REMNANT("asm/levels", func_L01_0041A500);

/* localdecomp:start func_L01_0041A508 */
extern u8 D_L01_001D551C;

/* Clears the byte D_L01_001D551C. */
void func_L01_0041A508(void) {
    D_L01_001D551C = 0;
}
/* localdecomp:end func_L01_0041A508 */

LINKER_REMNANT("asm/levels", func_L01_0041A510);

/* localdecomp:start func_L01_0041A518 */
/* Returns whether a level number is one of the Vid-Comic levels, 30 to 36. */
s32 func_L01_0041A518(s32 level) {
    return (u32)(level - 30) < 7;
}
/* localdecomp:end func_L01_0041A518 */

/* localdecomp:start func_L01_0041A528 */
extern S_0041A528 D_L01_002E5F30_0041A528;

/* Dismisses the current help message: sends an opening or open one into its closing state at the
   matching point, and drops a queued request when none is up. */
void func_L01_0041A528(void) {
    switch (D_L01_002E5F30_0041A528.f0) {
    case 0:
        D_L01_002E5F30_0041A528.f24 = -1;
        return;
    case 1:
    case 2:
        D_L01_002E5F30_0041A528.f0 = 7;
        D_L01_002E5F30_0041A528.f4 = 0;
        return;
    case 3:
        D_L01_002E5F30_0041A528.f0 = 7;
        D_L01_002E5F30_0041A528.f4 = 0;
        return;
    case 4:
        D_L01_002E5F30_0041A528.f0 = 6;
        D_L01_002E5F30_0041A528.f4 = 4 - D_L01_002E5F30_0041A528.f4;
        return;
    case 5:
        D_L01_002E5F30_0041A528.f0 = 6;
        D_L01_002E5F30_0041A528.f4 = 0;
        return;
    case 7:
        return;
    }
}
/* localdecomp:end func_L01_0041A528 */

/* localdecomp:start func_L01_0041A5B0 */
typedef struct {
    s32 f0;
    u8 pad[32];
    s32 f24;
    s32 f28;
    u8 pad2[20];
    s32 f40;
    s32 f44;
} S_00417F60;

typedef struct {
    u8 pad[36];
    s32 f24;
    u8 pad2[68];
    s32 f6C;
    u8 pad3[36];
    s32 f94;
} P_00417F60;

typedef struct {
    u16 h0;
    u8 pad[6];
    u32 x8;
} T_00417F60;

extern S_00417F60 D_L01_002E5F30;
extern P_00417F60 D_001CCFD0;
extern T_00417F60 D_001A7E18[];
extern s32 D_L01_001D6694;
extern s32 D_L01_001DFB40;
extern void func_L01_0041BD48(s32);

/* Asks for a help message from the help table, recorded under the given help slot, unless one is
   already up or blocked. Returns whether the request was taken. */
s32 func_L01_0041A5B0(s32 text, s32 slot) {
    S_00417F60 *help = &D_L01_002E5F30;
    P_00417F60 *stream;

    if (help->f0 != 0) {
        return 0;
    }
    if (help->f24 == -1) {
        stream = &D_001CCFD0;
        if (stream->f6C == 0 && stream->f24 == help->f24 && stream->f94 == 0) {
            if (D_001A7E18[slot].h0 == 0xFFFF || D_L01_001D6694 == 6 || D_L01_001DFB40 < 6) {
                return 0;
            }
            help->f28 = slot;
            help->f24 = text;
            help->f40 = 0;
            help->f44 = 0;
            func_L01_0041BD48(text);
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0041A5B0 */

/* localdecomp:start func_L01_0041A678 */
extern u8 D_00143A07[];
extern u8 D_00163288[];
extern u8 D_001638C8[];
extern u8 D_00163F08[];
extern u8 D_00164548[];
extern u8 D_00164B88[];

/* Returns one of five word tables chosen by the setting byte D_00143A07 (probably the language);
   the help code treats a zero entry as a message with no voice line. */
u32 *func_L01_0041A678(void)
{
    switch (D_00143A07[0]) {
    case 0:
    case 1:
    default:
        return (u32 *)D_00163288;
    case 2:
        return (u32 *)D_001638C8;
    case 3:
        return (u32 *)D_00163F08;
    case 4:
        return (u32 *)D_00164548;
    case 5:
        return (u32 *)D_00164B88;
    }
}
/* localdecomp:end func_L01_0041A678 */

/* localdecomp:start func_L01_0041A6E0 */
extern S_0041A528 D_L01_002E5F30_0041A6E0;
extern u32 *func_L01_0041A678(void);
extern u8 *D_L01_001DFCC0;
extern u8 D_L01_001CCFD0[];
__asm__(".extern D_L01_001DFCC0, 4");

/* Resets the help system if a message is active: stops its voice line if it is the one
   streaming, then clears the state. */
void func_L01_0041A6E0(void) {
    S_0041A528 *help = &D_L01_002E5F30_0041A6E0;
    u32 *voices;
    s32 voice;
    u8 *stream;

    if (D_L01_002E5F30_0041A6E0.f0 != 0) {
        voices = func_L01_0041A678();
        if (help->f20 != -1) {
            voice = *(s32 *)(D_L01_001DFCC0 + help->f20 * 16 + 8);
            if (voice != -1 && voices[voice] != 0) {
                stream = D_L01_001CCFD0;
                if (voice == *(s16 *)(stream + 0x98) - 0x1B58 || voice == *(s16 *)(stream + 0x70) - 0x1B58) {
                    if ((u16)(*(u16 *)(stream + 0x76) - 6) >= 2) {
                        *(s16 *)(stream + 0x76) = 5;
                    }
                    if ((u16)(*(u16 *)(stream + 0x9E) - 6) >= 2) {
                        *(s16 *)(stream + 0x9E) = 5;
                    }
                }
            }
        }
        D_L01_002E5F30_0041A6E0.f0 = 0;
        D_L01_002E5F30_0041A6E0.f24 = -1;
        D_L01_002E5F30_0041A6E0.f20 = -1;
        D_L01_002E5F30_0041A6E0.f4 = 0;
    }
}
/* localdecomp:end func_L01_0041A6E0 */

/* localdecomp:start func_L01_0041A7D0 */
/* Clears the top bit of the flags word in all 356 help slot records. */
void func_L01_0041A7D0(void) {
    s32 i;
    for (i = 0; i < 0x164; i++) {
        D_001A7E18[i].x8 &= 0x7FFFFFFF;
    }
}
/* localdecomp:end func_L01_0041A7D0 */
