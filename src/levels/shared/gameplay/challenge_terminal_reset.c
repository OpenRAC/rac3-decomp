#include "common.h"

typedef struct {
    u8 pad[0x34];
    u16 h34;
    u8 pad36[0x32];
    s32 *w68;
} Moby_003B3CC0;
typedef struct {
    u8 pad0[0x10];
    s32 w10;
    u8 pad14[0x1C - 0x14];
    s32 w1C;
    u8 pad20[0x30 - 0x20];
    s32 w30;
} S_3B4CC0b;
typedef struct {
    u8 pad0[0x68];
    S_3B4CC0b *p68;
} S_3B4CC0;
typedef int u128_3B5048 __attribute__((mode(TI)));
typedef struct { u8 p0[0x10]; s32 w10; u8 p14[0x30]; u16 h44; } C_3B5048;
typedef struct { u8 p0[0x81]; u8 b81; u16 h82; } V_3B5048;
typedef struct {
    u8 p0[0x10]; u128_3B5048 pos; u8 b20; u8 b21; u8 p22[2]; C_3B5048 *w24; u8 p28[8];
    u8 b30; u8 b31; u16 h32; u16 h34; u8 p36[0x32]; V_3B5048 *w68; u8 p6C[0x13]; u8 b7F; u8 p80[0x15]; u8 b95;
    u8 p96[2]; s32 w98; u8 p9C[0x24]; u8 vC0[0x30]; u128_3B5048 vF0;
} M_3B5048;
typedef struct { f32 f0; s16 h4; } A_3B5048;
typedef struct { s16 h0; s16 h2; u8 b4; u8 b5; u8 b6; u8 p7[0x13]; u8 b1A; u8 p1B[0x1D]; s16 h38; } B_3B5048;
typedef struct { u8 p0[8]; void *w8; } E_3B5048;
typedef struct Obj_003B51A0 {
    u8 pad[0x24];
    s32 w24;
    u8 pad28[0x3C];
    void (*fn64)(struct Obj_003B51A0 *);
} Obj_003B51A0;
typedef void (*Fn_003B52B0)(u8 *, s32);

/* declared by functions of L01_003B2688.c, which this file was cut from */
extern u8 *D_L01_001E001C;
extern void func_L01_004450F0(s32, s32, s32);

/* localdecomp:start func_L01_003B28D0 */
extern void func_L01_004450F0(s32, s32, s32);
/* Puts the moby into state 10. */
void func_L01_003B28D0(s32 moby) {
    func_L01_004450F0(moby, 10, -1);
}
/* localdecomp:end func_L01_003B28D0 */

/* localdecomp:start func_L01_003B28F0 */
/* Returns 1 if the moby is in state 10. */
s32 func_L01_003B28F0(u8 *moby) {
    return moby[32] == 10;
}
/* localdecomp:end func_L01_003B28F0 */

/* localdecomp:start func_L01_003B2900 */
extern void func_L01_004450F0(s32, s32, s32);
/* Resets a terminal: clears its challenge start frame and enters state 1. */
void func_L01_003B2900(u8 *moby) {
    *(s32 *)(*(u8 **)(moby + 104) + 96) = 0;
    ((void (*)(u8 *, s32, s32))func_L01_004450F0)(moby, 1, -1);
}
/* localdecomp:end func_L01_003B2900 */

/* localdecomp:start func_L01_003B2928 */
extern u8 *D_L01_001E001C;
extern void func_L01_003B3368(u8 *a0);
extern u8 *func_L01_003B3430(u8 *a0);

/* Walks the terminal's chain of rounds up to the class 0x19E4 end moby and runs
   func_L01_003B3368 on each. */
void func_L01_003B2928(u8 *terminal) {
    s32 first_round = *(s32 *)(*(u8 **)(terminal + 104) + 24);
    u8 *round;

    if (first_round != -1) {
        round = D_L01_001E001C + first_round * 256;
        while (round != 0 && *(s16 *)(round + 170) != 6628) {
            func_L01_003B3368(round);
            round = func_L01_003B3430(round);
        }
    }
}
/* localdecomp:end func_L01_003B2928 */

/* localdecomp:start func_L01_003B29A8 */
extern u8 *D_L01_001E0100[];
extern void func_L01_004F50C8(u8 *, u8 *, s32, s32);
extern void func_L01_003EE650(s32);

/* Teleports the hero to the cuboid named in the terminal's pvars and, if a second number is set,
   passes it to func_L01_003EE650. */
void func_L01_003B29A8(u8 *terminal) {
    u8 *vars = *(u8 **)(terminal + 104);
    u8 *cuboid = D_L01_001E0100[0] + (*(s32 *)(vars + 16) << 7);
    func_L01_004F50C8(cuboid + 48, cuboid + 112, 0, 1);
    if (*(s32 *)(vars + 20) != -1) {
        func_L01_003EE650(*(s32 *)(vars + 20));
    }
}
/* localdecomp:end func_L01_003B29A8 */

/* localdecomp:start func_L01_003B2A08 */
extern u8 *D_L01_001E001C_003B2A08;
__asm__(".extern D_L01_001E001C_003B2A08, 16");
extern s32 func_L01_003B3548(u8 *);

/* Sums func_L01_003B3548 over every round in the terminal's chain, up to the class 0x19E4 end
   moby. */
s32 func_L01_003B2A08(u8 *terminal) {
    s32 total = 0;
    u8 *round = D_L01_001E001C_003B2A08 + (*(s32 *)(*(u8 **)(terminal + 104) + 24) << 8);
    while (round != 0 && *(s16 *)(round + 170) != 6628) {
        s32 *round_vars = *(s32 **)(round + 104);
        total += func_L01_003B3548(round);
        round = D_L01_001E001C_003B2A08 + (*round_vars << 8);
    }
    return total;
}
/* localdecomp:end func_L01_003B2A08 */
