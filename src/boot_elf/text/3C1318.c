#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
u8 func_003BDFB0(void);
extern void func_003C1638();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003C1318 */
typedef struct { u8 p0[0x24]; struct { u8 p[0x24]; f32 f24; } *w24; u8 p28[4]; f32 f2C; u8 p30[0x32]; u8 b62; u8 p63[0x32]; u8 b95; u8 p96[0x14]; s16 hAA; } Q_3BBA50;
typedef struct { u8 p0[0x34]; s32 w34; u8 p38[8]; s16 h40; u8 p42[0x12]; Q_3BBA50 *w54; } G_3BBA50;
extern G_3BBA50 D_00225700_003C1318[];
extern u8 D_002D2008_003C1318[];
extern u32 D_001DA49C;
extern u32 D_001DA4A0;
extern f32 D_001D6EF0;
extern Q_3BBA50 *D_001DA008;
extern Q_3BBA50 *D_0022D8B0_003C1318[];
extern void func_003C8190();
extern void func_003A5CC0();
__asm__(".extern D_001DA49C, 16");
__asm__(".extern D_001DA4A0, 16");
__asm__(".extern D_001DA008, 16");
/* Per-frame update of the message screen: updates the mobys and advances the scene, and near the
   end of the closing scene shrinks and fades the screen's mobys. Returns 1 once a leave request
   has been taken and the scene has ended. */
s32 func_003C1318(s32 leave_requested) {
    u32 moby;
    s32 done;
    f32 remaining;
    Q_3BBA50 **pp;
    Q_3BBA50 *q;
    s32 i;
    Q_3BBA50 *g;
    done = 0;
    for (moby = D_001DA49C; moby < D_001DA4A0; moby += 0x100) {
        func_003C8190(moby);
    }
    D_002D2008_003C1318[0x50] = func_003BDFB0();
    D_00225700_003C1318->w54->b95 = 0xE8;
    D_00225700_003C1318->w54->b62 = 0xFF;
    if (D_002D2008_003C1318[0x51] != 0) {
        if (D_00225700_003C1318->h40 - 0x50 < D_00225700_003C1318->w34) {
            remaining = (f32)(D_00225700_003C1318->h40 - D_00225700_003C1318->w34 - 4) * 0.013157895f;
            if (remaining < 0.0f) remaining = 0.0f;
            D_00225700_003C1318->w54->f2C = D_00225700_003C1318->w54->w24->f24 * remaining;
            D_001D6EF0 = remaining;
            g = *(Q_3BBA50 * volatile *)&D_001DA008;
            if (g != 0) {
                g->f2C = g->w24->f24 * remaining;
            }
            D_00225700_003C1318->w54->b95 = (s32)(remaining * 232.0f);
            if (D_00225700_003C1318->w54->hAA == 0xD54 && D_001DA008 == 0 && D_0022D8B0_003C1318[0] != 0) {
                i = 0;
                do {
                    D_0022D8B0_003C1318[i]->f2C = D_0022D8B0_003C1318[i]->w24->f24 * remaining;
                    i++;
                } while (D_0022D8B0_003C1318[i] != 0);
            }
        }
    }
    if (D_002D2008_003C1318[0x50] != 0) {
        if (leave_requested != 0) done = D_002D2008_003C1318[0x51] != 0;
    }
    func_003A5CC0(D_00225700_003C1318->w54, 1);
    return done;
}
/* localdecomp:end func_003C1318 */

/* US draft of func_003C1510 (rac3-uya-decomp func_003C1408, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: differs: did not build, or built to other bytes, in PAL. */


/* localdecomp:start func_003C1510 */
extern s32 D_001D9030_003C1510;
extern u8 D_002D2008_003C1510[];
extern u8 D_00225700_003C1510[];
extern void func_003BCB20();
extern s32 func_003BE2C8();
extern s32 func_003BE2D0();
extern void func_003BBD20();
extern void func_003BE520();
extern s32 func_003BE0F0();
extern void func_003BE218();
extern void func_003BE6C0();
extern void func_003BE2F8();
extern void func_003C1058();
extern void func_003BE318();
extern void func_003C12B8();
__asm__(".extern D_001D9030_003C1510, 4");
/* Handles the end of a scene on the message screen: removes the mobys and starts a random next
   scene, or the closing one if asked to leave. Then sets the fade, 6 frames at each end; while
   leaving, the scene does not fade out early. */
void func_003C1510(s32 leave_requested) {
    s32 next_scene;
    s32 length;
    u8 *scene;
    if (D_002D2008_003C1510[0x50] != 0) {
        func_003BCB20();
        if (func_003BE2C8() == 1) {
            func_003BE520();
        }
        if (func_003BE2C8() > 0 && func_003BE2D0() != 0) {
            func_003BBD20();
        }
        if (D_002D2008_003C1510[0x51] == 0) {
            if (func_003BE2C8() > 0 && leave_requested != 0) {
                next_scene = D_001D9030_003C1510;
                D_002D2008_003C1510[0x51] = 1;
            } else {
                next_scene = func_003BE0F0();
            }
            func_003BE218(next_scene);
            func_003BE6C0(func_003C12B8);
            func_003BE2F8();
            func_003C1058();
        }
    }
    scene = D_00225700_003C1510;
    length = *(s16 *)(scene + 0x40);
    if (D_002D2008_003C1510[0x51] != 0) {
        if (*(s32 *)(scene + 0x34) >= 0x1F) length += 0x1E;
    }
    func_003BE318(*(s32 *)(scene + 0x34), length, 6, 6);
}
/* localdecomp:end func_003C1510 */

extern void func_0038A140(void (*)(), s32);
/* localdecomp:start func_003C1638 */
void func_003C1660();

/* from rac2-decomp's func_0034F780, renamed */
void func_003C1638(int moby) {
    /* Queues the draw callback for this moby. */
    func_0038A140(func_003C1660, moby);
}
/* localdecomp:end func_003C1638 */
