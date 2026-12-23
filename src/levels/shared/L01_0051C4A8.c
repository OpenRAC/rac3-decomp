#include "common.h"

typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_E;
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_3E6108;
typedef struct { u8 b[16]; } V16_003E6F50;


/* localdecomp:start func_L01_0051C4A8 */
extern s32 func_L01_0051C4A8(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);

extern s32 D_L01_001DC180_0051C4A8;
extern V16_003E6F50 D_L01_001DC110;
/* Computes the element's bounds with D_L01_001DC110 as the parent rectangle and writes left,
   top, right and bottom to the four outputs if it is an element of type D_L01_001DC180. Returns
   1 then, else 0. */
s32 func_L01_0051C4A8(void *element, f32 *left_out, f32 *top_out, f32 *right_out, f32 *bottom_out) {
    V16_003E6F50 parent_rect;
    f32 rect[4];
    if ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_L01_001DC180_0051C4A8) != 0) {
        parent_rect = D_L01_001DC110;
        (*(s32 (**)(void *, void *, f32 *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x20))(element, &parent_rect, rect, 1);
        *left_out = rect[0];
        *top_out = rect[1];
        *right_out = rect[2];
        *bottom_out = rect[3];
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051C4A8 */
