#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_32.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "common.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L32_003B61B8 */
#include "vu0.h"


extern void vidcomic_motion_reset(void *, void *);
extern void path_l32_point_at(void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern f32 vec_distance_us(void *, void *);
extern s32 coll_sphere_push(void *, f32, s32, void *);
extern void vec_split_along(void *, void *, void *, void *);
extern f32 vec_length_us(void *);
extern void *vidcomic4_path_table[];
extern vu0_v4 vidcomic4_coll_hit_point;
extern f32 D_L32_001DE564_003B61B8;
extern f32 D_L32_001DE57C_003B61B8;
extern f32 vidcomic4_enemy_weave_width_us;
extern s32 vidcomic4_path_push_max_tries_us;
__asm__(".extern D_L32_001DEFC8, 4");

/* Initializes the enemy spawner. For each of its four waves it samples the wave's spline at 32
   points and builds two side paths offset left and right, pulled in where they would cross a
   wall; frame counts are converted from 60 Hz to 50 Hz. */
void vidcomic_enemy_spawner_init_us(struct Moby *a0) {
    SpawnerPathVars *v = a0->pvar;
    vu0_v4 A;
    vu0_v4 B;
    vu0_v4 C;
    vu0_v4 up;
    vu0_v4 D;
    vu0_v4 E;
    vu0_v4 F;
    vu0_v4 G;
    vu0_v4 H;
    vu0_v4 I;
    f32 r;
    f32 w;
    s32 i;
    s32 j;
    s32 k;
    s32 flag;

    vidcomic_motion_reset(a0, &v->motion);
    r = D_L32_001DE564_003B61B8 * D_L32_001DE57C_003B61B8;
    w = r + vidcomic4_enemy_weave_width_us;
    qzero(&up);
    up.y = 1.0f;
    for (i = 0; i < 4; i++) {
        v->e[i].end = (v->e[i].end);
        v->e[i].start = (v->e[i].start);
        v->slot[i] = 0;
        path_l32_point_at(vidcomic4_path_table[v->e[i].vidcomic4_path_index], &A, 0.0f);
        v->e[i].a[0] = v->e[i].c[0] = A.x;
        v->e[i].b[0] = v->e[i].d[0] = A.z;
        for (j = 1; j < 32; j++) {
            path_l32_point_at(vidcomic4_path_table[v->e[i].vidcomic4_path_index], &B, (f32)j * 0.03125f);
            vec_sub_ab(&C, &B, &A);
            vec3_cross_us(&D, &C, &up);
            vec_set_length_us(&E, &D, w);
            vec_add_ab(&F, &E, &B);
            if (coll_line_us(&B, &F, 2, 0, 0)) {
                vec_set_length_us(&E, &E, vec_distance_us(&B, &vidcomic4_coll_hit_point) - r);
            }
            flag = 0;
            for (k = 0; k < vidcomic4_path_push_max_tries_us && flag == 0; k++) {
                vec_add_ab(&F, &E, &B);
                if (coll_sphere_push(&F, r, 2, 0)) {
                    vec_sub_ba(&G, &vidcomic4_coll_hit_point, &F);
                    vec_split_along(&G, &D, &H, &I);
                    vec_set_length_us(&E, &E, vec_length_us(&E) - r + vec_length_us(&H));
                } else {
                    flag = 1;
                }
            }
            if (flag == 0) {
                v->e[i].a[j] = B.x;
                v->e[i].b[j] = B.z;
            } else {
                v->e[i].a[j] = F.x;
                v->e[i].b[j] = F.z;
            }
            vec_set_length_us(&E, &D, -w);
            vec_add_ab(&F, &E, &B);
            if (coll_line_us(&B, &F, 2, 0, 0)) {
                vec_set_length_us(&E, &E, vec_distance_us(&B, &vidcomic4_coll_hit_point) - r);
            }
            flag = 0;
            for (k = 0; k < vidcomic4_path_push_max_tries_us && flag == 0; k++) {
                vec_add_ab(&F, &E, &B);
                if (coll_sphere_push(&F, r, 2, 0)) {
                    vec_sub_ba(&G, &vidcomic4_coll_hit_point, &F);
                    vec_split_along(&G, &D, &H, &I);
                    vec_set_length_us(&E, &E, vec_length_us(&E) - r + vec_length_us(&H));
                } else {
                    flag = 1;
                }
            }
            if (flag == 0) {
                v->e[i].c[j] = B.x;
                v->e[i].d[j] = B.z;
            } else {
                v->e[i].c[j] = F.x;
                v->e[i].d[j] = F.z;
            }
            A = B;
        }
    }
    v->unk_8E8 = 0;
    v->unk_8EC = v->unk_8EC * 0.000277777785f;
    v->unk_8D4 = (v->unk_8D4);
}
/* localdecomp:end func_L32_003B61B8 */
