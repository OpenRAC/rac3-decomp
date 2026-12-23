#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
u8 func_003BDBF8(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003C0F60 */
typedef struct { u8 p0[0x24]; struct { u8 p[0x24]; f32 f24; } *w24; u8 p28[4]; f32 f2C; u8 p30[0x32]; u8 b62; u8 p63[0x32]; u8 b95; u8 p96[0x14]; s16 hAA; } Q_3BBA50;
typedef struct { u8 p0[0x34]; s32 w34; u8 p38[8]; s16 h40; u8 p42[0x12]; Q_3BBA50 *w54; } G_3BBA50;
extern G_3BBA50 D_00225700_003C0F60[];
extern u8 D_002D2008_003C0F60[];
extern u32 D_001DA49C;
extern u32 D_001DA4A0;
extern f32 D_001D6EF0;
extern Q_3BBA50 *D_001DA008;
extern Q_3BBA50 *D_0022D8B0_003C0F60[];
extern void func_003C7DD8();
extern void func_003A58C0();
__asm__(".extern D_001DA49C, 16");
__asm__(".extern D_001DA4A0, 16");
__asm__(".extern D_001DA008, 16");
/* Per-frame update of the message screen: updates the mobys and advances the scene, and near the
   end of the closing scene shrinks and fades the screen's mobys. Returns 1 once a leave request
   has been taken and the scene has ended. */
s32 func_003C0F60(s32 leave_requested) {
    u32 moby;
    s32 done;
    f32 remaining;
    Q_3BBA50 **pp;
    Q_3BBA50 *q;
    s32 i;
    Q_3BBA50 *g;
    done = 0;
    for (moby = D_001DA49C; moby < D_001DA4A0; moby += 0x100) {
        func_003C7DD8(moby);
    }
    D_002D2008_003C0F60[0x50] = func_003BDBF8();
    D_00225700_003C0F60->w54->b95 = 0xE8;
    D_00225700_003C0F60->w54->b62 = 0xFF;
    if (D_002D2008_003C0F60[0x51] != 0) {
        if (D_00225700_003C0F60->h40 - 0x50 < D_00225700_003C0F60->w34) {
            remaining = (f32)(D_00225700_003C0F60->h40 - D_00225700_003C0F60->w34 - 4) * 0.013157895f;
            if (remaining < 0.0f) remaining = 0.0f;
            D_00225700_003C0F60->w54->f2C = D_00225700_003C0F60->w54->w24->f24 * remaining;
            D_001D6EF0 = remaining;
            g = *(Q_3BBA50 * volatile *)&D_001DA008;
            if (g != 0) {
                g->f2C = g->w24->f24 * remaining;
            }
            D_00225700_003C0F60->w54->b95 = (s32)(remaining * 232.0f);
            if (D_00225700_003C0F60->w54->hAA == 0xD54 && D_001DA008 == 0 && D_0022D8B0_003C0F60[0] != 0) {
                i = 0;
                do {
                    D_0022D8B0_003C0F60[i]->f2C = D_0022D8B0_003C0F60[i]->w24->f24 * remaining;
                    i++;
                } while (D_0022D8B0_003C0F60[i] != 0);
            }
        }
    }
    if (D_002D2008_003C0F60[0x50] != 0) {
        if (leave_requested != 0) done = D_002D2008_003C0F60[0x51] != 0;
    }
    func_003A58C0(D_00225700_003C0F60->w54, 1);
    return done;
}
/* localdecomp:end func_003C0F60 */

/* US draft of func_003C1158 (rac3-uya-decomp func_003BBC48, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: differs: did not build, or built to other bytes, in PAL. */


/* localdecomp:start func_003C1158 */
extern s32 D_001D9030_003C1158;
extern u8 D_002D2008_003C1158[];
extern u8 D_00225700_003C1158[];
extern void func_003BC768();
extern s32 func_003BDF10();
extern s32 func_003BDF18();
extern void func_003BB968();
extern void func_003BE168();
extern s32 func_003BDD38();
extern void func_003BDE60();
extern void func_003BE308();
extern void func_003BDF40();
extern void func_003C0CA0();
extern void func_003BDF60();
extern void func_003C0F00();
__asm__(".extern D_001D9030_003C1158, 4");
/* Handles the end of a scene on the message screen: removes the mobys and starts a random next
   scene, or the closing one if asked to leave. Then sets the fade, 6 frames at each end; while
   leaving, the scene does not fade out early. */
void func_003C1158(s32 leave_requested) {
    s32 next_scene;
    s32 length;
    u8 *scene;
    if (D_002D2008_003C1158[0x50] != 0) {
        func_003BC768();
        if (func_003BDF10() == 1) {
            func_003BE168();
        }
        if (func_003BDF10() > 0 && func_003BDF18() != 0) {
            func_003BB968();
        }
        if (D_002D2008_003C1158[0x51] == 0) {
            if (func_003BDF10() > 0 && leave_requested != 0) {
                next_scene = D_001D9030_003C1158;
                D_002D2008_003C1158[0x51] = 1;
            } else {
                next_scene = func_003BDD38();
            }
            func_003BDE60(next_scene);
            func_003BE308(func_003C0F00);
            func_003BDF40();
            func_003C0CA0();
        }
    }
    scene = D_00225700_003C1158;
    length = *(s16 *)(scene + 0x40);
    if (D_002D2008_003C1158[0x51] != 0) {
        if (*(s32 *)(scene + 0x34) >= 0x1F) length += 0x1E;
    }
    func_003BDF60(*(s32 *)(scene + 0x34), length, 6, 6);
}
/* localdecomp:end func_003C1158 */

/* US draft of func_003C1280 (rac3-uya-decomp func_003BBD70, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: unmapped symbols: func_003BBD98. */


/* localdecomp:start func_003C1280 */
extern void func_00389D60(void (*)(), s32);
extern void func_003C12A8();
 
/* Update function of the class 0x1E03 moby: queues func_003C12A8 as its draw callback. */
void func_003C1280(s32 moby) {
    func_00389D60(func_003C12A8, moby);
}
/* localdecomp:end func_003C1280 */
