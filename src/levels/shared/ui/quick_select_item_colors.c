#include "common.h"

LINKER_REMNANT("asm/levels", func_L01_004CD878);

/* localdecomp:start func_L01_004CD880 */
typedef struct {
    u8 b0;
    u8 b1;
    u8 pad[238];
} Entry240;

extern u8 D_001425C0[];
extern Entry240 D_L01_002C5600[];
extern s32 D_L01_001DB358[2];
extern s32 func_L01_00418D48(s32);

/* Gives an item's quick select colors: a color chosen by its weapon level, plus two highlight
   colors that are nonzero only when its row's first byte is set and func_L01_00418D48 is
   positive for it. */
void func_L01_004CD880(s32 item, s32 *highlight_0, s32 *highlight_1, s32 *level_color) {
    *highlight_0 = 0;
    *highlight_1 = 0;
    *level_color = D_L01_001DB358[(D_L01_002C5600 + D_001425C0[item])->b1];
    if (D_L01_002C5600[D_001425C0[item]].b0 != 0) {
        if (func_L01_00418D48(item) > 0) {
            *highlight_0 = 0x706EC8FF;
            *highlight_1 = 0x706EC8FF;
        }
    }
}
/* localdecomp:end func_L01_004CD880 */
