#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void func_0027EC18(s32);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0027EC18 */
/* Port of frontbin's func_0038A238: fades the screen out over arg0 frames, drawing a
 * darkening rectangle (the GIF packet at D_001A3940) each frame. */
extern s32 D_00244188;
extern u32 *D_002446A8;
extern u8 D_001A3940[];
extern void func_002990F0(s32 a);
extern s32 func_00139E08(s32);
extern void func_00298F08(void);
extern void func_00298FD0(void);
extern void func_00298F50(void);
extern void func_002842E8(void);
extern void func_00284380(s32);
extern void func_00284400(void);
extern void func_00299158(s32, unsigned long);

void func_0027EC18(s32 arg0) {
    s32 i;
    s32 t;

    func_002990F0(1);
    i = arg0 - 1;
    func_00139E08(0);
    D_00244188 = D_00244188 + 1;
    func_00298F08();

    while (i >= 0) {
        func_002842E8();
        func_00284380(1);
        func_00284400();
        func_00299158(0x42, 0x8000000044UL);
        t = (i << 7) / (i + 1);
        i--;
        func_00299158(1, (long)(0x80 - t) << 24);

        D_002446A8[0] = 0x30000014;
        D_002446A8[1] = (u32)D_001A3940;
        D_002446A8[2] = 0;
        D_002446A8[3] = 0x50000014;
        D_002446A8 = D_002446A8 + 4;

        func_002990F0(1);
        func_00139E08(0);
        D_00244188 = D_00244188 + 1;
        func_00298FD0();
        func_00298F50();
    }

    func_002990F0(1);
    func_00139E08(0);
    D_00244188 = D_00244188 + 1;
    func_00298F08();
    func_002842E8();
    func_00284380(1);
}
/* localdecomp:end func_0027EC18 */
LINKER_REMNANT("asm/mp_core/remnants", func_0027ED98);
