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
extern void func_L01_003B41E0(void *a0, s32 *a1);
extern void func_L01_003B4240(u8 *, u8 *);
extern s32 D_L01_001DE638;
extern s32 D_L01_001DE63C;
extern s32 D_L01_001DE640;
extern s32 D_L01_001DE644;
extern s32 D_L01_001DE648;

/* localdecomp:start func_L01_003B41E0 */
extern u8 *D_L01_001E001C_003B41E0[];
extern void func_L01_003B31B8(void *a0, u8 *a1);
extern void func_L01_003B3098(u8 *m);
extern void func_L01_003B54C0(Moby_003B3CC0 *m, s32 value);

/* Advances after a successful round: ends it, then starts the next round, or, if the next moby
   is the class 0x19E4 end moby, reports success to it. */
void func_L01_003B41E0(void *moby, s32 *vars) {
    u8 *next_round = D_L01_001E001C_003B41E0[0] + (*vars << 8);
    func_L01_003B31B8(moby, next_round);
    if (*(s16 *)(next_round + 0xAA) == 0x19E4) {
        func_L01_003B54C0((Moby_003B3CC0 *)next_round, 1);
    } else {
        func_L01_003B3098(next_round);
    }
}
/* localdecomp:end func_L01_003B41E0 */

/* localdecomp:start func_L01_003B4240 */
extern u8 *D_L01_001E001C_003B4240;
__asm__(".extern D_L01_001E001C_003B4240, 16");
extern void func_L01_003B31B8(void *a0, u8 *a1);
extern void func_L01_003B54C0(Moby_003B3CC0 *m, s32 value);

/* Fails the challenge: ends the current round, follows the chain to the class 0x19E4 end moby
   and reports failure to it. */
void func_L01_003B4240(u8 *moby, u8 *vars) {
    u8 *link;
    func_L01_003B31B8(moby, 0);
    link = D_L01_001E001C_003B4240 + (*(s32 *)vars << 8);
    while (*(s16 *)(link + 170) != 6628) {
        link = D_L01_001E001C_003B4240 + (**(s32 **)(link + 104) << 8);
    }
    func_L01_003B54C0((Moby_003B3CC0 *)link, 0);
}
/* localdecomp:end func_L01_003B4240 */

LINKER_REMNANT("asm/levels", func_L01_003B42C0);

/* localdecomp:start func_L01_003B42C8 */
extern s32 D_L01_001DFB40[];
extern s32 D_L01_001DE638;
extern s32 D_L01_001DE63C;
extern s32 D_L01_001DE640;
extern s32 D_L01_001DE644;
extern s32 D_L01_001DE648;
/* Queues a challenge message (text and three arguments) and stamps it with the current frame. */
void func_L01_003B42C8(s32 text_id, s32 amount, s32 item, s32 extra_phrase) {
    D_L01_001DE638 = text_id;
    D_L01_001DE63C = amount;
    D_L01_001DE640 = item;
    D_L01_001DE644 = extra_phrase;
    D_L01_001DE648 = D_L01_001DFB40[0];
}
/* localdecomp:end func_L01_003B42C8 */
