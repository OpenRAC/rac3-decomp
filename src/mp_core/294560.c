#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void func_00294560(void);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00294560 */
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
extern s32 D_002442C0;
extern s32 D_00240288;
extern s32 D_002412DC;
extern s32 D_002442EC;
extern u8 D_00225660[];
extern u8 D_001FE020[];
extern S_005F3E58 D_00246000;
extern u8 D_002441E4;
extern u8 D_002441E5;
extern u8 D_002441E6;
extern f32 D_002441E8;
extern f32 D_002441EC;
extern f32 D_002441F0;
extern f32 D_002441F4;
extern char D_0024F0C0[];

extern s32 func_00295A28(void);
extern void func_0027EC18(s32);
extern void func_001264E0(s32);
extern void func_00194BC8(s32, s32, s32, s32, s32);
extern void func_00194670(void);
extern s32 func_00193590(void);
extern void func_00294380(void);
extern void func_0028CE58(void);
extern void func_00193B80(s32);
extern void func_00193B50(void);
extern void func_00284290(s32, s32, s32);
extern void func_00194F58(s32, char *);
extern void func_00139E08(s32);
extern void func_00288CA8(void);
extern void func_00287B50(void);
extern void func_001959F8(void);
extern s32 func_002877A8(void);
extern s32 func_00194B88(s32);
extern s32 func_00194A38(s32);
extern void func_002994A0(void);

void func_00294560(void) {
    s32 i;

    if (func_00295A28() != 0) {
        return;
    }
    if (D_002442C0 != 0x27) {
        func_0027EC18(5);
    }
    D_00240288 = 0;
    D_002412DC = D_002442C0;
    func_001264E0(0);
    func_00194BC8(2, 0, 0, 0, 0);
    func_00194670();
    func_00193590();
    func_00294380();
    func_0028CE58();
    D_00225660[7] = 1;
    for (i = 0; i < 6; i++) {
        if (((T_005F3E58 *)D_001FE020)->slots[i] != 0) {
            func_00193B80(((T_005F3E58 *)D_001FE020)->slots[i]);
            func_00193B50();
            D_002442EC = 0;
            ((T_005F3E58 *)D_001FE020)->slots[i] = 0;
        }
    }
    D_00246000.w258 = 0x10;
    D_00246000.w250 = 0;
    D_00246000.w254 = 0;
    D_00246000.f228 = 0;
    D_00246000.f22C = 524288.0f;
    D_00246000.f238 = 255.0f;
    D_00246000.f23C = 128.0f;
    D_002441E4 = D_00246000.w250;
    D_002441E5 = D_00246000.w254;
    D_002441E6 = D_00246000.w258;
    D_002441E8 = D_00246000.f228;
    D_002441EC = 524288.0f;
    D_002441F0 = 255.0f;
    D_002441F4 = 128.0f;
    func_00284290(0, 0, 0);
    func_00194F58(D_002412DC, D_0024F0C0);
    D_00225660[7] = 1;
    do {
        func_001264E0(0);
        func_00139E08(0);
        func_00288CA8();
        func_00287B50();
        func_001959F8();
    } while (func_002877A8() == 0);
    func_001264E0(0);
    func_00139E08(0);
    func_00288CA8();
    func_00287B50();
    func_001959F8();
    while (func_00193590() != 0) {
    }
    func_00193B50();
    func_00194B88(0);
    func_00194A38(0);
    func_00194A38(0);
    D_00225660[7] = 0;
    func_002994A0();
}
/* localdecomp:end func_00294560 */
