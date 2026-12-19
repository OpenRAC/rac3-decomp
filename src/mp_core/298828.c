#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00298828 */
/* log: */
typedef int u128_t __attribute__((mode(TI)));
__asm__(".extern D_00240300, 16");
extern s32 D_00240300;
__asm__(".extern D_00240304, 16");
extern s32 D_00240304;
extern s32 D_00244660;
extern s32 D_00244664;
extern s32 D_00244668;
extern s32 D_0024466C;
extern s32 D_00243B10;
extern f32 D_00243B0C;
extern u8 D_0024E7F0[];
extern u8 D_00244D60[];
extern void func_00280670(void *, void *);
extern void func_0027C118(void);
extern void func_0027E110(s32);
extern void func_00297720(s32);
extern void func_0027EDA8(s32, s32, s32, s32);
extern long func_0027E360(s32);
extern void func_0027F458(s32, s32, s32, s32, s32, s32, s32, s32, long, long);
extern void func_00297ED0(s32);
extern void func_00298250(void);
extern void func_00297E28(s32 *, s32 *);
extern void func_00297640(void);
extern void func_00296D98(void);
extern void func_0027E240(void);

void func_00298828(void) {
    func_00280670(D_00244D60, D_0024E7F0);
    *(u128_t *)(D_00244D60 - 0x20) = *(u128_t *)(D_0024E7F0 - 0x10);
    func_0027C118();
    if (D_00244664 == 0) {
        D_00244664 = 1;
        D_00244660 = D_00240300 >> 1;
    }
    if (D_0024466C == 0) {
        D_0024466C = 1;
        D_00244668 = D_00240304 >> 1;
    }
    func_0027E110(1);
    func_00297720(*(s32 *)(D_0024E7F0 - 0x24) + 0x1A);
    func_0027EDA8(0, 0, 0, (s32)(D_00243B0C * 128.0f));
    func_0027F458(0, 0, D_00244660, D_00244668, 0, D_00243B10, 0x100, 0x100 - D_00243B10, (s32)0x80808080, func_0027E360(0x18));
    func_0027F458(D_00244660, 0, D_00244660, D_00244668, 0, D_00243B10, 0x100, 0x100 - D_00243B10, (s32)0x80808080, func_0027E360(0x19));
    func_0027F458(0, D_00244668, D_00244660, D_00244668, 0, 0, 0x100, 0x100 - D_00243B10, (s32)0x80808080, func_0027E360(0x16));
    func_0027F458(D_00244660, D_00244668, D_00244660, D_00244668, 0, 0, 0x100, 0x100 - D_00243B10, (s32)0x80808080, func_0027E360(0x17));
    func_00297ED0(10);
    func_00298250();
    func_00297E28(&D_00244660, &D_00244668);
    func_00297640();
    func_00296D98();
    func_0027E240();
}
/* localdecomp:end func_00298828 */
