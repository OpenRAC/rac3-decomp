#include "common.h"

typedef void (*fn_3A2780)(u8 *);

/* localdecomp:start func_L01_003A3EC8 */

extern fn_3A2780 *func_L01_0043B548(s32, s32);
extern void func_L01_003A4810(u8 *);
extern void func_003C2880(u8 *);

/* Ends a Mecha-Tyhrranoid's life: hands it to class 0x19E1's interface when pvars +0x240 is set
   (calling the second entry too when run_second is set), puts it back into hiding when pvars
   +0x41C is set, and otherwise removes it. */
void func_L01_003A3EC8(u8 *moby, s32 run_second) {
    u8 *pvars = *(u8 **)(moby + 104);
    fn_3A2780 *vtable;
    if (*(s32 *)(pvars + 576) != 0) {
        vtable = func_L01_0043B548(6625, 108);
        vtable[0](moby);
        if (run_second != 0) {
            vtable[1](moby);
        }
    } else if (*(s32 *)(pvars + 1052) != 0) {
        func_L01_003A4810(moby);
    } else {
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L01_003A3EC8 */

/* localdecomp:start func_L01_003A3F68 */
extern s32 D_001D545C;
extern s32 D_L01_001D67AC_003A3F68;
extern s32 D_L01_001D67B4_003A3F68;
extern s32 D_L01_001D67C0_003A3F68;
extern u8 D_L01_001D66B0_003A3F68[] __attribute__((section(".sdata")));
extern u8 D_00142758[];
extern void func_L01_00459C50(s32);
extern void func_L01_00452310(void *, f32, f32, s32, f32, void *, s32, s32, f32, f32, s32, f32, f32, s32, s32);
extern void func_L01_004443E8(void *, s32, s32);
extern s32 func_0039EF28(void);
extern void func_003A52A0(s32, s32, u8 *);

/* Death of a Mecha-Tyhrranoid: counts certain kinds of kill toward the skill points of levels 4,
   12 and 18, plays its sound and explosion unless pvars +0x5E is set, and reports the kill. */
void func_L01_003A3F68(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s16 saved_class;
    if (D_001D545C == 4 && *(u8 **)(pvars + 0x48) != 0 &&
        (*(s16 *)(*(u8 **)(pvars + 0x48) + 0xAA) == 0x185E || *(s16 *)(*(u8 **)(pvars + 0x48) + 0xAA) == 0x11C1)) {
        D_00142758[0] = 1;
        func_0039EF28();
        if (++D_L01_001D67AC_003A3F68 >= 25) func_L01_00459C50(6);
    } else if (D_001D545C == 12 && *(u8 **)(pvars + 0x48) != 0 && pvars[0x47] == 9) {
        if (++D_L01_001D67B4_003A3F68 >= 20) func_L01_00459C50(15);
    } else if (D_001D545C == 18 && *(u8 **)(pvars + 0x48) != 0 &&
               (*(s16 *)(*(u8 **)(pvars + 0x48) + 0xAA) == 0x185E || *(s16 *)(*(u8 **)(pvars + 0x48) + 0xAA) == 0x11C1)) {
        if (++D_L01_001D67C0_003A3F68 >= 20) func_L01_00459C50(21);
    }
    if (pvars[0x5E] == 0) {
        func_003A52A0(11, 0, moby);
        saved_class = *(s16 *)(moby + 0xAA);
        if (D_001D545C == 1 && *(s32 *)(pvars + 0x42C) != 0 && *(s32 *)(pvars + 0x3C0) != 0) {
            *(s16 *)(moby + 0xAA) = 0x1F02;
        }
        func_L01_00452310(moby, 0.75f, 3.0f, 0x7FFF, 6.0f, D_L01_001D66B0_003A3F68, 1, 20, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0);
        if (D_001D545C == 1 && *(s32 *)(pvars + 0x42C) != 0 && *(s32 *)(pvars + 0x3C0) != 0) {
            *(s16 *)(moby + 0xAA) = saved_class;
        }
    }
    func_L01_004443E8(moby, 0, 3);
}
/* localdecomp:end func_L01_003A3F68 */

/* localdecomp:start func_L01_003A4180 */
typedef int u128_3A4180 __attribute__((mode(TI)));
extern void func_003C2F58(void *, s32, void *);
extern void func_003C7C38(void *);
extern void func_L01_0044E850(void *, void *, s32, f32, f32);
extern s32 func_0038CAD0(void *);
extern s32 func_0038CB00(void *);
extern void func_L01_00451DF8(void *, void *, s32, s32, f32);

/* Per-frame upkeep of a Mecha-Tyhrranoid: keeps its two beams at joints 2 and 3 (forgetting
   beams that are gone), updates its attached mobys, joint layers and timers. */
void func_L01_003A4180(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 **slot;
    u8 *beam;
    s32 i;
    s32 j;
    u128_3A4180 point;

    slot = (u8 **)(pvars + 0x2F0);
    for (i = 0; i < 2; i++, slot++) {
        beam = *slot;
        if (beam != 0 && *(s16 *)(beam + 0xAA) == 0x1939 && *(u8 **)(beam + 0xB8) == moby && beam[0x20] != 0xFE && beam[0x20] != 0xFD) {
            u8 *beam_pvars = *(u8 **)(beam + 0x68);
            if (i != 0) {
                func_003C2F58(moby, 3, &point);
            } else {
                func_003C2F58(moby, 2, &point);
            }
            *(u128_3A4180 *)(beam_pvars + 0x20) = point;
        } else {
            *slot = 0;
        }
    }
    slot = (u8 **)(pvars + 0x3F0);
    for (j = 0; j < 8; j++) {
        if (slot[j] != 0) {
            *(s32 *)(slot[j] + 0x98) = 0;
            func_003C7C38(slot[j]);
        }
    }
    func_L01_0044E850(moby, pvars + 0x300, 4, 0.0432f, 0.43200004f);
    func_0038CAD0(pvars + 0x2E0);
    func_0038CB00(pvars + 0x2E4);
    if (*(u16 *)(moby + 0x96) < 0xFFFF) {
        *(u16 *)(moby + 0x96) += 1;
    }
    func_L01_00451DF8(moby, pvars + 0x250, 5, 1, 2.5f);
}
/* localdecomp:end func_L01_003A4180 */

/* localdecomp:start func_L01_003A4320 */
extern u16 *D_L01_0021DE20_003A4320[];
extern u8 *D_L01_001E001C_003A4320;
__asm__(".extern D_L01_001E001C_003A4320, 16");
extern s32 D_L01_001E0058_003A4320;
extern void func_L01_00445BE0_003A4320(s32 a0, s32 a1);

/* Alerts the moby's group: sets pvars +0x2E8 on every member of the same class. Does nothing
   when the moby has no group (+0x21 is 0xFF). */
void func_L01_003A4320(u8 *moby) {
    u16 *member;
    u8 *other;
    if (moby[0x21] == 0xFF) return;
    func_L01_00445BE0_003A4320(moby[0x21], 0);
    member = D_L01_0021DE20_003A4320[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= D_L01_001E0058_003A4320 && member != 0 &&
           ((s16)member[-1] >= 0 || member == D_L01_0021DE20_003A4320[moby[0x21]])) {
        other = D_L01_001E001C_003A4320 + ((*member & 0x7FFF) << 8);
        if (other == 0) break;
        member++;
        if (*(s16 *)(other + 0xAA) == *(s16 *)(moby + 0xAA)) {
            *(s32 *)(*(u8 **)(other + 0x68) + 0x2E8) = 1;
        }
    }
}
/* localdecomp:end func_L01_003A4320 */


/* localdecomp:start func_L01_003A43F8 */
typedef struct { u8 p0[0x20]; u8 b20; u8 p21[0x89]; s16 hAA; } R_003A43F8;
extern s16 *D_L01_0021DE20_003A43F8[];
extern u8 *D_L01_001E001C_003A43F8;
__asm__(".extern D_L01_001E001C_003A43F8, 16");
extern s32 D_L01_001E0058_003A43F8;
/* Returns the first member of a moby group that is a Mecha-Tyhrranoid (class 0x18A2) in state
   0x10 (hidden), or 0 when there is none. */
R_003A43F8 *func_L01_003A43F8(s32 group) {
    s16 *member = D_L01_0021DE20_003A43F8[group];
    if ((group & 0xFF) != 0xFF && group <= D_L01_001E0058_003A43F8 && member != 0) {
        do {
            R_003A43F8 *moby = (R_003A43F8 *)(D_L01_001E001C_003A43F8 + ((*(u16 *)member & 0x7FFF) << 8));
            if (moby == 0) break;
            if (moby->hAA == 0x18A2 && moby->b20 == 0x10) return moby;
            member++;
            if (!((group & 0xFF) != 0xFF && group <= D_L01_001E0058_003A43F8 && member != 0)) break;
        } while (member[-1] >= 0 || member == D_L01_0021DE20_003A43F8[group]);
    }
    return 0;
}
/* localdecomp:end func_L01_003A43F8 */
