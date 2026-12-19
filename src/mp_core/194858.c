#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00194858 */
extern s32 func_001941C0(s32, s32, void *, s32, long);
s32 func_00194858(s32 a) {
    s32 buf[4];
    buf[0] = a;
    return func_001941C0(0x2D, 4, buf, 0, 0);
}
/* localdecomp:end func_00194858 */

/* localdecomp:start func_00194888 */
extern s32 func_001941C0(s32, s32, void *, s32, long);
s32 func_00194888(s32 a) {
    s32 buf[4];
    buf[0] = a;
    return func_001941C0(0x2E, 4, buf, 0, 0);
}
/* localdecomp:end func_00194888 */

/* localdecomp:start func_001948B8 */
extern s32 func_001941C0(s32, s32, void *, s32, long);
s32 func_001948B8(s32 a, s32 b, long c) {
    s32 buf[4];
    buf[0] = a;
    return func_001941C0(0x30, 4, buf, b, c);
}
/* localdecomp:end func_001948B8 */

/* localdecomp:start func_001948E8 */
extern s32 func_001941C0(s32, s32, void *, s32, long);
s32 func_001948E8(s32 a, s32 b, long c) {
    s32 buf[4];
    buf[0] = a;
    return func_001941C0(0x32, 4, buf, b, c);
}
/* localdecomp:end func_001948E8 */

/* localdecomp:start func_00194918 */
extern s32 func_001941C0(s32, s32, void *, s32, long);
s32 func_00194918(s32 a, s32 b, long c) {
    s32 buf[4];
    buf[0] = a;
    return func_001941C0(0x4F, 4, buf, b, c);
}
/* localdecomp:end func_00194918 */

/* localdecomp:start func_00194948 */
extern s32 func_00193F90(s32, s32, void *);
s32 func_00194948(s32 a) {
    s32 buf[4];
    buf[0] = a;
    return func_00193F90(0x36, 4, buf);
}
/* localdecomp:end func_00194948 */

/* localdecomp:start func_00194970 */
extern s32 func_001941C0(s32, s32, void *, s32, long);
extern s32 func_00138E68(void);
extern s32 func_00194A38(s32);
extern void func_00126B28(void *, void *);
extern s32 func_001941C0();
/* Ported from rac2-decomp/src/core/001334B8-g8.c (CdStartRead). */
extern s32 D_00240B8C;
extern s32 D_00240B94;
extern s32 D_00240B98;
/* Sound-server read status, updated through the IOP transfer and polled by func_00194A38. */
extern volatile s32 D_002400C0_00194970;
extern volatile s32 D_002400D0_00194970;
extern u8 D_002400FF;
__asm__(".extern D_002400C0_00194970, 16");
__asm__(".extern D_002400D0_00194970, 16");
__asm__(".extern D_002400FF, 16");
int func_00194970(int lba, int sectors, void *buf, unsigned char *mode) {
    extern s32 func_00138E68(void);
    extern s32 func_00194A38(s32);
    extern void func_00126B28(void *, void *);
    extern s32 func_001941C0(s32, s32, void *, s32, long);
    int payload[4];

    if (D_00240B8C == 0) {
        /* Preserve the owning file's no-argument declaration of the SDK entry. */
        return ((s32 (*)(s32, s32, void *, u8 *))func_00138E68)(lba, sectors, buf, mode);
    }
    if (func_00194A38(1) == 1) {
        return 0;
    }
    D_002400C0_00194970 = 1;
    D_002400D0_00194970 = 0;
    func_00126B28((void *)&D_002400C0_00194970, &D_002400FF);
    payload[0] = lba;
    payload[1] = sectors;
    payload[2] = (int)buf;
    D_00240B94 = 1;
    D_00240B98 = 0;
    func_001941C0(0x38, 0xC, payload, 0, 0);
    return 1;
}
/* localdecomp:end func_00194970 */
