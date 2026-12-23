#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00435FC8 */
extern u8 story_flags[];

/* Returns nonzero if flag `flag` of the bit array at `story_flags`+0xC3 is set. */
s32 shop_owned_flag_test(s32 flag) {
    return story_flags[(flag >> 3) + 195] & (1 << (flag & 7));
}
/* localdecomp:end func_L01_00435FC8 */

/* localdecomp:start func_L01_00435FF0 */
extern unsigned char story_flags[];
/* Sets flag `flag` in the bit array at `story_flags`+0xC3. */
void shop_owned_flag_set(int flag) {
    story_flags[(flag >> 3) + 195] |= 1 << (flag & 7);
}
/* localdecomp:end func_L01_00435FF0 */

/* localdecomp:start func_L01_00436020 */
extern void draw_box_frame(char *, unsigned int, unsigned int, float, float, float, float);
extern s32 hud_object;

/* If the object at `hud_object` (probably the HUD) exists, passes the two words and the four
   edges to `draw_box_frame` on its panel at +0x1FCA8. Callers give a color as the second word and a
   box's edges. */
void hud_box_frame_draw(s32 first, s32 color, float top, float bottom, float left, float right) {
    s32 first_arg;
    s32 color_arg;
    first_arg = first;
    color_arg = color;
    if (hud_object != 0) {
        draw_box_frame((char *)(hud_object + 0x1FCA8), first_arg, color_arg, top, bottom, left, right);
    }
}
/* localdecomp:end func_L01_00436020 */

LINKER_REMNANT("asm/levels", func_L01_00436068);

/* localdecomp:start func_L01_00436070 */
extern s32 hud_object;
typedef struct { s32 a; s32 b; } GePair;
typedef struct { u8 pad[0x24E10]; GePair e[3]; } GeBig;
/* Stores a pair of callbacks in slot i (0 to 2) of the object at `hud_object`. Returns 1 on
   success, 0 if the object is missing or the slot is out of range. */
s32 hud_callback_pair_set(s32 first, s32 second, u32 slot) {
    GeBig *hud = (GeBig *)hud_object;
    if (hud != 0 && slot < 3) {
        hud->e[slot].a = first;
        hud->e[slot].b = second;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00436070 */

/* localdecomp:start func_L01_004360B8 */
extern s32 hud_object;
__asm__(".extern D_L01_001D67C8, 4");

typedef struct { s32 a; s32 b; } P8;
typedef struct { u8 pad[0x24E10]; P8 arr[3]; } Big;

/* Clears callback pair slot i (0 to 2) of the object at `hud_object`. */
void hud_callback_pair_clear(u32 slot) {
    if (slot < 3) {
        Big *hud = (Big *)hud_object;
        hud->arr[slot].a = 0;
        hud->arr[slot].b = 0;
    }
}
/* localdecomp:end func_L01_004360B8 */

LINKER_REMNANT("asm/levels", func_L01_004360E8);
