#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L19_00336330 */
#include "vu0.h"

typedef int Q_00336330 __attribute__((mode(TI)));

typedef struct {
    s32 n;
    s32 pad[3];
    Q_00336330 pt[1];
} StrandPath;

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
} StrandObstacleVars;

extern StrandPath *map_path_table[];
extern vu0_v4 strand_point_rows[][16];
extern vu0_v4 random_vector_table[];
extern vu0_v4 hero_position;
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_wrap(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 fast_cos(f32);

/* Copies one 16-byte vector. */
static __inline__ void qcopy_00336330(void *dest, void *source) {
    *(Q_00336330 *)dest = *(Q_00336330 *)source;
}

/* from rac2-decomp's func_L03_0038B5D8 (a near miss there) */
/* Rebuilds the points of the obstacle's four strands each frame, from paths (optionally bending
   toward the hero) or as straight lines, then makes a second copy with random jitter and
   traveling waves added. */
void strand_obstacle_build_points(u8 *moby) {
    StrandObstacleVars *pvars = *(StrandObstacleVars **)(moby + 0x68);
    vu0_v4 to_hero, relative, blend, tangent, radial, jitter;
    s32 strand, point;
    f32 dist, strength, len, amount, segment_length, vertical, phase, angle, mag, first, fc;

    pvars->f94 = angle_add(pvars->f94, pvars->f98);
    pvars->fA8 = angle_add(pvars->fA8, pvars->f98);
    pvars->t84 += pvars->t88;
    if (pvars->t84 > 1.0f) {
        pvars->t84 -= 1.0f;
    }
    for (strand = 0; strand < 4; strand++) {
        if ((pvars->flags & 1) && pvars->path[strand] >= 0) {
            StrandPath *p = map_path_table[pvars->path[strand]];
            for (point = 0; point < pvars->count; point++) {
                *(Q_00336330 *)&strand_point_rows[pvars->strand_row + strand][point] = p->pt[point];
            }
            if (pvars->flags & 8) {
                vec_sub_ab(&to_hero, &hero_position, &pvars->offset);
                dist = vec_length(&to_hero);
                vec_set_length(&to_hero, &to_hero, 1.1f);
                if (!(pvars->fD4 + 1.1f < dist)) {
                    strength = 1.0f - (dist - 1.1f) / pvars->fD4;
                    for (point = 0; point < pvars->count; point++) {
                        *(Q_00336330 *)&relative = *(Q_00336330 *)&strand_point_rows[pvars->strand_row + strand][point];
                        vec_sub_ab(&relative, &relative, &pvars->offset);
                        len = vec_length(&relative);
                        if (len > 1.1f) {
                            len = 1.1f;
                        }
                        len = len / 1.1f;
                        amount = strength * (1.0f - len);
                        vec_scale(&blend, &to_hero, amount);
                        vec_scale(&relative, &relative, 1.0f - amount);
                        vec_add_ba(&blend, &blend, &relative);
                        vec_add_ab(&strand_point_rows[pvars->strand_row + strand][point], &blend, &pvars->offset);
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
                vec_set_length(&radial, &tangent, (f32)point / ((f32)pvars->count - 0.5f));
                *(Q_00336330 *)&strand_point_rows[pvars->strand_row + strand][point] = *(Q_00336330 *)&radial;
                vec_add_ba(&strand_point_rows[pvars->strand_row + strand][point], &strand_point_rows[pvars->strand_row + strand][point], &pvars->offset);
            }
        }
    }
    vec_sub_ab(&tangent, &strand_point_rows[pvars->strand_row][1], &strand_point_rows[pvars->strand_row][0]);
    segment_length = vec_length(&tangent);
    for (point = 0; point < pvars->count; point++) {
        vertical = 0.0f;
        phase = 0.0f;
        if (!(pvars->flags & 0x40)) {
            vec_scale(&jitter, &random_vector_table[point], pvars->f90 * segment_length);
        }
        if (!(pvars->flags & 0x80)) {
            fc = (f32)point;
            first = pvars->fA0 * fast_sin(angle_wrap(pvars->f94 + fc * -1.7802358f));
            phase = angle_wrap(pvars->fA8 + fc * -1.5184364f);
            vertical = segment_length * (first * fast_sin(phase));
        }
        if (!(pvars->flags & 0x100)) {
            angle = angle_add(fast_atan2(tangent.x, tangent.y), 1.5707964f);
            mag = segment_length * pvars->fA4 * fast_cos(phase);
            radial.x = fast_cos(angle) * mag;
            radial.y = fast_sin(angle) * mag;
            radial.z = 0.0f;
        }
        for (strand = 0; strand < 4; strand++) {
            qcopy_00336330(&strand_point_rows[pvars->strand_row + strand + 4][point], &strand_point_rows[pvars->strand_row + strand][point]);
            if (point != 0 && point != pvars->count - 1) {
                if (!(pvars->flags & 0x40)) {
                    vec_add_ba(&strand_point_rows[pvars->strand_row + strand + 4][point], &strand_point_rows[pvars->strand_row + strand + 4][point], &jitter);
                    vec_add_ba(&strand_point_rows[pvars->strand_row + strand][point], &strand_point_rows[pvars->strand_row + strand][point], &jitter);
                }
                if (!(pvars->flags & 0x80)) {
                    strand_point_rows[pvars->strand_row + strand + 4][point].z += vertical;
                }
                if (!(pvars->flags & 0x100)) {
                    vec_add_ba(&strand_point_rows[pvars->strand_row + strand + 4][point], &strand_point_rows[pvars->strand_row + strand + 4][point], &radial);
                }
            }
        }
    }
}
/* localdecomp:end func_L19_00336330 */
