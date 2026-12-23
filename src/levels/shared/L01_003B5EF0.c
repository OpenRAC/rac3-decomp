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

/* localdecomp:start func_L01_003B5EF0 */
/* Returns the spawner's kill count. */
s32 func_L01_003B5EF0(u8 *self) {
    return *(s32 *)(*(u8 **)(self + 0x68) + 0xC4);
}
/* localdecomp:end func_L01_003B5EF0 */

/* localdecomp:start func_L01_003B5F00 */
/* Returns the spawner's flag at +0x44: non-zero when its objective is marking its mobys rather
   than killing them. */
s32 func_L01_003B5F00(u8 *self) {
    return *(s32 *)(*(u8 **)(self + 0x68) + 0x44);
}
/* localdecomp:end func_L01_003B5F00 */

/* localdecomp:start func_L01_003B5F10 */
/* Returns 1 for a marking spawner (+0x44) that also has +0x48 set, which makes its marks count
   toward failing the mission. */
s32 func_L01_003B5F10(u8 *self) {
    u8 *spawner = *(u8 **)(self + 104);
    s32 result = 0;
    if (*(s32 *)(spawner + 68) != 0) {
        result = *(s32 *)(spawner + 72) != 0;
    }
    return result;
}
/* localdecomp:end func_L01_003B5F10 */

/* localdecomp:start func_L01_003B5F30 */
/* Returns 1 when every living spawned moby is marked. Returns 0 before anything has spawned. */
int func_L01_003B5F30(char *self) {
    char *spawner = *(char **)(self + 104);
    int spawned = *(int *)(spawner + 192);
    if (spawned == 0) {
        return 0;
    }
    return *(int *)(spawner + 76) == spawned - *(int *)(spawner + 196);
}
/* localdecomp:end func_L01_003B5F30 */

/* localdecomp:start func_L01_003B5F60 */
typedef struct {
    u8 pad0[0x4C];
    s32 x4C;
    u8 pad50[0x70];
    s32 xC0;
    s32 xC4;
} V_003B5F60;
typedef struct {
    u8 pad0[0x68];
    V_003B5F60 *v;
} M_003B5F60;

/* Returns the fraction of the living spawned mobys that are marked. */
f32 func_L01_003B5F60(M_003B5F60 *self) {
    V_003B5F60 *spawner = self->v;
    s32 marked = spawner->x4C;
    s32 alive;
    if (marked == 0) return 0.0f;
    alive = spawner->xC0 - spawner->xC4;
    if (marked == alive) return 1.0f;
    return (f32)marked / (f32)alive;
}
/* localdecomp:end func_L01_003B5F60 */

/* localdecomp:start func_L01_003B5FC8 */
/* Returns the number of marked spawned mobys. */
s32 func_L01_003B5FC8(u8 *self) {
    return *(s32 *)(*(u8 **)(self + 0x68) + 0x4C);
}
/* localdecomp:end func_L01_003B5FC8 */
