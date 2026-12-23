#include "common.h"
#include "vu0.h"

typedef struct { u8 pad0[0x98]; s32 f98; } Slot_3626F0;

/* localdecomp:start func_L04_00362568 */
typedef struct {
    u8 pad0[0x47];
    u8 b47;
    u8 *p48;
} S_362568;
extern s32 D_001D545C_sda;
__asm__(".extern D_001D545C_sda, 4");
extern s32 D_L04_001D67AC_00362568;
__asm__(".extern D_L04_001D67AC_00362568, 4");
extern s32 D_L04_001D67AC;
__asm__(".extern D_L04_001D67AC, 16");
extern s32 D_L04_001D67B4_00362568;
__asm__(".extern D_L04_001D67B4_00362568, 4");
extern s32 D_L04_001D67B4;
__asm__(".extern D_L04_001D67B4, 16");
extern s32 D_L04_001D67C0_00362568;
__asm__(".extern D_L04_001D67C0_00362568, 4");
extern s32 D_L04_001D67C0;
__asm__(".extern D_L04_001D67C0, 16");
extern s32 D_L04_001DD6C8;
__asm__(".extern D_L04_001DD6C8, 4");
extern void func_L01_00459C50(s32);
extern void func_003C2880(s32);
extern void func_L01_004443E8(u8 *, s32, s32);
/* Handles a Tyhrranoid's death: counts kills toward skill points by level, killer class or
   weapon, removes its gun and credits the kill. */
void func_L04_00362568(u8 *moby) {
    S_362568 *pvars = *(S_362568 **)(moby + 0x68);
    if (pvars == 0) {
        return;
    }
    if (D_001D545C_sda == 4 && pvars->p48 != 0 && (*(s16 *)(pvars->p48 + 0xAA) == 0x185E || *(s16 *)(pvars->p48 + 0xAA) == 0x11C1)) {
        D_L04_001D67AC_00362568 = D_L04_001D67AC + 1;
        if (D_L04_001D67AC_00362568 >= 0x19) {
            func_L01_00459C50(6);
        }
    } else if (D_001D545C_sda == 0xC && pvars->p48 != 0 && pvars->b47 == 9) {
        D_L04_001D67B4_00362568 = D_L04_001D67B4 + 1;
        if (D_L04_001D67B4_00362568 >= 0x14) {
            func_L01_00459C50(0xF);
        }
    } else if (D_001D545C_sda == 0x12 && pvars->p48 != 0 && (*(s16 *)(pvars->p48 + 0xAA) == 0x185E || *(s16 *)(pvars->p48 + 0xAA) == 0x11C1)) {
        D_L04_001D67C0_00362568 = D_L04_001D67C0 + 1;
        if (D_L04_001D67C0_00362568 >= 0x14) {
            func_L01_00459C50(0x15);
        }
    }
    if (*(s32 *)((u8 *)pvars + 0x2FC) != 0) {
        func_003C2880(*(s32 *)((u8 *)pvars + 0x2FC));
        *(s32 *)((u8 *)pvars + 0x2FC) = 0;
        *(s32 *)((u8 *)pvars + 0x240) = 0;
    }
    if (*(s32 *)((u8 *)pvars + 0x4F8) != 0 && pvars->b47 == 0x6F) {
        D_L04_001DD6C8++;
        if (D_L04_001DD6C8 >= 10) {
            func_L01_00459C50(0xD);
        }
    }
    func_L01_004443E8(moby, 0, 3);
}
/* localdecomp:end func_L04_00362568 */

/* localdecomp:start func_L04_003626F0 */
extern void func_0038CAD0(void *p);
extern void func_0038CB00(void *p);
extern void func_003C7C38(void *p);
extern void func_L01_00451DF8(void *a, void *b, s32 c, s32 d, f32 e);
extern void func_L01_0044E850(void *a, void *b, s32 c, f32 d, f32 e);

/* Per-frame upkeep after the state table runs: ticks two timers, turns off collision on the
   eight attached mobys, advances the state timer and drives two joint layers. */
void func_L04_003626F0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    Slot_3626F0 **part = (Slot_3626F0 **)(pvars + 0x4B0);
    s32 i;
    func_0038CAD0(pvars + 0x2F0);
    func_0038CB00(pvars + 0x2F4);
    for (i = 7; i >= 0; i--) {
        if (*part != 0) {
            (*part)->f98 = 0;
            func_003C7C38(*part);
        }
        part++;
    }
    if (*(u16 *)(moby + 0x96) < 0xFFFF) {
        *(u16 *)(moby + 0x96) += 1;
    }
    func_L01_00451DF8(moby, pvars + 0x260, 2, 1, 2.5f);
    func_L01_0044E850(moby, pvars + 0x390, 1, 0.0432f, 0.43200004f);
}
/* localdecomp:end func_L04_003626F0 */

