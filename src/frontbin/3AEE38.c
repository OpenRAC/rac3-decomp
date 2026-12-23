#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void * func_003AF0B8();
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3AD270.c's earlier functions */
extern s32 *func_003AAEB8();
extern u8 *func_003AED10(u8 *p);

extern u8 *D_001D5C78_003AEE38;
extern s32 D_001D545C;
extern u8 D_001D8730[];
extern u8 D_001D8740[];
extern s32 func_003ABDD8();
extern void func_003AB4A0();
extern void func_003ABD18();
extern void func_003ABBE0();
extern void func_003ABBE8();
extern void func_003AB530();
extern void func_003AB548();
extern void func_003ABD30();
extern void func_003ABD10();
extern void func_003AD7D8();
extern void func_003ABFA8();
extern void func_003AB778();
extern f32 *func_003AB820();
typedef struct { u8 pad[0x5100]; s32 corner_models[4]; s32 edge_models[4]; } S_3A9890;
/* localdecomp:start func_003AEE38 */
/* Initializes the GUI: looks up the two box frame models for each of four players, then (unless
   D_001D545C is -2) sets up their bars, weapon panels and message boxes, and finally the shared
   sprite and fifth message box. */
void func_003AEE38(void *p0, void *p1, void *p2) {
    S_3A9890 *hud = (S_3A9890 *)p0;
    s32 gui = (s32)p1;
    s32 pool = (s32)p2;
    u8 *bytes = (u8 *)hud;
    u8 *bar;
    u8 *sprite;
    s32 i;
    s32 player;
    u32 j;
    for (player = 0; player < 4; player++) {
        hud->corner_models[player] = func_003ABDD8(D_001D5C78_003AEE38 + 0x7090, 0xC);
        hud->edge_models[player] = func_003ABDD8(D_001D5C78_003AEE38 + 0x7090, 0xD);
    }
    if (D_001D545C != -2) {
        for (i = 0; i < 4; i++) {
            bar = bytes + i * 0x618;
            j = 0;
            do {
                func_003AB4A0(bar, 0x16, 1, D_001D8730, pool);
                func_003ABD18(bar, 5);
                func_003ABBE0(bar, 0x64);
                func_003ABBE8(bar, 0);
                func_003AB530(bar, 0x706EC8FF, 0x706EC8FF);
                func_003AB548(bar, 0x80808080, 0x80808080);
                func_003ABD30(bar, 0x80000000);
                func_003ABD10(bar, 1);
                j++;
                bar += 0x3C;
            } while (j < 0x1A);
            func_003AD7D8(bytes + (i * 0xB50 + 0x18A0), gui, pool);
            func_003ABFA8(bytes + (i * 0x230 + 0x4610), pool);
        }
    }
    sprite = bytes + 0x45E0;
    func_003AB778(sprite, D_001D8740, pool);
    *(f32 *)func_003AAEB8(sprite) = 2155905024.0f;
    *func_003AB820(sprite) = 60008.0f;
    ((s32 *)func_003AB820(sprite))[1] = 0;
    *(s32 *)(bytes + 0x189C) = pool;
    func_003ABFA8(bytes + 0x4ED0, pool);
}
/* localdecomp:end func_003AEE38 */

LINKER_REMNANT("asm/remnants", func_003AF058);

/* localdecomp:start func_003AF068 */
extern void func_003ACBC0(void *);
 
/* Updates message box `index` of the GUI. */
void func_003AF068(void *hud, s32 index) {
    func_003ACBC0((u8 *)hud + (index * 0x230 + 0x4610));
}
/* localdecomp:end func_003AF068 */

/* localdecomp:start func_003AF090 */
extern void func_003AD278(void *);
 
/* Draws message box `index` of the GUI. */
void func_003AF090(void *hud, s32 index) {
    func_003AD278((u8 *)hud + (index * 0x230 + 0x4610));
}
/* localdecomp:end func_003AF090 */

extern void *func_003ABE28(void *);
extern void func_00121760(void *, void *);
extern s32 func_003A26F0();
extern void func_003ABE30(void *, s32, void *, s32);
extern void func_0011F0A0(s32);
extern s32 func_003A2750(s32);
extern void func_003ABD38(void *);
extern void func_003AEE38(void *, void *, void *);
extern s32 D_001D5C78;
extern u8 D_00160C40[];
typedef struct { u8 b[8]; } V8_3A9B10;
extern u8 D_001D8790[];
extern u8 D_001D8770[];
extern void func_11A264();
extern void func_121760();
extern void func_11F0A0();
/* localdecomp:start func_003AF0B8 */
/* Constructs the GUI memory map in the buffer at `gui`: constructs the pool and widgets, loads
   the 3D widget archive, parses it and initializes the GUI. Returns `gui`. */
void *func_003AF0B8(u8 *gui, s32 log_value) {
    s32 i;
    s32 *p;
    s32 z;
    V8_3A9B10 v;
    u32 j;
    s32 arena_offset;
    u8 *toc;

    p = (s32 *)(gui + 4);
    for (i = 0x707; i != -1; i--) {
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        p += 4;
    }
    func_003ABE28(gui + 0x1FC90);
    func_003AED10(gui + 0x1FCA8);
    func_121760(D_001D8770, log_value);
    arena_offset = 0x24F10;
    D_001D5C78 = (s32)gui;
    *(s32 *)gui = ((s32)gui + arena_offset + 3) & ~3;
    *(s32 *)(gui + 0x24DC8) = arena_offset;
    toc = D_00160C40;
    func_003A26F0(gui + 0x7090, *(s32 *)(toc + 0x61C8) + *(s32 *)(toc + 0x4954), *(s32 *)(toc + 0x61CC));
    ((void (*)(void *, u32, s32, s32))func_003ABE30)(gui + 0x1FC90, 0x10, (s32)(gui + 4), 0x7080);
    *(s32 *)(gui + 0x24DCC) = 0;
    *(s32 *)(gui + 0x24DD0) = 0;
    *(s32 *)(gui + 0x24DD4) = 0;
    *(s32 *)(gui + 0x24DD8) = 0;
    *(s32 *)(gui + 0x24DE4) = 0;
    *(s32 *)(gui + 0x24DE8) = 0;
    *(s32 *)(gui + 0x24DEC) = 0;
    func_11A264(gui + 0x24DF0, 0, 0x20);
    func_11A264(gui + 0x24E10, 0, 0x100);
    func_11F0A0(0);
    z = 0;
    do {
        v = *(V8_3A9B10 *)D_001D8790;
    } while (z);
    j = 0;
    do { j++; } while (j < 8);
    func_003A2750(1);
    func_003ABD38(gui + 0x7090);
    func_003AEE38(gui + 0x1FCA8, gui, gui + 0x1FC90);
    return gui;
}
/* localdecomp:end func_003AF0B8 */

LINKER_REMNANT("asm/remnants", func_003AF290);
