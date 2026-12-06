#include "common.h"

/* NTSC-U counterpart of func_L39_005F3E58 (src/levels/shared/L39_005F3E38.c). */
/* localdecomp:start func_L39_005F1758 */
typedef struct S_005F3E58 {
    u8 pad0[0x228];
    f32 f228;
    f32 f22C;
    u8 pad230[8];
    f32 f238;
    f32 f23C;
    u8 pad240[0x10];
    s32 w250;
    s32 w254;
    s32 w258;
} S_005F3E58;

typedef struct { u8 pad[0x90]; s32 slots[6]; } T_005F3E58;
typedef struct {
    u8 pad[0x15C];
    s32 state;
    s32 f160;
    s32 pending;
} MenuState_005F1758;

extern MenuState_005F1758 D_001A4560;
extern s32 D_L39_0024BC40;
extern s32 D_L39_00240408_00609248;
extern s32 D_L39_0024145C;
__asm__(".extern D_L39_0024145C, 16");
extern s32 D_L39_0024BC6C;
extern u8 D_L39_002257E0[];
extern u8 D_L39_001FE1A0[];
extern S_005F3E58 D_L39_0025D7C0;
extern u8 D_L39_0024BB64;
extern u8 D_L39_0024BB65;
extern u8 D_L39_0024BB66;
extern f32 D_L39_0024BB68_00609248;
extern f32 D_L39_0024BB6C_00609248;
extern f32 D_L39_0024BB70_00609248;
extern f32 D_L39_0024BB74;
extern char D_L39_00269600[];

extern s32 func_L39_00609700(void);
extern void func_L39_00589460(s32);
extern void func_001264E0(s32);
extern void func_00194CB8(s32, s32, s32, s32, s32);
extern void func_00194760(void);
extern s32 func_00193680(void);
extern void func_L39_005F1248(void);
extern void func_L39_005BFDC8(void);
extern void func_00193C70(s32);
extern void func_00193C40(void);
extern void func_0038DA28(s32, s32, s32);
extern void func_00195048(s32, void *);
extern s32 func_00139E08(s32);
extern void func_L39_005A43D8(void);
extern void func_L39_005A33A0(void);
extern s32 func_00195AE8(void);
extern s32 func_L39_005A23F0(void);
extern s32 func_00194C78(s32);
extern s32 func_00194B28(s32);
extern void func_L39_005FAF60(void);

void func_L39_005F1758(void) {
    s32 i;

    if (func_L39_00609700() != 0) {
        return;
    }
    if (D_L39_0024BC40 != 0x27) {
        func_L39_00589460(6);
    }
    D_L39_00240408_00609248 = 0;
    D_L39_0024145C = D_L39_0024BC40;
    func_001264E0(0);
    func_00194CB8(2, 0, 0, 0, 0);
    func_00194760();
    func_00193680();
    func_L39_005F1248();
    func_L39_005BFDC8();
    D_L39_002257E0[7] = 1;
    for (i = 0; i < 6; i++) {
        if (((T_005F3E58 *)D_L39_001FE1A0)->slots[i] != 0) {
            func_00193C70(((T_005F3E58 *)D_L39_001FE1A0)->slots[i]);
            func_00193C40();
            D_L39_0024BC6C = 0;
            ((T_005F3E58 *)D_L39_001FE1A0)->slots[i] = 0;
        }
    }
    D_L39_0025D7C0.w258 = 0x10;
    D_L39_0025D7C0.w250 = 0;
    D_L39_0025D7C0.w254 = 0;
    D_L39_0025D7C0.f228 = 0;
    D_L39_0025D7C0.f22C = 524288.0f;
    D_L39_0025D7C0.f238 = 255.0f;
    D_L39_0025D7C0.f23C = 128.0f;
    D_L39_0024BB64 = D_L39_0025D7C0.w250;
    D_L39_0024BB65 = D_L39_0025D7C0.w254;
    D_L39_0024BB66 = D_L39_0025D7C0.w258;
    D_L39_0024BB68_00609248 = D_L39_0025D7C0.f228;
    D_L39_0024BB6C_00609248 = 524288.0f;
    D_L39_0024BB70_00609248 = 255.0f;
    D_L39_0024BB74 = 128.0f;
    func_0038DA28(0, 0, 0);
    func_00195048(D_L39_0024145C, D_L39_00269600);
    D_L39_002257E0[7] = 1;
    do {
        func_001264E0(0);
        func_00139E08(0);
        func_L39_005A43D8();
        func_L39_005A33A0();
        func_00195AE8();
    } while (func_L39_005A23F0() == 0);
    while (D_001A4560.state != 2 || D_001A4560.pending >= 0) {
        func_001264E0(0);
        func_00139E08(0);
        func_L39_005A43D8();
        func_L39_005A33A0();
        func_00195AE8();
    }
    while (func_00193680() != 0) {
    }
    func_00193C40();
    func_00194C78(0);
    func_00194B28(0);
    func_00194B28(0);
    D_L39_002257E0[7] = 0;
    func_L39_005FAF60();
}
/* localdecomp:end func_L39_005F1758 */
