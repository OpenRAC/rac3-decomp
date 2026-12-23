#include "common.h"

/* localdecomp:start func_L28_003098F0 */
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 16");
extern s16 D_001426A2[];
extern s32 D_001426A4[];
/* Returns how many of the level's collectible the player is carrying: the sewer crystals on
   level 28, a second count on level 19, 0 elsewhere. */
s32 func_L28_003098F0(void) {
    if (D_001D545C == 0x1C) return D_001426A2[0];
    if (D_001D545C == 0x13) return D_001426A4[0];
    return 0;
}
/* localdecomp:end func_L28_003098F0 */

/* localdecomp:start func_L28_00309928 */
__asm__(".extern D_001D545C, 16");
extern s32 D_001D545C;

/* from rac2-decomp's func_L08_003DB4E8 */
/* Returns the frame of the collectible counter's HUD icon for the current level: 2 on level 19,
   otherwise 1. */
s32 func_L28_00309928(void)
{
    s32 level = D_001D545C;
    s32 frame = 1;
    if (level == 8)
        return 1;
    if (level == 0x13)
        frame = 2;
    return frame;
}
/* localdecomp:end func_L28_00309928 */

/* localdecomp:start func_L28_00309958 */
extern s32 func_L28_00309928(void);
typedef struct {
    u8 b[16];
} V16_309958;

__asm__(".extern D_L28_001DC560, 4");
__asm__(".extern D_L28_001DC544, 4");
__asm__(".extern D_L28_001DC564, 4");
__asm__(".extern D_L28_001DC568, 4");
__asm__(".extern D_L28_001DC56C, 4");
__asm__(".extern D_L28_001DC540, 4");
__asm__(".extern D_L28_001DC538, 4");
__asm__(".extern D_L28_001DC554, 4");
__asm__(".extern D_L28_001DC558, 4");
extern u8 *D_L28_001DC560;
extern f32 D_L28_001DC544;
extern s32 D_L28_001DC564;
extern s32 D_L28_001DC568;
extern f32 D_L28_001DC56C;
extern f32 D_L28_001DC540;
extern f32 D_L28_001DC538;
extern s32 D_L28_001DC554;
extern s32 D_L28_001DC558;
extern u8 *D_L28_001D67C8;
extern s32 D_001D4BC4;
extern f32 D_L28_001DFE24;
extern s32 D_L28_001DFE20;
extern V16_309958 D_L28_001DC570[];
extern char D_L28_001DC580[];
extern void func_L01_004C5DC8(void);
extern s32 func_L24_00402798(void);
extern void func_L24_00402808(void);
extern int func_L24_004027C8(void);
extern void *func_003ABDD8(void *, s32);
extern void func_003AA320(void *, s32, f32, f32, f32, f32, f32);
extern s32 func_00396968(s32, s32);
extern void func_00396E50(s32, s32, s32, s32, s32, void *);
extern s32 func_0011B2E8(char *, char *, ...);
extern s32 func_0011B868(char *);
extern s32 func_L01_00412858(s32, s32, unsigned long, char *, s32);

static __inline__ s32 func_L28_00309958_scr(f32 v, f32 off) {
    return v * D_L28_001DFE24 + 0.5f + (D_L28_001DFE20 == 1 ? off : 0.0f);
}

/* HUD draw callback for the collectible counter: grows the icon in, then draws it with the
   number held (pvars +0) beside it. Returns 0. */
