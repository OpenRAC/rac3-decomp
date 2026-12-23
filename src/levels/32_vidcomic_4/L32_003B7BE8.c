#include "common.h"

/* localdecomp:start func_L32_003B7BE8 */
#include "vu0.h"
typedef struct {
    s32 count;
    s32 end;
    s32 start;
    s32 id;
    f32 a[32];
    f32 b[32];
    f32 c[32];
    f32 d[32];
} E_003B7BE8;

typedef struct {
    u8 pad0[0x50];
    vu0_v4 f50;
    u8 pad60[0x20];
    E_003B7BE8 e[4];
    s32 slot[4];
    s32 f8D0;
    s32 f8D4;
    f32 f8D8;
    f32 f8DC;
    f32 f8E0;
    f32 f8E4;
    s32 f8E8;
    f32 f8EC;
} V_003B7BE8;

extern void func_L31_00346998(void *, void *);
extern void func_L32_00348578(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern f32 func_0038CF00(void *, void *);
extern s32 func_L01_003FB640(void *, f32, s32, void *);
extern void func_L02_003BA9F8(void *, void *, void *, void *);
extern f32 func_0038CEA8(void *);
extern void *D_L32_0021DF40[];
extern vu0_v4 D_L32_001E99A0;
extern f32 D_L32_001DE524;
extern f32 D_L32_001DE53C;
extern f32 D_L32_001DE558;
extern s32 D_L32_001DEF88;
__asm__(".extern D_L32_001DEF88, 4");

/* Initializes the enemy spawner. For each of its four waves it samples the wave's spline at 32
   points and builds two side paths offset left and right, pulled in where they would cross a
   wall; frame counts are converted from 60 Hz to 50 Hz. */
void func_L32_003B7BE8(u8 *moby) {
    V_003B7BE8 *pvars = *(V_003B7BE8 **)(moby + 0x68);
    vu0_v4 previous_point;
    vu0_v4 point;
    vu0_v4 tangent;
    vu0_v4 up;
    vu0_v4 side;
    vu0_v4 offset;
    vu0_v4 probe;
    vu0_v4 to_contact;
    vu0_v4 along;
    vu0_v4 across;
    f32 clearance;
    f32 half_width;
    s32 i;
    s32 j;
    s32 k;
    s32 clear;

    func_L31_00346998(moby, &pvars->f50);
    clearance = D_L32_001DE524 * D_L32_001DE53C;
    half_width = clearance + D_L32_001DE558;
    qzero(&up);
    up.y = 1.0f;
    for (i = 0; i < 4; i++) {
        pvars->e[i].end = (pvars->e[i].end * 5 + 2) / 6;
        pvars->e[i].start = (pvars->e[i].start * 5 + 2) / 6;
        pvars->slot[i] = 0;
        func_L32_00348578(D_L32_0021DF40[pvars->e[i].id], &previous_point, 0.0f);
        pvars->e[i].a[0] = pvars->e[i].c[0] = previous_point.x;
        pvars->e[i].b[0] = pvars->e[i].d[0] = previous_point.z;
        for (j = 1; j < 32; j++) {
            func_L32_00348578(D_L32_0021DF40[pvars->e[i].id], &point, (f32)j * 0.03125f);
            vec_sub_ab(&tangent, &point, &previous_point);
            func_0038CE90(&side, &tangent, &up);
            func_0038CF68(&offset, &side, half_width);
            vec_add_ab(&probe, &offset, &point);
            if (func_003D3CB0(&point, &probe, 2, 0, 0)) {
                func_0038CF68(&offset, &offset, func_0038CF00(&point, &D_L32_001E99A0) - clearance);
            }
            clear = 0;
            for (k = 0; k < D_L32_001DEF88 && clear == 0; k++) {
                vec_add_ab(&probe, &offset, &point);
                if (func_L01_003FB640(&probe, clearance, 2, 0)) {
                    vec_sub_ba(&to_contact, &D_L32_001E99A0, &probe);
                    func_L02_003BA9F8(&to_contact, &side, &along, &across);
                    func_0038CF68(&offset, &offset, func_0038CEA8(&offset) - clearance + func_0038CEA8(&along));
                } else {
                    clear = 1;
                }
            }
            if (clear == 0) {
                pvars->e[i].a[j] = point.x;
                pvars->e[i].b[j] = point.z;
            } else {
                pvars->e[i].a[j] = probe.x;
                pvars->e[i].b[j] = probe.z;
            }
            func_0038CF68(&offset, &side, -half_width);
            vec_add_ab(&probe, &offset, &point);
            if (func_003D3CB0(&point, &probe, 2, 0, 0)) {
                func_0038CF68(&offset, &offset, func_0038CF00(&point, &D_L32_001E99A0) - clearance);
            }
            clear = 0;
            for (k = 0; k < D_L32_001DEF88 && clear == 0; k++) {
                vec_add_ab(&probe, &offset, &point);
                if (func_L01_003FB640(&probe, clearance, 2, 0)) {
                    vec_sub_ba(&to_contact, &D_L32_001E99A0, &probe);
                    func_L02_003BA9F8(&to_contact, &side, &along, &across);
                    func_0038CF68(&offset, &offset, func_0038CEA8(&offset) - clearance + func_0038CEA8(&along));
                } else {
                    clear = 1;
                }
            }
            if (clear == 0) {
                pvars->e[i].c[j] = point.x;
                pvars->e[i].d[j] = point.z;
            } else {
                pvars->e[i].c[j] = probe.x;
                pvars->e[i].d[j] = probe.z;
            }
            *(vu0_q *)&previous_point = *(vu0_q *)&point;
        }
    }
    pvars->f8E8 = 0;
    pvars->f8EC = pvars->f8EC * 0.00040000002f;
    pvars->f8D4 = (pvars->f8D4 * 5 + 2) / 6;
}
/* localdecomp:end func_L32_003B7BE8 */
