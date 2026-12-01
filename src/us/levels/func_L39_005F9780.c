/* NTSC-U counterpart of func_L39_005FBF18 (src/levels/shared/L39_005FBF18.c). */
#include "common.h"

/* localdecomp:start func_L39_005F9780 */
#include "vu0.h"
typedef struct {
    u8 pad0[4];
    void *p4;
    u8 pad8[0x1A4 - 8];
    s16 h1A4;
} S2558_005FBF18;
typedef struct {
    u8 pad0[8];
    s32 w8;
    u8 padC[0x168 - 0xC];
    u8 b168;
    u8 pad169[0x170 - 0x169];
    s32 w170;
    u8 pad174[0x2DC - 0x174];
    s32 w2DC;
    s32 w2E0;
} G_005FBF18;
extern s32 D_L39_002412A8;
extern s32 *D_L39_002412A0;
extern u32 D_L39_0024057C;
extern u8 D_L39_00242B2D;
extern s32 D_L39_0024BC44;
extern s32 D_L39_0024BD28;
extern s32 D_L39_00242B84;
extern s32 D_L39_00242A94;
extern s32 D_L39_00242B80;
extern void *D_L39_002417C0;
extern s32 D_L39_002417C4;
extern vu0_q D_L39_002435F0 __attribute__((section(".sdata")));
extern u8 D_L39_00235920[];
extern u8 D_L39_00235B60[];
extern G_005FBF18 D_001A5E50;
extern u8 D_001A5995[];
extern s32 func_L39_005BD7D8(s32, s32, s32, s32, s32);
extern u8 func_L01_0041FD10(void);
extern s32 func_L01_004300D8(void);
extern s32 func_L01_004B5360(void);
extern u8 *func_L39_006197C0(s32);
extern void func_L39_00619968(s32, s32);
extern void func_L39_006747A8(s32);
extern s32 func_L01_0040BAF0(void *);
extern void func_L39_005E2068(s32);
extern void func_L39_005BB350(void);
extern s32 func_L01_003252E8(void);
extern void func_L01_00457268(s32);
extern void func_L39_005F9640(void);
extern void func_00388550(void *, void *, s32);
extern s32 func_00195AE8(void);
extern void func_00197618(s32);
extern void func_00196128(void);
extern void func_00197628(void);
extern void func_L01_0047B558(void);
extern void func_L01_00435DE0(void);
extern void func_003C7AE8(void);
extern void func_L39_005F1128(void);
extern void func_L01_00484610(void);
extern void func_003C7DE0(void);
extern void func_L39_0057A218(void);
extern void func_L39_005EFFE8(void);
extern void func_L39_005EF018(void);
extern void func_003CB5B0(void);
extern void func_L39_005A9B48(void);
extern void func_L39_0059B260(s32);
extern void func_L39_005A70C0(void);
extern void func_L01_00475040(void);
extern void func_003ADAE0(s32);
extern void func_L39_00599908(void);
extern void func_L39_005F9670(void);

void func_L39_005F9780(void) {
    s32 i;
    s32 j;
    s32 k;
    s32 m;

    if (D_L39_002412A8 == 0 && D_L39_00242B2D == 0 && (D_L39_0024057C & 1)) {
        func_L39_005BD7D8(4, 1, 1, 0, 0);
        return;
    }
    if (func_L01_0041FD10() != 0 && D_L39_002412A8 == 0 && (D_L39_0024057C & 0x600)) {
        if (func_L39_005BD7D8(4, 1, 1, 0, 0) == 0) {
            return;
        }
    }
    if (func_L01_004300D8() != 0 && D_L39_002412A8 == 0 && func_L01_0041FD10() != 0) {
        if (func_L39_005BD7D8(4, 1, 1, 0, 0) == 0) {
            return;
        }
    }
    if (func_L01_004B5360() != 0) {
        return;
    }
    for (i = 0; i < *D_L39_002412A0; i++) {
        u8 *o = func_L39_006197C0(i);
        if (D_L39_0024BC44 >= 8 && (*(s32 *)(*(u8 **)(o + 0x2534) + 0x1A4) & 0x800) && D_L39_002412A8 == 0) {
            func_L39_00619968(i, 1);
            o[0x2519] = 15;
        }
        func_L39_006747A8(i);
        if (o[0x2518] != 0 && func_L01_0040BAF0(o + 0x2519) == 2) {
            func_L39_005E2068(i);
        }
    }
    func_L39_005BB350();
    if (D_L39_0024BD28 != 0 && func_L39_005BD7D8(6, 1, 0, 0, 0) == 0) {
        func_L01_00457268(func_L01_003252E8() != 0);
        D_L39_0024BD28 = 0;
        return;
    }
    func_L39_005F9640();
    func_00195AE8();
    if ((f32)D_001A5E50.w2E0 > 1500.0f && D_001A5E50.w170 == 0) {
        switch (D_001A5E50.w2DC) {
        case 0:
            break;
        case 2:
        case 5:
        default:
            D_L39_00242B84 = 1;
            D_001A5995[0] = 0;
            for (j = 0; j < *D_L39_002412A0; j++) {
                u8 *o = func_L39_006197C0(j);
                S2558_005FBF18 *p;
                if (o != 0 && (p = *(S2558_005FBF18 **)(o + 0x2558)) != 0 && p->p4 != 0) {
                    func_00388550(D_L39_00235920 + j * 0x90, p->p4, 0x90);
                }
            }
            func_00388550(D_L39_00235B60, D_L39_002417C0, 0x1A4);
            D_L39_002417C0 = D_L39_00235B60;
            func_00197618(D_001A5E50.w8);
            func_00196128();
            func_00197628();
            D_001A5E50.w170 = 1;
            D_001A5E50.b168 = 1;
            for (k = 0; k < *D_L39_002412A0; k++) {
                u8 *o = func_L39_006197C0(k);
                S2558_005FBF18 *p;
                if (o != 0 && (p = *(S2558_005FBF18 **)(o + 0x2558)) != 0) {
                    p->p4 = D_L39_00235920 + k * 0x90;
                    (*(S2558_005FBF18 **)(o + 0x2558))->h1A4 = 0;
                    D_L39_002417C4--;
                }
            }
            break;
        }
    }
    func_L01_0047B558();
    func_L01_00435DE0();
    func_003C7AE8();
    func_L39_005F1128();
    func_L01_00484610();
    func_003C7DE0();
    qzero(&D_L39_002435F0);
    if (*D_L39_002412A0 == 1) {
        func_L39_0057A218();
    }
    if (D_L39_00242A94 != 0) {
        if (D_L39_00242B80 != 0) {
            func_L39_005EFFE8();
        }
    } else {
        func_L39_005EF018();
    }
    func_003CB5B0();
    func_L39_005A9B48();
    if (D_L39_00242B80 != 0) {
        func_L39_0059B260(1);
        func_L39_005A70C0();
        func_L01_00475040();
        for (m = 0; m < *D_L39_002412A0; m++) {
            func_003ADAE0(m);
        }
        if (*D_L39_002412A0 >= 2) {
            func_003ADAE0(4);
        }
    }
    func_L39_00599908();
    func_L39_005F9670();
}
/* localdecomp:end func_L39_005F9780 */
