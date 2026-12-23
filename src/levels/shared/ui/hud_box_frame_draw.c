#include "common.h"

/* localdecomp:start func_L01_00435FC8 */
extern u8 D_001426E0[];

/* Returns nonzero if flag `flag` of the bit array at D_001426E0+0xC3 is set. */
s32 func_L01_00435FC8(s32 flag) {
    return D_001426E0[(flag >> 3) + 195] & (1 << (flag & 7));
}
/* localdecomp:end func_L01_00435FC8 */

/* localdecomp:start func_L01_00435FF0 */
extern unsigned char D_001426E0[];
/* Sets flag `flag` in the bit array at D_001426E0+0xC3. */
void func_L01_00435FF0(int flag) {
    D_001426E0[(flag >> 3) + 195] |= 1 << (flag & 7);
}
/* localdecomp:end func_L01_00435FF0 */

/* localdecomp:start func_L01_00436020 */
extern void func_003AC638(char *, unsigned int, unsigned int, float, float, float, float);
extern s32 D_L01_001D67C8;

/* If the object at D_L01_001D67C8 (probably the HUD) exists, passes the two words and the four
   edges to func_003AC638 on its panel at +0x1FCA8. Callers give a color as the second word and a
   box's edges. */
void func_L01_00436020(s32 first, s32 color, float top, float bottom, float left, float right) {
    s32 first_arg;
    s32 color_arg;
    first_arg = first;
    color_arg = color;
    if (D_L01_001D67C8 != 0) {
        func_003AC638((char *)(D_L01_001D67C8 + 0x1FCA8), first_arg, color_arg, top, bottom, left, right);
    }
}
/* localdecomp:end func_L01_00436020 */

LINKER_REMNANT("asm/levels", func_L01_00436068);

/* localdecomp:start func_L01_00436070 */
extern s32 D_L01_001D67C8;
typedef struct { s32 a; s32 b; } GePair;
typedef struct { u8 pad[0x24E10]; GePair e[3]; } GeBig;
/* Stores a pair of callbacks in slot i (0 to 2) of the object at D_L01_001D67C8. Returns 1 on
   success, 0 if the object is missing or the slot is out of range. */
s32 func_L01_00436070(s32 first, s32 second, u32 slot) {
    GeBig *hud = (GeBig *)D_L01_001D67C8;
    if (hud != 0 && slot < 3) {
        hud->e[slot].a = first;
        hud->e[slot].b = second;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00436070 */

/* localdecomp:start func_L01_004360B8 */
extern s32 D_L01_001D67C8;
__asm__(".extern D_L01_001D67C8, 4");

typedef struct { s32 a; s32 b; } P8;
typedef struct { u8 pad[0x24E10]; P8 arr[3]; } Big;

/* Clears callback pair slot i (0 to 2) of the object at D_L01_001D67C8. */
void func_L01_004360B8(u32 slot) {
    if (slot < 3) {
        Big *hud = (Big *)D_L01_001D67C8;
        hud->arr[slot].a = 0;
        hud->arr[slot].b = 0;
    }
}
/* localdecomp:end func_L01_004360B8 */

LINKER_REMNANT("asm/levels", func_L01_004360E8);
