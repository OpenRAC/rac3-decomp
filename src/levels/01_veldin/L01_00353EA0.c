#include "common.h"

/* localdecomp:start func_L01_00353EA0 */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
typedef union { u8 b[0x2A00]; s16 h[0x1500]; u16 uh[0x1500]; s32 i[0xA80]; u32 u[0xA80]; f32 f[0xA80]; u8 *ptr[0xA80]; u128_t q[0x2A0]; } Hero_353EA0;
typedef union { u8 b[0x600]; s8 c[0x600]; s16 h[0x300]; u16 uh[0x300]; s32 i[0x180]; u32 u[0x180]; f32 f[0x180]; u8 *ptr[0x180]; u128_t q[0x60]; } Obj_353EA0;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_353EA0;

extern Hero_353EA0 D_001A4BE0;
extern s32 D_001D545C;
extern u8 *D_L01_001E001C;
extern f32 D_L01_001DD5B4;
__asm__(".extern D_L01_001DD5B4, 4");
extern f32 D_L01_001DD5B8;
__asm__(".extern D_L01_001DD5B8, 4");
extern f32 D_L01_001DD5BC;
__asm__(".extern D_L01_001DD5BC, 4");
extern f32 D_L01_001DD5D4;
__asm__(".extern D_L01_001DD5D4, 4");
extern f32 D_L01_001DD5DC;
__asm__(".extern D_L01_001DD5DC, 4");
extern f32 D_L01_001DD5E0;
__asm__(".extern D_L01_001DD5E0, 4");
extern f32 D_L01_001DD5E4;
__asm__(".extern D_L01_001DD5E4, 4");
extern s32 D_L01_001DD5E8;
__asm__(".extern D_L01_001DD5E8, 4");
extern void func_L01_00356568(void *);

extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern f32 func_00382538(void);
extern s32 func_0038CAD0(void *);
extern s32 func_0038CB00(void *);
extern f32 func_0038CEA8(void *);
extern f32 func_0038CF38(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern s32 func_003A52A0(s32, s32, void *);
extern void *func_003C24B0(s32, s32);
extern void func_003C2F58(void *, s32, void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern void func_003C41A0(void *, f32, f32, f32, f32, void *);
extern void func_L01_00315900(Obj_353EA0 *, s32, void *);
extern s32 func_L01_00355D88(u8 *);
extern void func_L01_00356588(void *);
extern void func_L01_003564D0(u8 *, s32);
extern void func_L01_003565E0(Obj_353EA0 *);
extern void func_L01_003569A0(Obj_353EA0 *, void *, f32);
extern s32 func_L01_003CD878(void *, void *, void *, s32, s32, f32);
extern f32 func_L01_004395E0(Obj_353EA0 *);
extern f32 func_L01_00443A18(f32, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_004468C8(Obj_353EA0 *, f32, f32, f32, s32, s32, s32, s32, s32);
extern void func_L01_00448890(void *, f32, f32, f32, f32, void *, s32);
extern s32 func_L01_0044E1B8(Obj_353EA0 *, f32);
extern s32 func_L01_00454370(Obj_353EA0 *, void *);
extern void func_L01_00456160(void *, void *);
extern s32 func_L01_004561B8(Obj_353EA0 *);
extern s32 func_L01_004561E0(Obj_353EA0 *);
extern s32 func_L01_00456250(void *);
extern s32 func_L01_00456500(void *, s32);
extern void func_L01_00458F78(Obj_353EA0 *, void *, s32, s32);
extern void func_L01_00459188(Obj_353EA0 *, void *, void *);
extern void func_L01_004591B8(Obj_353EA0 *, void *, void *);
extern u8 *func_L01_004592A8(Obj_353EA0 *, void *, s32, void *);
extern u8 *func_L01_004593B8(Obj_353EA0 *, void *, void *, void *, void *);
extern void func_L01_0045A7A8(Obj_353EA0 *, void *, f32);
extern void func_L01_0045A898(Obj_353EA0 *, void *, f32);
extern s32 func_L01_0045A9F0(Obj_353EA0 *);
extern s32 func_L01_0045AA10(Obj_353EA0 *, f32);
extern s32 func_L01_0045AA30(Obj_353EA0 *, void *);
extern void func_L01_0045BD10(Obj_353EA0 *, f32);
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern s32 func_L01_0045BDE8(Obj_353EA0 *, s32);
extern s32 func_L01_0045C2A0(Obj_353EA0 *, f32, f32, f32);

/* Update for the Two-Eyed Tyhrranoid. After perception it runs two switches: the sub-state
   (+0x95) decides when to wake, drop in or change tactics, and the state (+0x20) carries out the
   current action, such as wandering, chasing, path following, shooting and jumping. */
void func_L01_00353EA0(Obj_353EA0 *moby) {
    V4_353EA0 previous_pos, point, delta, step;
    Obj_353EA0 *pvars;

    pvars = (Obj_353EA0 *)moby->ptr[0x68 / 4];
    if (func_L01_00355D88((u8 *)moby) != 0) {
        func_L01_003564D0((u8 *)moby, 1);
        return;
    }
    *(u128_t *)&previous_pos = moby->q[1];
    switch (moby->b[0x95]) {
    case 0: {
        u8 *linked_moby = D_L01_001E001C + (pvars->i[0x344 / 4] << 8);
        if (pvars->i[0x2F8 / 4] != 0) {
            if ((D_001D545C == 1 || D_001D545C == 0x60) && pvars->i[0x360 / 4] == 0) {
                pvars->ptr[0x360 / 4] = func_003C24B0(0x1AA2, 0x80);
                func_L01_00456160(pvars->ptr[0x360 / 4], moby);
                pvars->i[0x240 / 4] = pvars->i[0x360 / 4];
            }
            moby->i[0x98 / 4] = ((Obj_353EA0 *)moby->ptr[0x24 / 4])->i[0x10 / 4];
            func_L01_003569A0(moby, &moby->q[1], pvars->f[0x35C / 4]);
        } else if (func_L01_00456250(linked_moby) != 0) {
            func_L01_004450F0(moby, 7, 1);
            if (moby->b[0x43] != 0x12) {
                func_003C3A10(moby, 0x12, func_00382498(0, 0xA), 0);
            }
        }
        break;
    }
    case 1:
        if (func_L01_004561E0(moby) != 0 && pvars->i[0x350 / 4] == 0) {
            pvars->h[0x2F6 / 2] = (func_00382498(0, 0x28) * 5 + 2) / 6;
        }
        if (pvars->h[0x234 / 2] == 1 && func_0038CB00(&pvars->h[0x2F6 / 2]) != 0) {
            if (moby->b[0x43] != 0x13) {
                func_003C3A10(moby, 0x13, 0, 8);
            }
            func_L01_004450F0(moby, 0xB, 3);
            if (pvars->i[0x348 / 4] != -1) {
                func_L01_004450F0(moby, 0xA, -1);
            }
        } else if (pvars->i[0x2F8 / 4] != 0 && func_0038CB00(&pvars->h[0x2F6 / 2]) != 0) {
            func_L01_004450F0(moby, moby->b[0x20], 2);
            pvars->i[0x2F8 / 4] = 0;
            if (pvars->i[0x2F0 / 4] < 0xFA) {
                pvars->i[0x2F0 / 4] = (func_00382498(0x1E0, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    case 2:
        if (pvars->h[0x234 / 2] == 1) {
            if (moby->b[0x43] != 0x13) {
                func_003C3A10(moby, 0x13, 0, 8);
            }
            func_L01_004450F0(moby, 0xB, 3);
        } else if (pvars->i[0x2F0 / 4] == 0) {
            func_L01_004450F0(moby, moby->b[0x20], 1);
        }
        break;
    case 3:
        if (pvars->h[0x234 / 2] != 1 && func_L01_004561E0(moby) == 0 && moby->b[0x20] != 1) {
            func_L01_004450F0(moby, 7, 2);
            if (moby->b[0x43] != 0x12) {
                func_003C3A10(moby, 0x12, func_00382498(0, 0xA), 8);
            }
            pvars->i[0x2F0 / 4] = (func_00382498(0x30C, 0x384) * 5 + 2) / 6;
        }
        break;
    case 7: {
        s32 r = func_L01_00454370(moby, &pvars->b[0x160]);
        if ((r & 1) || (moby->uh[0x96 / 2] >= 0x65 && pvars->f[0x30 / 4] <= 0.0f)) {
            func_L01_00356588(moby);
            func_L01_00315900(moby, 0, func_L01_00356568);
            return;
        }
        if (r & 2) {
            if (pvars->h[0x234 / 2] == 1) {
                if (moby->b[0x43] != 0x13) {
                    func_003C3A10(moby, 0x13, 0, 8);
                }
                func_L01_004450F0(moby, 0xB, 3);
            } else {
                func_L01_004450F0(moby, 9, 2);
                pvars->i[0x2F0 / 4] = (func_00382498(0x244, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    }
    }

    /* The action for the current state. */
    switch (moby->b[0x20]) {
    case 6:
        if (moby->b[0x60] & 2) {
            func_L01_004450F0(moby, 7, -1);
            if (moby->b[0x43] != 0x12) {
                func_003C3A10(moby, 0x12, 0, 8);
            }
        }
        break;
    case 7:
        if (func_L01_004561B8(moby) != 0) {
            f32 angle = func_00382538();
            f32 r = func_003824E0(2.0f, 6.0f);
            qzero(&pvars->b[0x330]);
            pvars->f[0x330 / 4] = func_0038D098(angle) * r;
            pvars->f[0x334 / 4] = func_0038D0B0(angle) * r;
            vec_add_ab(&pvars->b[0x330], &pvars->b[0x330], &pvars->b[0x320]);
            if (pvars->i[0x34C / 4] != -1 && func_L01_00456500(&pvars->b[0x330], pvars->i[0x34C / 4]) == 0) {
                pvars->q[0x330 / 16] = pvars->q[0x320 / 16];
            }
            pvars->i[0x340 / 4] = func_00382498(0x12C, 0x212);
            func_L01_0045BD78(moby, 0.0036000002f, 0.030000001f, 0.0018151426f, 0.12566371f);
        }
        func_L01_0045A898(moby, &pvars->b[0x330], moby->f[0xF8 / 4]);
        func_L01_00448890(&moby->f[0xF8 / 4], func_0038D160(pvars->f[0x330 / 4] - moby->f[0x10 / 4], pvars->f[0x334 / 4] - moby->f[0x14 / 4]),
                          0.0018151426f, 0.0018151426f, 0.03490659f, &pvars->b[0x31C], 0);
        if (func_0038CF38(&moby->q[1], &pvars->b[0x330]) < 0.75f) {
            f32 angle = func_00382538();
            f32 r = func_003824E0(2.0f, 6.0f);
            qzero(&pvars->b[0x330]);
            pvars->f[0x330 / 4] = func_0038D098(angle) * r;
            pvars->f[0x334 / 4] = func_0038D0B0(angle) * r;
            vec_add_ab(&pvars->b[0x330], &pvars->b[0x330], &pvars->b[0x320]);
            if (pvars->i[0x34C / 4] != -1 && func_L01_00456500(&pvars->b[0x330], pvars->i[0x34C / 4]) == 0) {
                pvars->q[0x330 / 16] = pvars->q[0x320 / 16];
            }
        }
        if (func_0038CAD0(&pvars->b[0x340]) != 0) {
            if (moby->b[0x43] != 0xB) {
                func_003C3A10(moby, 0xB, 0, 8);
            }
            func_L01_004450F0(moby, 6, -1);
        }
        break;
    case 4:
        if (func_L01_004561E0(moby) != 0) {
            pvars->f[0x308 / 4] = moby->f[0x18 / 4];
        }
        if (moby->b[0x42] == 3) {
            f32 t = func_L01_004395E0(moby);
            if (t > 2.0f && t < 10.0f) {
                func_0038CF68(&step, &moby->b[0xC0], 0.0f);
                vec_add_ba(&point, &moby->q[1], &step);
            }
            if (t > 2.0f) {
                func_003C41A0(&point.z, pvars->f[0x308 / 4] + 1.0f, 0.09375f, 0.15625f, 0.0625f, &pvars->b[0x310]);
            }
            if (t > 2.0f && t < 10.0f) {
                vec_sub_ab(&delta, &point, &moby->q[1]);
                func_L01_0045AA30(moby, &delta);
                func_L01_0045BD10(moby, func_0038D160(pvars->f[0x220 / 4] - moby->f[0x10 / 4], pvars->f[0x224 / 4] - moby->f[0x14 / 4]));
            }
        }
        if (moby->b[0x60] & 2) {
            pvars->i[0x310 / 4] = 0;
            func_L01_004450F0(moby, 5, -1);
            if (moby->b[0x43] != 8) {
                func_003C3A10(moby, 8, 0, 0);
            }
        }
        break;
    case 5: {
        f32 t = func_L01_004395E0(moby);
        if (t < 22.0f) {
            func_0038CF68(&step, &moby->b[0xC0], 0.0f);
            vec_add_ba(&point, &moby->q[1], &step);
        }
        if (t < 15.0f) {
            func_L01_0045BD10(moby, func_0038D160(pvars->f[0x220 / 4] - moby->f[0x10 / 4], pvars->f[0x224 / 4] - moby->f[0x14 / 4]));
            func_003C41A0(&point.z, func_003C3D30(&moby->q[1], 0, 0, 0.5f), 0.050000004f, 0.4166667f, 0.050000004f, &pvars->b[0x310]);
        }
        if (t < 22.0f) {
            vec_sub_ab(&delta, &point, &moby->q[1]);
            func_L01_0045AA30(moby, &delta);
        }
        if (moby->b[0x60] & 2) {
            pvars->i[0x310 / 4] = 0;
            func_L01_004450F0(moby, 0xB, -1);
            if (moby->b[0x43] != 0x13) {
                func_003C3A10(moby, 0x13, 0, 7);
            }
        }
        break;
    }
    case 8:
        if (func_L01_004561B8(moby) != 0) {
            f32 angle = func_0038DAB8(moby->f[0xF8 / 4], func_L01_00443A18(60.0f, 80.0f) * 0.017453292f);
            f32 r = func_003824E0(3.0f, 4.0f);
            qzero(&pvars->b[0x300]);
            pvars->f[0x300 / 4] = func_0038D098(angle) * r;
            pvars->f[0x304 / 4] = func_0038D0B0(angle) * r;
            vec_add_ab(&pvars->b[0x300], &moby->q[1], &pvars->b[0x300]);
            func_L01_0045BD78(moby, 0.0036000002f, 0.030000001f, 0.0018151426f, 0.12566371f);
        }
        func_L01_0045A898(moby, &pvars->b[0x300], moby->f[0xF8 / 4]);
        func_L01_00448890(&moby->f[0xF8 / 4], func_0038D160(pvars->f[0x300 / 4] - moby->f[0x10 / 4], pvars->f[0x304 / 4] - moby->f[0x14 / 4]),
                          0.0018151426f, 0.0018151426f, 0.03490659f, &pvars->b[0x31C], 0);
        if (func_0038CF38(&moby->q[1], &pvars->b[0x300]) < 0.75f) {
            f32 angle = func_0038DAB8(moby->f[0xF8 / 4], func_L01_00443A18(60.0f, 80.0f) * 0.017453292f);
            f32 r = func_003824E0(3.0f, 4.0f);
            qzero(&pvars->b[0x300]);
            pvars->f[0x300 / 4] = func_0038D098(angle) * r;
            pvars->f[0x304 / 4] = func_0038D0B0(angle) * r;
            vec_add_ab(&pvars->b[0x300], &moby->q[1], &pvars->b[0x300]);
        }
        if (func_0038DBA0(moby->f[0xF8 / 4], func_0038D160(pvars->f[0x220 / 4] - moby->f[0x10 / 4], pvars->f[0x224 / 4] - moby->f[0x14 / 4])) < 1.9198622f
            || D_001A4BE0.f[0x174 / 4] > 0.030000001f) {
            if (moby->b[0x43] != 0x13) {
                func_003C3A10(moby, 0x13, 0, 5);
            }
            func_L01_004450F0(moby, 0xB, -1);
        }
        break;
    /* Close on the target; switch to aiming once near enough and facing it. */
    case 11: {
        f32 height_gap;
        if (func_L01_004561B8(moby) != 0) {
            func_L01_00459188(moby, pvars->ptr[0x230 / 4], &pvars->b[0x370]);
            func_L01_0045BD78(moby, 0.0032000002f, 0.10000001f, 0.010053097f, 0.25132743f);
        }
        height_gap = fabs_asm(moby->f[0x18 / 4] - pvars->f[0x228 / 4]);
        if (pvars->i[0x368 / 4] != 0) {
            func_L01_0045BD10(moby, func_0038D160(pvars->f[0x220 / 4] - moby->f[0x10 / 4], pvars->f[0x224 / 4] - moby->f[0x14 / 4]));
        } else {
            func_L01_00458F78(moby, &pvars->b[0x370], 0, 0);
            func_L01_0045A7A8(moby, &pvars->b[0x370], pvars->f[0x318 / 4]);
        }
        if (func_0038CF38(&moby->q[1], &pvars->b[0x220]) < 2.5f) {
            if (func_0038DBA0(moby->f[0xF8 / 4], func_0038D160(pvars->f[0x220 / 4] - moby->f[0x10 / 4], pvars->f[0x224 / 4] - moby->f[0x14 / 4])) < 0.34906584f) {
                func_L01_004450F0(moby, 0x10, -1);
                if (moby->b[0x43] != 3) {
                    func_003C3A10(moby, 3, 0, 8);
                }
            }
        }
        if (pvars->i[0x360 / 4] != 0) {
            if (func_0038CF38(&moby->q[1], &pvars->b[0x220]) < 7.0f) {
                if (func_0038DBA0(moby->f[0xF8 / 4], func_0038D160(pvars->f[0x220 / 4] - moby->f[0x10 / 4], pvars->f[0x224 / 4] - moby->f[0x14 / 4])) < 0.34906584f) {
                    pvars->i[0x364 / 4] = 0;
                    func_L01_004450F0(moby, 0xC, -1);
                    if (moby->b[0x43] != 0xF) {
                        func_003C3A10(moby, 0xF, 0, 8);
                    }
                }
            }
            if (pvars->i[0x368 / 4] != 0) {
                if (func_0038DBA0(moby->f[0xF8 / 4], func_0038D160(pvars->f[0x220 / 4] - moby->f[0x10 / 4], pvars->f[0x224 / 4] - moby->f[0x14 / 4])) < 0.34906584f) {
                    pvars->i[0x364 / 4] = 0;
                    func_L01_004450F0(moby, 0xC, -1);
                    if (moby->b[0x43] != 0xF) {
                        func_003C3A10(moby, 0xF, 0, 8);
                    }
                }
            }
        }
        if (height_gap > 5.0f) {
            if (moby->b[0x43] != 0x13) {
                func_003C3A10(moby, 0x13, 0, 8);
            }
            func_L01_004450F0(moby, 0x17, -1);
        }
        break;
    }
    /* Follow path nodes towards the target. */
    case 23:
        if (func_L01_004561B8(moby) != 0) {
            u8 *node;
            pvars->i[0x458 / 4] = 0;
            pvars->i[0x454 / 4] = 0;
            node = func_L01_004592A8(moby, &pvars->b[0x3F0], pvars->i[0x36C / 4], &pvars->b[0x420]);
            pvars->ptr[0x450 / 4] = node;
            *(u128_t *)&point = *(u128_t *)(node + 0x10);
            func_L01_004591B8(moby, &point, &pvars->b[0x370]);
            func_L01_0045BD78(moby, 0.0032000002f, 0.10000001f, 0.010053097f, 0.25132743f);
        }
        if (pvars->i[0x458 / 4] == 0) {
            func_L01_00458F78(moby, &pvars->b[0x370], 0, 0);
            func_L01_0045A7A8(moby, &pvars->b[0x370], pvars->f[0x318 / 4]);
        } else {
            func_L01_0045A7A8(moby, pvars->ptr[0x450 / 4] + 0x10, pvars->f[0x318 / 4]);
        }
        if (func_0038CF38(&moby->q[1], pvars->ptr[0x450 / 4] + 0x10) <= 1.0f) {
            pvars->i[0x458 / 4] = 1;
            *(u128_t *)&point = pvars->q[0x220 / 16];
            pvars->ptr[0x450 / 4] = func_L01_004593B8(moby, pvars->ptr[0x450 / 4], &pvars->b[0x420], &pvars->b[0x454], &point);
            if (pvars->ptr[0x450 / 4] == 0) {
                func_L01_004450F0(moby, 0xB, -1);
                if (moby->b[0x43] != 0x13) {
                    func_003C3A10(moby, 0x13, 0, 8);
                }
            }
        }
        break;
    case 12:
        if (func_L01_004561B8(moby) != 0) {
            func_L01_0045BD78(moby, 0.2f, 0.030000001f, 0.0018151426f, 0.12566371f);
            moby->f[0x48 / 4] = D_L01_001DD5E4;
        }
        if (moby->b[0x60] & 2) {
            func_L01_004450F0(moby, 0xD, -1);
            if (moby->b[0x43] != 0x10) {
                func_003C3A10(moby, 0x10, 0, 3);
            }
        }
        func_L01_0045AA10(moby, func_0038D160(((Obj_353EA0 *)pvars->ptr[0x230 / 4])->f[0x10 / 4] - moby->f[0x10 / 4],
                                         ((Obj_353EA0 *)pvars->ptr[0x230 / 4])->f[0x14 / 4] - moby->f[0x14 / 4]));
        break;
    case 13:
        if ((moby->b[0x60] & 2) && D_L01_001DD5E8 < pvars->i[0x364 / 4]) {
            func_L01_004450F0(moby, 0xE, -1);
            if (moby->b[0x43] != 0x11) {
                func_003C3A10(moby, 0x11, 0, 8);
            }
        }
        if (func_L01_0044E1B8(moby, 1.0f) != 0 && moby->b[0x42] == 0x10) {
            moby->f[0x48 / 4] = 0.5f;
            pvars->i[0x364 / 4] = pvars->i[0x364 / 4] + 1;
            func_003C2F58(pvars->ptr[0x360 / 4], 0, &point);
            if (pvars->ptr[0x230 / 4] != D_001A4BE0.ptr[0x25C0 / 4]) {
                vec_sub_ab(&delta, &pvars->b[0x220], &point);
            } else {
                vec_sub_ab(&delta, &D_001A4BE0.b[0xD0], &point);
                func_0038CF68(&delta, &delta, D_L01_001DD5E0);
            }
            func_003A52A0(8, 0, moby);
            func_L01_003CD878(pvars->ptr[0x360 / 4], &point, &delta, 0, -1, (f32)pvars->b[0x44]);
        }
        func_L01_0045A9F0(moby);
        break;
    case 14:
        if (moby->b[0x60] & 2) {
            func_L01_004450F0(moby, 0xB, -1);
            if (moby->b[0x43] != 0x13) {
                func_003C3A10(moby, 0x13, 0, 8);
            }
        }
        break;
    case 10:
        if (func_L01_004561B8(moby) != 0) {
            func_L01_0045BD78(moby, 0.0032000002f, 0.10000001f, 0.010053097f, 0.25132743f);
        }
        if (func_0038CF38(&moby->q[1], &pvars->b[0x220]) < 5.0f) {
            func_L01_004450F0(moby, 0xC, -1);
            if (moby->b[0x43] != 0xF) {
                func_003C3A10(moby, 0xF, 0, 8);
            }
        }
        if (func_L01_0045BDE8(moby, pvars->i[0x348 / 4]) != 0) {
            if (func_0038CF38(&moby->q[1], &pvars->b[0x220]) < 5.0f) {
                func_L01_004450F0(moby, 0xC, -1);
                if (moby->b[0x43] != 0xF) {
                    func_003C3A10(moby, 0xF, 0, 8);
                }
            } else {
                func_L01_004450F0(moby, 0xB, -1);
                if (moby->b[0x43] != 0x13) {
                    func_003C3A10(moby, 0x13, 0, 8);
                }
            }
        }
        break;
    case 16:
        if (func_L01_004561E0(moby) != 0) {
            pvars->f[0x308 / 4] = moby->f[0x18 / 4];
        }
        if (moby->b[0x42] == 3) {
            f32 t = func_L01_004395E0(moby);
            if (t > 2.0f && t < 10.0f) {
                func_0038CF68(&step, &moby->b[0xC0], 0.125f);
                vec_add_ba(&point, &moby->q[1], &step);
            }
            if (t > 2.0f) {
                *(u128_t *)&step = moby->q[1];
                if (pvars->b[0x5F] != 0) {
                    func_L01_004468C8(moby, 0.75f, 1.0f, 0.75f, 0, 0x10000, 0, 1, 0);
                } else {
                    func_L01_004468C8(moby, 0.75f, 1.0f, 0.75f, 0, 1, 0, 1, 0);
                }
                func_003C41A0(&point.z, pvars->f[0x308 / 4] + 0.5f, 0.09375f, 0.15625f, 0.0625f, &pvars->b[0x310]);
            }
            if (t > 2.0f && t < 10.0f) {
                vec_sub_ab(&delta, &point, &moby->q[1]);
                func_L01_0045AA30(moby, &delta);
            } else {
                func_L01_0045AA10(moby, moby->f[0xF8 / 4]);
            }
        } else {
            func_L01_0045AA10(moby, moby->f[0xF8 / 4]);
        }
        if (moby->b[0x60] & 2) {
            pvars->i[0x310 / 4] = 0;
            func_L01_004450F0(moby, 0x12, -1);
            if (moby->b[0x43] != 4) {
                func_003C3A10(moby, 4, 0, 0);
            }
        }
        break;
    case 17: {
        f32 t;
        if (func_L01_004561B8(moby) != 0) {
            pvars->f[0x314 / 4] = 0.083333336f;
        }
        t = func_L01_004395E0(moby);
        if (t > 15.0f) {
            pvars->f[0x314 / 4] = pvars->f[0x314 / 4] - 0.004f;
        }
        if (t < 22.0f) {
            func_0038CF68(&step, &moby->b[0xC0], pvars->f[0x314 / 4]);
            vec_add_ba(&point, &moby->q[1], &step);
        }
        if (t < 15.0f) {
            func_003C41A0(&point.z, func_003C3D30(&moby->q[1], 0, 0, 0.5f), 0.050000004f, 0.4166667f, 0.050000004f, &pvars->b[0x310]);
        }
        if (t < 22.0f) {
            vec_sub_ab(&delta, &point, &moby->q[1]);
            func_L01_0045AA30(moby, &delta);
        } else {
            func_L01_0045AA10(moby, moby->f[0xF8 / 4]);
        }
        if (moby->b[0x60] & 2) {
            pvars->i[0x310 / 4] = 0;
            func_L01_004450F0(moby, 0x13, -1);
            if (moby->b[0x43] != 0xB) {
                func_003C3A10(moby, 0xB, 8, 7);
            }
        }
        break;
    }
    case 18: {
        f32 t = func_L01_004395E0(moby);
        if (t < 7.0f) {
            func_0038CF68(&step, &moby->b[0xC0], -0.14285715f);
            vec_add_ba(&point, &moby->q[1], &step);
        }
        if (t < 7.0f) {
            func_003C41A0(&point.z, func_003C3D30(&moby->q[1], 0, 0, 0.5f), 0.023809524f, 0.17857143f, 0.04761905f, &pvars->b[0x310]);
        }
        if (t < 7.0f) {
            vec_sub_ab(&delta, &point, &moby->q[1]);
            func_L01_0045AA30(moby, &delta);
        } else {
            func_L01_0045AA10(moby, moby->f[0xF8 / 4]);
        }
        if (func_L01_0044E1B8(moby, 10.0f) != 0) {
            pvars->i[0x310 / 4] = 0;
            func_L01_004450F0(moby, 0x14, -1);
            if (moby->b[0x43] != 6) {
                func_003C3A10(moby, 6, 1, 3);
            }
        }
        break;
    }
    case 20:
        if (func_L01_004561B8(moby) != 0) {
            pvars->f[0x308 / 4] = moby->f[0x18 / 4];
        }
        if (moby->b[0x42] == 6) {
            f32 t = func_L01_004395E0(moby);
            if (t > 4.0f && t < 18.0f) {
                func_0038CF68(&step, &moby->b[0xC0], -0.071428575f);
                vec_add_ba(&point, &moby->q[1], &step);
            }
            if (t > 4.0f && t < 12.0f) {
                func_003C41A0(&point.z, pvars->f[0x308 / 4] + 0.75f, 0.09375f, 0.1875f, 0.09375f, &pvars->b[0x310]);
            }
            if (t == 12.0f) {
                pvars->i[0x310 / 4] = 0;
            }
            if (t > 12.0f && t < 18.0f) {
                func_003C41A0(&point.z, func_003C3D30(&moby->q[1], 0, 0, 0.5f), 0.020833334f, 0.25f, 0.1875f, &pvars->b[0x310]);
            }
            if (t > 4.0f && t < 18.0f) {
                vec_sub_ab(&delta, &point, &moby->q[1]);
                func_L01_0045AA30(moby, &delta);
            } else {
                func_L01_0045AA10(moby, moby->f[0xF8 / 4]);
            }
            if (moby->b[0x60] & 2) {
                func_L01_004450F0(moby, 0xB, -1);
                if (moby->b[0x43] != 0x13) {
                    func_003C3A10(moby, 0x13, 0, 5);
                }
            }
        }
        break;
    case 1:
        if (func_L01_004561B8(moby) != 0) {
            pvars->f[0x308 / 4] = moby->f[0x18 / 4];
        }
        if (moby->b[0x42] == 6) {
            f32 t = func_L01_004395E0(moby);
            if (t > 4.0f && t < 18.0f) {
                func_0038CF68(&step, &moby->b[0xC0], -0.071428575f);
                vec_add_ba(&point, &moby->q[1], &step);
            }
            if (t > 4.0f && t < 12.0f) {
                func_003C41A0(&point.z, pvars->f[0x308 / 4] + 0.75f, 0.09375f, 0.1875f, 0.09375f, &pvars->b[0x310]);
            }
            if (t == 12.0f) {
                pvars->i[0x310 / 4] = 0;
            }
            if (t > 12.0f && t < 18.0f) {
                moby->f[0x48 / 4] = 0.5f;
                func_003C41A0(&point.z, func_003C3D30(&moby->q[1], 0, 0, 0.5f), 0.0625f, 0.625f, 0.5625f, &pvars->b[0x310]);
            }
            if (t > 4.0f && t < 18.0f) {
                vec_sub_ab(&delta, &point, &moby->q[1]);
                func_L01_0045AA30(moby, &delta);
            } else {
                func_L01_0045AA10(moby, moby->f[0xF8 / 4]);
            }
            if (moby->b[0x60] & 2) {
                moby->f[0x48 / 4] = 1.0f;
                func_L01_004450F0(moby, 0xB, -1);
                if (moby->b[0x43] != 0x13) {
                    func_003C3A10(moby, 0x13, 0, 5);
                }
            }
        }
        break;
    case 21:
        func_L01_0045AA10(moby, moby->f[0xF8 / 4]);
        if (moby->b[0x60] & 2) {
            func_L01_004450F0(moby, 0xB, -1);
            if (moby->b[0x43] != 0x13) {
                func_003C3A10(moby, 0x13, 0, 5);
            }
        }
        break;
    case 19:
        if (func_L01_004561B8(moby) != 0) {
            pvars->h[0x2F6 / 2] = 0;
        }
        func_L01_0045AA10(moby, moby->f[0xF8 / 4]);
        if (moby->b[0x60] & 2) {
            if (moby->b[0x43] != 0x13) {
                func_003C3A10(moby, 0x13, 0, 5);
            }
            func_L01_004450F0(moby, 0xB, -1);
        }
        /* falls through */
    case 22:
        if (func_L01_004561B8(moby) != 0) {
            pvars->h[0x2F6 / 2] = 0;
        }
        func_L01_0045AA10(moby, moby->f[0xF8 / 4]);
        if (moby->b[0x60] & 2) {
            if (moby->b[0x43] != 0x12) {
                func_003C3A10(moby, 0x12, 0, 3);
            }
            func_L01_004450F0(moby, 8, -1);
        }
        break;
    /* In the air after jumping in; restores the collision of what it jumped from. */
    case 25: {
        Obj_353EA0 *launched_from;
        f32 t;
        if (func_L01_004561B8(moby) != 0) {
            pvars->f[0x1B8 / 4] = 2.0f;
            pvars->f[0x1BC / 4] = 2.0f;
        }
        if (pvars->f[0x358 / 4] < 1.0f) {
            pvars->f[0x358 / 4] = pvars->f[0x358 / 4] + D_L01_001DD5D4;
            if (pvars->f[0x358 / 4] > 1.0f) {
                pvars->f[0x358 / 4] = 1.0f;
            }
            moby->f[0x2C / 4] = ((Obj_353EA0 *)moby->ptr[0x24 / 4])->f[0x24 / 4] * pvars->f[0x358 / 4];
        }
        pvars->f[0x120 / 4] = pvars->f[0x120 / 4] * D_L01_001DD5DC;
        t = pvars->f[0x118 / 4];
        pvars->i[0x118 / 4] = 0;
        func_0038CF68(&pvars->b[0x110], &pvars->b[0x110], pvars->f[0x120 / 4]);
        pvars->f[0x118 / 4] = t;
        pvars->f[0x9C / 4] = 0.00392f;
        if (0.0f < t) {
            pvars->f[0x9C / 4] = 0.00196f;
        }
        if (pvars->ptr[0x354 / 4] != 0) {
            ((Obj_353EA0 *)pvars->ptr[0x354 / 4])->i[0x98 / 4] = 0;
        }
        if (func_L01_0045C2A0(moby, D_L01_001DD5B4, D_L01_001DD5B8, D_L01_001DD5BC) != 0) {
            moby->f[0x48 / 4] = 1.0f;
            func_L01_0045A9F0(moby);
            pvars->f[0x9C / 4] = 0.00392f;
            pvars->f[0x1BC / 4] = 0.75f;
            pvars->f[0x1B8 / 4] = 0.2f;
            func_L01_004450F0(moby, 0xB, 3);
            if (moby->b[0x43] != 0x13) {
                func_003C3A10(moby, 0x13, func_00382498(0, 0x14), 0);
            }
        }
        if ((launched_from = (Obj_353EA0 *)pvars->ptr[0x354 / 4]) != 0) {
            launched_from->i[0x98 / 4] = ((Obj_353EA0 *)launched_from->ptr[0x24 / 4])->i[0x10 / 4];
        }
        break;
    }
    }
    /* Count frames in which the moby barely moved. */
    vec_sub_ab(&point, &previous_pos, &moby->q[1]);
    if (func_0038CEA8(&point) < pvars->f[0x98 / 4] * 0.5f) {
        pvars->i[0x3B0 / 4]++;
    }
    func_L01_003565E0(moby);
}
/* localdecomp:end func_L01_00353EA0 */

/* localdecomp:start func_L01_00355D88 */
extern s32 func_L01_00356050(void *);
extern void func_L01_00356588(void *);
extern void func_L01_00356668(void *);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);
extern void func_L01_0044FD88(void *, s32, s32, s32);
extern void func_L01_00452860(void *, void *, s32);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern void func_L01_00456BD0(void *, s32);
extern void func_L01_00456C98(void *, s32, f32, void *, s32, s32, s32, s32, s32, f32, f32, s32, s32);
extern u8 D_L01_001E2A40[];
extern s32 D_001DD61C_sda;
__asm__(".extern D_001DD61C_sda, 4");
/* Perception and damage for the Two-Eyed Tyhrranoid, run first in its update: initializes it in
   state 0, takes hits, alerts its group, joins the team roster and searches for a target (team
   depends on whether it is infected). Returns 1 when the update should stop, on initialisation
   failure or death. */
s32 func_L01_00355D88(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 0) {
        if (func_L01_00356050(moby) != 0) return 1;
    }
    if (pvars[0x3e] == 2) goto L68;
    if (moby[0x31] != 0) {
        if (func_L01_0040E548(D_L01_001E2A40, moby + 0x10) < 576.0f) {
            func_L01_004472C0(moby);
            moby[0x6f] = 0x16;
        }
    }
    if (*(s32 *)(pvars + 0x360) != 0) func_L01_0044FD88(moby, *(s32 *)(pvars + 0x360), 1, D_001DD61C_sda);
    func_L01_00452860(moby, pvars + 0x30, 0);
    if (func_L01_00452FB0(moby, pvars + 0x160, 0, 0, 0) != 0) func_L01_00356668(moby);
    if (pvars[0x5e] != 0) {
L68:
        func_L01_00356588(moby);
        return 1;
    }
    if (pvars[0x5f] != 0) {
        if ((*(unsigned long *)(moby + 0x30) & 0x104100000000ul) != 0x4100000000ul || *(s32 *)(moby + 0x98) != 0) {
            if (0.0f < *(f32 *)(pvars + 0x30)) func_L01_00456BD0(moby, 5);
        }
        if (moby[0x95] == 1) {
            func_L01_00456C98(moby, *(s32 *)(pvars + 0x2E0), *(f32 *)(pvars + 0x2E4), pvars + 0x320, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
        } else {
            func_L01_00456C98(moby, *(s32 *)(pvars + 0x2E8), *(f32 *)(pvars + 0x2EC), pvars + 0x320, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
        }
    } else {
        if ((*(unsigned long *)(moby + 0x30) & 0x104100000000ul) != 0x4100000000ul || *(s32 *)(moby + 0x98) != 0) {
            if (0.0f < *(f32 *)(pvars + 0x30)) func_L01_00456BD0(moby, 3);
        }
        if (moby[0x95] == 1 || moby[0x95] == 4) {
            func_L01_00456C98(moby, *(s32 *)(pvars + 0x2E0), *(f32 *)(pvars + 0x2E4), pvars + 0x320, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 0);
        } else {
            func_L01_00456C98(moby, *(s32 *)(pvars + 0x2E8), *(f32 *)(pvars + 0x2EC), pvars + 0x320, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 0);
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00355D88 */

/* localdecomp:start func_L01_00356050 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_356050;
typedef struct { void (*fn0)(void *); } Vt_356050;
extern s32 func_00443948(s32);
extern s32 func_00443978(s32, s32);
extern f32 func_L01_00443A18(f32, f32);
extern void func_L01_00459218(void *, void *, s32, void *);
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern void *func_L01_0043B548(s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_004AA7E8(void *, s32);
extern void *func_003C24B0(s32, s32);
extern void func_L01_00456160(void *, void *);

extern s32 D_001D545C;
extern u8 *D_001E001C_sda;
__asm__(".extern D_001E001C_sda, 4");

/* Initializes a Two-Eyed Tyhrranoid: walker, hit reaction and health settings, then its starting
   state (dropped by a class interface, hidden, tied to a linked moby or idle), and on levels 1
   and 0x60 spawns its gun. Returns 0. */
s32 func_L01_00356050(void *arg) {
    u8 *moby = arg;
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 one;
    s32 skip_gun;
    s32 level;
    f32 full, half;
    Vt_356050 *iface;
    if (func_00443948(2)) *(u16 *)(moby + 0x34) |= 0x8000;
    one = 1;
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    *(V4_356050 *)(pvars + 0x300) = *(V4_356050 *)(moby + 0x10);
    *(V4_356050 *)(pvars + 0x320) = *(V4_356050 *)(moby + 0x10);
    *(f32 *)(pvars + 0x318) = func_L01_00443A18(0.0f, 20.0f) * 0.01745329238474369f;
    func_L01_00459218(moby, pvars + 0x3F0, 12, pvars + 0x36C);
    pvars[0x1D7] = one;
    pvars[0x170] = 0x1B;
    pvars[0x1A8] = 7;
    *(f32 *)(pvars + 0x190) = 0.5f;
    *(f32 *)(pvars + 0x194) = 0.5f;
    *(f32 *)(pvars + 0x19C) = 0.15000000596046448f;
    if (func_00443948(2)) {
        pvars[0x1D3] = 0x11;
        pvars[0x1D2] = 0xB;
        pvars[0x176] = 0;
    } else {
        pvars[0x176] = one;
        pvars[0x1D3] = 0x13;
        pvars[0x1D2] = 0xA;
    }
    *(f32 *)(pvars + 0x17C) = 0.30000001192092896f;
    *(f32 *)(pvars + 0x180) = 0.020000001415610313f;
    *(f32 *)(pvars + 0x184) = 0.010000000707805157f;
    *(f32 *)(pvars + 0x188) = 0.014000000432133675f;
    *(f32 *)(pvars + 0x18C) = 0.000800000037997961f;
    pvars[0x1DB] = 0xFF;
    pvars[0x1D8] = 0;
    pvars[0x1D9] = 0;
    pvars[0x1DA] = 0;
    full = 1.0f;
    half = 0.5f;
    *(f32 *)(pvars + 0x1A0) = *(f32 *)(moby + 0x18) - 10.0f;
    *(f32 *)(pvars + 0x70) = 0.44999998807907104f;
    *(f32 *)(pvars + 0x74) = 0.25f;
    *(f32 *)(pvars + 0x80) = 1.3089969158172607f;
    *(f32 *)(pvars + 0xA0) = 0.3490658402442932f;
    *(f32 *)(pvars + 0x9C) = 0.0020000000949949026f;
    *(f32 *)(pvars + 0x78) = half;
    *(f32 *)(pvars + 0x7C) = full;
    *(f32 *)(pvars + 0x210) = full;
    func_L01_0045BD78(moby, 0.003200000151991844f, 0.10000000894069672f, 0.005026548635214567f, 0.12566371262073517f);
    pvars[0x58] = 0x14;
    pvars[0x5A] = 0xE;
    if (*(s16 *)(pvars + 0x34) == 0) {
        *(f32 *)(pvars + 0x30) = full;
        *(s16 *)(pvars + 0x34) = 1;
    }
    *(f32 *)(pvars + 0x40) = half;
    skip_gun = 0;
    pvars[0x38] = 0;
    pvars[0x39] = 1;
    pvars[0x3E] = 1;
    pvars[0x5E] = 0;
    pvars[0x5F] = 0;
    *(s32 *)(pvars + 0x2F0) = 0;
    *(s16 *)(pvars + 0x2F4) = 0;
    *(s32 *)(pvars + 0x2F8) = 0;
    *(s32 *)(pvars + 0x340) = 0;
    *(s32 *)(pvars + 0x35C) = 0;
    if (*(s32 *)(pvars + 0x250) > 0) {
        iface = func_L01_0043B548(0x19E1, 0x6C);
        *(s32 *)(pvars + 0x250) = -1;
        skip_gun = 1;
        if (moby[0x43] != 5) func_003C3A10(moby, 5, 0, 0);
        pvars[0x25E] = 0x1A;
        pvars[0x25F] = 6;
        iface->fn0(moby);
    } else if (*(s32 *)(pvars + 0x350) != 0) {
        func_L01_004450F0(moby, 0x18, 5);
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        *(s32 *)(moby + 0x98) = 0;
        func_L01_004AA7E8(moby, 1);
        if (*(u8 **)(pvars + 0x360) != 0) {
            *(u16 *)(*(u8 **)(pvars + 0x360) + 0x34) |= 0x41;
            *(u16 *)(*(u8 **)(pvars + 0x360) + 0x34) &= 0xEFFF;
            *(s32 *)(*(u8 **)(pvars + 0x360) + 0x98) = 0;
            func_L01_004AA7E8(*(u8 **)(pvars + 0x360), 1);
        } else {
        }
    } else {
        s32 linked_index = *(s32 *)(pvars + 0x344);
        if (linked_index != -1) {
            s32 linked_class = *(s16 *)(D_001E001C_sda + (linked_index << 8) + 0xAA);
            if (linked_class == 0x19B1 || linked_class == 0x1AB4) skip_gun = 1;
            func_L01_004450F0(moby, 3, 0);
            if (moby[0x43] != 5) {
                func_003C3A10(moby, 5, func_00443978(0, 5), 0);
            } else {
            }
        } else {
            func_L01_004450F0(moby, 7, 1);
            if (moby[0x43] != 0x12) {
                func_003C3A10(moby, 0x12, func_00443978(0, 10), 0);
            }
        }
    }
    level = D_001D545C;
    if ((level == 1 || level == 0x60) && skip_gun == 0) {
        void *gun = func_003C24B0(0x1AA2, 0x80);
        *(void **)(pvars + 0x360) = gun;
        func_L01_00456160(gun, moby);
        *(void **)(pvars + 0x240) = *(void **)(pvars + 0x360);
    }
    return 0;
}
/* localdecomp:end func_L01_00356050 */

/* localdecomp:start func_L01_003564D0 */
typedef struct {
    void (*fn0)(void *);
    void (*fn1)(void *);
} Vt_003564D0;

extern void *func_L01_0043B548(s32, s32);
extern void func_003C2880(void *);

/* Removes the Tyhrranoid and its gun. When pvars +0x250 is set it goes through the class 0x19E1
   interface instead of removing the moby directly, and a non-zero second argument calls that
   interface's second hook too. */
void func_L01_003564D0(u8 *moby, s32 a1) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    if (*(void **)(pvars + 0x360) != 0) {
        func_003C2880(*(void **)(pvars + 0x360));
        *(void **)(pvars + 0x360) = 0;
        *(s32 *)(pvars + 0x240) = 0;
    }
    if (*(s32 *)(pvars + 0x250) != 0) {
        Vt_003564D0 *iface = func_L01_0043B548(6625, 108);
        iface->fn0(moby);
        if (a1 != 0) {
            iface->fn1(moby);
        }
    } else {
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L01_003564D0 */
