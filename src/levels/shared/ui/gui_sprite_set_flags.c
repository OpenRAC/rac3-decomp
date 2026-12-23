#include "common.h"

typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_E;
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_3E6108;
typedef struct { u8 b[16]; } V16_003E6F50;

/* localdecomp:start func_L01_0051BBB8 */
extern s32 func_L01_0051BBB8(u8 *p, s32 a, s32 b);
extern void func_003EDAD0(void *, s32, s32);
extern s32 D_L01_001DC1B0;

/* Sets or clears mask bits in the element's flags word (+0xC) if it is a sprite element. Returns
   1 then, else 0. */
s32 func_L01_0051BBB8(u8 *element, s32 mask, s32 set) {
    if ((*(VT_E **)(element + 8))->isA(element, D_L01_001DC1B0)) {
        func_003EDAD0(element, mask, set != 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051BBB8 */

/* localdecomp:start func_L01_0051BC20 */
extern s32 func_L01_0051BC20(u8 *p, s32 a, u8 *out);
extern s32 func_003EDAF8();
extern s32 D_L01_001DC1B0_0051BC20;

/* Writes to is_set whether any of the mask bits are set in the element's flags word (+0xC) if it
   is a sprite element. Returns 1 then, else 0. */
s32 func_L01_0051BC20(u8 *element, s32 mask, u8 *is_set) {
    if ((*(VT_E **)(element + 8))->isA(element, D_L01_001DC1B0_0051BC20)) {
        *is_set = func_003EDAF8(element, mask);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051BC20 */

/* localdecomp:start func_L01_0051BC88 */
extern s32 func_L01_0051BC88(u8 *p, s32 a, s32 b);
extern void func_003EDB08_0051BC88();
extern s32 D_L01_001DC1B0_0051BC88;

/* Sets the element's horizontal and vertical alignment (two 2-bit fields of its flags) if it is
   a sprite element. Returns 1 then, else 0. */
s32 func_L01_0051BC88(u8 *element, s32 align_x, s32 align_y) {
    if ((*(VT_E **)(element + 8))->isA(element, D_L01_001DC1B0_0051BC88)) {
        func_003EDB08_0051BC88(element, align_x, align_y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051BC88 */

/* localdecomp:start func_L01_0051BCF0 */
extern s32 func_L01_0051BCF0(u8 *p, s32 a, s32 b);
extern void func_003EDB40_0051BCF0();
extern s32 D_L01_001DC1B0_0051BCF0;

/* Reads the element's horizontal and vertical alignment into the two outputs if it is a sprite
   element. Returns 1 then, else 0. */
s32 func_L01_0051BCF0(u8 *element, s32 align_x_out, s32 align_y_out) {
    if ((*(VT_E **)(element + 8))->isA(element, D_L01_001DC1B0_0051BCF0)) {
        func_003EDB40_0051BCF0(element, align_x_out, align_y_out);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051BCF0 */
