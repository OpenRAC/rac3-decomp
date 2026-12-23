#include "common.h"
#include "vu0.h"

typedef struct {
    f32 v[4];
} V4_003F5ED8;
typedef int u128_3F6DA0 __attribute__((mode(TI)));
typedef struct {
    f32 x, y, z, w;
} V_003F6ED8;

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L01_003F7CE0 */
extern s32 func_L01_00439A98(u8 *self, void *a, void *buf, s32 b);
extern void func_L01_004398C8(void *, s32, void *);
extern void func_003C5060(void *, void *, void *, s32);
extern void func_0038CE20(V_003F6ED8 *, V_003F6ED8 *, f32);

/* Sets up a debris moby's variables: velocity, spin quaternion, gravity (per second squared),
   lifetime in frames, bounce sound and mode. Also stores the pivot it turns about, in its own
   frame; modes 1 and 2 use bangle index and show only that one. */
void func_L01_003F7CE0(u8 *moby, s32 mode, s32 index, vu0_q *velocity, vu0_q *spin, s32 sound, s32 life, f32 gravity) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 center;
    gravity *= 0.00040000002f;
    *(s32 *)(moby + 0x98) = 0;
    *(u16 *)(moby + 0x34) |= 0x100;
    *(vu0_q *)pvars = *velocity;
    *(vu0_q *)(pvars + 0x10) = *spin;
    *(f32 *)(pvars + 0x38) = 0.45f;
    *(f32 *)(pvars + 0x3C) = 0.040000003f;
    *(f32 *)(pvars + 0x40) = 0.5f;
    *(f32 *)(pvars + 0x44) = 0.015707964f;
    *(f32 *)(pvars + 0x48) = gravity;
    *(f32 *)(pvars + 0x4C) = 0.0025132743f;
    *(s16 *)(pvars + 0x34) = life;
    pvars[0x5E] = sound;
    pvars[0x5D] = mode;
    pvars[0x58] = 0;
    pvars[0x5C] = 0;
    *(s32 *)(pvars + 0x30) = 0;
    switch (mode) {
    case 2:
        *(s16 *)(pvars + 0x36) = index;
        *(u16 *)(moby + 0x7C) = (1 << index) | 0x8000;
        pvars[0x58] = func_L01_00439A98(moby, pvars + 0x20, *(void **)(pvars + 0x30), index);
        vec_sub_ab(pvars + 0x20, pvars + 0x20, moby + 0x10);
        func_003C5060(moby, pvars + 0x20, pvars + 0x20, 0);
        break;
    case 0:
    case 3:
        func_0038CE20((V_003F6ED8 *)(pvars + 0x20), (V_003F6ED8 *)moby, 0.0009765625f);
        *(f32 *)(pvars + 0x2C) = *(f32 *)(moby + 0xC) * 0.0009765625f;
        vec_sub_ab(pvars + 0x20, pvars + 0x20, moby + 0x10);
        func_003C5060(moby, pvars + 0x20, pvars + 0x20, 0);
        break;
    case 1:
        *(s16 *)(pvars + 0x36) = index;
        *(u16 *)(moby + 0x7C) = (1 << index) | 0x8000;
        func_L01_004398C8(moby, index, &center);
        vec_sub_ab(pvars + 0x20, &center, moby + 0x10);
        func_003C5060(moby, pvars + 0x20, pvars + 0x20, 0);
        break;
    }
}
/* localdecomp:end func_L01_003F7CE0 */

/* localdecomp:start func_L01_003F7EE8 */
extern void func_L01_00450F00(u8 *self, void *out);
extern s32 func_L01_003F9080(u8 *m, V_003F6ED8 *out, s32 max);
extern s32 func_L01_00439A98(u8 *self, void *a, void *buf, s32 b);
extern s32 func_L01_003F8080(u8 *self);
extern s32 func_L01_003F8470_003F7EE8();
extern s32 func_L01_003F8478_003F7EE8();
extern s32 func_L01_003F8208(u8 *self);
extern s32 func_0038CB00(void *a);

