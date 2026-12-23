#include "common.h"

/* localdecomp:start func_L18_00320C30 */
#include "vu0.h"

typedef struct {
    u8 p0[0x18];
    u8 *hit;
    s32 n1C;
    vu0_v4 pos;
    u8 p30[0x10];
    vu0_v4 nrm;
} C_00320C30;

typedef struct {
    vu0_v4 dir;
    void *owner;
    s32 flags;
    u8 b18;
    u8 b19;
    u16 oclass;
    f32 f1C;
    s32 w20;
    u8 p24[4];
    s32 w28;
} Q_00320C30;

extern C_00320C30 D_L18_001EAA80;

extern f32 func_0038D160(f32, f32);
extern f32 func_L18_00457C10(f32, f32, f32 *, f32, f32, f32);
extern f32 func_0038CED8(void *);
extern f32 func_0038CEA8(void *);
extern void func_00382760(void *, f32, f32, f32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_00382498(s32, s32);
extern void *func_L01_004637C8(void *, void *, s32, s32, s32, s32, s32, s32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D098(f32);
extern void func_0038D328(void *, void *);
extern void func_0038D028(void *, void *, void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern f32 func_0038CF38(void *, void *);
extern void func_0038CFB8(void *, void *, f32);
extern void func_L01_0040E790(void *, void *, void *);
extern void func_L01_0044AF78(void *, void *, s32, f32, f32, s32, s32, s32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern s32 func_0038CAD0(void *);
extern void func_003C2880(void *);
extern s32 func_0013D3E0(void);

/* Update of a projectile that corkscrews around a point moving towards its aim point, trailing
   smoke. It narrows the spiral when something is in the way, and explodes into pieces on a hit
   or removes itself when its time runs out. */
void func_L18_00320C30(u8 *moby) {
    u8 *pvars;
    vu0_v4 prev_pos;
    vu0_v4 bounce_dir;
    vu0_v4 point;
    vu0_v4 forward;
    vu0_v4 to_aim;
    s32 hit;
    f32 radius;

    if (moby == 0) {
        return;
    }
    pvars = *(u8 **)(moby + 0x68);
    if (pvars == 0) {
        return;
    }
    bounce_dir = (vu0_v4){0};
    bounce_dir.z = 0.16000001f;
    *(f32 *)(moby + 0x2C) += (*(f32 *)(*(u8 **)(moby + 0x24) + 0x24) - *(f32 *)(moby + 0x2C)) * 0.060000002f;
    *(f32 *)(pvars + 0x38) += (1.2f - *(f32 *)(pvars + 0x38)) * 0.120000005f * 1.44f;
    vec_sub_ab(&to_aim, pvars + 0x10, moby + 0x10);
    if (*(s32 *)(pvars + 0x34) < 0xCC) {
        f32 len;

        *(f32 *)(moby + 0xF8) = func_L18_00457C10(*(f32 *)(moby + 0xF8), func_0038D160(to_aim.x, to_aim.y), (f32 *)(pvars + 0x3C),
                                               0.037699115f, 0.0f, 0.0f);
        len = func_0038CED8(&to_aim);
        *(f32 *)(moby + 0xF4) = func_L18_00457C10(*(f32 *)(moby + 0xF4), -func_0038D160(len, to_aim.z), (f32 *)(pvars + 0x40),
                                               0.037699115f, 0.0f, 0.0f);
        vec_sub_ab(&to_aim, pvars + 0x10, pvars + 0x20);
        len = func_0038CEA8(&to_aim);
        if (len < 6.0f) {
            *(f32 *)(pvars + 0x44) *= len / 6.0f;
        } else {
            *(f32 *)(pvars + 0x44) += 0.120000005f;
        }
    }
    {
        {
            vu0_v4 offset;
            vu0_v4 random_dir;
            f32 rotation[16];

            func_00382760(&forward, *(f32 *)(pvars + 0x38), *(f32 *)(moby + 0xF8), -*(f32 *)(moby + 0xF4));
            random_dir = (vu0_v4){0};
            random_dir.x = func_003824E0(-1.0f, 1.0f);
            random_dir.y = func_003824E0(-1.0f, 1.0f);
            random_dir.z = func_003824E0(-1.0f, 1.0f);
            offset = random_dir;
            func_0038CF68(&offset, &offset, func_003824E0(0.1f, 0.2f) * 0.020000001f);
            func_0038CF68(&point, &forward, -func_003824E0(0.002f, 0.020000001f));
            vec_add_ba(&offset, &offset, &point);
            func_0038CF68(&point, &forward, func_003824E0(0.0f, 1.0f) * *(f32 *)(pvars + 0x38));
            vec_add_ab(&point, &point, moby + 0x10);
            {
                s32 life = (func_00382498(0x1C, 0x28) * 5 + 2) / 6;

                func_L01_004637C8(&point, &offset, 0x6F00AFFF, 0x100000FF, life, 0x28, func_00382498(0x28, 0x46), 1);
            }
            prev_pos = *(vu0_v4 *)(moby + 0x10);
            vec_add_ba(pvars + 0x20, pvars + 0x20, &forward);
            *(f32 *)(pvars + 0x48) = func_0038DAB8(*(f32 *)(pvars + 0x48), *(f32 *)(pvars + 0x50));
            *(f32 *)(pvars + 0x4C) = func_0038DAB8(*(f32 *)(pvars + 0x4C), *(f32 *)(pvars + 0x54));
            *(f32 *)(pvars + 0x48) = func_0038DAB8(*(f32 *)(pvars + 0x48), func_0038D0B0(*(f32 *)(pvars + 0x4C)) * 0.075f);
            if (0.7f < *(f32 *)(pvars + 0x44)) {
                *(f32 *)(pvars + 0x44) = 0.7f;
            }
            hit = 0;
            for (;;) {
                offset.y = *(f32 *)(pvars + 0x44) * func_0038D0B0(*(f32 *)(pvars + 0x48)) * func_0038D098(*(f32 *)(pvars + 0x4C));
                offset.z = *(f32 *)(pvars + 0x44) * func_0038D098(*(f32 *)(pvars + 0x48)) * func_0038D098(*(f32 *)(pvars + 0x4C));
                offset.x = offset.w = 0.0f;
                func_0038D328(rotation, moby + 0xF0);
                func_0038D028(&offset, &offset, rotation);
                vec_add_ba(moby + 0x10, pvars + 0x20, &offset);
                if (func_003D3CB0(&prev_pos, moby + 0x10, 6, *(void **)(pvars + 0x30), 0) != 0) {
                    radius = *(f32 *)(pvars + 0x44) * 0.7f;
                    *(f32 *)(pvars + 0x44) = radius;
                    hit = 1;
                } else {
                    break;
                }
                if (!(0.1f < radius)) {
                    break;
                }
            }
            if (hit) {
                *(f32 *)(moby + 0xF8) = func_0038D160(*(f32 *)(moby + 0x10) - prev_pos.x, *(f32 *)(moby + 0x14) - prev_pos.y);
                *(f32 *)(moby + 0xF4) = -func_0038D160(func_0038CF38(&prev_pos, moby + 0x10), *(f32 *)(moby + 0x18) - prev_pos.z);
                *(s32 *)(pvars + 0x3C) = 0;
                *(s32 *)(pvars + 0x40) = 0;
            }
        }
    }
    if (*(f32 *)(moby + 0x10) < 0.0f || *(f32 *)(moby + 0x14) < 0.0f || *(f32 *)(moby + 0x18) < 0.0f) {
        func_003C2880(moby);
        return;
    }
    {
        Q_00320C30 damage_info;

        damage_info.owner = *(void **)(pvars + 0x30);
        damage_info.flags = 0x1030001;
        damage_info.f1C = *(f32 *)(pvars + 0x5C);
        damage_info.dir = forward;
        damage_info.w20 = 1;
        func_0038CFB8(&damage_info, &damage_info, 1.0f);
        damage_info.dir.z = 1.0f;
        damage_info.dir.w = 5627.9248f;
        damage_info.b18 = 3;
        damage_info.b19 = 3;
        damage_info.oclass = *(u16 *)(moby + 0xAA);
        damage_info.w28 = *(s32 *)(pvars + 0x60);
        if (func_003D3CB0(&prev_pos, moby + 0x10, 0, *(void **)(pvars + 0x30), &damage_info) != 0) {
            C_00320C30 *collision = &D_L18_001EAA80;

            if (collision->hit != 0) {
                if (collision->hit != *(u8 **)(pvars + 0x30) && *(s16 *)(collision->hit + 0xAA) != 0x1092) {
                    moby[0xBC] = 2;
                    *(vu0_v4 *)(moby + 0x10) = collision->pos;
                    func_L01_0040E790(&bounce_dir, &forward, &collision->nrm);
                    func_0038CF68(&bounce_dir, &bounce_dir, 0.040000003f);
                    func_L01_0044AF78(moby, &bounce_dir, 0, 0.0f, 0.0f, 10, 3, 9, 4.0f, 2.0f, 9.0f, 1.0f, 15.0f, 0, 1, 1, -1, 0,
                                      0x1010001);
                    func_003C2880(moby);
                    return;
                }
            } else if (collision->n1C > 0) {
                moby[0xBC] = 1;
                *(vu0_v4 *)(moby + 0x10) = collision->pos;
                func_L01_0040E790(&bounce_dir, &forward, &collision->nrm);
                func_0038CF68(&bounce_dir, &bounce_dir, 0.040000003f);
                func_L01_0044AF78(moby, &bounce_dir, 0, 0.0f, *(f32 *)(pvars + 0x5C), 10, 3, 9, 4.0f, 2.0f, 9.0f, 1.0f, 15.0f, 0, 1, 1,
                                  -1, 0, 0x1010001);
                func_003C2880(moby);
                return;
            }
        } else if (func_0038CAD0(pvars + 0x34) != 0) {
            func_003C2880(moby);
            return;
        }
    }
    if (*(s32 *)(pvars + 0x34) % 0x1B == 0) {
        if (func_0013D3E0() & 1) {
            *(f32 *)(pvars + 0x50) *= func_003824E0(-0.7f, -1.5f);
        }
        if (func_0013D3E0() & 1) {
            *(f32 *)(pvars + 0x54) *= func_003824E0(-0.6f, -1.6f);
        }
    }
}
/* localdecomp:end func_L18_00320C30 */
