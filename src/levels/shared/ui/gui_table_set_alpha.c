#include "common.h"

typedef struct {
    s32 id;
    s32 f4;
    s32 kind;
    s32 color;
    u8 pad[32];
} Ent4BD808;

/* localdecomp:start func_L01_004C13B0 */

extern s32 func_L01_0040F598(s32, s32);
extern void func_L01_005170B8_004C13B0(s32, s32);
extern void func_L01_00516AA0(s32, s32, s32);

/* Fades a GUI element table: each entry with a nonzero type gets its color combined with `alpha`
   (0 to 128), and text elements have flag 0x40 set only while alpha is above 64. */
void func_L01_004C13B0(s32 alpha, Ent4BD808 *elements) {
    s32 i;

    for (i = 0; elements[i].id != 0; i++) {
        if (elements[i].kind != 0) {
            func_L01_005170B8_004C13B0(elements[i].id, func_L01_0040F598(elements[i].color, (alpha << 24) + 0x808080));
        }
        if (elements[i].kind == 4) {
            func_L01_00516AA0(elements[i].id, 64, alpha > 64);
        }
    }
}
/* localdecomp:end func_L01_004C13B0 */