/* Updates a debris moby by its mode and returns 1 when it is done: it came to rest or timed out
   (the conditions differ by mode), or it left the 2..1021 world bounds. */
s32 func_L01_003F7EE8(u8 *self) {
    f32 unused_out[4];
    u8 vertices[0x200];
    f32 tmp[4];
    u8 *pvars;
    s32 ret;
    f32 coordinate;

    ret = 0;
    pvars = *(u8 **)(self + 0x68);
    func_L01_00450F00(self, unused_out);
    switch (pvars[0x5D]) {
    case 0:
    case 2:
        if (pvars[0x5D] == 0) {
            pvars[0x58] = func_L01_003F9080(self, (V_003F6ED8 *)vertices, 0x20);
        } else {
            func_L01_00439A98(self, tmp, vertices, *(s16 *)(pvars + 0x36));
        }
        *(u8 **)(pvars + 0x30) = vertices;
        ret = func_L01_003F8080(self);
        if (pvars[0x5C] != 0 || func_0038CB00(pvars + 0x34) != 0) {
            ret = 1;
        }
        *(u8 **)(pvars + 0x30) = 0;
        break;
    case 4:
        ret = func_L01_003F8470_003F7EE8(self);
        break;
    case 5:
        ret = func_L01_003F8478_003F7EE8(self);
        break;
    case 1:
    case 3:
        ret = func_L01_003F8208(self);
        if (func_0038CB00(pvars + 0x34) != 0) {
            ret = 1;
        }
        break;
    }
    coordinate = *(f32 *)(self + 0x10);
    if (coordinate < 2.0f || coordinate > 1021.0f) {
        return 1;
    }
    coordinate = *(f32 *)(self + 0x14);
    if (coordinate < 2.0f || coordinate > 1021.0f) {
        return 1;
    }
    coordinate = *(f32 *)(self + 0x18);
    if (coordinate < 2.0f || coordinate > 1021.0f) {
        return 1;
    }
    return ret;
}
/* localdecomp:end func_L01_003F7EE8 */

/* localdecomp:start func_L01_003F8080 */
extern s32 func_L01_003F8F98(f32 *v, f32 *a, f32 *b, f32 scale, f32 min);
extern void func_L01_003F8620(u8 *self);
extern void func_L01_003F8480(u8 *self);
extern s32 func_L01_003F8820(u8 *self);
extern void func_0038CF68(void *a, void *b, f32 s);
extern void func_0038CE90(void *out, void *m, void *v);
extern void func_L01_003F8E78(u8 *self, void *a, void *b);
extern void func_003C5180(void *a, void *b, s32 c);

extern s32 func_003A52A0(s32 a, s32 b, u8 *c);
extern u32 func_L01_003F8B30(u8 *self, s32 a, void *b);
extern void func_L01_004AAFD0(s32 a, void *b);
extern u8 D_L01_001EAA40[];

/* One frame of a tumbling piece: moves it, and if a vertex hits something kicks its spin and
   bounces its velocity, recording the vertex as a resting contact once the bounce has died out.
   Returns 1 when three contacts hold it. */
s32 func_L01_003F8080(u8 *self) {
    V4_003F5ED8 a;
    V4_003F5ED8 b;
    u8 *pvars;
    u8 contact_count;
    s32 hit_vertex;
    s32 sound_handle;

    pvars = *(u8 **)(self + 104);
    contact_count = pvars[92];
    if (contact_count >= 3) {
        return 1;
    }
    if (contact_count != 0) {
        func_L01_003F8620(self);
    } else {
        func_L01_003F8480(self);
    }
    /* below, a is the spin kick (normal x velocity) and b the up direction at the moby */
    hit_vertex = func_L01_003F8820(self);
    if (hit_vertex != -1) {
        sound_handle = -1;
        func_0038CF68(D_L01_001EAA40, D_L01_001EAA40, 1.0f);
        func_0038CE90(&a, D_L01_001EAA40, pvars);
        func_L01_003F8E78(self, pvars + 16, &a);
        func_003C5180(self + 16, &b, 1);
        if (((s32 (*)(void *a, void *b, void *c, f32 d, f32 e))func_L01_003F8F98)(pvars, D_L01_001EAA40, &b, *(f32 *)(pvars + 56), *(f32 *)(pvars + 60)) == 0) {
            if (pvars[94] != 255 && pvars[92] == 0) {
                sound_handle = func_003A52A0(pvars[94], 0, self);
            }
            func_L01_003F8B30(self, hit_vertex, &b);
        } else if (pvars[94] != 255) {
            sound_handle = func_003A52A0(pvars[94], 0, self);
        }
        if (sound_handle != -1) {
            func_L01_004AAFD0(sound_handle, pvars + 32);
        }
    }
    return 0;
}
/* localdecomp:end func_L01_003F8080 */

