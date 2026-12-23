#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L30_00341D88 */
extern s32 func_L01_00452FB0(u8 *, u8 *, s32, s32, s32);
extern void func_L01_004450F0(u8 *, s32, s32);
extern void func_L24_0043C3B0(u8 *, s32, s32, s32, f32, f32);
extern f32 D_001A4C60[];

/* Hit handling for the beam enemy: a hit sends it to state 3 (dying), otherwise it is kept on
   the roster and target search; finally locks its y to the hero's, keeping it on the
   side-scrolling plane (probably). */
void func_L30_00341D88(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (func_L01_00452FB0(moby, pvars + 0x160, 0, 0, 0) != 0) {
        if (moby[0x20] != 3 && moby[0x20] != 0x42) {
            func_L01_004450F0(moby, 3, -1);
        }
    }
    if (moby[0x20] != 3 && moby[0x20] != 0x42) {
        func_L24_0043C3B0(moby, *(s32 *)(pvars + 0x290), 0, 0, 16.0f, 8.0f);
    }
    *(f32 *)(moby + 0x14) = D_001A4C60[1];
}
/* localdecomp:end func_L30_00341D88 */

/* localdecomp:start func_L30_00341E38 */
extern void func_003C2F58(u8 *, s32, u8 *);
extern s32 func_L30_00340E18(u8 *, u8 *, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32);

/* Sets up the beam enemy: hit reaction and walker settings scaled by its size, its home
   position, and the beam between joints 2 and 3. */
void func_L30_00341E38(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 size_scale = *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);

    pvars[0x170] = 3;
    pvars[0x1A8] = moby[0x95];
    pvars[0x38] = 3;
    *(f32 *)(pvars + 0xA4) = size_scale * 0.05f;
    *(f32 *)(pvars + 0x190) = 0.5f;
    *(f32 *)(pvars + 0x194) = 0.5f;
    *(f32 *)(pvars + 0x19C) = 0.4f;
    *(f32 *)(pvars + 0x74) = size_scale * 0.25f;
    *(f32 *)(pvars + 0x70) = size_scale * 0.5f;
    *(f32 *)(pvars + 0x78) = 0.4f;
    *(f32 *)(pvars + 0x7C) = 0.4f;
    *(f32 *)(pvars + 0x80) = 0.7853982f;
    *(f32 *)(pvars + 0x84) = 0.25132743f;
    *(f32 *)(pvars + 0x88) = 0.25132743f;
    *(f32 *)(pvars + 0xA0) = 0.5235988f;
    *(u128_t *)(pvars + 0x240) = *(u128_t *)(moby + 0x10);
    *(f32 *)(pvars + 0x90) = size_scale * 0.0012f;
    *(f32 *)(pvars + 0x94) = size_scale * 0.0012f;
    *(f32 *)(pvars + 0x98) = size_scale * 0.24000001f;
    *(f32 *)(pvars + 0x84) = 0.010053097f;
    *(f32 *)(pvars + 0x88) = 0.010053097f;
    *(f32 *)(pvars + 0x8C) = 0.50265485f;
    *(s32 *)(pvars + 0xA8) |= 0x10;
    func_003C2F58(moby, 2, pvars + 0x2B0);
    func_003C2F58(moby, 3, pvars + 0x2C0);
    *(s32 *)(pvars + 0x2A0) = func_L30_00340E18(pvars + 0x2B0, moby, pvars + 0x2C0, 0x32, 0x32, 0x14, 5, 0xFF0808,
                                            0.2f, 0.22f, 0.1f, 1.3f, 0xFF0808, 1, -1, 1);
    *(s32 *)(pvars + 0x298) = 0;
}
/* localdecomp:end func_L30_00341E38 */

/* localdecomp:start func_L30_00342030 */
extern void func_L01_0043A430(void *, s32, void *);
extern void func_0038D750(void *, s32, f32);
extern f32 func_0038DB00(f32, f32);

/* Hooks a joint layer on the moby's point 0 once and spins it about axis 2 by 10 degrees a
   frame. */
void func_L30_00342030(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    if (pvars[0x251] == 0) {
        func_L01_0043A430(moby, 0, pvars + 0x250);
    }
    func_0038D750(pvars + 0x260, 2, *(f32 *)(pvars + 0x29C));
    *(f32 *)(pvars + 0x29C) = func_0038DB00(*(f32 *)(pvars + 0x29C), 0.17453293f);
}
/* localdecomp:end func_L30_00342030 */

