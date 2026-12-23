#include "common.h"

/* declared by functions of L32_003B5828.c, which this file was cut from */
typedef int u128_t __attribute__((mode(TI)));
extern void func_L32_003B6408(void *);

/* localdecomp:start func_L32_003B5F58 */
extern f32 func_0038D0B0(f32);
extern void func_L30_0034D1E8(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern s32 D_L32_001DF9C0;
extern u8 D_001D66B0;
extern s32 D_L32_001DEE4C;
__asm__(".extern D_L32_001DEE4C, 4");
extern f32 D_L32_001DEE48;
__asm__(".extern D_L32_001DEE48, 4");
extern f32 D_L32_001DEE0C;
__asm__(".extern D_L32_001DEE0C, 4");
extern f32 D_L32_001DEE54;
__asm__(".extern D_L32_001DEE54, 4");
extern f32 D_L32_001DEE50;
__asm__(".extern D_L32_001DEE50, 4");
extern const f32 D_L32_001DEE58;
__asm__(".extern D_L32_001DEE58, 4");
extern const f32 D_L32_001DEE7C;
__asm__(".extern D_L32_001DEE7C, 4");
extern f32 D_L32_001DEE80;
__asm__(".extern D_L32_001DEE80, 4");

/* Moves the platform for one frame: accelerates its vertical velocity toward a bobbing target
   height, braking as it nears it, pitches the model by the height error and moves it with
   collision. */
void func_L32_003B5F58(void *moby_ptr) {
    u8 *moby;
    u8 *pvars;
    f32 gravity;
    f32 target_z;
    f32 velocity_z;
    f32 sign;
    f32 z_error;
    f32 k;
    f32 t;
    f32 w;

    moby = moby_ptr;
    pvars = *(u8 **)(moby + 0x68);
    if (*(u8 *)(moby + 0x20) != 5) {
        if (*(f32 *)(moby + 0x10) > *(f32 *)(pvars + 0x238)) {
            gravity = D_L32_001DEE7C;
        } else {
            gravity = D_L32_001DEE80;
        }
    } else {
        gravity = 0.0f;
    }
    target_z = *(f32 *)(pvars + 0x250) + D_L32_001DEE48 * func_0038D0B0((f32)(D_L32_001DF9C0 % D_L32_001DEE4C) * 6.2831855f / (f32)D_L32_001DEE4C);
    *(f32 *)(pvars + 0x138) = target_z;
    velocity_z = *(f32 *)(pvars + 0x148);
    if (velocity_z == 0.0f) {
        if (target_z < *(f32 *)(moby + 0x18)) {
            *(f32 *)(pvars + 0x148) = -D_L32_001DEE0C;
        } else {
            *(f32 *)(pvars + 0x148) = D_L32_001DEE0C;
        }
    } else {
        sign = 1.0f;
        if (velocity_z < 0.0f) {
            sign = -1.0f;
        }
        z_error = target_z - *(f32 *)(moby + 0x18);
        if (velocity_z * z_error < 0.0f || __builtin_fabsf(z_error) < __builtin_fabsf(velocity_z * (velocity_z + D_L32_001DEE0C) / (D_L32_001DEE0C + D_L32_001DEE0C))) {
            *(f32 *)(pvars + 0x148) = velocity_z + -sign * D_L32_001DEE0C;
        } else {
            *(f32 *)(pvars + 0x148) = velocity_z + sign * D_L32_001DEE0C;
        }
    }
    t = (*(f32 *)(moby + 0x18) - *(f32 *)(pvars + 0x138)) / D_L32_001DEE54;
    if (t > 1.0f) {
        t = 1.0f;
    } else if (t < -1.0f) {
        t = -1.0f;
    }
    w = D_L32_001DEE58;
    *(f32 *)(moby + 0xF4) = -t * D_L32_001DEE50;
    func_L30_0034D1E8(moby, moby + 0x10, pvars + 0x140, &D_001D66B0, 0.5f, 0.0f, 1.0f, gravity, w, 0.0f, 1, 0, 0, 0);
}
/* localdecomp:end func_L32_003B5F58 */

/* localdecomp:start func_L32_003B6170 */
extern f32 func_003C4088(f32, f32, f32);
extern void func_L30_0034C8A8(void *, void *);
extern void func_L03_0034B248(void *, void *);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003A4F28(s32);
extern u8 D_001A30B0[];
typedef struct {
    s32 x0;
    f32 x4;
} S2_003B6170;
extern S2_003B6170 D_L32_001E2480;
extern s32 D_L32_001E24A0;
extern s32 D_L32_001E24C0;
extern f32 D_L32_001DEEB8;
__asm__(".extern D_L32_001DEEB8, 4");
extern f32 D_L32_001DEEBC;
__asm__(".extern D_L32_001DEEBC, 4");

/* Keeps the platform's particle emitters and looping sounds going according to how far in x it
   has travelled: one set past the first damage mark, another inside certain x ranges, and the
   default otherwise. */
void func_L32_003B6170(void *moby_ptr) {
    u8 *moby;
    u8 *pvars;
    f32 t;
    s32 slot;
    s32 held_slot;
    u8 *sound_slot;

    moby = moby_ptr;
    pvars = *(u8 **)(moby + 0x68);
    if (*(f32 *)(moby + 0x10) > *(f32 *)(pvars + 0x238)) {
        t = (*(f32 *)(moby + 0x10) - *(f32 *)(pvars + 0x238)) / (*(f32 *)(pvars + 0x22C) - *(f32 *)(pvars + 0x238));
        if (t > 1.0f) {
            t = 1.0f;
        }
        D_L32_001E2480.x4 = func_003C4088(D_L32_001DEEB8, D_L32_001DEEBC, t);
        func_L30_0034C8A8(&D_L32_001E2480, moby);
        held_slot = *(s32 *)(pvars + 0x25C);
        if (held_slot == -1 || (sound_slot = (held_slot << 7) + D_001A30B0, *(void **)(sound_slot + 0xDC) != moby) || *(u8 *)(sound_slot + 0xD0) == 0) {
            *(s32 *)(pvars + 0x25C) = func_003A52A0(2, 4, moby);
        }
    } else {
        slot = *(s32 *)(pvars + 0x25C);
        if (slot != -1) {
            sound_slot = (slot << 7) + D_001A30B0;
            if (*(void **)(sound_slot + 0xDC) == moby && *(u8 *)(sound_slot + 0xD0) != 0) {
                func_003A4F28(slot);
            }
        }
        *(s32 *)(pvars + 0x25C) = -1;
    }
    if (*(f32 *)(moby + 0x10) > *(f32 *)(pvars + 0x22C)
        || (*(f32 *)(moby + 0x10) > *(f32 *)(pvars + 0xD0) && *(f32 *)(moby + 0x10) < *(f32 *)(pvars + 0xD4))
        || (*(f32 *)(moby + 0x10) > *(f32 *)(pvars + 0xD8) && *(f32 *)(moby + 0x10) < *(f32 *)(pvars + 0xDC))) {
        func_L30_0034C8A8(&D_L32_001E24C0, moby);
        if (*(s32 *)(pvars + 0x260) != 0) {
            slot = *(s32 *)(pvars + 0x258);
            if (slot != -1) {
                sound_slot = (slot << 7) + D_001A30B0;
                if (*(void **)(sound_slot + 0xDC) == moby && *(u8 *)(sound_slot + 0xD0) != 0) {
                    func_003A4F28(slot);
                }
            }
            *(s32 *)(pvars + 0x258) = -1;
            *(s32 *)(pvars + 0x258) = func_003A52A0(3, 4, moby);
        }
        *(s32 *)(pvars + 0x260) = 0;
    } else {
        func_L03_0034B248(&D_L32_001E24A0, moby);
        if (*(s32 *)(pvars + 0x260) == 0) {
            slot = *(s32 *)(pvars + 0x258);
            if (slot != -1) {
                sound_slot = (slot << 7) + D_001A30B0;
                if (*(void **)(sound_slot + 0xDC) == moby && *(u8 *)(sound_slot + 0xD0) != 0) {
                    func_003A4F28(slot);
                }
            }
            *(s32 *)(pvars + 0x258) = -1;
            if (*(f32 *)(moby + 0x10) < *(f32 *)(pvars + 0xD8)) {
                *(s32 *)(pvars + 0x258) = func_003A52A0(0, 4, moby);
            } else {
                *(s32 *)(pvars + 0x258) = func_003A52A0(6, 4, moby);
            }
        }
        *(s32 *)(pvars + 0x260) = 1;
    }
}
/* localdecomp:end func_L32_003B6170 */

/* localdecomp:start func_L32_003B6408 */
extern u8 *D_L32_001DFF00;
extern s32 D_L32_001DEE8C;
extern s32 D_L32_001DEEA0;
extern s32 D_L32_001DEEA4;
extern s32 D_L32_001DEEA8;
extern f32 D_L32_001DEEB8;
extern s32 D_L32_001DEEC8;
extern s32 D_L32_001DEEF8;
extern s32 D_L32_001DEF08;
extern f32 D_L32_001DEF0C;
extern s32 D_L32_001DEF10;
extern s32 D_L32_001DEF34;
extern s32 D_L32_001DEF3C;
extern s32 D_L32_001DEF40;
extern f32 D_L32_001DEF54;
extern s32 D_L32_001DEF5C;
#include "vu0.h"
__asm__(".extern D_L32_001DEE8C, 4");
__asm__(".extern D_L32_001DEEA0, 4");
__asm__(".extern D_L32_001DEEA4, 4");
__asm__(".extern D_L32_001DEEA8, 4");
__asm__(".extern D_L32_001DEEB8, 4");
__asm__(".extern D_L32_001DEEC8, 4");
__asm__(".extern D_L32_001DEEF8, 4");
__asm__(".extern D_L32_001DEF08, 4");
__asm__(".extern D_L32_001DEF0C, 4");
__asm__(".extern D_L32_001DEF10, 4");
__asm__(".extern D_L32_001DEF34, 4");
__asm__(".extern D_L32_001DEF3C, 4");
__asm__(".extern D_L32_001DEF40, 4");
__asm__(".extern D_L32_001DEF54, 4");
__asm__(".extern D_L32_001DEF5C, 4");
extern void func_L03_0034B218(u8 *, s32, s32, f32, s32, void *);
extern void func_L32_003B58D0(void *, void *);
extern void func_L32_003B5C98(void *, void *);
extern void func_L32_003B66A0(void *, void *);

typedef struct {
    u8 pad0[0x30];
    f32 f30;
    u8 pad34[0x4C];
} E_003B6408;

typedef struct {
    u8 pad0[0x70];
    s32 idx16[16];
    f32 val16[16];
    u8 padF0[0x40];
    u128_t pos;
    u128_t vel;
    s32 w150[48];
    s32 w210[2];
    s32 idx3[3];
    f32 val3[3];
    u8 pad230[4];
    s32 idx;
    f32 val;
    s32 w23C;
    u8 pad240[0xC];
    s32 w24C;
    f32 f250;
    s32 w254;
    s32 w258;
    s32 w25C;
    s32 w260;
} V_003B6408;

/* Initializes the platform: reads the x positions of its marker cuboids into pvars, clears
   velocity and the carried mobys, remembers the start position and sets up the three particle
   emitters the first time. */
void func_L32_003B6408(void *moby_ptr) {
    u8 *moby = (u8 *)moby_ptr;
    V_003B6408 *pvars;
    s32 i;

    moby[0x30] = 0xFF;
    pvars = *(V_003B6408 **)(moby + 0x68);
    for (i = 1; i >= 0; i--) {
        pvars->w210[i] = 0;
    }
    if (pvars->idx != -1) {
        pvars->val = ((E_003B6408 *)D_L32_001DFF00)[pvars->idx].f30;
    } else {
        pvars->val = 0.0f;
    }
    for (i = 0; i < 3; i++) {
        if (pvars->idx3[i] != -1) {
            pvars->val3[i] = ((E_003B6408 *)D_L32_001DFF00)[pvars->idx3[i]].f30;
        } else {
            pvars->val3[i] = 0.0f;
        }
    }
    pvars->w23C = 0;
    pvars->w24C = 0;
    pvars->w254 = 0;
    pvars->w258 = -1;
    pvars->w25C = -1;
    pvars->w260 = 0;
    for (i = 0; i < 16; i++) {
        if (pvars->idx16[i] != -1) {
            pvars->val16[i] = ((E_003B6408 *)D_L32_001DFF00)[pvars->idx16[i]].f30;
        } else {
            pvars->val16[i] = -1.0f;
        }
    }
    pvars->pos = *(u128_t *)(moby + 0x10);
    qzero(&pvars->vel);
    pvars->f250 = *(f32 *)((u8 *)&pvars->pos + 8);
    for (i = 47; i >= 0; i--) {
        pvars->w150[i] = 0;
    }
    if (D_L32_001DEE8C == 0) {
        D_L32_001DEE8C = 1;
        func_L03_0034B218((u8 *)&D_L32_001E2480, D_L32_001DEEA4, D_L32_001DEEA8, D_L32_001DEEB8, D_L32_001DEEC8, (void *)func_L32_003B58D0);
        *(s32 *)((u8 *)&D_L32_001E2480 + 0x10) = D_L32_001DEEA0;
        func_L03_0034B218((u8 *)&D_L32_001E24C0, D_L32_001DEF3C, D_L32_001DEF40, D_L32_001DEF54, D_L32_001DEF5C, (void *)func_L32_003B66A0);
        *(s32 *)((u8 *)&D_L32_001E24C0 + 0x10) = D_L32_001DEF34;
        func_L03_0034B218((u8 *)&D_L32_001E24A0, D_L32_001DEF08, D_L32_001DEF08, D_L32_001DEF0C, D_L32_001DEF10, (void *)func_L32_003B5C98);
        *(s32 *)((u8 *)&D_L32_001E24A0 + 0x10) = D_L32_001DEEF8;
    }
}
/* localdecomp:end func_L32_003B6408 */
