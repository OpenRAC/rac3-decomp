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
extern void func_L01_004450F0(s32, s32, s32);
extern void func_L01_003B78F8(u8 *a0, u8 *s, s32 a2, f32 t);
extern Fn_003B52B0 *func_L01_00326D98(void);

/* localdecomp:start func_L01_003B78F8 */
extern s32 func_L01_003B71B0(u8 *a0, u8 *a1);
extern void func_L01_003B6B68(u8 *a0, u8 *a1, s32 a2, s32 a3, s32 a4);
extern void func_L01_003B6EB8(u8 *a0, u8 *a1, s32 a2);
extern void func_L01_003B7290_003B78F8(u8 *a0, u8 *a1, s32 a2);
extern void func_L01_003B7568(u8 *a0, u8 *a1, s32 a2);
extern u8 *D_L01_001E001C_003B78F8[];

/* Spawns a wave of count enemies the way the spawner is set up: through its carrier, as saucers,
   as class 0x1AB4, or directly. first_set_share is the share for the first spawn point set. */
void func_L01_003B78F8(u8 *self, u8 *spawner, s32 count, f32 first_set_share) {
    Fn_003B52B0 *iface;
    if (*(s32 *)(spawner + 0x6C) != -1) {
        if (*(s32 *)spawner == 0x194C) {
            if (func_L01_003B71B0(self, spawner) == 0) {
                *(s32 *)(spawner + 0x24) = 1;
            } else {
                *(s32 *)(spawner + 0x24) = *(s32 *)(spawner + 0x80);
            }
            return;
        }
        if (first_set_share == 1.0f && *(s32 *)(spawner + 0x70) == 0) {
            func_L01_003B6B68(self, spawner, *(s32 *)spawner, count, 1);
            return;
        }
        if (first_set_share == 0.0f && *(s32 *)(spawner + 0x74) == 0) {
            func_L01_003B6B68(self, spawner, *(s32 *)spawner, count, 1);
            return;
        }
        iface = func_L01_00326D98();
        if (((s32 (*)(u8 *))iface[2])(D_L01_001E001C_003B78F8[0] + (*(s32 *)(spawner + 0x6C) << 8)) == 0) {
            *(s32 *)(spawner + 0x24) = 1;
            return;
        }
        func_L01_003B6EB8(self, spawner, count);
        func_L01_003B7140(self, (s32 *)spawner);
        *(s32 *)(spawner + 0x24) = *(s32 *)(spawner + 0x80);
        self[0xBC] = self[0x20];
        ((void (*)(u8 *, s32, s32))func_L01_004450F0)(self, 4, -1);
    } else if (*(s32 *)spawner == 0x18AD) {
        func_L01_003B7290_003B78F8(self, spawner, count);
    } else if (*(s32 *)spawner == 0x1AB4) {
        func_L01_003B7568(self, spawner, count);
    } else {
        func_L01_003B6B68(self, spawner, *(s32 *)spawner, count, 1);
    }
}
/* localdecomp:end func_L01_003B78F8 */
