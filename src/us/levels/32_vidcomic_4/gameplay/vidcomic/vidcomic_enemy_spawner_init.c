#include "names/us/levels/level_32.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L32_003B7BE8 (src/levels/32_vidcomic_4/L32_003B7BE8.c). */
#include "common.h"

/* localdecomp:start func_L32_003B61B8 */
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
extern void func_00388758(void *, void *, void *);
extern void func_00388830(void *, void *, f32);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern f32 func_003887C8(void *, void *);
extern s32 coll_sphere_push(void *, f32, s32, void *);
extern void vec_split_along(void *, void *, void *, void *);
extern f32 func_00388770(void *);
extern void *vidcomic4_path_table[];
extern vu0_v4 vidcomic4_coll_hit_point;
extern f32 D_L32_001DE564_003B61B8;
extern f32 D_L32_001DE57C_003B61B8;
extern f32 vidcomic4_enemy_weave_width_us;
extern s32 vidcomic4_path_push_max_tries_us;
__asm__(".extern D_L32_001DEFC8, 4");

void vidcomic_enemy_spawner_init_us(u8 *a0) {
    SpawnerPathVars *v = *(SpawnerPathVars **)(a0 + 0x68);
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

    vidcomic_motion_reset(a0, &v->f50);
    r = D_L32_001DE564_003B61B8 * D_L32_001DE57C_003B61B8;
    w = r + vidcomic4_enemy_weave_width_us;
    qzero(&up);
    up.y = 1.0f;
    for (i = 0; i < 4; i++) {
        v->e[i].end = (v->e[i].end);
        v->e[i].start = (v->e[i].start);
        v->slot[i] = 0;
        path_l32_point_at(vidcomic4_path_table[v->e[i].id], &A, 0.0f);
        v->e[i].a[0] = v->e[i].c[0] = A.x;
        v->e[i].b[0] = v->e[i].d[0] = A.z;
        for (j = 1; j < 32; j++) {
            path_l32_point_at(vidcomic4_path_table[v->e[i].id], &B, (f32)j * 0.03125f);
            vec_sub_ab(&C, &B, &A);
            func_00388758(&D, &C, &up);
            func_00388830(&E, &D, w);
            vec_add_ab(&F, &E, &B);
            if (func_003CE740(&B, &F, 2, 0, 0)) {
                func_00388830(&E, &E, func_003887C8(&B, &vidcomic4_coll_hit_point) - r);
            }
            flag = 0;
            for (k = 0; k < vidcomic4_path_push_max_tries_us && flag == 0; k++) {
                vec_add_ab(&F, &E, &B);
                if (coll_sphere_push(&F, r, 2, 0)) {
                    vec_sub_ba(&G, &vidcomic4_coll_hit_point, &F);
                    vec_split_along(&G, &D, &H, &I);
                    func_00388830(&E, &E, func_00388770(&E) - r + func_00388770(&H));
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
            func_00388830(&E, &D, -w);
            vec_add_ab(&F, &E, &B);
            if (func_003CE740(&B, &F, 2, 0, 0)) {
                func_00388830(&E, &E, func_003887C8(&B, &vidcomic4_coll_hit_point) - r);
            }
            flag = 0;
            for (k = 0; k < vidcomic4_path_push_max_tries_us && flag == 0; k++) {
                vec_add_ab(&F, &E, &B);
                if (coll_sphere_push(&F, r, 2, 0)) {
                    vec_sub_ba(&G, &vidcomic4_coll_hit_point, &F);
                    vec_split_along(&G, &D, &H, &I);
                    func_00388830(&E, &E, func_00388770(&E) - r + func_00388770(&H));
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
            *(vu0_q *)&A = *(vu0_q *)&B;
        }
    }
    v->f8E8 = 0;
    v->f8EC = v->f8EC * 0.000277777785f;
    v->f8D4 = (v->f8D4);
}
/* localdecomp:end func_L32_003B61B8 */