/* localdecomp:start func_L04_003627C8 */
extern u16 *D_L04_0021C9A0[];
extern u8 *D_L04_001DFD9C;
__asm__(".extern D_L04_001DFD9C, 16");
extern s32 D_L04_001DFDD8;
extern void func_L01_00445BE0(s32 a, s32 b);

/* Alerts the Tyhrranoid's group: raises the group alert and sets the alerted flag in the pvars
   of the group's mobys of its class, class 0x16BD and class 0x1B39. */
void func_L04_003627C8(u8 *moby) {
    u16 *entry;
    u8 *member;
    s16 member_class;
    if (moby[0x21] == 0xFF)
        return;
    func_L01_00445BE0(moby[0x21], 0);
    entry = D_L04_0021C9A0[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= D_L04_001DFDD8 && entry != 0 &&
           ((s16)entry[-1] >= 0 || entry == D_L04_0021C9A0[moby[0x21]])) {
        member = D_L04_001DFD9C + ((*entry & 0x7FFF) << 8);
        if (member == 0)
            break;
        member_class = *(s16 *)(member + 0xAA);
        if (member_class == *(s16 *)(moby + 0xAA))
            *(s32 *)(*(u8 **)(member + 0x68) + 0x2F8) = 1;
        else if (member_class == 0x16BD)
            *(s32 *)(*(u8 **)(member + 0x68) + 0x2E8) = 1;
        else if (member_class == 0x1B39)
            *(s32 *)(*(u8 **)(member + 0x68) + 0x3E4) = 1;
        entry++;
    }
}
/* localdecomp:end func_L04_003627C8 */

/* localdecomp:start func_L04_003628D8 */
extern s32 D_L04_001DFDD8_003628D8;
__asm__(".extern D_L04_001DFDD8_003628D8, 16");

/* Returns the first Three-Eyed Tyhrranoid of group n that is in state 0x1A (waiting, hidden), or
   0. */
u8 *func_L04_003628D8(s32 group) {
    u16 *entry;
    u8 *member;
    entry = D_L04_0021C9A0[group];
    for (;;) {
        if ((group & 0xFF) == 0xFF) break;
        if (D_L04_001DFDD8_003628D8 < group) break;
        if (entry == 0) break;
        if ((s16)entry[-1] < 0 && entry != D_L04_0021C9A0[group]) break;
        member = D_L04_001DFD9C + ((*entry & 0x7FFF) << 8);
        if (member == 0)
            break;
        if (*(s16 *)(member + 0xAA) == 0x16E5 && member[0x20] == 0x1A)
            return member;
        entry++;
    }
    return 0;
}
/* localdecomp:end func_L04_003628D8 */

/* localdecomp:start func_L04_003629A8 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) W4_003629A8;
typedef struct { char p0[0x10]; s32 f10; char p1[0x10]; f32 f24; char p2[0x1c]; u16 f44; } C_003629A8;
typedef struct Q_003629A8 { char p0[0x20]; u8 f20; char p21[2]; u8 f23; C_003629A8 *f24; char p28[4]; f32 f2c; char p30[4]; u16 f34; char p36[0x32]; struct P_003629A8 *f68; char p6c[0x2c]; s32 f98; } Q_003629A8;
typedef struct { char p0[0x10]; W4_003629A8 f10; char p1[0xa0]; W4_003629A8 fC0; char p2[0x20]; W4_003629A8 fF0; } R_003629A8;
typedef struct P_003629A8 { char p0[0xC0]; W4_003629A8 fC0; char p1[0x28]; s32 f0F8; s32 f0FC; s32 f100; char p2[0x14]; f32 f118; char p3[4]; f32 f120; char p4[0x24]; s32 f148; char p5[0x1B0]; Q_003629A8 *f2FC; char p6[0x78]; s32 f378; f32 f37C; } P_003629A8;
__asm__(".extern D_L04_001DD750_003629A8, 4");
__asm__(".extern D_L04_001DD748_003629A8, 4");
__asm__(".extern D_L04_001DD74C_003629A8, 4");
__asm__(".extern D_L04_001DD760_003629A8, 4");
__asm__(".extern D_L04_001DD73C_003629A8, 4");
__asm__(".extern D_L04_001DD738_003629A8, 4");
extern f32 D_L04_001DD750_003629A8;
extern f32 D_L04_001DD748_003629A8;
extern f32 D_L04_001DD74C_003629A8;
extern f32 D_L04_001DD760_003629A8;
extern f32 D_L04_001DD73C_003629A8;
extern s32 D_L04_001DD738_003629A8;
extern void func_0038D308(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_0044FD88(void *, void *, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C3938(void *, s32, s32);

/* Brings a waiting Tyhrranoid into play at a position with a yaw: restores its collision, scale
   and gun, gives it a forward launch velocity and fade, and puts it in state 0x1B. */
