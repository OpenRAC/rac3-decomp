#include "common.h"

typedef struct S_004E56D0 {
    u8 pad0[0x1B04];
    s32 x1B04;
    u8 pad1[0x1B24 - 0x1B08];
    u8 *x1B24;
    u8 pad2[0x25C0 - 0x1B28];
    u8 *x25C0;
} S_004E56D0;

typedef struct {
    u8 pad0[0x25C0];
    u8 *p25C0;
    s32 w25C4;
} S_004E6988;

extern S_004E6988 D_001A4BE0;
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_0050FB40(s32, s32, f32);
extern void func_L30_004CF4B0(s32, s32);

typedef struct {
    u8 pad0[0x43];
    u8 b43;
} P_004E6D08;
typedef struct {
    u8 pad0[0xC08];
    s32 w_C08;
    u8 pad1[0x1AC0 - 0xC0C];
    s32 w_1AC0;
    u8 pad2[0x25C0 - 0x1AC4];
    P_004E6D08 *p_25C0;
    s32 w_25C4;
    u8 pad3[0x25CC - 0x25C8];
    s32 w_25CC;
    u8 pad4[0x25E9 - 0x25D0];
    u8 b_25E9;
    u8 pad5[0x25EB - 0x25EA];
    u8 b_25EB;
} S_004E6D08;

typedef struct Hero_4E5BF0 {
    u8 pad0[0x208];
    s16 h208;
    u8 pad20A[0x1B08 - 0x20A];
    s32 w1B08;
} Hero_4E5BF0;
typedef struct Slot_4E5BF0 {
    u8 pad0[0x58];
    f32 rate;
    u8 pad5C[4];
    s32 busy;
    u8 pad64[0xC];
} Slot_4E5BF0;

/* localdecomp:start func_L30_004E6988 */
/* Returns the aim angle in radians of the vid-comic hero's current aiming sequence (0, +-pi/4 or
   +-pi/2, only in state 0xA3), mirrored when he faces the other way. */
f32 func_L30_004E6988(void) {
    s32 sequence = D_001A4BE0.p25C0[0x43];
    f32 angle = 0.0f;
    if (D_001A4BE0.w25C4 == 0xA3) {
        if ((u32)(sequence - 0x11) < 3) {
            angle = 1.5707964f;
        }
        if ((u32)(sequence - 0x14) < 3) {
            angle = 0.7853982f;
        }
        if ((u32)(sequence - 0x1A) < 3) {
            angle = -0.7853982f;
        }
        if ((u32)(sequence - 0x1D) < 3) {
            angle = -1.5707964f;
        }
    }
    if (*(u16 *)(D_001A4BE0.p25C0 + 0x34) & 0x8000) {
        angle = 3.1415927f - angle;
    }
    return angle;
}
/* localdecomp:end func_L30_004E6988 */
