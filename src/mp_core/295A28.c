#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
extern s32 func_00295A28(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00295A28 */
extern s32 D_002442C0;
__asm__(".extern D_002442C0, 16");
extern s32 D_00242770;
__asm__(".extern D_00242770, 16");
extern s32 D_00240288;
__asm__(".extern D_00240288, 16");
/* Retail stores the frame counter through $gp and reads it through %hi/%lo. */
extern s32 D_00244188;
extern s32 D_00244188_00295A28;
__asm__(".extern D_00244188_00295A28, 16");
extern s32 D_00244314;
extern u8 D_00243660;
extern u8 D_00243661;
extern f32 D_00243680;
extern u8 D_00243684;
extern s32 func_001959F8(void);
extern void func_00295378(void);
extern s32 func_00295570(void);
extern void func_0027DE18(void);
extern void func_0028EED0(void);
extern s32 func_002950F0(s32 value);
extern void func_0027D140(void);
extern void func_00295050(void);
extern void func_00288CA8(void);
extern void func_00287B50(void);
extern void func_002990F0(s32 a);
extern s32 func_00139E08(s32);
extern s32 func_002877A8(void);
extern void func_00298FD0(void);
extern void func_00298F50(void);
extern void func_00284400(void);
extern void func_00295E18(void);
extern void func_002844D0(s32);
extern void func_002842E8(void);
extern void func_00284380(s32);
extern void func_0027EC18(s32);
extern void func_002958E8(void);

s32 func_00295A28(void) {
    s32 done;

    func_001959F8();
    if (D_002442C0 < 0) {
        func_00295378();
        return 1;
    }
    done = 0;
    func_001959F8();
    func_00295570();
    func_001959F8();
    D_00243660 = 0;
    D_00243661 = 0;
    while (1) {
        func_00298FD0();
        func_00298F50();
        func_00284400();
        if (D_00243684 != 0) {
            func_00295E18();
        } else {
            func_002844D0(1);
        }
        func_002842E8();
        func_00284380(0);
        if (done != 0) {
            break;
        }
        func_0027DE18();
        func_0028EED0();
        func_001959F8();
        done = func_002950F0(D_00243660);
        D_00244314 = 0;
        func_0027D140();
        func_00295050();
        func_00288CA8();
        func_00287B50();
        func_002990F0(1);
        func_00139E08(0);
        D_00244188 = D_00244188_00295A28 + 1;
        if (D_00242770 == 0) {
            D_00243661 = func_002877A8() != 0;
        }
        D_00243660 = D_00240288 >= 2;
    }
    func_002990F0(1);
    func_00139E08(0);
    if (D_00243680 > 0.0f) {
        func_0027EC18(2);
    }
    func_002958E8();
    return 1;
}
/* localdecomp:end func_00295A28 */
LINKER_REMNANT("asm/mp_core/remnants", func_00295BB8);