void func_L04_003629A8(Q_003629A8 *moby, W4_003629A8 *position, s32 a2, f32 yaw) {
    W4_003629A8 angles;
    P_003629A8 *pvars;
    s32 fade;
    qzero(&angles);
    pvars = moby->f68;
    angles.z = yaw;
    ((R_003629A8 *)moby)->f10 = *position;
    ((R_003629A8 *)moby)->fF0 = angles;
    func_0038D308((char *)moby + 0xC0, &angles);
    moby->f34 = (moby->f34 & 0xFFBE);
    moby->f34 |= moby->f24->f44 & 0x1000;
    moby->f98 = moby->f24->f10;
    pvars->f37C = D_L04_001DD750_003629A8;
    moby->f2c = moby->f24->f24 * pvars->f37C;
    if (pvars->f2FC) {
        func_L01_0044FD88(moby, pvars->f2FC, 0, 0);
        pvars->f2FC->f34 &= 0xFFBE;
        pvars->f2FC->f34 |= pvars->f2FC->f24->f44 & 0x1000;
        pvars->f2FC->f98 = pvars->f2FC->f24->f10;
        pvars->f2FC->f2c = pvars->f2FC->f24->f24 * pvars->f37C;
    }
    pvars->f378 = a2;
    func_0038CE20((char *)pvars + 0x110, (char *)moby + 0xC0, D_L04_001DD748_003629A8 * 0.020000001f);
    pvars->f148 = -1;
    pvars->f100 = 0;
    pvars->f120 = D_L04_001DD748_003629A8 * 0.020000001f;
    pvars->f118 = D_L04_001DD74C_003629A8 * 0.020000001f;
    pvars->f0F8 = 0;
    pvars->f0FC = 0;
    qzero((char *)pvars + 0xC0);
    fade = (s32)(D_L04_001DD760_003629A8 * 0.020000001f * 127.0f);
    moby->f34 |= 0x2800;
    moby->f23 = fade;
    if (pvars->f2FC) {
        pvars->f2FC->f23 = fade;
        pvars->f2FC->f34 |= 0x2800;
    }
    func_L01_004450F0(moby, 0x1B, 8);
    func_003C3938(moby, D_L04_001DD738_003629A8, (s32)D_L04_001DD73C_003629A8);
}
/* localdecomp:end func_L04_003629A8 */

/* localdecomp:start func_L04_00362B88 */
/* Clears the word at pvar +0x378, which tyhrranoid_three_eyed_deploy sets from its third
   argument. */
void func_L04_00362B88(void *moby) {
    *(s32 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x378) = 0;
}
/* localdecomp:end func_L04_00362B88 */

/* localdecomp:start func_L04_00362B98 */
extern u8 *func_L01_00449050(void *, void *);
extern void func_003C3A10(void *, s32, s32, s32);

/* Copies the Tyhrranoid's settings from the source moby's pvars (model byte, targets, timing and
   switch indices), and a flag from its pool link, then resets the animation. */
void func_L04_00362B98(u8 *moby, u8 *source) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *link = func_L01_00449050(moby, source);
    u8 *source_pvars = *(u8 **)(source + 0x68);
    u8 *link_pvars = *(u8 **)(*(u8 **)(link + 8) + 0x68);
    f32 f;
    pvars[0x25D] = source_pvars[0x80];
    *(s32 *)(pvars + 0x2E0) = *(s32 *)(source_pvars + 0x0);
    f = *(f32 *)(source_pvars + 0x4);
    if (f > 0.0f) {
        *(f32 *)(pvars + 0x2E4) = f;
    }
    *(s32 *)(pvars + 0x2E8) = *(s32 *)(source_pvars + 0x8);
    f = *(f32 *)(source_pvars + 0xC);
    if (f > 0.0f) {
        *(f32 *)(pvars + 0x2EC) = f;
    }
    *(s32 *)(pvars + 0x300) = *(s32 *)(source_pvars + 0x14);
    *(s32 *)(pvars + 0x304) = *(s32 *)(source_pvars + 0x20);
    *(s32 *)(pvars + 0x38C) = *(s32 *)(source_pvars + 0x68);
    *(s32 *)(pvars + 0x308) = *(s32 *)(source_pvars + 0x24);
    *(s32 *)(pvars + 0x30C) = *(s32 *)(source_pvars + 0x10);
    *(s32 *)(pvars + 0x310) = *(s32 *)(source_pvars + 0x28);
    *(s32 *)(pvars + 0x314) = *(s32 *)(source_pvars + 0x2C);
    *(s32 *)(pvars + 0x318) = *(s32 *)(source_pvars + 0x1C);
    *(s32 *)(pvars + 0x31C) = *(s32 *)(source_pvars + 0x18);
    *(s32 *)(pvars + 0x4D0) = *(s32 *)(source_pvars + 0x74);
    *(s32 *)(pvars + 0x4D4) = *(s32 *)(source_pvars + 0x78);
    *(s32 *)(pvars + 0x500) = *(s32 *)(source_pvars + 0x88);
    *(s32 *)(pvars + 0x374) = *(s32 *)(link_pvars + 0x78);
    if (moby[0x43] != 0) {
        func_003C3A10(moby, 0, 0, 0);
    }
}
/* localdecomp:end func_L04_00362B98 */