/* localdecomp:start func_L01_003F8208 */
#include "vu0.h"

typedef struct {
    f32 v[4];
} V4_003F5ED8_003F8208;

extern void func_L01_003F8550_003F8208(u8 *a0);
extern s32 func_L01_003F8A90_003F8208(u8 *self);
extern void func_0038CF68(void *a, void *b, f32 s);
extern void func_0038CE90(void *out, void *m, void *v);
extern void func_L01_003F8E78_003F8208(u8 *self, void *a, void *b);
extern void func_003C5180(void *a, void *b, s32 c);
extern f32 func_0038CE68(f32 *, f32 *);
extern f32 func_0038CEA8(f32 *);
extern void func_003C4138(f32 *, f32, f32);
extern void func_003C4CE8(u8 *a0, void *a1, f32 f12);
extern void func_0038D6C8(void *, void *, void *, f32);
extern s32 func_003A52A0(s32 a, s32 b, u8 *c);
extern s32 func_003A5348(s32, s32, s32);
extern void func_L01_004AAFD0_003F8208(s32 a, void *b);
extern void func_L01_0040E790_003F8208(void *, void *, void *);
extern u8 D_L01_001EAA40_003F8208[];

/* One frame of a piece that collides as a single sphere at its pivot. On floor it bounces with
   half its speed, or, once the bounce is small, rolls and slows; off anything steeper it
   reflects. Always returns 0. */
s32 func_L01_003F8208(u8 *self) {
    V4_003F5ED8_003F8208 spin_kick;
    V4_003F5ED8_003F8208 up;
    V4_003F5ED8_003F8208 impulse;
    V4_003F5ED8_003F8208 roll;
    f32 speed;
    u8 *pvars;
    f32 into_speed;
    f32 bounce;
    s32 sound_handle;

    pvars = *(u8 **)(self + 104);
    func_L01_003F8550_003F8208(self);
    if (func_L01_003F8A90_003F8208(self) != 0) {
        func_0038CF68(D_L01_001EAA40_003F8208, D_L01_001EAA40_003F8208, 1.0f);
        func_0038CE90(&spin_kick, D_L01_001EAA40_003F8208, pvars);
        func_L01_003F8E78_003F8208(self, pvars + 16, &spin_kick);
        func_003C5180(self + 16, &up, 1);
        if (func_0038CE68(&up, D_L01_001EAA40_003F8208) > 0.7f) {
            into_speed = func_0038CE68(pvars, D_L01_001EAA40_003F8208);
            bounce = into_speed * 0.5f;
            if (fabs_asm(bounce) < 0.040000003f) {
                bounce = 0.0f;
            }
            func_0038CF68(&impulse, D_L01_001EAA40_003F8208, into_speed + bounce);
            vec_sub_ab(pvars, pvars, &impulse);
            if (bounce == 0.0f) {
                speed = func_0038CEA8(pvars);
                func_003C4138(&speed, 0.040000003f, 0.0028000001f);
                func_0038CF68(pvars, pvars, speed);
                func_0038CE90(&roll, pvars, D_L01_001EAA40_003F8208);
                func_003C4CE8(&roll, &roll, (func_0038CEA8(&roll) * -0.5f) / *(f32 *)(pvars + 44));
                func_0038D6C8(pvars + 16, pvars + 16, &roll, 0.1f);
            }
            if (fabs_asm(into_speed) >= 0.040000003f) {
                if (pvars[94] != 255) {
                    sound_handle = func_003A52A0(pvars[94], 0, self);
                } else {
                    sound_handle = func_003A5348(8, 0, (s32)self);
                }
                if (sound_handle != -1) {
                    func_L01_004AAFD0_003F8208(sound_handle, pvars + 32);
                }
            }
        } else {
            func_L01_0040E790_003F8208(pvars, pvars, D_L01_001EAA40_003F8208);
        }
    }
    return 0;
}
/* localdecomp:end func_L01_003F8208 */

