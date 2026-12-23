#include "common.h"

typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_E;
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_3E6108;
typedef struct { u8 b[16]; } V16_003E6F50;

/* localdecomp:start func_L01_0051C2A0 */
extern s32 func_L01_0051C2A0(u8 *p, s32 a, s32 b);
extern void func_003EDAD0(void *, s32, s32);
extern s32 D_L01_001DC180_0051C2A0;

/* Sets or clears mask bits in the element's flags word (+0xC) if it is an element of type
   D_L01_001DC180. Returns 1 then, else 0. */
s32 func_L01_0051C2A0(u8 *element, s32 mask, s32 set) {
    if ((*(VT_E **)(element + 8))->isA(element, D_L01_001DC180_0051C2A0)) {
        func_003EDAD0(element, mask, set != 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051C2A0 */

/* localdecomp:start func_L01_0051C308 */
extern s32 func_L01_0051C308(u8 *p, s32 a, u8 *out);
extern s32 func_003EDAF8();
extern s32 D_L01_001DC180_0051C308;

/* Writes to is_set whether any of the mask bits are set in the element's flags word (+0xC) if it
   is an element of type D_L01_001DC180. Returns 1 then, else 0. */
s32 func_L01_0051C308(u8 *element, s32 mask, u8 *is_set) {
    if ((*(VT_E **)(element + 8))->isA(element, D_L01_001DC180_0051C308)) {
        *is_set = func_003EDAF8(element, mask);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051C308 */

/* localdecomp:start func_L01_0051C370 */
extern s32 func_L01_0051C370(u8 *p, s32 a, s32 b);
extern void func_003EDB08_0051C370();
extern s32 D_L01_001DC180_0051C370;

/* Sets the element's horizontal and vertical alignment (two 2-bit fields of its flags) if it is
   an element of type D_L01_001DC180. Returns 1 then, else 0. */
s32 func_L01_0051C370(u8 *element, s32 align_x, s32 align_y) {
    if ((*(VT_E **)(element + 8))->isA(element, D_L01_001DC180_0051C370)) {
        func_003EDB08_0051C370(element, align_x, align_y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051C370 */

/* localdecomp:start func_L01_0051C3D8 */
extern s32 func_L01_0051C3D8(u8 *p, s32 a, s32 b);
extern void func_003EDB40_0051C3D8();
extern s32 D_L01_001DC180_0051C3D8;

/* Reads the element's horizontal and vertical alignment into the two outputs if it is an element
   of type D_L01_001DC180. Returns 1 then, else 0. */
s32 func_L01_0051C3D8(u8 *element, s32 align_x_out, s32 align_y_out) {
    if ((*(VT_E **)(element + 8))->isA(element, D_L01_001DC180_0051C3D8)) {
        func_003EDB40_0051C3D8(element, align_x_out, align_y_out);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051C3D8 */