/* localdecomp:start func_L30_00342090 */
extern void func_L01_00446780(u8 *, u8 *, s32, s32, s32, s32, f32, f32, f32);

/* Damages everything within 1 unit of the given point on the moby's behalf, with the strength
   taken from the byte at pvars +0x44. The second argument is not used. */
void func_L30_00342090(u8 *moby, s32 damage, u8 *center) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    func_L01_00446780(moby, center, 0x10001, 0, 1, 0, 1.0f, (f32)pvars[0x44], 0.0f);
}
/* localdecomp:end func_L30_00342090 */

/* localdecomp:start func_L30_003420E0 */
#include "vu0.h"
extern f32 D_001A4C60[];
__asm__(".extern D_L30_001DCE24, 4");
extern s32 D_L30_001DCE24;
__asm__(".extern D_L30_001DCE30, 2");
extern s16 D_L30_001DCE30;
__asm__(".extern D_L30_001DCE38, 4");
extern f32 D_L30_001DCE38;
extern u8 D_L30_001D66B0[8];
extern u8 D_001A4BE0[];
extern s32 func_L01_004561B8(u8 *);
extern void func_003A52A0(s32, s32, void *);
extern void func_003C2880(void *);
extern void func_L01_004AA7E8(void *, s32);
extern s32 func_L30_0034D8D8(void *, f32);
extern void func_L01_004450F0(u8 *, s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L30_003427F8(u8 *);
extern s32 func_L30_00342980(u8 *);
extern void func_L30_00342A08(u8 *);
extern f32 func_0038CF00(void *, void *);
extern void func_L30_0034CB68(u8 *, s32, s32, s32, u128_t *, s32, f32, f32);
extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L30_00342600(u8 *);


/* Update of a vid-comic enemy that patrols, attacks and then rushes the hero, exploding when
   close (state 4). State 0x42 is dead: it returns home and is removed, or hides until its home
   has left the view and come back. */
void func_L30_003420E0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 flags;

    switch (moby[0x20]) {
    case 0x42:
        if (func_L01_004561B8(moby)) {
            *(u128_t *)(moby + 0x10) = *(u128_t *)(pvars + 0x50);
            func_003A52A0(2, 0, moby);
            flags = *(s32 *)(pvars + 0x84);
            *(s32 *)(pvars + 0x84) = flags & ~4;
            if ((flags & 2) || ((pvars[0x84] ^ 1) & 1)) {
                func_003C2880(moby);
                return;
            }
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
            func_L01_004AA7E8(moby, 1);
        }
        if (func_L30_0034D8D8(moby + 0x10, 1.5f) != 0) {
            flags = *(s32 *)(pvars + 0x84);
            if (flags & 1) {
                if (flags & 4) {
                u8 *class_data;
                *(u16 *)(moby + 0x34) &= 0xFFBE;
                class_data = *(u8 **)(moby + 0x24);
                *(u16 *)(moby + 0x34) |= *(u16 *)(class_data + 0x44) & 0x1000;
                *(s32 *)(moby + 0x98) = *(s32 *)(class_data + 0x10);
                func_L01_004450F0(moby, 0, -1);
                }
            }
        } else {
            *(s32 *)(pvars + 0x84) |= 4;
        }
        break;
    case 1:
        if (func_L01_004561B8(moby) && moby[0x43] != 1) {
            func_003C3A10(moby, 1, 0, (D_L30_001DCE24 * 5 + 2) / 6);
        }
        func_L30_003427F8(moby);
        if (func_L30_00342980(moby)) {
            func_L30_00342A08(moby);
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    case 2:
        if (func_L01_004561B8(moby) && moby[0x43] != 5) {
            func_003C3A10(moby, 5, 0, (D_L30_001DCE24 * 5 + 2) / 6);
        }
        if (__builtin_fabsf(D_001A4C60[0] - *(f32 *)(moby + 0x10)) <= *(f32 *)(pvars + 0x78)) {
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    case 0:
        if (*(s16 *)(pvars + 4) <= 0) {
            *(s16 *)(pvars + 4) = D_L30_001DCE30;
        }
        *(s16 *)(pvars + 0x4C) = 4;
        *(s16 *)(pvars + 0x4E) = 0xF;
        *(f32 *)pvars = (f32)*(s16 *)(pvars + 4);
        *(u128_t *)(pvars + 0x50) = *(u128_t *)(moby + 0x10);
        *(f32 *)(pvars + 0x70) = *(f32 *)(moby + 0x2C) * 1.6f / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
        *(f32 *)(pvars + 0x74) = *(f32 *)(moby + 0x2C) * 1.6f / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
        *(s32 *)(pvars + 0x80) = 0;
        if (*(s32 *)(pvars + 0x84) & 2) {
            func_L01_004450F0(moby, 5, -1);
        } else {
            qzero(pvars + 0x60);
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 3:
        if (func_L01_004561B8(moby) && moby[0x43] != 2) {
            func_003C3A10(moby, 2, 0, (D_L30_001DCE24 * 5 + 2) / 6);
        }
        if (moby[0x60] & 2) {
            func_L01_004450F0(moby, 4, -1);
        }
        break;
    case 4:
        if (func_L01_004561B8(moby) && moby[0x43] != 4) {
            func_003C3A10(moby, 4, 0, (D_L30_001DCE24 * 5 + 2) / 6);
        }
        {
            f32 speed = *(f32 *)(pvars + 0x60);
            *(f32 *)(pvars + 0x60) = D_001A4C60[0] < *(f32 *)(moby + 0x10) ? speed - D_L30_001DCE38 : speed + D_L30_001DCE38;
        }
        func_L30_003427F8(moby);
        if (func_0038CF00(D_001A4BE0 + 0x80, moby + 0x10) < *(f32 *)(pvars + 0x7C)) {
            func_L30_0034CB68(moby, (s32)D_L30_001D66B0, 1, -1, 0, 0, (f32)pvars[0x14], *(f32 *)(pvars + 0x7C) * 1.5f);
            func_L01_003303B8(moby + 0x10, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, *(f32 *)(pvars + 0x7C) / 3.0f, 1.0f, 0.0f, 0.0f,
                              1, 1, 0, 0, 1, 1, 0, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                              0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            func_L01_004450F0(moby, 0x42, -1);
        }
        break;
    case 5:
        func_L01_004561B8(moby);
        func_L01_004450F0(moby, 1, -1);
        break;
    }
    func_L30_00342600(moby);
}
/* localdecomp:end func_L30_003420E0 */

/* localdecomp:start func_L30_00342600 */
extern f32 D_001A4C64[];
__asm__(".extern D_L30_001DCE34, 4");
extern s32 D_L30_001DCE34;
extern s32 func_0038CAD0(void *);
extern void func_L01_0044ABD0(void *, void *);
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_003C4A40(void *, void *);
extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_004450F0(u8 *, s32, s32);
extern s32 func_L30_0034D8D8(void *, f32);

/* Damage handling for the exploding enemy: a hit takes its damage from the health at pvars +0
   and flashes it, exploding it at zero. Also pins its y to the hero's and, for respawning ones,
   retires it once it leaves the view. */
void func_L30_00342600(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hit;
    f32 damage;

    func_0038CAD0(pvars + 0x80);
    func_L01_0044ABD0(moby, pvars + 0x40);
    hit = (u8 *)func_L01_00447490(moby, 0x10000, 0);
    if (hit != 0) {
        moby[0xA8] = 0xFF;
        damage = *(f32 *)(hit + 0x2C);
        if (damage > 0.0f && moby[0x20] != 0x42 && *(s32 *)(pvars + 0x80) == 0) {
            pvars[0x47] = 0xFF;
            *(f32 *)pvars -= damage;
            func_003C4A40(moby, pvars + 0x40);
            *(s32 *)(pvars + 0x80) = D_L30_001DCE34;
            if (*(f32 *)pvars <= 0.0f) {
                func_L01_003303B8(moby + 0x10, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, *(f32 *)(pvars + 0x7C) / 3.0f, 1.0f, 0.0f, 0.0f,
                                  1, 1, 0, 0, 1, 1, 0, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                                  0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                func_L01_004450F0(moby, 0x42, -1);
            }
        }
    }
    *(f32 *)(moby + 0x14) = D_001A4C64[0];
    if (moby[0x20] != 0x42 && (*(s32 *)(pvars + 0x84) & 1) && !func_L30_0034D8D8(moby + 0x10, 1.5f)) {
        func_L01_004450F0(moby, 0x42, -1);
    }
}
/* localdecomp:end func_L30_00342600 */