/* localdecomp:start func_L01_003F8470 */
/* Always returns 1: debris mode 4 ends at once. */
s32 func_L01_003F8470(void) {
    return 1;
}
/* localdecomp:end func_L01_003F8470 */

/* localdecomp:start func_L01_003F8478 */
/* Always returns 1: debris mode 5 ends at once. */
s32 func_L01_003F8478(void) {
    return 1;
}
/* localdecomp:end func_L01_003F8478 */

/* localdecomp:start func_L01_003F8480 */
extern void func_003C5278(void *, void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_0038D810(void *, void *);
extern void func_0038D5F0(void *, void *, void *);

/* Free flight for a debris moby: adds gravity to its velocity, moves it, and applies its spin so
   that it turns about its pivot. */
void func_L01_003F8480(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 104);
    f32 scratch[24];
    func_003C5278(moby + 16, pvars, pvars, *(f32 *)(pvars + 72));
    vec_add_ba(moby + 16, moby + 16, pvars);
    func_0038D000(scratch, pvars + 32, moby + 192);
    func_0038D810(pvars + 16, scratch + 12);
    func_0038D5F0(moby + 192, scratch + 12, moby + 192);
    func_0038D000(scratch + 4, pvars + 32, moby + 192);
    vec_sub_ba(scratch + 8, scratch + 4, scratch);
    vec_sub_ab(moby + 16, moby + 16, scratch + 8);
}
/* localdecomp:end func_L01_003F8480 */

/* localdecomp:start func_L01_003F8550 */
extern void func_003C5278(void *, void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_0038D810(void *, void *);
extern void func_0038D5F0(void *, void *, void *);

/* Same free flight step as func_L01_003F8480, used by the single-sphere debris: gravity,
   movement, and spin about the pivot. */
void func_L01_003F8550(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 104);
    f32 scratch[24];
    func_003C5278(moby + 16, pvars, pvars, *(f32 *)(pvars + 72));
    vec_add_ba(moby + 16, moby + 16, pvars);
    func_0038D000(scratch, pvars + 32, moby + 192);
    func_0038D810(pvars + 16, scratch + 12);
    func_0038D5F0(moby + 192, scratch + 12, moby + 192);
    func_0038D000(scratch + 4, pvars + 32, moby + 192);
    vec_sub_ba(scratch + 8, scratch + 4, scratch);
    vec_sub_ab(moby + 16, moby + 16, scratch + 8);
}
/* localdecomp:end func_L01_003F8550 */

/* localdecomp:start func_L01_003F8620 */
#include "vu0.h"


