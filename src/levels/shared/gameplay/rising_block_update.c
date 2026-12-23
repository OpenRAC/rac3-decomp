#include "common.h"

typedef int Quad_3B4618 __attribute__((mode(TI)));

/* localdecomp:start func_L13_003B3938 */
#include "vu0.h"

typedef struct {
    s32 w00;
    f32 f04;
    s32 w08;
    s32 w0C;
    s32 w10;
    s32 w14;
    s32 w18;
    u8 pad1C[4];
    vu0_v4 v20;
    s32 w30;
    s32 w34;
} Priv_003B1A80;
extern u8 D_001BBC40[];
extern u8 D_001A30B0[];
extern u8 D_001A4C60[];
extern s32 D_L13_001D545C;
__asm__(".extern D_L13_001D545C, 4");
extern u8 *D_L13_001DF59C;
__asm__(".extern D_L13_001DF59C, 4");
extern f32 D_L13_001DE8B8;
__asm__(".extern D_L13_001DE8B8, 4");
extern f32 D_L13_001DE8BC;
__asm__(".extern D_L13_001DE8BC, 4");
extern f32 D_L13_001DE8C0;
__asm__(".extern D_L13_001DE8C0, 4");
extern s32 func_L01_00456250(void *);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_004561B8(void *);
extern void func_003A4F28(s32);
extern void func_L01_00456230(u8 *, s32);
extern s32 func_L01_00445AD0(s32, s32, s32);
extern f32 func_L01_0040E570(void *, void *);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003C41A0(f32 *, void *, f32, f32, f32, f32);

/* Update of something that rises out of the ground, set off by the hero coming close, a moby
   group being cleared or a signal, and that may sink again once the hero is far. */
