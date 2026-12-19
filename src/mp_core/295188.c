#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00295188 */
typedef struct {
    u8 pad0[0x8];
    s32 f08;
} S_00295188;
extern S_00295188 D_001FC450_00295188;
extern s32 D_00242660;
extern s32 D_0024267C;
extern s32 D_00243664;
__asm__(".extern D_00243664, 4");
extern s32 D_002441C8;
extern s32 D_002441CC;
extern s32 D_002442D8;
extern u8 D_00100AE0[];
extern void func_0027D2E8();
extern void func_0027C118(void);
extern void func_00295320(void);
extern void func_0027E110(s32);
extern void func_0027EB28(void);
extern void func_00299398(void);
extern void func_00299158(s32, unsigned long);
extern void func_001264E0(s32);
extern void func_0028F0A8(void);
extern void func_00298D70(u32 a);
extern void func_0027E240(void);
extern void func_0027EBA0(void);
extern void func_0027C3E8(s32);
extern void func_00292010_00295188(s32);
extern void func_00292090(void);
extern void func_00292CB0_00295188(s32);

void func_00295188(void)
{
    D_00242660 = 0;
    func_0027D2E8();
    func_0027C118();
    if (D_00243664 & 1)
        func_00295320();
    func_0027E110(1);
    if (D_002441C8 != 0)
        func_0027EB28();
    func_00299398();
    func_00299158(8, 5);
    func_00299158(0x47, 0x53001);
    func_001264E0(0);
    func_0028F0A8();
    D_002442D8 = 9;
    func_00299158(0x47, 0x5360B);
    func_00298D70((u32)D_00100AE0);
    func_001264E0(0);
    func_0027E240();
    if (D_002441CC != 0) {
        func_0027E110(1);
        func_00299158(0x4E, (D_001FC450_00295188.f08 >> 13) | 0x31000000 | 0x100000000);
        func_00299398();
        func_0027EBA0();
        func_00299158(0x4E, 0x31000000 | (D_001FC450_00295188.f08 >> 13));
        func_0027E240();
    }
    func_0027C3E8(0);
    if (D_00242660 != 0) {
        func_00292010_00295188(0);
        func_00292090();
    }
    if (D_0024267C != 0) {
        func_00292CB0_00295188(0);
        D_0024267C = 0;
    }
}
/* localdecomp:end func_00295188 */