extern void func_0038CDF8(void *, void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_003C5180(void *a, void *b, s32 c);
extern void func_0038CF68(void *a, void *b, f32 s);
extern void func_0038CE90(void *out, void *m, void *v);
extern void func_L01_003F8E78_003F8620(u8 *self, void *a, void *b);
extern void func_L01_003F8F48_003F8620(u8 *a0, u8 *a1, u8 *a2);
extern void func_0038D810(void *, void *);
extern void func_0038D5F0(void *, void *, void *);

/* Tips a piece over its contact: gravity adds spin about the contact vertex (or, with two
   contacts, only about the edge between them), and the moby turns about that point. */
void func_L01_003F8620(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 104);
    f32 scratch[44];
    if (pvars[0x5C] >= 2) {
        func_0038CDF8(scratch, *(u8 **)(pvars + 0x30) + pvars[0x59] * 16, *(u8 **)(pvars + 0x30) + pvars[0x5A] * 16, 0.5f);
        vec_sub_ab(scratch + 16, *(u8 **)(pvars + 0x30) + pvars[0x59] * 16, *(u8 **)(pvars + 0x30) + pvars[0x5A] * 16);
        func_0038D000(scratch + 16, scratch + 16, moby + 192);
    } else {
        *(u128_t *)scratch = *(u128_t *)(*(u8 **)(pvars + 0x30) + pvars[0x59] * 16);
    }
    func_0038D000(scratch + 4, scratch, moby + 192);
    func_003C5180(moby + 16, scratch + 20, 1);
    vec_sub_ab(scratch + 24, scratch, pvars + 32);
    func_0038D000(scratch + 24, scratch + 24, moby + 192);
    func_0038CF68(scratch + 24, scratch + 24, 1.0f);
    func_0038CE90(scratch + 28, scratch + 24, scratch + 20);
    func_0038CF68(scratch + 28, scratch + 28, *(f32 *)(pvars + 76));
    func_L01_003F8E78_003F8620(moby, pvars + 16, scratch + 28);
    if (pvars[0x5C] >= 2) {
        func_L01_003F8F48_003F8620(moby, pvars + 16, (u8 *)(scratch + 16));
    }
    func_0038D810(pvars + 16, scratch + 32);
    func_0038D5F0(moby + 192, scratch + 32, moby + 192);
    func_0038D000(scratch + 8, scratch, moby + 192);
    vec_sub_ba(scratch + 12, scratch + 8, scratch + 4);
    vec_sub_ab(moby + 16, moby + 16, scratch + 12);
}
/* localdecomp:end func_L01_003F8620 */

/* localdecomp:start func_L01_003F8820 */
typedef struct {
    u8 pad0[0x2C];
    f32 radius;
    u8 pad30[0x24];
    u8 *parent;
    u8 vertex_count;
    u8 contacts[3];
    u8 contact_count;
} S_003F8820;
extern s32 D_L01_001E1060[];
extern s32 D_L01_001E1068;
extern s32 D_L01_001E1070;
extern s32 D_L01_001E1074;
extern s32 D_L01_001DFC08;
extern s32 D_L01_001D545C;
__asm__(".extern D_L01_001D545C, 16");
extern vu0_v4 D_L01_001EAA20[];
extern void func_003A92F0(s32);
extern s32 func_L01_003FB640(void *, s32, f32, u8 *);
extern s32 func_L01_003FE1E8(void *, void *, s32, s32);

/* Tests the piece's vertices against nearby collision, skipping those already in contact. On the
   first one through a surface, pushes the moby back out and returns its index; returns -1 when
   none hit, and forgets all contacts when nothing is near. */
s32 func_L01_003F8820(u8 *moby) {
    vu0_v4 pivot;
    vu0_v4 vertex;
    vu0_v4 past_hit;
    vu0_v4 push;
    S_003F8820 *pvars = *(S_003F8820 **)(moby + 0x68);
    s32 flags;
    s32 nearby;
    s32 i;
    s32 k;
    s32 found;
    f32 depth;

    func_0038D000(&pivot, (u8 *)pvars + 0x20, moby + 0xC0);
    vec_add_ab(&pivot, &pivot, moby + 0x10);
    D_L01_001DFC08 = D_L01_001E1060[D_L01_001E1074] + D_L01_001E1070 - 0x8000;
    if (D_L01_001DFC08 < D_L01_001E1068) {
        func_003A92F0(1);
        D_L01_001DFC08 = D_L01_001E1060[1 - D_L01_001E1074] + D_L01_001E1070 - 0x8000;
    }
    switch (D_L01_001D545C) {
    case 0x2A:
    case 0x2D:
        flags = 0xB20;
        break;
    case 0x29:
        flags = 0xD20;
        break;
    default:
        flags = 0x20;
        break;
    }
    nearby = func_L01_003FB640(&pivot, flags | 0x42, pvars->radius, pvars->parent);
    if (nearby != 0) {
        for (i = 0; i < pvars->vertex_count; i++) {
            found = 0;
            for (k = 0; k < pvars->contact_count; k++) {
                if (pvars->contacts[k] == i) {
                    found = 1;
                    break;
                }
            }
            if (!found) {
                func_0038D000(&vertex, *(u8 **)((u8 *)pvars + 0x30) + i * 16, moby + 0xC0);
                vec_add_ab(&vertex, &vertex, moby + 0x10);
                if (func_L01_003FE1E8(&pivot, &vertex, nearby, 0)) {
                    vec_sub_ab(&past_hit, &vertex, &D_L01_001EAA20[0]);
                    func_0038CF68(&D_L01_001EAA20[2], &D_L01_001EAA20[2], 1.0f);
                    depth = func_0038CE68(&past_hit.x, &D_L01_001EAA20[2].x);
                    func_0038CF68(&push, &D_L01_001EAA20[2], -depth);
                    vec_add_ab(moby + 0x10, moby + 0x10, &push);
                    return i;
                }
            }
        }
    } else {
        pvars->contact_count = 0;
    }
    return -1;
}
/* localdecomp:end func_L01_003F8820 */