void func_L13_003B3938(u8 *moby) {
    Priv_003B1A80 *pvars;
    u8 *slot;
    s32 slot_index;
    s32 slot_index_2;
    s32 slot_index_3;
    s32 slot_index_4;
    f32 height;

    pvars = *(Priv_003B1A80 **)(moby + 0x68);
    if (moby[0x20] != 0 && pvars->w14 != 0) {
        if (func_L01_00456250(moby) == 0) {
            return;
        }
    }
    if (pvars->w18 != 0) {
        if (D_L13_001D545C == 0x16) {
            if ((D_001BBC40[moby[0xB0] + 0x160] & 0x80) != 0) {
                pvars->w30 = -1;
                pvars->w34 = -1;
            }
        }
    }
    if (pvars->w30 != -1) {
        if (func_L01_00456250(D_L13_001DF59C + (pvars->w30 << 8)) == 0) {
            return;
        }
    }
    if (pvars->w34 != -1) {
        if (func_L01_00456250(D_L13_001DF59C + (pvars->w34 << 8)) == 0) {
            return;
        }
    }
    switch (moby[0x20]) {
    /* State 0: set up. 1: down. 4: rising. 3: up. 2: sinking. */
    case 0:
        pvars->f04 = pvars->f04 * pvars->f04;
        pvars->w0C = 0;
        pvars->w10 = -1;
        *(f32 *)(moby + 0x18) = func_003C3D30(moby + 0x10, 0, 0, 0.5f);
        *(vu0_q *)&pvars->v20 = *(vu0_q *)(moby + 0x10);
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (func_L01_004561B8(moby) != 0) {
            slot_index = pvars->w10;
            if (slot_index != -1) {
                slot = D_001A30B0 + (slot_index << 7);
                if (*(u8 **)(slot + 0xDC) == moby && slot[0xD0] != 0) {
                    func_003A4F28(slot_index);
                }
            }
            pvars->w10 = -1;
            if (pvars->w14 == 0) {
                func_L01_00456230(moby, 0);
            }
        }
        if (pvars->w00 >= 0) {
            if (func_L01_00445AD0(pvars->w00, -1, 0) == 0) {
                pvars->w00 = -1;
                func_L01_004450F0(moby, 4, -1);
            }
        } else if (pvars->w14 != 0) {
            if (func_L01_00456250(moby) != 0) {
                func_L01_004450F0(moby, 4, -1);
            }
        } else if (func_L01_0040E570(moby + 0x10, D_001A4C60) < pvars->f04) {
            func_L01_004450F0(moby, 4, -1);
        }
        break;
    case 3:
        if (func_L01_004561B8(moby) != 0) {
            slot_index_3 = pvars->w10;
            if (slot_index_3 != -1) {
                slot = D_001A30B0 + (slot_index_3 << 7);
                if (*(u8 **)(slot + 0xDC) == moby && slot[0xD0] != 0) {
                    func_003A4F28(slot_index_3);
                }
            }
            pvars->w10 = -1;
            if (pvars->w14 == 0) {
                func_L01_00456230(moby, 1);
            }
        }
        if (pvars->w08 == 0) {
            *(u16 *)(moby + 0x34) |= 2;
        } else if (*(u16 *)(moby + 0x96) >= 0x65) {
            if (pvars->f04 < func_L01_0040E570(moby + 0x10, D_001A4C60)) {
                func_L01_004450F0(moby, 2, -1);
            }
        }
        break;
    case 2:
        if (func_L01_004561B8(moby) != 0) {
            slot_index_2 = pvars->w10;
            if (slot_index_2 == -1 || *(u8 **)((slot = D_001A30B0 + (slot_index_2 << 7)) + 0xDC) != moby || slot[0xD0] == 0) {
                pvars->w10 = func_003A52A0(0, 4, moby);
            }
        }
        {
            f32 accel = D_L13_001DE8BC;
            func_003C41A0((f32 *)(moby + 0x18), &pvars->w0C, pvars->v20.z, accel, D_L13_001DE8BC, D_L13_001DE8C0);
        }
        if (fabs_asm(*(f32 *)(moby + 0x18) - pvars->v20.z) < 0.001f) {
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    case 4:
        if (func_L01_004561B8(moby) != 0) {
            slot_index_4 = pvars->w10;
            if (slot_index_4 == -1 || *(u8 **)((slot = D_001A30B0 + (slot_index_4 << 7)) + 0xDC) != moby || slot[0xD0] == 0) {
                pvars->w10 = func_003A52A0(0, 4, moby);
            }
        }
        func_003C41A0((f32 *)(moby + 0x18), &pvars->w0C, pvars->v20.z + D_L13_001DE8B8, D_L13_001DE8BC, D_L13_001DE8BC, D_L13_001DE8C0);
        height = *(f32 *)(moby + 0x18) - pvars->v20.z;
        if (D_L13_001DE8B8 - 0.001f < fabs_asm(height)) {
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    }
    if (*(u16 *)(moby + 0x96) < 0xFFFF) {
        *(u16 *)(moby + 0x96) += 1;
    }
}
/* localdecomp:end func_L13_003B3938 */

/* localdecomp:start func_L13_003B3DA8 */
#include "vu0.h"

extern f32 D_L13_001DE8C4;
__asm__(".extern D_L13_001DE8C4, 4");
extern f32 D_L13_001DE8C8;
__asm__(".extern D_L13_001DE8C8, 4");
extern f32 D_L13_001DE8CC;
__asm__(".extern D_L13_001DE8CC, 4");
extern f32 D_L13_001DE8D0;
__asm__(".extern D_L13_001DE8D0, 4");
extern s32 D_L13_001DE8D4;
__asm__(".extern D_L13_001DE8D4, 4");
extern u32 D_L13_001DE8D8;
__asm__(".extern D_L13_001DE8D8, 4");
extern void func_L01_00451290(void *, void *, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_0040A8C0(void *, void *, s32, s32, u32, u32, u32, u32, f32, f32, f32);

/* Draw callback for the beam: scrolls its texture and draws a camera-facing quad from the beam's
   start to its end, 1.5 times wider at the end. */
void func_L13_003B3DA8(void *moby) {
    vu0_v4 m0, m1, m2, m3, m4, m5, m6;
    f32 scroll;
    u8 *pvars;

    pvars = *(u8 **)((u8 *)moby + 0x68);
    func_L01_00451290(moby, &m0, 1);
    *(Quad_3B4618 *)&m2 = *(Quad_3B4618 *)pvars;
    func_0038CF68(&m0, &m0, 1.0f);
    func_0038CF68(&m2, &m2, -1.0f);
    func_0038CE90(&m1, &m0, &m2);
    func_0038CF68(&m1, &m1, 1.0f);
    *(Quad_3B4618 *)&m3 = *(Quad_3B4618 *)(pvars + 0x10);
    func_0038CE20(&m0, &m0, D_L13_001DE8C8 * *(f32 *)(pvars + 0x2C));
    func_0038CE20(&m1, &m1, D_L13_001DE8D0 * *(f32 *)(pvars + 0x2C));
    func_0038CE20(&m2, &m2, D_L13_001DE8CC);
    func_0038CE20(&m4, &m2, -1.0f);
    vec_add_ab(&m3, &m3, &m4);
    scroll = *(f32 *)(pvars + 0x28) + D_L13_001DE8C4 * 1.2f;
    *(f32 *)(pvars + 0x28) = scroll;
    if (1.0f < scroll) {
        *(f32 *)(pvars + 0x28) = scroll - 1.0f;
    }
    func_0038CF68(&m5, pvars, *(f32 *)(pvars + 0x30));
    vec_add_ab(&m5, pvars + 0x10, &m5);
    *(Quad_3B4618 *)&m6 = *(Quad_3B4618 *)(pvars + 0x10);
    func_L01_0040A8C0(&m6, &m5, D_L13_001DE8D4, 0, D_L13_001DE8D8, D_L13_001DE8D8, D_L13_001DE8D8, D_L13_001DE8D8,
                      *(f32 *)(pvars + 0x2C), *(f32 *)(pvars + 0x2C) * 1.5f, *(f32 *)(pvars + 0x28));
}
/* localdecomp:end func_L13_003B3DA8 */

/* localdecomp:start func_L13_003B3F58 */
#include "vu0.h"

extern void func_L01_00443B88(f32 *, f32, f32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_00382498(s32, s32);
extern void func_L01_0046B458(f32 *, s32, s32, s32, s32, f32 *, f32, f32, f32, s32);

/* Spawns six pairs of sparkle particles with random velocities at the end of the beam. */
void func_L13_003B3F58(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 velocity[4];
    f32 position[4];
    s32 i;
    f32 size;
    f32 half_size;

    for (i = 5; i >= 0; i--) {
        func_L01_00443B88(velocity, 0.120000005f, 0.20000002f);
        size = func_003824E0(1.0f, 2.0f);
        func_0038CF68(position, pvars, *(f32 *)(pvars + 0x30));
        vec_add_ba(position, pvars + 0x10, position);
        ((void (*)(f32 *, s32, f32, f32, s32, s32, s32, f32 *, f32, s32))func_L01_0046B458)(position, 8, size, size, 0x7F076007, 0, func_00382498(-3, 3), velocity, 0.0f, 0);
        half_size = size * 0.5f;
        ((void (*)(f32 *, s32, f32, f32, s32, s32, s32, f32 *, f32, s32))func_L01_0046B458)(position, 8, half_size, half_size, 0x7F075F07, 0, func_00382498(-3, 3), velocity, 0.0f, 0);
    }
}
/* localdecomp:end func_L13_003B3F58 */

/* localdecomp:start func_L13_003B40A0 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x18];
    u8 x18;
    u8 x19;
    u16 x1A;
    u8 pad1C[0x14];
} __attribute__((aligned(16))) S_003B40A0;

typedef struct {
    u8 pad0[0x18];
    u8 *x18;
    u8 pad1C[4];
    vu0_v4 x20;
} G_003B40A0;

typedef struct {
    u8 pad0[0x184];
    u8 *x184;
    u8 pad188[0x1A0 - 0x188];
    u8 *x1A0;
} H_003B40A0;

extern u8 *D_L13_001E8E98[];
extern G_003B40A0 D_L13_001E8E80;
extern vu0_v4 D_L13_001E8EA0;
extern H_003B40A0 D_L13_0021EF18;
extern f32 D_L13_001D66B0[2];
__asm__(".extern D_L13_001D66B0, 16");

extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CF38(void *, void *);
extern s32 func_L01_0040E020(void *);
extern void func_003C2880(void *);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern void func_L01_004CB320(void);
extern void func_L01_004CB358(void);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern f32 func_0038CEA8(void *);
extern void func_L13_003B3F58(u8 *);
extern s32 func_00382498(s32, s32);
extern u8 *func_L01_004713C8(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_L01_00404808(void *, void *);
extern void func_L13_003B3DA8(void *);
extern void func_L01_0046B458(f32 *, s32, s32, s32, s32, f32 *, f32, f32, f32, s32);

/* Update of a beam shot: lengthens it each frame, damages what the line hits, cuts it at the
   first obstacle with sparks, sheds particles and queues its drawing. It deletes itself when its
   life timer runs out. */
void func_L13_003B40A0(u8 *moby) {
    vu0_v4 end_pos;
    vu0_v4 step;
    S_003B40A0 damage_info;
    vu0_v4 push;
    vu0_v4 span;
    u8 *pvars;
    u8 *hit_moby;
    void *skip_moby;
    s32 hit;
    s32 min_life;
    s32 max_life;
    s32 i;
    f32 width;

    pvars = *(u8 **)(moby + 0x68);
    func_0038CF68(&end_pos, pvars, *(f32 *)(pvars + 0x30));
    vec_add_ab(&end_pos, pvars + 0x10, &end_pos);
    func_0038CF68(&step, pvars, 0.90000004f);
    if (pvars[0x25] < 0x3A) {
        if (func_0038CF38(pvars + 0x10, &end_pos) > 3.0000002f) {
            vec_add_ab(pvars + 0x10, pvars + 0x10, &step);
        }
    }
    if (func_L01_0040E020(pvars + 0x25) != 0) {
        func_003C2880(moby);
        return;
    }
    *(f32 *)(pvars + 0x30) = *(f32 *)(pvars + 0x30) + 0.90000004f;
    if (pvars[0x25] < 0xD) {
        width = *(f32 *)(pvars + 0x2C) - 0.15f;
        *(f32 *)(pvars + 0x2C) = width;
        if (width < 0.0f) {
            *(f32 *)(pvars + 0x2C) = 0.0f;
        }
    }
    func_0038CF68(&push, pvars, 1.0f);
    func_L01_00446760(&damage_info, moby, *(s32 *)(pvars + 0x20), (f32)pvars[0x24], &push);
    damage_info.x18 = 1;
    damage_info.x19 = 1;
    damage_info.x1A = *(u16 *)(moby + 0xAA);
    skip_moby = *(void **)(moby + 0xB8);
    func_L01_004CB320();
    hit = func_003D3CB0(pvars + 0x10, &end_pos, 0x10, skip_moby, &damage_info);
    if (hit != 0) {
        hit_moby = D_L13_001E8E98[0];
        if (hit_moby != 0 && *(s16 *)(hit_moby + 0xAA) == 0x186D && hit_moby[0x20] != 2 && hit_moby[0x20] != 5) {
            hit_moby[0x20] = 4;
        }
    }
    func_L01_004CB358();
    if (hit != 0) {
        u8 *q = D_L13_001E8E80.x18;

        if (q == 0 || *(s16 *)(q + 0xAA) == 0x1868) {
            *(s32 *)(pvars + 0x34) = 1;
            *(vu0_q *)&end_pos = *(vu0_q *)&D_L13_001E8E80.x20;
            vec_sub_ab(&span, &end_pos, pvars + 0x10);
            *(f32 *)(pvars + 0x30) = func_0038CEA8(&span);
            func_L13_003B3F58(moby);
        }
    }
    skip_moby = *(void **)(moby + 0xB8);
    func_L01_004CB320();
    hit = func_003D3CB0(pvars + 0x10, &end_pos, 0x12, skip_moby, 0);
    if (hit != 0) {
        hit_moby = D_L13_001E8E98[0];
        if (hit_moby != 0 && *(s16 *)(hit_moby + 0xAA) == 0x186D && hit_moby[0x20] != 2 && hit_moby[0x20] != 5) {
            hit_moby[0x20] = 4;
        }
    }
    func_L01_004CB358();
    if (hit != 0) {
        *(s32 *)(pvars + 0x34) = 1;
        *(vu0_q *)&end_pos = *(vu0_q *)&D_L13_001E8EA0;
        vec_sub_ab(&span, &end_pos, pvars + 0x10);
        *(f32 *)(pvars + 0x30) = func_0038CEA8(&span);
        func_L13_003B3F58(moby);
    }
    max_life = 0x1E;
    min_life = 0x14;
    if (*(s32 *)(pvars + 0x34) != 0) {
        max_life = 5;
        min_life = 3;
    }
    if (pvars[0x25] >= 0xA) {
        u8 *p;
        s32 n;

        p = ((u8 * (*)(f32 *, s32, s32, s32, s32, f32 *, f32, f32, f32, s32))func_L01_0046B458)(
            (f32 *)(pvars + 0x10), 8, 0xAF076007, 0, 2, D_L13_001D66B0, 2.0f, 0.0f, 0.0f, 0);
        if (p != 0) {
            p[3] = 0x44;
        }
    }
    for (i = 0; i < 2; i++) {
        u8 *p;
        s32 n;

        n = (func_00382498(min_life, max_life) * 5 + 2) / 6;
        p = func_L01_004713C8(&end_pos, D_L13_001D66B0, n, 0x96309, func_00382498(-5, 5), 0x4F, 0, 262500.0f, 0.0f, -0.00040000002f,
                              0);
        if (p != 0) {
            p[2] = D_L13_0021EF18.x1A0[func_00382498(0, 3)];
        }
    }
    span = end_pos;
    for (i = 0; i < 2; i++) {
        u8 *p;
        s32 n;

        span.x += func_003824E0(-0.2f, 0.2f);
        span.y += func_003824E0(-0.2f, 0.2f);
        span.z += func_003824E0(-0.2f, 0.2f);
        n = (func_00382498(min_life, max_life) * 5 + 2) / 6;
        p = func_L01_004713C8(&span, D_L13_001D66B0, n, 0x509650, func_00382498(-5, 5), 0x4F, 0, 262500.0f, 0.0f, -0.00040000002f,
                              0);
        if (p != 0) {
            p[2] = D_L13_0021EF18.x184[5];
        }
    }
    func_L01_00404808(func_L13_003B3DA8, moby);
}
/* localdecomp:end func_L13_003B40A0 */
