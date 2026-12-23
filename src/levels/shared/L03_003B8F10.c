#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L03_003B8F10 */
extern f32 func_003824E0(f32, f32);
extern s32 func_00382468(s32);
extern u8 *func_L01_0046B458(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, s32 delay, f32 unk);
extern u8 D_L03_001D66B0[8];

/* Spawns one sparkle particle at the moby, of random size and spin direction. */
void func_L03_003B8F10(u8 *moby) {
    f32 size = func_003824E0(1.0f, 2.0f);
    s32 spin = func_00382468(2);
    if (spin == 0) {
        spin--;
    }
    func_L01_0046B458(moby + 0x10, 0x11, size * 0.3f, size, 0x88202080, 0, spin, D_L03_001D66B0, 0, 0.0f);
}
/* localdecomp:end func_L03_003B8F10 */

/* localdecomp:start func_L03_003B8FA0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003B8FA0;
extern void func_L01_00443B88(f32 *, f32, f32);

/* Spawns a burst of n pairs of sparkle particles in two colors, flying out from a point in
   random directions and spinning opposite ways. */
void func_L03_003B8FA0(V4_003B8FA0 *center, s32 count, s32 color_a, s32 color_b) {
    V4_003B8FA0 pos;
    V4_003B8FA0 vel;
    f32 size;
    s32 spin;
    u8 *p;
    u8 *origin_ptr = (u8 *)&pos;
    s32 i;

    pos = *center;
    for (i = 0; i < count; i++) {
        size = func_003824E0(1.0f, 2.0f);
        spin = func_00382468(2);
        if (spin == 0) {
            spin--;
        }
        func_L01_00443B88((f32 *)&vel, 0.05f, 0.25f);
        p = func_L01_0046B458(origin_ptr, 0x11, size * 0.1f, size, color_a, 0, spin, &vel, 0, 0.0028800003f);
        if (p != 0) {
            p[9] = 0x74;
        }
        p = func_L01_0046B458(origin_ptr, 0x11, size * 0.07f, size * 0.7f, color_b, 1, -spin, &vel, 0, 0.0028800003f);
        if (p != 0) {
            p[9] = 0x74;
        }
    }
}
/* localdecomp:end func_L03_003B8FA0 */

/* localdecomp:start func_L03_003B9130 */
extern void func_L01_00443B88(f32 *, f32, f32);
extern void func_0038CE20(void *, void *, f32);
__asm__(".extern D_L03_001DEA8C, 4");
__asm__(".extern D_L03_001DEA90, 4");
__asm__(".extern D_L03_001DEA94, 4");
__asm__(".extern D_L03_001DEA98, 4");
extern f32 D_L03_001DEA8C;
extern f32 D_L03_001DEA90;
extern u8 D_L03_001DEA94;
extern f32 D_L03_001DEA98;

typedef struct {
    u8 *m;
    s32 w4;
    s16 h8;
    u16 hA;
    s32 pad0C;
    f32 v10[3];
} Ctl_3B9130;

/* Particle update for a shot's trail: gives a new particle a random velocity, then places it
   that velocity times its age from the shot and fades it. */
void func_L03_003B9130(u8 *particle, Ctl_3B9130 *source) {
    u8 *moby;
    vu0_v4 offset;
    s32 i;
    f32 age;
    f32 c;
    s32 w;
    if (source == 0) {
        return;
    }
    moby = source->m;
    w = source->w4;
    if (moby == 0 || w == 0) {
        return;
    }
    if ((u8)(moby[0x20] + 2) < 2) {
        *(s16 *)(particle + 0xA) = 0;
        return;
    }
    if (source->hA & 1) {
        particle[2] = D_L03_001DEA94;
        *(vu0_q *)(particle + 0x10) = *(vu0_q *)(moby + 0x10);
        func_L01_00443B88(&offset.x, D_L03_001DEA8C * 0.020000001f, D_L03_001DEA90 * 0.020000001f);
        c = D_L03_001DEA98 * 210000.0f;
        source->v10[0] = offset.x;
        source->v10[1] = offset.y;
        source->v10[2] = offset.z;
        *(u32 *)(particle + 4) = 0x88202080;
        *(f32 *)(particle + 0xC) = c;
    }
    *(u32 *)(particle + 4) = (*(u32 *)(particle + 4) & 0xFFFFFF) | ((s32)((f32)*(s16 *)(particle + 0xA) * 128.0f / (f32)source->h8) << 24);
    for (i = 0; i < 3; i++) {
        (&offset.x)[i] = source->v10[i];
    }
    age = (f32)(source->h8 - *(s16 *)(particle + 0xA));
    if (age < 1.0f) {
        age = 1.0f;
    }
    func_0038CE20(&offset, &offset, age);
    vec_add_ab(particle + 0x10, moby + 0x10, &offset);
}
/* localdecomp:end func_L03_003B9130 */

