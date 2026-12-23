#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0038E530(s32);
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 38E1F8.c's earlier functions (tools/port_from_us.py) */
typedef struct { s16 x; s16 y; } P_3896E8;
typedef struct {
    u8 n0; u8 n1; u8 p2[0x2E];
    u8 k30[0x10];
    u8 k40[0x10];
    P_3896E8 pt[0x10];
    s32 o90[0x10];
    s32 oD0[0x10];
} T_3896E8;
extern T_3896E8 *D_001D55D0_0038E2B0[2];
extern s32 D_001D9BC8_0038E2B0;
extern s32 D_001D5B34;
extern u8 *D_001D5B38;
extern u8 *D_001D5B3C;
extern s32 D_001D5B30;
extern s32 D_001D55E8;
extern s32 D_0031CFD0_0038E2B0[][16];
extern s32 D_0031CF50_0038E2B0[][16];
extern s32 func_0038A028(s32 a, s32 b);
extern s32 func_00389EF0(s32, s32, s32, s32);

/* localdecomp:start func_0038E488 */
/* Reads the glyph code at text[pos] into *code. A byte with the top bit set starts a two-byte
   code (offset by 0x7F); returns 1 in that case, else 0, so the caller can skip the extra byte. */
s32 func_0038E488(u8 *text, s32 pos, s32 *code) {
    u8 *bytes = text + pos;
    s32 extra_bytes = 0;
    s32 first_byte = bytes[0];
    *code = first_byte;
    if (first_byte & 0x80) {
        extra_bytes = 1;
        *code = (((first_byte & 0x7F) << 8) | bytes[1]) + 0x7F;
    }
    return extra_bytes;
}
/* localdecomp:end func_0038E488 */

extern u8 D_00144440[];
extern u8 D_00143E40[];
extern u8 D_0014A840[];
extern u8 D_0014A240[];
extern void func_0038E1F8(s32, void *, void *);
/* localdecomp:start func_0038E4C8 */
/* Registers both fonts and selects font 0. */
void func_0038E4C8(void) {
    func_0038E1F8(0, D_00144440, D_00143E40);
    func_0038E1F8(1, D_0014A840, D_0014A240);
    func_0038E530(0);
}
/* localdecomp:end func_0038E4C8 */
