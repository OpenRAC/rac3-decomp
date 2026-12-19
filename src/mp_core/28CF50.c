#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0028CF50 */
typedef struct { u32 f0; s16 f4; s16 f6; s16 f8; s16 fA; s16 fC; u8 fE[2]; } S_005C1F38;
extern void func_00193D98(s32);
extern void func_00194858(s32);
extern void func_00194888(s32);
extern void func_001948B8(s32, void *, unsigned long);
extern void func_001948E8(s32, void *, unsigned long);
extern void func_00193E80(s32, void *, unsigned long);
extern void func_00194918(s32, void *, unsigned long);
extern s32 func_002800B8(void *);
extern void func_0028DE68(s32, long);
extern void func_0028DE80(s32, long);
extern void func_0028DE28(s32, long);
extern void func_0028DC20(s32, long);
void func_0028CF50(S_005C1F38 *s) {
    s32 h;
    if (s->fA != 9 && s->f0 != 0 && s->f0 != 0xFFFFFFFF) {
        if (s->fA == 5) {
            if (s->f0 == 0) {
                s->fA = 0;
            } else {
                func_00193D98(s->f0);
                s->fA = 6;
            }
        } else if (s->fA == 6) {
            if (s->f0 == 0) s->fA = 0;
        }
        if (s->f0 != 0) {
            if (s->fC & 0x8000) {
                if (!(s->fA & 0x8000)) {
                    func_00194858(s->f0);
                    s->fA |= 0x8000;
                }
                if (func_002800B8(s->fE) == 2) s->fC = 4;
            } else if (s->fA & 0x8000) {
                func_00194888(s->f0);
                s->fA ^= 0x8000;
            }
            if (!(s->fA & 0x8000)) {
                if (s->fA == 1 || s->fA == 8 || s->fA == 9) {
                } else if (s->fA != 2 && s->fA != 3) {
                    h = s->f0;
                    s->f0 = 0xFFFFFFFF;
                    func_001948B8(h, func_0028DE68, (u32)s);
                    func_001948E8(h, func_0028DE80, (u32)s);
                    func_00193E80(h, func_0028DE28, (u32)s);
                } else if (s->f0 != 0xFFFFFFFF && s->fA == 2) {
                    func_00194918(s->f0, func_0028DC20, (u32)s);
                }
            }
        }
    } else if (s->fA == 7 || s->f0 == 0) {
        s->fA = 0;
    }
    if (s->fA == 0) s->f4 = -1;
}
/* localdecomp:end func_0028CF50 */
