/* NTSC-U counterpart of func_L01_00366400 (src/levels/shared/L01_00363E68.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L01_00365678 */
/* The sound-slot checks: slot handles live in the player at 0x27D4-0x27DC; a handle is valid while
   its 128-byte slot (D_001A30B0) still names this moby as owner and is active. */
typedef int Q_00366400 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x1224];
    s32 x1224;
    u8 pad1228[0x25C0 - 0x1228];
    u8 *x25C0;
    s32 x25C4;
    u8 pad25C8[0x27D4 - 0x25C8];
    s32 x27D4;
    s32 x27D8;
    s32 x27DC;
} Hero_00366400;
extern Hero_00366400 D_001A4BE0;
extern u8 D_001A30B0[];
extern u8 *D_L01_001E1D44;
extern s32 D_L01_001E1D40, D_L01_001E1D48, D_L01_001E1D4C, D_L01_001E1D50, D_L01_001E1D54, D_L01_001E1D80;
extern s32 D_L01_001E1BE0[] __attribute__((section(".sdata")));
extern s32 D_L01_001E1BF0[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1C00_00365678, 16");
extern s32 D_L01_001E1C00_00365678[] __attribute__((section(".sdata")));
extern f32 D_L01_001E1CA0_00365678, D_L01_001E1CA8_00365678, D_L01_001E1CE8_00365678;
extern s32 D_L01_001E1CA4_00365678, D_L01_001E1CE0_00365678, D_L01_001E1CEC_00365678;
extern u8 D_L01_001E1CF0_00365678[] __attribute__((section(".sdata")));
extern u8 D_L01_001E1CF4_00365678[] __attribute__((section(".sdata")));
extern u8 D_L01_001E1D00_00365678[] __attribute__((section(".sdata")));
extern Q_00366400 D_L01_001E1D60 __attribute__((section(".sdata")));
extern Q_00366400 D_L01_001E1D70_00365678 __attribute__((section(".sdata")));
static __inline__ u8 *slot_00366400(s32 idx) {
    return D_001A30B0 + (idx << 7);
}
extern void func_0039FB08(s32);
#define slot_free_00366400(self, h) { \
    if ((h) != -1 && *(u8 **)(slot_00366400(h) + 0xDC) == (self) && slot_00366400(h)[0xD0] != 0) { \
        func_0039FB08(h); \
    } \
    (h) = -1; \
}
#define slot_bad_00366400(self, h) ((h) == -1 || *(u8 **)(slot_00366400(h) + 0xDC) != (self) || slot_00366400(h)[0xD0] == 0)
void func_L01_00365678(u8 *self) {
    extern void *func_L01_00438488(s32, s32, s32);
    extern s32 func_0039FE80(s32, s32, void *);
    extern void func_L01_00441FB8(void *, s32, s32);
    extern s32 func_00388398(void *);
    extern void func_L01_003660C0(void *, void *, void *, void *, s32);
    extern void func_L01_00366120(void *, void *, void *, s32, s32);
    extern void func_L01_00366058(void);
    extern void func_L01_00365E58(void *);
    extern void func_L01_00365F48(void);
    extern void func_L01_003669F8(void *);
    extern void func_L01_00367158(void *);
    extern void func_L01_00367D38(void);
    extern void func_L01_004026A0(void *, void *);
    s32 i;

    if (D_001A4BE0.x1224 == 3 || D_001A4BE0.x25C4 == 0x74) {
        if (D_L01_001E1D44 != 0) {
            void **vt = (void **)func_L01_00438488(0x1860, 0, 8);
            ((void (*)(void *, void *, s32))vt[1])(D_L01_001E1D44, self, 0);
            D_L01_001E1D44 = 0;
        }
        slot_free_00366400(self, D_001A4BE0.x27D4);
        slot_free_00366400(self, D_001A4BE0.x27D8);
        slot_free_00366400(self, D_001A4BE0.x27DC);
        return;
    }
    if (slot_bad_00366400(self, D_001A4BE0.x27D4)) {
        D_001A4BE0.x27D4 = func_0039FE80(1, 4, self);
    }
    switch (self[0x20]) {
    case 0:
        {
            s32 k;
            for (k = 0; k < 4; k++) {
                D_L01_001E1BE0[k] = 0;
                D_L01_001E1BF0[k] = -1;
                D_L01_001E1C00_00365678[k] = 0;
            }
        }
        D_L01_001E1CA8_00365678 = 0.75f;
        D_L01_001E1CE8_00365678 = 1.0f;
        D_L01_001E1CA0_00365678 = 0.0f;
        D_L01_001E1CA4_00365678 = 0;
        D_L01_001E1CE0_00365678 = 0;
        func_L01_003660C0(self, D_L01_001E1CF0_00365678, D_L01_001E1CF4_00365678, D_L01_001E1D00_00365678, 0);
        D_L01_001E1D40 = 0;
        D_L01_001E1D44 = 0;
        D_L01_001E1D48 = 0;
        D_L01_001E1D4C = 0;
        D_L01_001E1D50 = 0;
        D_L01_001E1D54 = 0;
        D_L01_001E1D80 = 0;
        D_L01_001E1D60 = *(Q_00366400 *)(self + 0x10);
        D_L01_001E1D70_00365678 = *(Q_00366400 *)(self + 0x10);
        D_L01_001E1CEC_00365678 = 12;
        func_0039FE80(0, 0, self);
        func_L01_00441FB8(self, 1, -1);
        break;
    case 1:
        if (func_00388398(&D_L01_001E1CEC_00365678) != 0) {
            func_L01_00441FB8(self, 2, -1);
        } else {
            if ((u32)(D_001A4BE0.x25C4 - 0x17) >= 4) {
                return;
            }
            func_L01_00441FB8(self, 5, -1);
            return;
        }
        break;
    case 2:
        if ((u32)(D_001A4BE0.x25C4 - 0x17) < 4) {
            func_L01_00441FB8(self, 4, -1);
        } else {
            if (D_L01_001E1CA8_00365678 < 1.2000000476837158f) {
                D_L01_001E1CA8_00365678 += 0.03999999910593033f;
                if (1.2000000476837158f < D_L01_001E1CA8_00365678) {
                    D_L01_001E1CA8_00365678 = 1.2000000476837158f;
                }
            }
            if (D_L01_001E1CE8_00365678 < 14.0f) {
                D_L01_001E1CE8_00365678 += 0.400000006f;
                if (14.0f < D_L01_001E1CE8_00365678) {
                    D_L01_001E1CE8_00365678 = 14.0f;
                }
            }
            if (D_L01_001E1CA8_00365678 == 1.2000000476837158f && D_L01_001E1CE8_00365678 == 14.0f) {
                func_L01_00441FB8(self, 3, -1);
            }
        }
        break;
    case 3:
        if (D_L01_001E1D80 == 1) {
            if (slot_bad_00366400(self, D_001A4BE0.x27D8)) {
                D_001A4BE0.x27D8 = func_0039FE80(2, 4, self);
            }
        } else {
            slot_free_00366400(self, D_001A4BE0.x27D8);
        }
        for (i = 0; i < 4; i++) {
            if (D_L01_001E1C00_00365678[i] != 0) {
                break;
            }
        }
        if (i < 4) {
            if (slot_bad_00366400(self, D_001A4BE0.x27DC)) {
                D_001A4BE0.x27DC = func_0039FE80(3, 4, self);
            }
        } else {
            slot_free_00366400(self, D_001A4BE0.x27DC);
        }
        if ((u32)(D_001A4BE0.x25C4 - 0x17) < 4) {
            func_L01_00441FB8(self, 4, -1);
            D_L01_001E1CE8_00365678 -= 0.699999988f;
            if (D_L01_001E1CE8_00365678 < 1.0f) {
                D_L01_001E1CE8_00365678 = 1.0f;
                D_L01_001E1CA8_00365678 = 0.75f;
                func_L01_00441FB8(self, 5, -1);
            }
        }
        break;
    case 4:
        D_L01_001E1CE8_00365678 -= 0.699999988f;
        if (D_L01_001E1CE8_00365678 < 1.0f) {
            D_L01_001E1CE8_00365678 = 1.0f;
            D_L01_001E1CA8_00365678 = 0.75f;
            func_L01_00441FB8(self, 5, -1);
        }
        break;
    case 5:
        slot_free_00366400(self, D_001A4BE0.x27D4);
        slot_free_00366400(self, D_001A4BE0.x27D8);
        slot_free_00366400(self, D_001A4BE0.x27DC);
        if ((u32)(D_001A4BE0.x25C4 - 0x17) < 4) {
            return;
        }
        D_L01_001E1CEC_00365678 = 12;
        func_L01_00441FB8(self, 1, -1);
        break;
    default:
        break;
    }
    func_00388398(&D_L01_001E1D40);
    {
        s32 on = D_L01_001E1CA0_00365678 > 0.0f;
        func_L01_00366120(D_L01_001E1CF0_00365678, D_L01_001E1CF4_00365678, D_L01_001E1D00_00365678, 1, on);
    }
    func_L01_00366058();
    func_L01_00365E58(self);
    func_L01_00365F48();
    func_L01_003669F8(self);
    func_L01_00367158(self);
    func_L01_004026A0(func_L01_00367D38, D_001A4BE0.x25C0);
}
/* localdecomp:end func_L01_00365678 */