s32 func_L28_00309958(void) {
    V16_309958 colors;
    char text[16];
    u8 *pvars;
    f32 icon_size;
    f32 inset;
    f32 y;
    s32 texture;
    s32 size;
    void *model;

    pvars = *(u8 **)(D_L28_001DC560 + 0x68);
    func_L01_004C5DC8();
    icon_size = 32.0f;
    *(f32 *)(pvars + 4) += D_L28_001DC544 * 1.2f;
    if (1.0f < *(f32 *)(pvars + 4)) {
        *(f32 *)(pvars + 4) = 1.0f;
    }
    if (D_L28_001D67C8 != 0) {
        func_L24_00402798();
        func_L24_00402808();
        model = func_003ABDD8(D_L28_001D67C8 + 0x7090, 0x77);
        func_003AA320(model, 0x411465B7, D_L28_001DC564, func_L28_00309958_scr(D_L28_001DC568, 0.0f), 1.0f, 1.0f, D_L28_001DC56C);
        model = func_003ABDD8(D_L28_001D67C8 + 0x7090, 0x76);
        func_003AA320(model, 0x462299DE, D_L28_001DC564, func_L28_00309958_scr(D_L28_001DC568, 0.0f), 1.0f, 1.0f, D_L28_001DC56C);
        func_L24_004027C8();
    }
    inset = icon_size * (1.0f - *(f32 *)(pvars + 4)) * 0.5f;
    y = D_001D4BC4 - func_L28_00309958_scr(D_L28_001DC540, 0.0f);
    colors = D_L28_001DC570[0];
    texture = func_00396968(0xEAA2, func_L28_00309928());
    size = icon_size * *(f32 *)(pvars + 4);
    func_00396E50(texture, D_L28_001DC538 + inset, y, size, func_L28_00309958_scr(size, 0.0f), &colors);
    func_0011B2E8(text, D_L28_001DC580, *(s32 *)pvars);
    func_L01_00412858(D_L28_001DC538 + D_L28_001DC554, (s32)y + func_L28_00309958_scr(D_L28_001DC558, 4.0f),
                      0x80F0F0F0, text, func_0011B868(text));
    return 0;
}
/* localdecomp:end func_L28_00309958 */

/* localdecomp:start func_L28_00309CE8 */
/* Ps2EeAs uses $gp for these only if it knows they are small before the first use;
   D_L28_001DE840 stays unknown, so its delay-slot copy is the only $gp read of it. */
__asm__(".extern D_L28_001DC560, 4");
__asm__(".extern D_L28_001D6694, 4");
typedef int u128_00309CE8 __attribute__((mode(TI)));
extern u128_00309CE8 D_001A4C60;
extern u8 *D_L28_001DC560;
extern s32 D_L28_001DE840;
extern s32 D_L28_001D6694;
extern s32 func_L28_00309958(void);
extern s32 func_L24_0041CE48(s32 a, void *b, s32 c);

/* from rac2-decomp's func_L08_003DB8E8 */
/* Update of the moby that shows the collectible counter: moves the displayed number one step
   towards the real count every 10 frames, and keeps the draw callback registered while the count
   is above 0 and the game mode is not 2. */
void func_L28_00309CE8(u8 *moby) {
    s32 *pvars = *(s32 **)(moby + 0x68);
    s32 held;
    s32 displayed;

    *(u128_00309CE8 *)(moby + 0x10) = D_001A4C60;
    held = func_L28_003098F0();
    if (moby[0x20] == 0) {
        moby[0x20] = 1;
        pvars[0] = held;
        pvars[1] = 0;
        moby[0x30] = 0xFF;
        D_L28_001DC560 = moby;
    }
    if (D_L28_001DE840 % 10 == 0) {
        displayed = pvars[0];
        if (displayed < held) {
            pvars[1] = 0;
            pvars[0] = displayed + 1;
        } else if (held < displayed) {
            pvars[0] = displayed - 1;
        }
    }
    if (held > 0 && D_L28_001D6694 != 2 && (moby[0x20] == 1 || moby[0x20] == 2)) {
        moby[0x20] = 2;
        func_L24_0041CE48(0, func_L28_00309958, 2);
        return;
    }
    if ((held <= 0 || D_L28_001D6694 == 2) && moby[0x20] == 2) {
        func_L24_0041CE48(0, 0, 2);
        moby[0x20] = 1;
    }
}
/* localdecomp:end func_L28_00309CE8 */
