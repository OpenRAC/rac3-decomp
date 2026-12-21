#include "common.h"

typedef struct S_00680198 {
    u8 pad[0x68];
    s32 f68;
    s32 f6C;
    s32 f70;
} S_00680198;

/* declared by functions of L39_0067FAE8.c, which this file was cut from */
s32 func_L01_00516C78(s32, s32, s32);
s32 func_003E5360(s32);
s32 func_003E8630(s32, s32);
s32 func_L39_0067F1B0(void);
s32 func_L01_00516FD8(s32, void *);

/* localdecomp:start func_L39_00680230 */
/*
 * Class method of the Yes/No toggle row class (vtable D_L39_0047B7B0: a label at +0x68, a
 * separator at +0x6C and the value at +0x70): creates the three elements that do not exist yet.
 * Each takes the next id of the current slot (func_L39_0067F1B0), is created (func_003E5360),
 * attached to the slot's container D_L39_0024736C and anchored (func_L01_00516C78): the label
 * with anchor 1, the separator with the text D_L39_00247388, and the value with anchor 2.
 */
s32 func_003E5360(s32);
s32 func_003E8630(s32, s32);
s32 func_L39_0067F1B0(void);
s32 func_L01_00516C78(s32, s32, s32);
s32 func_L01_00516FD8(s32, void *);
extern s32 D_L39_0024736C;
__asm__(".extern D_L39_0024736C, 16");
extern u8 D_L39_00247388[];

void func_L39_00680230(void *self) {
    s32 element;

    if (*(s32 *)((u8 *)self + 0x68) == -1) {
        element = func_L39_0067F1B0();
        *(s32 *)((u8 *)self + 0x68) = element;
        func_003E5360(element);
        func_003E8630(D_L39_0024736C, *(s32 *)((u8 *)self + 0x68));
        func_L01_00516C78(*(s32 *)((u8 *)self + 0x68), 1, 3);
    }
    if (*(s32 *)((u8 *)self + 0x6C) == -1) {
        element = func_L39_0067F1B0();
        *(s32 *)((u8 *)self + 0x6C) = element;
        func_003E5360(element);
        func_003E8630(D_L39_0024736C, *(s32 *)((u8 *)self + 0x6C));
        func_L01_00516FD8(*(s32 *)((u8 *)self + 0x6C), D_L39_00247388);
        func_L01_00516C78(*(s32 *)((u8 *)self + 0x6C), 1, 3);
    }
    if (*(s32 *)((u8 *)self + 0x70) == -1) {
        element = func_L39_0067F1B0();
        *(s32 *)((u8 *)self + 0x70) = element;
        func_003E5360(element);
        func_003E8630(D_L39_0024736C, *(s32 *)((u8 *)self + 0x70));
        func_L01_00516C78(*(s32 *)((u8 *)self + 0x70), 2, 3);
    }
}
/* localdecomp:end func_L39_00680230 */
