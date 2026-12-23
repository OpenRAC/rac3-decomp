#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"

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
} SpawnerWave;

typedef struct {
    u8 pad0[0x50];
    vu0_v4 f50;
    u8 pad60[0x20];
    SpawnerWave e[4];
    s32 slot[4];
    s32 f8D0;
    s32 f8D4;
    f32 f8D8;
    f32 f8DC;
    f32 f8E0;
    f32 f8E4;
    s32 f8E8;
    f32 f8EC;
} SpawnerPathVars;

extern void vidcomic_motion_reset(void *, void *);
extern void path_l32_point_at(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 vec_distance(void *, void *);
extern s32 coll_sphere_push(void *, f32, s32, void *);
extern void vec_split_along(void *, void *, void *, void *);
extern f32 vec_length(void *);
extern void *vidcomic4_path_table[];
extern vu0_v4 vidcomic4_coll_hit_point;
extern f32 vidcomic4_enemy_scale_max;
extern f32 vidcomic4_enemy_radius_per_scale;
extern f32 vidcomic4_enemy_weave_width;
extern s32 vidcomic4_path_push_max_tries;
__asm__(".extern D_L32_001DEF88, 4");

/* Initializes the enemy spawner. For each of its four waves it samples the wave's spline at 32
   points and builds two side paths offset left and right, pulled in where they would cross a
   wall; frame counts are converted from 60 Hz to 50 Hz. */
void vidcomic_enemy_spawner_init(u8 *moby) {
    SpawnerPathVars *pvars = *(SpawnerPathVars **)(moby + 0x68);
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

    vidcomic_motion_reset(moby, &pvars->f50);
    clearance = vidcomic4_enemy_scale_max * vidcomic4_enemy_radius_per_scale;
    half_width = clearance + vidcomic4_enemy_weave_width;
    qzero(&up);
    up.y = 1.0f;
    for (i = 0; i < 4; i++) {
        pvars->e[i].end = (pvars->e[i].end * 5 + 2) / 6;
        pvars->e[i].start = (pvars->e[i].start * 5 + 2) / 6;
        pvars->slot[i] = 0;
        path_l32_point_at(vidcomic4_path_table[pvars->e[i].id], &previous_point, 0.0f);
        pvars->e[i].a[0] = pvars->e[i].c[0] = previous_point.x;
        pvars->e[i].b[0] = pvars->e[i].d[0] = previous_point.z;
        for (j = 1; j < 32; j++) {
            path_l32_point_at(vidcomic4_path_table[pvars->e[i].id], &point, (f32)j * 0.03125f);
            vec_sub_ab(&tangent, &point, &previous_point);
            vec3_cross(&side, &tangent, &up);
            vec_set_length(&offset, &side, half_width);
            vec_add_ab(&probe, &offset, &point);
            if (coll_line(&point, &probe, 2, 0, 0)) {
                vec_set_length(&offset, &offset, vec_distance(&point, &vidcomic4_coll_hit_point) - clearance);
            }
            clear = 0;
            for (k = 0; k < vidcomic4_path_push_max_tries && clear == 0; k++) {
                vec_add_ab(&probe, &offset, &point);
                if (coll_sphere_push(&probe, clearance, 2, 0)) {
                    vec_sub_ba(&to_contact, &vidcomic4_coll_hit_point, &probe);
                    vec_split_along(&to_contact, &side, &along, &across);
                    vec_set_length(&offset, &offset, vec_length(&offset) - clearance + vec_length(&along));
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
            vec_set_length(&offset, &side, -half_width);
            vec_add_ab(&probe, &offset, &point);
            if (coll_line(&point, &probe, 2, 0, 0)) {
                vec_set_length(&offset, &offset, vec_distance(&point, &vidcomic4_coll_hit_point) - clearance);
            }
            clear = 0;
            for (k = 0; k < vidcomic4_path_push_max_tries && clear == 0; k++) {
                vec_add_ab(&probe, &offset, &point);
                if (coll_sphere_push(&probe, clearance, 2, 0)) {
                    vec_sub_ba(&to_contact, &vidcomic4_coll_hit_point, &probe);
                    vec_split_along(&to_contact, &side, &along, &across);
                    vec_set_length(&offset, &offset, vec_length(&offset) - clearance + vec_length(&along));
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
