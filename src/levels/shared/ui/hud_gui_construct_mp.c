#include "common.h"

/* localdecomp:start func_L39_00606D28 */
extern u8 *func_L01_004CCD08_00606D28(u8 *);
extern u8 *func_003AD608(u8 *);
extern void func_003ABF70(u8 *);

/* from the boot code's func_003AF0C8 (same shape, other callees) */
/* Constructor of the multiplayer in-game GUI: four sets of 26 bar widgets, one more bar, four
   weapon panels and five message boxes. Returns the object. */
u8 *func_L39_00606D28(u8 *hud) {
    u8 *item; u8 *bar_set; s32 i, j, k;
    bar_set = hud;
    for (j = 3; j != -1; j--) {
        item = bar_set;
        for (k = 25; k != -1; k--) { func_L01_004CCD08_00606D28(item); item += 0x3C; }
        bar_set += 0x618;
    }
    func_L01_004CCD08_00606D28(hud + 0x1860);
    item = hud + 0x18A0;
    for (i = 3; i != -1; i--) { func_003AD608(item); item += 0xB50; }
    item = hud + 0x45E0;
    for (i = 3; i != -1; i--) { func_003ABF70(item); item += 0x230; }
    func_003ABF70(hud + 0x4EA0);
    return hud;
}
/* localdecomp:end func_L39_00606D28 */

/* localdecomp:start func_L39_00606E40 */
extern s32 func_003ABDD8(u8 *, s32);
extern void func_003AB4A0(void *, s32, s32, s32, s32);
extern void func_003ABD18(void *, s32);
extern void func_003ABBE0(void *, s32);
extern void func_003ABBE8(void *, s32);
extern void func_003AB530(void *, s32, s32);
extern void func_003AB548(void *, s32, s32);
extern void func_L01_004CD640(void *, s32);
extern void func_L01_004CD620(void *, s32);
extern void func_L39_006044E0(void *, s32, s32);
extern void func_L39_006023D8(void *, s32);
extern u8 *D_L39_00242A50;
__asm__(".extern D_L39_00242A50, 16");
extern s32 D_L39_002412DC;
__asm__(".extern D_L39_002412DC, 16");
extern s32 D_L39_002456C8[];

typedef struct { u8 pad[0x50D0]; s32 a[4]; s32 b[4]; } S_00606E40;
/* Initializes the multiplayer GUI: looks up the two box frame models for each of four players
   and, except on level 39, sets up their bar widgets, quick select menus and message boxes.
   Stores the pool at +0x189C. */
void func_L39_00606E40(u8 *hud, s32 gui, s32 pool) {
    S_00606E40 *models = (S_00606E40 *)hud;
    s32 player, j;
    u32 k;
    u8 *bar;

    for (player = 0; player < 4; player++) {
        models->a[player] = func_003ABDD8(D_L39_00242A50 + 0x7090, 0xC);
        models->b[player] = func_003ABDD8(D_L39_00242A50 + 0x7090, 0xD);
    }
    if (D_L39_002412DC != 39) {
        for (j = 0; j < 4; j++) {
            bar = hud + j * 0x618;
            for (k = 0; k < 26; k++) {
                func_003AB4A0(bar, 0x16, 1, (s32)D_L39_002456C8, pool);
                func_003ABD18(bar, 5);
                func_003ABBE0(bar, 100);
                func_003ABBE8(bar, 0);
                func_003AB530(bar, 0x706EC8FF, 0x706EC8FF);
                func_003AB548(bar, 0x80808080, 0x80808080);
                ((void (*)(void *, u32))func_L01_004CD640)(bar, 0x80000000);
                func_L01_004CD620(bar, 1);
                bar += 0x3C;
            }
            func_L39_006044E0(hud + (j * 0xB50 + 0x18A0), gui, pool);
            func_L39_006023D8(hud + (j * 0x230 + 0x45E0), pool);
        }
    }
    *(s32 *)(hud + 0x189C) = pool;
}
/* localdecomp:end func_L39_00606E40 */
