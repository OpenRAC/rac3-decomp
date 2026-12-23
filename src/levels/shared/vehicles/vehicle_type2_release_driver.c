#include "common.h"

/* localdecomp:start func_L39_0052CB90 */
typedef union Buf_0052CB90 {
    u8 b[8];
    u32 w[2];
} Buf_0052CB90;

typedef struct Inner_0052CB90 {
    u8 padA0_[0xA0];
    u8 bA0[0x10];
    u8 bB0[0x10];
    u8 pad0C0[0x19E4 - 0xC0];
    u8 b19E4;
    u8 pad19E5;
    u8 b19E6;
} Inner_0052CB90;

typedef struct Obj_0052CB90 {
    u8 pad0[0xC0];
    Inner_0052CB90 *pC0;
    u8 padC4[0x1F0 - 0xC4];
    s32 w1F0;
    u8 pad1F4[8];
    s32 w1FC;
} Obj_0052CB90;

typedef struct Self_0052CB90 {
    u8 pad0[0x68];
    Obj_0052CB90 *p68;
} Self_0052CB90;

extern u8 D_L39_004997E0[];
extern void func_00382810(s32, s32, s32, f32, f32, f32, f32);
extern void func_L01_003EB5E0(s32, s32);
extern void func_L39_00637EC8(void *, void *, void *, s32, s32, s32, s32);

/* Releases the driver from the vehicle: ends the zoomed field of view and the vehicle camera
   and, unless the driver's scrambled field at 0x19E6 decodes to 0x14, puts the driver back into
   the world at the seat position. */
void func_L39_0052CB90(Self_0052CB90 *moby) {
    Obj_0052CB90 *pvars = moby->p68;

    if (pvars->w1F0 != 0) {
        pvars->w1F0 = 0;
        func_00382810(pvars->w1FC, 0, 0, 1.1100293f, 0.005f, 0.2f, 0.0f);
    }
    func_L01_003EB5E0(pvars->w1FC, 0);
    if (pvars->pC0 != 0) {
        u32 driver_state;
        {
            Buf_0052CB90 decode_buf;
            u32 a;
            u32 b;
            s32 n;
            s32 k;
            s32 m;
            s32 i;
            u8 *d;
            u8 *field = &pvars->pC0->b19E6;

            if (*field == 0) {
                driver_state = 0;
            } else {
                n = *field;
                k = ((u32)field - n) & 7;
                m = n + 1;
                d = decode_buf.b;
                for (i = 0; i < 40; i += 5) {
                    *d++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
                }
                a = decode_buf.w[0] ^ (u32)field;
                b = decode_buf.w[1] ^ a;
                decode_buf.w[0] = a;
                decode_buf.w[1] = b;
                driver_state = b;
            }
        }
        if ((driver_state ^ 0x14) == 0) {
            pvars->pC0 = 0;
        } else {
            Inner_0052CB90 *driver = pvars->pC0;
            u8 *seat_pos = driver->bA0;
            u8 *seat_rot = driver->bB0;
            u32 hero_state;
            {
                Buf_0052CB90 decode_buf;
                u32 a;
                u32 b;
                s32 n;
                s32 k;
                s32 m;
                s32 i;
                u8 *d;
                u8 *field = &driver->b19E4;

                if (*field == 0) {
                    hero_state = 0;
                } else {
                    n = *field;
                    k = ((u32)field - n) & 7;
                    m = n + 1;
                    d = decode_buf.b;
                    for (i = 0; i < 40; i += 5) {
                        *d++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
                    }
                    a = decode_buf.w[0] ^ (u32)field;
                    b = decode_buf.w[1] ^ a;
                    decode_buf.w[0] = a;
                    decode_buf.w[1] = b;
                    hero_state = b;
                }
            }
            func_L39_00637EC8(pvars->pC0, seat_pos, seat_rot, hero_state, 0, 1, 0);
            pvars->pC0 = 0;
        }
    }
}
/* localdecomp:end func_L39_0052CB90 */
