#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L19_00336330 */
#include "vu0.h"



typedef struct {
    u8 unk_00[0x28];
    s32 path[4];
    s32 count;
    s32 flags;
    u8 unk_40[0x44];
    f32 unk_84;
    f32 unk_88;
    u8 unk_8C[4];
    f32 unk_90;
    f32 angle;
    f32 angle2;
    u8 unk_9C[4];
    f32 unk_A0;
    f32 unk_A4;
    f32 angle3;
    u8 unk_AC[0x28];
    f32 unk_D4;
    u8 unk_D8[4];
    s32 strand_row;
    vu0_v4 offset;
} StrandObstacleVars;

extern struct MapPathTable *map_path_table[];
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
    *(vu0_q *)dest = *(vu0_q *)source;
}

/* from rac2-decomp's func_L03_0038B5D8 */
/* Rebuilds the points of the obstacle's four strands each frame, from paths (optionally bending
   toward the hero) or as straight lines, then makes a second copy with random jitter and
   traveling waves added. */
void strand_obstacle_build_points(struct Moby *moby) {
    StrandObstacleVars *pvars = moby->pvar;
    vu0_v4 to_hero, relative, blend, tangent, radial, jitter;
    s32 strand, point;
    f32 dist, strength, len, amount, segment_length, vertical, phase, angle, mag, first, fc;

    pvars->angle = angle_add(pvars->angle, pvars->angle2);
    pvars->angle3 = angle_add(pvars->angle3, pvars->angle2);
    pvars->unk_84 += pvars->unk_88;
    if (pvars->unk_84 > 1.0f) {
        pvars->unk_84 -= 1.0f;
    }
    for (strand = 0; strand < 4; strand++) {
        if ((pvars->flags & 1) && pvars->path[strand] >= 0) {
            struct MapPathTable *p = map_path_table[pvars->path[strand]];
            for (point = 0; point < pvars->count; point++) {
                *(vu0_q *)&strand_point_rows[pvars->strand_row + strand][point] = ((vu0_q *)&p->pts)[point];
            }
            if (pvars->flags & 8) {
                vec_sub_ab(&to_hero, &hero_position, &pvars->offset);
                dist = vec_length(&to_hero);
                vec_set_length(&to_hero, &to_hero, 1.1f);
                if (pvars->unk_D4 + 1.1f < dist) {
                } else {
                    strength = 1.0f - (dist - 1.1f) / pvars->unk_D4;
                    for (point = 0; point < pvars->count; point++) {
                        *(vu0_q *)&relative = *(vu0_q *)&strand_point_rows[pvars->strand_row + strand][point];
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
            *(vu0_q *)&tangent = 0;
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
                *(vu0_q *)&strand_point_rows[pvars->strand_row + strand][point] = *(vu0_q *)&radial;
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
            vec_scale(&jitter, &random_vector_table[point], pvars->unk_90 * segment_length);
        }
        if (!(pvars->flags & 0x80)) {
            fc = (f32)point;
            first = pvars->unk_A0 * fast_sin(angle_wrap(pvars->angle + fc * -DEG_TO_RAD(102.0f)));
            phase = angle_wrap(pvars->angle3 + fc * -DEG_TO_RAD(87.0f));
            vertical = segment_length * (first * fast_sin(phase));
        }
        if (!(pvars->flags & 0x100)) {
            angle = angle_add(fast_atan2(tangent.x, tangent.y), DEG_TO_RAD(90.0f));
            mag = segment_length * pvars->unk_A4 * fast_cos(phase);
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