/* localdecomp:start func_L03_003B92E8 */
#include "vu0.h"

extern void func_003C2F58(u8 *, s32, u8 *);

typedef struct {
    vu0_q v0;
    void *p10;
    s32 i14;
    u8 b18;
    u8 b19;
    u16 h1A;
    f32 f1C;
    s32 i20;
} __attribute__((aligned(16))) Coll_3B92E8;

typedef struct {
    u8 pad0[0x18];
    u8 *f18;
} G_3B92E8_003B92E8;

extern s32 func_003A52A0(s32, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00446748_003B92E8(void *, void *, s32, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern s32 func_L01_003FB640_003B92E8(void *, s32, void *, f32);
extern f32 func_0038CF38(void *, void *);
extern s32 func_L01_004AAC98_003B92E8(s32, s32, void *, s32);
extern void func_003A4F28(s32);
extern void func_003C2880(void *);
extern void func_L01_00404808_003B92E8(void *, void *);
extern void func_L03_003B97E0_003B92E8(u8 *a0);
extern u8 D_001A30B0[];
extern G_3B92E8_003B92E8 D_L03_001E9200_003B92E8;
extern s32 D_L03_001D6694_003B92E8;
__asm__(".extern D_L03_001D6694_003B92E8, 16");

static __inline__ void stop_3B92E8(u8 *m, u8 *s) {
    s32 id = *(s32 *)(s + 0x38);
    if (id != -1) {
        u8 *c = D_001A30B0 + id * 0x80;
        if (*(u8 **)(c + 0xDC) == *(u8 **)(m + 0xB8) && c[0xD0] != 0) {
            func_003A4F28(id);
        }
    }
    *(s32 *)(s + 0x38) = -1;
    func_003C2880(m);
}

/* Update of the grabber (class 0x1C19): extends down its lane until it hits a projectile or
   reaches the end, latching onto a pickup, then pulls back; on return the pickup counts as
   collected. */
void func_L03_003B92E8(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *c;
    u8 *owner;
    u8 *target;
    s32 slot;
    vu0_v4 path;
    vu0_v4 previous_pos;
    Coll_3B92E8 coll;

    if (moby[0x20] == 0) {
        slot = *(s32 *)(vars + 0x38);
        if (slot == -1 || *(u8 **)((c = D_001A30B0 + slot * 0x80) + 0xDC) != *(u8 **)(moby + 0xB8) || c[0xD0] == 0) {
            *(s32 *)(vars + 0x38) = func_003A52A0(6, 4, *(u8 **)(moby + 0xB8));
        }
        func_003C2F58(*(u8 **)(vars + 0x30), *(s32 *)(vars + 0x34), vars + 0x10);
        func_003C2F58(*(u8 **)(vars + 0x30), *(s32 *)(vars + 0x34) - 0x20, vars);
        if (*(s32 *)(vars + 0x28) == 0) {
            *(f32 *)(vars + 0x2C) += *(f32 *)(vars + 0x20);
        } else {
            *(f32 *)(vars + 0x2C) -= *(f32 *)(vars + 0x20);
        }
        *(vu0_q *)&previous_pos = *(vu0_q *)(moby + 0x10);
        vec_sub_ba(&path, vars, vars + 0x10);
        func_0038CF68(&path, &path, *(f32 *)(vars + 0x2C));
        vec_add_ab(moby + 0x10, vars + 0x10, &path);
        func_L01_00446748_003B92E8(&coll, moby, 1, 1.0f);
        coll.h1A = *(u16 *)(moby + 0xAA);
        if (*(s32 *)(vars + 0x28) == 0) {
            if (func_003D3CB0(&previous_pos, moby + 0x10, 0, moby, &coll) != 0 ||
                func_L01_003FB640_003B92E8(moby + 0x10, 0, moby, 0.3f) != 0) {
                if (D_L03_001E9200_003B92E8.f18 != 0 && (*(s16 *)(D_L03_001E9200_003B92E8.f18 + 0xAA) == 0x1C04 ||
                                                 *(s16 *)(D_L03_001E9200_003B92E8.f18 + 0xAA) == 0x1C06)) {
                    *(s32 *)(vars + 0x28) = 1;
                    target = D_L03_001E9200_003B92E8.f18;
                    if (*(s16 *)(target + 0xAA) == 0x1C04 && *(s32 *)(*(u8 **)(target + 0x68) + 0x24) == 1) {
                        *(u8 **)(vars + 0x24) = target;
                        target[0x20] = 1;
                        *(s32 *)(*(u8 **)(vars + 0x24) + 0x98) = 0;
                    }
                    return;
                }
            }
        }
        if ((*(s32 *)(vars + 0x28) == 0 && func_0038CF38(moby + 0x10, vars) <= *(f32 *)(vars + 0x20) * 0.88f) ||
            (*(s32 *)(vars + 0x28) == 1 && func_0038CF38(moby + 0x10, vars + 0x10) <= *(f32 *)(vars + 0x20) * 0.88f)) {
            target = *(u8 **)(vars + 0x24);
            if (target != 0) {
                target[0x20] = 2;
                owner = *(u8 **)(moby + 0xB8);
                if (owner != 0 && *(s16 *)(owner + 0xAA) == 0x1AE0) {
                    func_L01_004AAC98_003B92E8(7, 0, owner, 0x1AE0);
                }
            }
            stop_3B92E8(moby, vars);
            return;
        }
        func_L01_00404808_003B92E8(func_L03_003B97E0_003B92E8, moby);
        if (*(u8 **)(vars + 0x24) != 0) {
            *(vu0_q *)(*(u8 **)(vars + 0x24) + 0x10) = *(vu0_q *)(moby + 0x10);
        }
    } else if (moby[0x20] == 1) {
        if (D_L03_001D6694_003B92E8 != 7) {
            stop_3B92E8(moby, vars);
        }
    }
}
/* localdecomp:end func_L03_003B92E8 */

/* localdecomp:start func_L03_003B9688 */
typedef int u128_3B9760 __attribute__((mode(TI)));
extern u8 *func_003C24B0(s32, s32);
extern void func_003C2F58(u8 *, s32, u8 *);

/* Fires the grabber (class 0x1C19) down the lane at the given joint and speed. */
u8 *func_L03_003B9688(u8 *owner, s32 joint, f32 speed) {
    u8 *grabber = func_003C24B0(0x1C19, 0x80);
    if (grabber != 0) {
        u8 *vars = *(u8 **)(grabber + 0x68);
        u8 *owner_vars;
        grabber[0x30] = 0xFF;
        *(s16 *)(grabber + 0x32) = 0x40;
        grabber[0x31] = 1;
        *(u8 **)(grabber + 0xB8) = owner;
        *(f32 *)(vars + 0x20) = speed * 0.020000001f;
        *(s32 *)(vars + 0x28) = 0;
        *(s32 *)(vars + 0x2C) = 0;
        *(s32 *)(vars + 0x34) = joint;
        owner_vars = *(u8 **)(owner + 0x68);
        func_003C2F58(*(u8 **)owner_vars, joint, vars + 0x10);
        func_003C2F58(*(u8 **)owner_vars, joint - 0x20, vars);
        *(s32 *)(vars + 0x30) = *(s32 *)owner_vars;
        *(u128_3B9760 *)(grabber + 0x10) = *(u128_3B9760 *)(vars + 0x10);
    }
    return grabber;
}
/* localdecomp:end func_L03_003B9688 */

/* localdecomp:start func_L03_003B9760 */
extern void func_003D9508(u8 *, s32, u32, s32, f32, f32, f32);
__asm__(".extern D_L03_001DEAA0, 4");
__asm__(".extern D_L03_001DEAA4, 4");
extern s32 D_L03_001DEAA0;
extern s32 D_L03_001DEAA4;

/* Draws two billboards at a point: a larger one in the given color and a smaller green one. */
void func_L03_003B9760(u8 *position, u32 color) {
    u128_3B9760 v = *(u128_3B9760 *)position;
    func_003D9508((u8 *)&v, D_L03_001DEAA0, color, 1, 0.75f, 0.0f, 0.0f);
    func_003D9508((u8 *)&v, D_L03_001DEAA4, 0x8020F020, 1, 0.5f, 0.08f, 0.0f);
}
/* localdecomp:end func_L03_003B9760 */

/* localdecomp:start func_L03_003B97E0 */
extern void func_L03_003B9760(u8 *a0, u32 a1);
extern void func_L01_0040A8C0(u128_3B9760 *a, u128_3B9760 *b, s32 c, s32 d, u32 c0, u32 c1, u32 c2, u32 c3, f32 f0, f32 f1, f32 f2);
__asm__(".extern D_L03_001DEAA8, 4");
extern u32 D_L03_001DEAA8;

/* Draw callback of the grabber: draws its two ends (the tip only while extending) and the beam
   between them. */
void func_L03_003B97E0(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    u128_3B9760 start;
    u128_3B9760 end;
    if (*(s32 *)(vars + 0x28) == 0) {
        start = *(u128_3B9760 *)(moby + 0x10);
        func_L03_003B9760((u8 *)&start, 0x80288020);
    }
    start = *(u128_3B9760 *)(vars + 0x10);
    func_L03_003B9760((u8 *)&start, 0x80288020);
    start = *(u128_3B9760 *)(vars + 0x10);
    end = *(u128_3B9760 *)(moby + 0x10);
    func_L01_0040A8C0(&start, &end, 0x1C, 1, D_L03_001DEAA8, D_L03_001DEAA8, D_L03_001DEAA8, D_L03_001DEAA8, 0.4f, 1.0f, 0.0f);
}
/* localdecomp:end func_L03_003B97E0 */

/* localdecomp:start func_L03_003B9898 */
extern s32 D_L03_001DF4C0;
extern s32 func_L03_0043F5D0(s32, s32, f32);

/* Update of a cover segment (class 0x1C3E): copies the parent's +0x38 value and pulses its glow
   color. */
void func_L03_003B9898(u8 *moby) {
    u8 *parent = *(u8 **)(moby + 0xB8);
    s32 n;
    f32 phase;
    if (parent != 0) {
        *(long *)(moby + 0x38) = *(long *)(parent + 0x38);
    }
    n = 100;
    phase = (f32)(D_L03_001DF4C0 % n) * 6.2831855f / (f32)n - 3.1415927f;
    *(u16 *)(moby + 0x34) &= 0xFF7F;
    *(s32 *)(moby + 0x78) = func_L03_0043F5D0(0x55200000, 0x55100000, phase);
}
/* localdecomp:end func_L03_003B9898 */

/* localdecomp:start func_L03_003B9938 */
typedef int u128_t __attribute__((mode(TI)));

extern u8 *func_003C24B0(s32 a, s32 b);

/* Spawns a cover segment (class 0x1C3E) with the parent's position and rotation and returns it. */
u8 *func_L03_003B9938(u8 *parent) {
    u8 *segment = func_003C24B0(7230, 128);
    if (segment != 0) {
        *(u8 *)(segment + 48) = 255;
        *(u16 *)(segment + 52) &= ~0x80;
        *(s16 *)(segment + 50) = 64;
        *(u8 *)(segment + 49) = 1;
        *(u8 **)(segment + 184) = parent;
        *(u128_t *)(segment + 16) = *(u128_t *)(parent + 16);
        *(u128_t *)(segment + 240) = *(u128_t *)(parent + 240);
    }
    return segment;
}
/* localdecomp:end func_L03_003B9938 */
