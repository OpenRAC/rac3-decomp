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

extern void func_L01_004450F0(s32, s32, s32);
extern u8 *D_L01_001E001C;
extern void func_L01_003B3368(u8 *a0);
extern u8 *func_L01_003B3430(u8 *a0);
extern u8 *D_L01_001E0100[];
extern void func_L01_004F50C8(u8 *, u8 *, s32, s32);
extern void func_L01_003EE650(s32);
extern s32 func_L01_003B3548(u8 *);

/* declared by functions of L01_003B2F80.c, which this file was cut from */
extern s32 D_L01_001DE630;
extern s32 D_L01_001DE634;

/* localdecomp:start func_L01_003B3430 */
extern unsigned char *D_L01_001E001C_003B3430[];

/* Returns the next moby in the round chain, whose index is the first word of the moby's pvars. */
unsigned char *func_L01_003B3430(unsigned char *moby) {
    int *vars = *(int **)(moby + 0x68);
    return D_L01_001E001C_003B3430[0] + (*vars << 8);
}
/* localdecomp:end func_L01_003B3430 */

/* localdecomp:start func_L01_003B3450 */
extern s32 D_L01_001DE634;

/* Pushes the moby onto the tracked member list, loading its rounds-remaining count from its
   pvars. */
void func_L01_003B3450(s32 moby) {
    u8 *vars = *(u8 **)(moby + 104);
    s32 head = D_L01_001DE634;
    s32 rounds = *(s32 *)(vars + 80);
    *(s32 *)(vars + 88) = head;
    D_L01_001DE634 = moby;
    *(s32 *)(vars + 84) = rounds;
}
/* localdecomp:end func_L01_003B3450 */

/* localdecomp:start func_L01_003B3470 */
extern s32 D_L01_001DE630;
extern s32 D_L01_001DE634;
extern s32 func_L01_003B5B40(u8 *);
extern s32 func_L01_003B5B68(u8 *);

/* Returns whether the moby belongs to the running round, by group or through the tracked list,
   and passes the success-member test (fail_side 0) or the failure-member test (fail_side 1). */
s32 func_L01_003B3470(u8 *moby, s32 fail_side) {
    u8 *round = (u8 *)D_L01_001DE630;
    u8 *node;
    if (round == 0) {
        return 0;
    }
    if (moby[0x21] == *(s32 *)(*(u8 **)(round + 0x68) + 0xC)) {
        if (fail_side == 0) {
            if (func_L01_003B5B40(moby)) return 1;
        } else {
            if (func_L01_003B5B68(moby)) return 1;
        }
        return 0;
    }
    for (node = (u8 *)D_L01_001DE634; node != 0; ) {
        u8 *node_vars = *(u8 **)(node + 0x68);
        if (node == moby) {
            if (fail_side == 0) {
                if (func_L01_003B5B40(moby)) return 1;
            } else {
                if (func_L01_003B5B68(moby)) return 1;
            }
            return 0;
        }
        node = *(u8 **)(node_vars + 0x58);
    }
    return 0;
}
/* localdecomp:end func_L01_003B3470 */

/* localdecomp:start func_L01_003B3508 */
extern u8 *D_L01_001E0100_003B3508;

/* Returns the position of the cuboid named by the current round, or 0 if there is no round or no
   cuboid. */
u8 *func_L01_003B3508(void) {
    u8 *round = (u8 *)D_L01_001DE630;
    s32 cuboid;
    if (round == 0) return 0;
    cuboid = *(s32 *)(*(u8 **)(round + 0x68) + 0x20);
    if (cuboid == -1) return 0;
    return D_L01_001E0100_003B3508 + (cuboid << 7) + 0x30;
}
/* localdecomp:end func_L01_003B3508 */
