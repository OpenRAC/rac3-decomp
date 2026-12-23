#include "common.h"

/* localdecomp:start func_L19_00336330 */
#include "vu0.h"

typedef int Q_00336330 __attribute__((mode(TI)));

typedef struct {
    s32 n;
    s32 pad[3];
    Q_00336330 pt[1];
} P_00336330;

typedef struct {
    u8 p0[0x28];
    s32 path[4];
    s32 count;
    s32 flags;
    u8 p40[0x44];
    f32 t84;
    f32 t88;
    u8 p8C[4];
    f32 f90;
    f32 f94;
    f32 f98;
    u8 p9C[4];
    f32 fA0;
    f32 fA4;
    f32 fA8;
    u8 pAC[0x28];
    f32 fD4;
    u8 pD8[4];
    s32 strand_row;
    vu0_v4 offset;
} V_00336330;

extern P_00336330 *D_L19_0021D500[];
extern vu0_v4 D_L19_00276F40[][16];
extern vu0_v4 D_L19_00276E40[];
extern vu0_v4 D_001A4C60;
extern f32 func_0038CEA8(void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_L01_0044AE78(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038D098(f32);

/* Copies one 16-byte vector. */
static __inline__ void qcopy_00336330(void *dest, void *source) {
    *(Q_00336330 *)dest = *(Q_00336330 *)source;
}

/* from rac2-decomp's func_L03_0038B5D8 (a near miss there) */
/* Rebuilds the points of the obstacle's four strands each frame, from paths (optionally bending
   toward the hero) or as straight lines, then makes a second copy with random jitter and
   traveling waves added. */
void func_L19_00336330(u8 *moby) {
    V_00336330 *pvars = *(V_00336330 **)(moby + 0x68);
    vu0_v4 to_hero, relative, blend, tangent, radial, jitter;
    s32 strand, point;
    f32 dist, strength, len, amount, segment_length, vertical, phase, angle, mag, first, fc;

    pvars->f94 = func_0038DAB8(pvars->f94, pvars->f98);
    pvars->fA8 = func_0038DAB8(pvars->fA8, pvars->f98);
    pvars->t84 += pvars->t88;
    if (pvars->t84 > 1.0f) {
        pvars->t84 -= 1.0f;
    }
    for (strand = 0; strand < 4; strand++) {
        if ((pvars->flags & 1) && pvars->path[strand] >= 0) {
            P_00336330 *p = D_L19_0021D500[pvars->path[strand]];
            for (point = 0; point < pvars->count; point++) {
                *(Q_00336330 *)&D_L19_00276F40[pvars->strand_row + strand][point] = p->pt[point];
            }
            if (pvars->flags & 8) {
                vec_sub_ab(&to_hero, &D_001A4C60, &pvars->offset);
                dist = func_0038CEA8(&to_hero);
                func_0038CF68(&to_hero, &to_hero, 1.1f);
                if (!(pvars->fD4 + 1.1f < dist)) {
                    strength = 1.0f - (dist - 1.1f) / pvars->fD4;
                    for (point = 0; point < pvars->count; point++) {
                        *(Q_00336330 *)&relative = *(Q_00336330 *)&D_L19_00276F40[pvars->strand_row + strand][point];
                        vec_sub_ab(&relative, &relative, &pvars->offset);
                        len = func_0038CEA8(&relative);
                        if (len > 1.1f) {
                            len = 1.1f;
                        }
                        len = len / 1.1f;
                        amount = strength * (1.0f - len);
                        func_0038CE20(&blend, &to_hero, amount);
                        func_0038CE20(&relative, &relative, 1.0f - amount);
                        vec_add_ba(&blend, &blend, &relative);
                        vec_add_ab(&D_L19_00276F40[pvars->strand_row + strand][point], &blend, &pvars->offset);
                    }
                }
            }
        } else {
            *(Q_00336330 *)&tangent = 0;
            tangent.w = 1.0f;
            switch (strand) {
            case 0:
                tangent.z += 1.1f;
                break;
            case 1:
                tangent.z -= 0.6395349f;
                tangent.y -= 0.6395349f;
                tangent.x -= 0.6395349f;
                break;
            case 2:
                tangent.z -= 0.6395349f;
                tangent.y -= 0.6395349f;
                tangent.x += 0.6395349f;
                break;
            default:
                tangent.z -= 0.6395349f;
                tangent.y += 0.78571433f;
                break;
            }
            for (point = 0; point < pvars->count; point++) {
                func_0038CF68(&radial, &tangent, (f32)point / ((f32)pvars->count - 0.5f));
                *(Q_00336330 *)&D_L19_00276F40[pvars->strand_row + strand][point] = *(Q_00336330 *)&radial;
                vec_add_ba(&D_L19_00276F40[pvars->strand_row + strand][point], &D_L19_00276F40[pvars->strand_row + strand][point], &pvars->offset);
            }
        }
    }
    vec_sub_ab(&tangent, &D_L19_00276F40[pvars->strand_row][1], &D_L19_00276F40[pvars->strand_row][0]);
    segment_length = func_0038CEA8(&tangent);
    for (point = 0; point < pvars->count; point++) {
        vertical = 0.0f;
        phase = 0.0f;
        if (!(pvars->flags & 0x40)) {
            func_0038CE20(&jitter, &D_L19_00276E40[point], pvars->f90 * segment_length);
        }
        if (!(pvars->flags & 0x80)) {
            fc = (f32)point;
            first = pvars->fA0 * func_0038D0B0(func_L01_0044AE78(pvars->f94 + fc * -1.7802358f));
            phase = func_L01_0044AE78(pvars->fA8 + fc * -1.5184364f);
            vertical = segment_length * (first * func_0038D0B0(phase));
        }
        if (!(pvars->flags & 0x100)) {
            angle = func_0038DAB8(func_0038D160(tangent.x, tangent.y), 1.5707964f);
            mag = segment_length * pvars->fA4 * func_0038D098(phase);
            radial.x = func_0038D098(angle) * mag;
            radial.y = func_0038D0B0(angle) * mag;
            radial.z = 0.0f;
        }
        for (strand = 0; strand < 4; strand++) {
            qcopy_00336330(&D_L19_00276F40[pvars->strand_row + strand + 4][point], &D_L19_00276F40[pvars->strand_row + strand][point]);
            if (point != 0 && point != pvars->count - 1) {
                if (!(pvars->flags & 0x40)) {
                    vec_add_ba(&D_L19_00276F40[pvars->strand_row + strand + 4][point], &D_L19_00276F40[pvars->strand_row + strand + 4][point], &jitter);
                    vec_add_ba(&D_L19_00276F40[pvars->strand_row + strand][point], &D_L19_00276F40[pvars->strand_row + strand][point], &jitter);
                }
                if (!(pvars->flags & 0x80)) {
                    D_L19_00276F40[pvars->strand_row + strand + 4][point].z += vertical;
                }
                if (!(pvars->flags & 0x100)) {
                    vec_add_ba(&D_L19_00276F40[pvars->strand_row + strand + 4][point], &D_L19_00276F40[pvars->strand_row + strand + 4][point], &radial);
                }
            }
        }
    }
}
/* localdecomp:end func_L19_00336330 */
