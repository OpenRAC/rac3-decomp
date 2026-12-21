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

/* localdecomp:start func_L39_00680B18 */
/*
 * Class method of the choice row class (vtable D_L39_0047B8A0; label, separator and option text
 * elements at +0x1470, +0x1474 and +0x1478): creates the three elements that are missing. Each
 * takes the next id of the current slot (func_L39_0067F1B0), is created (func_003E5360),
 * attached to the slot's container D_L39_0024736C and anchored (1, 3); the separator gets the
 * text D_L39_00247388.
 */
s32 func_003E5360(s32);
s32 func_003E8630(s32, s32);
s32 func_L39_0067F1B0(void);
s32 func_L01_00516C78(s32, s32, s32);
s32 func_L01_00516FD8(s32, void *);
extern s32 D_L39_0024736C __attribute__((section(".data")));
extern u8 D_L39_00247388[];

void func_L39_00680B18(void *self) {
    s32 element;

    if (*(s32 *)((u8 *)self + 0x1470) == -1) {
        element = func_L39_0067F1B0();
        *(s32 *)((u8 *)self + 0x1470) = element;
        func_003E5360(element);
        func_003E8630(D_L39_0024736C, *(s32 *)((u8 *)self + 0x1470));
        func_L01_00516C78(*(s32 *)((u8 *)self + 0x1470), 1, 3);
    }
    if (*(s32 *)((u8 *)self + 0x1474) == -1) {
        element = func_L39_0067F1B0();
        *(s32 *)((u8 *)self + 0x1474) = element;
        func_003E5360(element);
        func_L01_00516FD8(*(s32 *)((u8 *)self + 0x1474), D_L39_00247388);
        func_003E8630(D_L39_0024736C, *(s32 *)((u8 *)self + 0x1474));
        func_L01_00516C78(*(s32 *)((u8 *)self + 0x1474), 1, 3);
    }
    if (*(s32 *)((u8 *)self + 0x1478) == -1) {
        element = func_L39_0067F1B0();
        *(s32 *)((u8 *)self + 0x1478) = element;
        func_003E5360(element);
        func_003E8630(D_L39_0024736C, *(s32 *)((u8 *)self + 0x1478));
        func_L01_00516C78(*(s32 *)((u8 *)self + 0x1478), 1, 3);
    }
}
/* localdecomp:end func_L39_00680B18 */
