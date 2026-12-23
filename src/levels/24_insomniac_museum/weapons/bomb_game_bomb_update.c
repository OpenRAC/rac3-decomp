#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L24_003B7820.c, which this file was cut from */
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* localdecomp:start func_L24_003B8278 */
#include "vu0.h"

typedef struct { s32 a; s32 b; } __attribute__((aligned(8))) V2_003B8278;

extern f32 D_L24_001DD578;
__asm__(".extern D_L24_001DD578, 16");
extern u8 *D_L24_0021EFD8[];
extern u8 D_001D66B0;
extern f32 func_0038CF38(void *, void *);
extern void func_L01_0043B9E8(void *, s32, s32, s32);
extern s32 func_L01_00447490(void *, s32, s32);
extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_0038CAD0(void *);
extern void func_003C2880(void *);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_L24_003B8878(void *, void *, void *, s32, s32, s32, s32, f32, f32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CDF8(void *, void *, void *, f32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L01_004713C8(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);

/* Bomb update. In state 2 it becomes solid once the owner has moved away, flashes while its fuse
   (+0xBC) runs down, shortened by a hit, then explodes; in state 4 it sends the blast out in
   four directions until its timer ends, then frees the owner's bomb slot and removes itself. */
void func_L24_003B8278(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *owner;
    u8 **slots;
    s32 i;
    u8 fuse;

    switch (moby[0x20]) {
    case 2:
        if (*(u8 **)(moby + 0xB8) != 0) {
            if (func_0038CF38(moby + 0x10, *(u8 **)(moby + 0xB8) + 0x10) >= D_L24_001DD578) {
                *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
            }
        }
        if (moby[0xBC] == 0) {
            moby[0xBC] = 0x56;
            *(V2_003B8278 *)pvars = *(V2_003B8278 *)(moby + 0x38);
            ((V2_003B8278 *)pvars)->a = ((V2_003B8278 *)(moby + 0x38))->a;
            ((V2_003B8278 *)pvars)->b = 0x15;
        }
        fuse = moby[0xBC];
        if (fuse % 50 >= 34 || fuse < 12) {
            func_L01_0043B9E8(moby, 200, 64, 64);
        } else {
            *(V2_003B8278 *)(moby + 0x38) = *(V2_003B8278 *)pvars;
        }
        if (func_L01_00447490(moby, -1, 0) != 0 && moby[0xBC] >= 7) {
            moby[0xBC] = 6;
        }
        if (moby[0xBC] == 1) {
            *(V2_003B8278 *)(moby + 0x38) = *(V2_003B8278 *)pvars;
            func_L01_003303B8(moby + 0x10, 0, 0x1E, 0x19, 0x19, 0x19, 0x19, 3, 1.0f, 0.0f, 0.0f, 0.0f,
                0, 1, 0, 0, 0, 1, 1, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            *(f32 *)(moby + 0x18) += 0.75f;
            moby[0x31] = 0;
            *(u16 *)(moby + 0x34) |= 1;
            func_L01_004450F0(moby, 4, -1);
        }
        moby[0xA8] = 0xFF;
        moby[0xBC]--;
        break;
    case 4:
        if (func_0038CAD0(pvars + 4) != 0) {
            s32 k;
            owner = *(u8 **)(moby + 0xB8);
            if (*(s16 *)(owner + 0xAA) == 0x1B5B) {
                slots = (u8 **)(*(u8 **)(owner + 0x68) + 0x910);
                for (k = 7; k >= 0; k--, slots++) if (*slots == moby) *slots = 0;
            }
            owner = *(u8 **)(moby + 0xB8);
            if (*(s16 *)(owner + 0xAA) == 0x1B97) {
                slots = (u8 **)(*(u8 **)(owner + 0x68) + 0x940);
                for (k = 7; k >= 0; k--, slots++) if (*slots == moby) *slots = 0;
            }
            owner = *(u8 **)(moby + 0xB8);
            if (*(s16 *)(owner + 0xAA) == 0x1B96) {
                slots = (u8 **)(*(u8 **)(owner + 0x68) + 0x130);
                for (k = 7; k >= 0; k--, slots++) if (*slots == moby) *slots = 0;
            }
            owner = *(u8 **)(moby + 0xB8);
            if (*(s16 *)(owner + 0xAA) == 0x1B9A) {
                slots = (u8 **)(*(u8 **)(owner + 0x68) + 0x170);
                for (k = 7; k >= 0; k--, slots++) if (*slots == moby) *slots = 0;
            }
            func_003C2880(moby);
        } else {
            vu0_v4 axis;
            vu0_v4 reach_point;
            vu0_v4 blast_end;
            vu0_v4 spark_pos;
            f32 sign;
            s32 j;
            u8 *particle;

            i = 0;
            do {
                if (i == 0 || i == 1) *(u128_t *)&axis = *(u128_t *)(moby + 0xC0);
                else *(u128_t *)&axis = *(u128_t *)(moby + 0xD0);
                sign = -1.0f;
                if (i & 1) sign = 1.0f;
                func_0038CE20(&reach_point, &axis, sign);
                {
                s32 n2 = i + 1;
                func_0038CE20(&axis, &axis, *(f32 *)(pvars + 8) * sign);
                vec_add_ba(&blast_end, moby + 0x10, &axis);
                vec_add_ab(&reach_point, moby + 0x10, &reach_point);
                if (func_003D3CB0(moby + 0x10, &reach_point, 2, moby, 0) == 0) {
                    func_L24_003B8878(moby, moby + 0x10, &blast_end, 0x110000, 0, 1, 0, 10.0f, 2.5f);
                    for (j = 0; j < 30; j++) {
                        s32 n, m;
                        func_0038CDF8(&spark_pos, moby + 0x10, &blast_end, func_003824E0(0.0f, 1.0f));
                        n = (func_00382498(5, 10) * 5 + 2) / 6;
                        m = func_00382498(-1, -3);
                        particle = func_L01_004713C8(&spark_pos, &D_001D66B0, n, 0x204080, m, 0x50, 0, 168000.0f,
                            func_003824E0(1.4f, 1.6f) * 210000.0f, -0.00040000002f, 0);
                        if (particle != 0) particle[2] = D_L24_0021EFD8[0x68][func_00382498(0, 3)];
                    }
                }
                i = n2;
                }
            } while (i < 4);
        }
        break;
    }
}
/* localdecomp:end func_L24_003B8278 */