/* localdecomp:start func_L01_003F8A90 */
#include "vu0.h"
extern s32 func_L01_003FB640(void *, s32, f32, u8 *);
extern vu0_v4 D_L01_001EAA30;
typedef struct { vu0_q q; } vu0_s_003F8A90;

static __inline__ void gp_add_n_003F8A90(void *d, void *a, void *b) {
    vu0_q qa, qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_s_003F8A90 *)a));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_s_003F8A90 *)b));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_s_003F8A90 *)d) : "j"(qr));
}

static __inline__ void gp_copy_003F8A90(void *d, void *s) {
    vu0_q q;
    __asm__("lqc2 %0, %1" : "=j"(q) : "m"(*(vu0_s_003F8A90 *)s));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_s_003F8A90 *)d) : "j"(q));
}

/* Collides the piece's pivot sphere (radius at pvar +0x2C) with the world, ignoring its parent.
   On a hit, moves the moby by the push-out and returns 1. */
s32 func_L01_003F8A90(u8 *moby) {
    vu0_v4 pivot;
    vu0_v4 push;
    vu0_v4 moby_pos;
    vu0_v4 q;
    u8 *pvars = *(u8 **)(moby + 0x68);

    func_0038D000(&pivot, pvars + 0x20, moby + 0xC0);
    gp_add_n_003F8A90(&pivot, &pivot, moby + 0x10);
    if (func_L01_003FB640(&pivot, 2, *(f32 *)(pvars + 0x2C), *(u8 **)(pvars + 0x54))) {
        vu0_q qo, qd, t, x, y;
        gp_copy_003F8A90(&q, &pivot);
        __asm__("lqc2 %0, %2\n\tlqc2 %1, %3" : "=&j"(qo), "=&j"(qd) : "m"(*(vu0_s_003F8A90 *)(moby + 0x10)), "m"(D_L01_001EAA30));
        __asm__("sqc2 %1, %0" : "=m"(moby_pos) : "j"(qo));
        __asm__("lqc2 %1, %2\n\tvsub.xyz %0, %0, %1" : "+j"(qd), "=&j"(t) : "m"(q));
        __asm__("sqc2 %1, %0" : "=m"(push) : "j"(qd));
        __asm__("lqc2 %0, %2\n\tlqc2 %1, %3" : "=&j"(x), "=&j"(y) : "m"(push), "m"(moby_pos));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(y), "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)(moby + 0x10)) : "j"(x));
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_003F8A90 */

/* localdecomp:start func_L01_003F8B30 */
typedef struct {
    u8 gap0[0x10];
    u8 plane[0x10];
    u8 gap20[0x10];
    vu0_q *points;
    u8 gap34[0x25];
    u8 indices[3];
    u8 count;
} S_003F8B30;
extern void func_L01_003F8BE0(u8 *self, s32 i, void *dir);
extern void func_0038D000(void *, void *, void *);
extern void func_L01_003F8F48(u8 *a0, u8 *a1, u8 *a2);

/* Records a vertex as a resting contact, drops contacts that no longer help hold the piece, and
   with more than one left limits the spin to the edge between the first two. Returns the contact
   count. */
u32 func_L01_003F8B30(u8 *self, s32 vertex, void *up) {
    vu0_q edge;
    S_003F8B30 *pvars = *(S_003F8B30 **)(self + 0x68);
    pvars->indices[pvars->count] = vertex;
    pvars->count++;
    func_L01_003F8BE0(self, pvars->count - 1, up);
    if (pvars->count != 1) {
        vec_sub_ab(&edge, &pvars->points[pvars->indices[0]], &pvars->points[pvars->indices[1]]);
        func_0038D000(&edge, &edge, self + 0xC0);
        func_L01_003F8F48(self, pvars->plane, (u8 *)&edge);
    }
    return pvars->count;
}
/* localdecomp:end func_L01_003F8B30 */

/* localdecomp:start func_L01_003F8BE0 */
typedef struct {
    u8 gap0[0x30];
    vu0_v4 *points;
    u8 gap34[0x25];
    u8 indices[3];
    u8 count;
} S_003F8BE0;
extern void func_0038D000(void *, void *, void *);
extern f32 func_0038CE68(f32 *, f32 *);
extern void func_0038CF68(void *a, void *b, f32 s);
extern void func_0038CE90(void *out, void *m, void *v);

/* Prunes the contact list after a contact was added at slot new_slot, working in the plane
   across up: removes contacts on the new one's side of it, and if three are left drops one when
   the cross-product tests say it is not needed. */
void func_L01_003F8BE0(u8 *self, s32 new_slot, void *up) {
    vu0_v4 new_offset;
    vu0_v4 offsets[3];
    vu0_v4 along_up;
    vu0_v4 crosses[4];
    S_003F8BE0 *pvars = *(S_003F8BE0 **)(self + 0x68);
    s32 i;

    func_0038D000(&new_offset, &pvars->points[pvars->indices[new_slot]], self + 0xC0);
    func_0038CF68(&along_up, up, func_0038CE68((f32 *)up, (f32 *)&new_offset));
    vec_sub_ab(&new_offset, &new_offset, &along_up);
    for (i = 0; i < pvars->count; i++) {
        if (pvars->indices[i] == new_slot) {
            *(vu0_q *)&offsets[i] = *(vu0_q *)&new_offset;
        } else {
            vec_sub_ab(&offsets[i], &pvars->points[pvars->indices[i]], &pvars->points[pvars->indices[new_slot]]);
            func_0038D000(&offsets[i], &offsets[i], self + 0xC0);
            func_0038CF68(&along_up, up, func_0038CE68((f32 *)up, (f32 *)&offsets[i]));
            vec_sub_ab(&offsets[i], &offsets[i], &along_up);
            if (func_0038CE68((f32 *)&offsets[i], (f32 *)&new_offset) > 0.0f) {
                pvars->indices[i] = pvars->indices[pvars->count - 1];
                pvars->count--;
            }
        }
    }
    if (pvars->count == 3) {
        func_0038CE90(&crosses[0], &offsets[0], &offsets[2]);
        func_0038CE90(&crosses[1], &offsets[1], &offsets[2]);
        func_0038CE90(&crosses[2], &offsets[0], &offsets[1]);
        func_0038CE90(&crosses[3], &offsets[1], &offsets[0]);
        if (func_0038CE68((f32 *)&crosses[0], (f32 *)&crosses[2]) < 0.0f) {
            pvars->indices[1] = pvars->indices[2];
            pvars->count--;
        } else if (func_0038CE68((f32 *)&crosses[1], (f32 *)&crosses[3]) < 0.0f) {
            pvars->indices[0] = pvars->indices[2];
            pvars->count--;
        }
    }
}
/* localdecomp:end func_L01_003F8BE0 */

/* localdecomp:start func_L01_003F8E78 */
extern f32 func_0038CEA8(f32 *);
extern void func_003C4CE8(u8 *a0, void *a1, f32 f12);
extern f32 func_0038D0B0(f32);
extern void func_0038D688(void *, void *, void *);

/* Adds a turn to the spin quaternion: half of the vector turn, capped at sin(0.9 degrees), and
   then limits the spin's vector part to sin(1.8 degrees). */
void func_L01_003F8E78(u8 *self, void *spin, void *turn)
{
    u128_t half_turn;
    f32 length;
    f32 turn_cap;
    f32 spin_cap;

    half_turn = *(u128_t *)turn;
    length = func_0038CEA8((f32 *)&half_turn) * 0.5f;
    turn_cap = func_0038D0B0(0.015707964077591896f);
    spin_cap = func_0038D0B0(0.03141592815518379f);
    if (turn_cap < length)
        length = turn_cap;
    func_003C4CE8((u8 *)&half_turn, &half_turn, length);
    func_0038D688(spin, spin, &half_turn);
    if (spin_cap < func_0038CEA8((f32 *)spin))
        func_003C4CE8(spin, spin, spin_cap);
}
/* localdecomp:end func_L01_003F8E78 */

/* localdecomp:start func_L01_003F8F48 */
extern f32 func_0038CE68(f32 *, f32 *);
extern void func_0038CF68(void *a, void *b, f32 s);
extern void func_003C4CE8(u8 *a0, void *a1, f32 f12);
/* Replaces vec by its projection onto the direction of axis. */
void func_L01_003F8F48(u8 *a0, u8 *vec, u8 *axis) {
    u128_3F6DA0 unit_axis;
    ((void (*)(void *a0, u8 *vec, f32 f12))func_0038CF68)(&unit_axis, axis, 1.0f);
    func_003C4CE8(vec, &unit_axis, ((f32 (*)(void *a0, u8 *vec))func_0038CE68)(&unit_axis, vec));
}
/* localdecomp:end func_L01_003F8F48 */

/* localdecomp:start func_L01_003F8F98 */
extern void func_0038CF68(void *a, void *b, f32 s);
extern void func_L01_0040E790(f32 *, f32 *, f32 *);
extern f32 func_0038CEA8(f32 *);
extern f32 func_0038CE68(f32 *, f32 *);
extern void func_003C4138(f32 *, f32, f32);
/* Reflects the velocity v off the surface normal. On floor (dot of up and normal over 0.7) it
   also takes off loss times the speed, at least min_loss. Returns 0 once no speed is left. */
s32 func_L01_003F8F98(f32 *v, f32 *normal, f32 *up, f32 loss, f32 min_loss) {
    f32 speed;
    f32 drop;
    func_L01_0040E790(v, v, normal);
    speed = func_0038CEA8(v);
    if (0.7f < func_0038CE68(up, normal)) {
        drop = speed * loss;
        if (drop < min_loss) {
            drop = min_loss;
        }
        func_003C4138(&speed, 0.0f, drop);
        ((void (*)(f32 *, f32 *, f32))func_0038CF68)(v, v, speed);
    }
    return speed != 0.0f;
}
/* localdecomp:end func_L01_003F8F98 */

/* localdecomp:start func_L01_003F9080 */
extern void func_0038CE20(V_003F6ED8 *, V_003F6ED8 *, f32);
/* Copies up to max vertices of the moby class's collision data into out, scaled by the moby's
   scale over 1024, with w = 1. Returns the number written, 0 when the class has none. */
s32 func_L01_003F9080(u8 *moby, V_003F6ED8 *out, s32 max) {
    u8 *collision;
    s16 *vertex;
    s32 count;
    s32 i;
    f32 scale;
    collision = *(u8 **)(*(u8 **)(moby + 36) + 16);
    if (collision == 0) {
        return 0;
    }
    count = *(s32 *)(collision + 12) / 8;
    vertex = (s16 *)(collision + *(s32 *)(collision + 4) + 16);
    if (max < count) {
        count = max;
    }
    scale = *(f32 *)(moby + 44) * 0.0009765625f;
    for (i = 0; i < count; i++) {
        out[i].x = vertex[0];
        out[i].y = vertex[1];
        out[i].z = vertex[2];
        vertex += 4;
        func_0038CE20(&out[i], &out[i], scale);
        out[i].w = 1.0f;
    }
    return count;
}
/* localdecomp:end func_L01_003F9080 */
