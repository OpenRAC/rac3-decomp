#include "common.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l05_001e2680.h"
#include "names/variants/levels/shared/gameplay/sharpshooter_bolt_update.h"

typedef int u128_t __attribute__((mode(TI)));

#include "vu0.h"
/* localdecomp:start func_L05_003629B8 */
typedef int Q_3629B8 __attribute__((mode(TI)));
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V_3629B8;
typedef struct { V_3629B8 origin, pos, dir; u8 pad30[4]; float distance, age, damage; } SharpshooterBoltVars;
typedef struct { u8 pad[0x68]; SharpshooterBoltVars *p; u8 pad6c[0xaa - 0x6c]; s16 kind; u8 padac[12]; void *owner; } SharpshooterBoltMoby;
typedef struct { u8 pad[0x18]; SharpshooterBoltMoby *obj; u8 gap[4]; V_3629B8 pos; } SharpshooterBoltCollResult;
typedef struct { u8 pad[0x1a]; u16 kind; u8 rest[0x14]; } SharpshooterBoltDamage;
extern float sharpshooter_bolt_speed, sharpshooter_bolt_tail_speed, sharpshooter_bolt_extend_frames, sharpshooter_bolt_lifetime_frames, sharpshooter_bolt_ripple_size_min, sharpshooter_bolt_ripple_size_max, sharpshooter_bolt_ripple_growth;
extern int sharpshooter_bolt_ripple_color, sharpshooter_bolt_ripple_chance;
__asm__(".extern D_L05_001DDA40,4");
__asm__(".extern D_L05_001DDA44,4");
__asm__(".extern D_L05_001DDA48,4");
__asm__(".extern D_L05_001DDA4C,4");
__asm__(".extern D_L05_001DDA50,4");
__asm__(".extern D_L05_001DDA54,4");
__asm__(".extern D_L05_001DDA58,4");
__asm__(".extern D_L05_001DDA5C,4");
__asm__(".extern D_L05_001DDA60,4");
extern SharpshooterBoltMoby *coll_hit_moby[];
extern SharpshooterBoltCollResult coll_result[];
extern void sharpshooter_bolt_draw(u8 *);
extern void vec_set_length(void *, void *, float);
extern float vec_distance_xy(void *, void *);
extern void damage_info_fill(void *, SharpshooterBoltMoby *, int, float, void *);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern int coll_line(void *, void *, int, void *, void *);
extern int moby_is_triggered(void *);
extern void sharpshooter_bolt_explode_003629B8(void *, int);
extern void moby_set_triggered(void *, int);
extern void moby_remove(void *);
extern int rand_below(int);
extern float rand_range(float, float);
extern u8 *particle_spawn_ripple(void *, void *, int, float, float);
extern void draw_callback_add(void *, void *);

/* Update for the Sharpshooter's bolt. The head flies out for a while, then the tail catches up,
   damaging what the line between them hits; on a hit or when its time is up it explodes and is
   removed. */
void sharpshooter_bolt_update(SharpshooterBoltMoby *bolt) {
    V_3629B8 trace_from;
    V_3629B8 push;
    SharpshooterBoltDamage damage_info;
    V_3629B8 behind_head;
    V_3629B8 tail_step;
    SharpshooterBoltVars *pvars = bolt->p;
    int did_hit;
    SharpshooterBoltCollResult *g;
    V_3629B8 *point;
    V_3629B8 *dst;
    u8 *particle;
    float damage;
    pvars->age += 1.0f;
    if (pvars->age > 2.0f) trace_from = pvars->pos;
    else trace_from = pvars->origin;
    damage = pvars->damage;
    if (pvars->age < sharpshooter_bolt_extend_frames) {
        pvars->distance += sharpshooter_bolt_speed * 0.020000001f;
        vec_set_length(&pvars->pos, &pvars->dir, pvars->distance);
        vec_set_length(&push, &pvars->dir, 0.080000006f);
        damage_info_fill(&damage_info, bolt, 0x10001, damage, &push);
        damage_info.kind = bolt->kind;
        vec_add_ba(&pvars->pos, &pvars->origin, &pvars->pos);
        vec_set_length(&behind_head, &pvars->dir, -(sharpshooter_bolt_speed * 0.020000001f));
        vec_add_ab(&behind_head, &behind_head, &pvars->pos);
        moby_list_coll_on();
        did_hit = coll_line(&trace_from, &pvars->pos, 0, bolt, &damage_info);
        if (did_hit && coll_hit_moby[0] && coll_hit_moby[0]->kind == 0x186d && ((u8 *)coll_hit_moby[0])[0x20] != 2 && ((u8 *)coll_hit_moby[0])[0x20] != 5) ((u8 *)coll_hit_moby[0])[0x20] = 4;
        moby_list_coll_off();
        if (did_hit && (g = coll_result, g->obj != bolt->owner) && (!g->obj || g->obj->kind != 0x1625)) goto impact;
    } else if (pvars->age >= sharpshooter_bolt_extend_frames && pvars->age < sharpshooter_bolt_lifetime_frames) {
        if (vec_distance_xy(&pvars->origin, &pvars->pos) > sharpshooter_bolt_speed * 0.020000001f) {
            pvars->distance += sharpshooter_bolt_speed * 0.020000001f;
            vec_set_length(&pvars->pos, &pvars->dir, pvars->distance);
            vec_set_length(&push, &pvars->dir, 0.080000006f);
            damage_info_fill(&damage_info, bolt, 0x10001, damage, &push);
            damage_info.kind = bolt->kind;
            vec_add_ba(&pvars->pos, &pvars->origin, &pvars->pos);
            /* Dead store kept by user ruling (2026-12-10): the first `point = &retreat` is overwritten at
             * once, but it puts the frame address (fp + 96) into cse's table in this extended block, so
             * `dst = &retreat` gets a REG_EQUAL note and local-alloc folds it back into the call's
             * addiu $a0,$sp,0x60 (update_equiv_regs), which gives retail's argument order. No live form
             * exists: retail computes &retreat nowhere else, and without the earlier copy dst is 3 off. */
            point = &tail_step;
            point = &pvars->pos;
            dst = &tail_step;
            vec_set_length(&behind_head, &pvars->dir, -(sharpshooter_bolt_speed * 0.020000001f));
            vec_add_ab(&behind_head, &behind_head, point);
            moby_list_coll_on();
            did_hit = coll_line(&trace_from, point, 0, bolt, &damage_info);
            if (did_hit && coll_hit_moby[0] && coll_hit_moby[0]->kind == 0x186d && ((u8 *)coll_hit_moby[0])[0x20] != 2 && ((u8 *)coll_hit_moby[0])[0x20] != 5) ((u8 *)coll_hit_moby[0])[0x20] = 4;
            moby_list_coll_off();
            if (did_hit && (g = coll_result, g->obj != bolt->owner) && (!g->obj || g->obj->kind != 0x1625)) {
impact:
                point = &g->pos;
                pvars->pos = *point;
                if (!moby_is_triggered(bolt)) {
                    sharpshooter_bolt_explode_003629B8(point, 20);
                    moby_set_triggered(bolt, 1);
                }
                moby_remove(bolt);
                return;
            }
            vec_set_length(dst, &pvars->dir, sharpshooter_bolt_tail_speed * 0.020000001f);
            vec_add_ab(&pvars->origin, &pvars->origin, &tail_step);
        } else return;
    } else {
        goto expired;
    }
    if (!rand_below(sharpshooter_bolt_ripple_chance)) {
        float f = rand_range(sharpshooter_bolt_ripple_size_min, sharpshooter_bolt_ripple_size_max);
        particle = particle_spawn_ripple(&pvars->pos, 0, sharpshooter_bolt_ripple_color, f, sharpshooter_bolt_ripple_growth * 210000.0f);
        if (particle) particle[1] = 0;
    }
    draw_callback_add(sharpshooter_bolt_draw, bolt);
    return;
expired:
    sharpshooter_bolt_explode_003629B8(&pvars->pos, 20);
    moby_remove(bolt);
}
/* localdecomp:end func_L05_003629B8 */

/* localdecomp:start func_L05_00362E38 */
extern char *moby_spawn(int, int);

/* Spawns the Sharpshooter's bolt (class 0x16F1) for owner, starting at *a, heading along *b and
   doing f damage. Returns the new moby, or 0. */
void *sharpshooter_fire(char *owner, u128_t *origin, u128_t *direction, float damage)
{
    float origin_copy[4] __attribute__((aligned(16)));
    float direction_copy[4] __attribute__((aligned(16)));
    char *bolt;
    char *pvars;

    *(u128_t *)origin_copy = *origin;
    *(u128_t *)direction_copy = *direction;
    bolt = moby_spawn(0x16F1, 0x80);
    if (bolt != 0) {
        *(unsigned char *)(bolt + 0x30) = 0xFF;
        *(short *)(bolt + 0x32) = 0xFF;
        *(unsigned char *)(bolt + 0x31) = 1;
        *(unsigned char *)(bolt + 0x20) = 0;
        *(char **)(bolt + 0xB8) = owner;
        pvars = *(char **)(bolt + 0x68);
        *(long *)(bolt + 0x38) = *(long *)(owner + 0x38);
        *(u128_t *)(bolt + 0x10) = *(u128_t *)pvars;
        *(u128_t *)pvars = *(u128_t *)origin_copy;
        *(u128_t *)(pvars + 0x20) = *(u128_t *)direction_copy;
        *(float *)(pvars + 0x3C) = damage;
        *(int *)(pvars + 0x38) = 0;
        *(int *)(pvars + 0x34) = 0;
    }
    return bolt;
}
/* localdecomp:end func_L05_00362E38 */

/* localdecomp:start func_L05_00362EE0 */
typedef int u128_361BA8 __attribute__((mode(TI)));
extern void sharpshooter_bolt_draw_ribbon_00362EE0(u8 *a0, u128_361BA8 *a1);
extern void sharpshooter_bolt_draw_double_ribbon_00362EE0(u8 *a0, u128_361BA8 *a1);
/* Draw callback for the Sharpshooter's bolt: draws its two ribbon layers. */
void sharpshooter_bolt_draw(u8 *bolt) {
    u128_361BA8 origin;
    u128_361BA8 *pvars = *(u128_361BA8 **)(bolt + 104);
    origin = *pvars;
    sharpshooter_bolt_draw_ribbon_00362EE0(bolt, &origin);
    origin = *pvars;
    sharpshooter_bolt_draw_double_ribbon_00362EE0(bolt, &origin);
}
/* localdecomp:end func_L05_00362EE0 */



/* localdecomp:start func_L05_00362F30 */
#include "vu0.h"
typedef struct { f32 a; f32 b; } SharpshooterBoltUv;
typedef struct {
    vu0_v4 v[4];
    s32 c[4];
    SharpshooterBoltUv p[4];
    long z;
    long r;
    long k;
    long m;
} SharpshooterBoltQuad;
extern vu0_v4 view_position_00362F30;
__asm__(".extern D_L05_001E2680_00362F30, 16");
extern f32 sharpshooter_bolt_quad_u[2];
extern f32 sharpshooter_bolt_quad_v[2];
extern f32 D_L05_001DDA64_00362F30;
__asm__(".extern D_L05_001DDA64_00362F30, 4");
extern s32 D_L05_001DDA6C_00362F30;
__asm__(".extern D_L05_001DDA6C_00362F30, 4");
extern s32 D_L05_001DDA74_00362F30;
__asm__(".extern D_L05_001DDA74_00362F30, 4");
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern long fx_tex0(s32);
extern void fx_quad_draw(void *, s32, s32);

/* Draws one camera-facing textured quad (effect texture 0xE) stretched between the bolt's tail
   and head. */
void sharpshooter_bolt_draw_ribbon(u8 *bolt, u128_361BA8 *origin) {
    vu0_v4 arg;
    SharpshooterBoltQuad quad;
    vu0_v4 tail_side;
    vu0_v4 head_side;
    vu0_v4 along;
    vu0_v4 d;
    vu0_v4 e;
    vu0_v4 f;
    vu0_v4 g;
    u8 *pvars;
    s32 i;
    f32 *pu;
    f32 *pv;
    u128_361BA8 tu;
    vu0_q M;
    vu0_q T;
    vu0_q cs;

    tu = *origin;
    vec_copy(&f, &view_position_00362F30);
    vec_copy(&g, &view_position_00362F30);
    *(u128_361BA8 *)&arg = tu;
    pvars = *(u8 **)(bolt + 0x68);
    __asm__("lqc2 %0, %1" : "=j"(cs) : "m"(*(vu0_v4 *)(pvars + 0x10)));
    __asm__("lqc2 %0, %1" : "=j"(M) : "m"(*(vu0_v4 *)pvars));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(M) : "j"(M), "j"(cs));
    __asm__("sqc2 %1, %0" : "=m"(along) : "j"(M));
    __asm__("lqc2 %0, %1" : "=j"(M) : "m"(f));
    __asm__("lqc2 %0, %1" : "=j"(T) : "m"(*(vu0_v4 *)pvars));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(T) : "j"(T), "j"(M));
    __asm__("sqc2 %1, %0" : "=m"(tail_side) : "j"(T));
    __asm__("lqc2 %0, %1" : "=j"(T) : "m"(g));
    __asm__("lqc2 %0, %1" : "=j"(M) : "m"(*(vu0_v4 *)(pvars + 0x10)));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(M) : "j"(M), "j"(T));
    __asm__("sqc2 %1, %0" : "=m"(head_side) : "j"(M));
    vec3_cross(&tail_side, &tail_side, &along);
    vec_set_length(&tail_side, &tail_side, D_L05_001DDA64_00362F30);
    vec3_cross(&head_side, &head_side, &along);
    vec_set_length(&head_side, &head_side, D_L05_001DDA64_00362F30);
    quad.r = fx_tex0(0xE);
    quad.k = 0x0000FF9000000260;
    quad.m = ((long)D_L05_001DDA6C_00362F30 << 32) | 0x48;
    quad.z = 0;
    quad.c[0] = quad.c[1] = quad.c[2] = quad.c[3] = D_L05_001DDA74_00362F30;
    pu = &quad.p[0].a;
    pv = &quad.p[0].b;
    for (i = 0; i < 4; i++) {
        pu[i * 2] = sharpshooter_bolt_quad_u[i * 2];
        pv[i * 2] = sharpshooter_bolt_quad_v[i * 2];
    }
    vec_sub_ba(&e, pvars, &tail_side);
    d = e;
    quad.v[0] = d;
    vec_add_ba(&e, pvars, &tail_side);
    d = e;
    quad.v[1] = d;
    vec_sub_ba(&e, pvars + 0x10, &head_side);
    d = e;
    quad.v[2] = d;
    vec_add_ab(&e, pvars + 0x10, &head_side);
    d = e;
    quad.v[3] = d;
    fx_quad_draw(&quad, 0, 0);
}
/* localdecomp:end func_L05_00362F30 */



/* localdecomp:start func_L05_00363110 */
#include "vu0.h"
typedef struct { f32 a; f32 b; } P_00363110;
typedef struct {
    vu0_v4 v[4];
    s32 c[4];
    P_00363110 p[4];
    long z;
    long r;
    long k;
    long m;
} S_00363110;
extern vu0_v4 view_position;
__asm__(".extern D_L05_001E2680, 16");
extern f32 sharpshooter_bolt_quad_u[2];
extern f32 sharpshooter_bolt_quad_v[2];
extern f32 D_L05_001DDA68_00363110;
__asm__(".extern D_L05_001DDA68_00363110, 4");
extern s32 D_L05_001DDA70_00363110;
__asm__(".extern D_L05_001DDA70_00363110, 4");
extern s32 sharpshooter_bolt_double_ribbon_color;
__asm__(".extern D_L05_001DDA78, 4");
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern long fx_tex0(s32);
extern void fx_quad_draw(void *, s32, s32);

/* Draws the bolt's second quad between tail and head, once with effect texture 0x13 and again
   with texture 0x17 blended differently. */
void sharpshooter_bolt_draw_double_ribbon(u8 *bolt, u128_361BA8 *origin) {
    vu0_v4 arg;
    S_00363110 quad;
    vu0_v4 tail_side;
    vu0_v4 head_side;
    vu0_v4 along;
    vu0_v4 d;
    vu0_v4 e;
    vu0_v4 f;
    vu0_v4 g;
    u8 *pvars;
    s32 i;
    f32 *pu;
    f32 *pv;
    u128_361BA8 tu;
    vu0_q M;
    vu0_q T;
    vu0_q cs;

    tu = *origin;
    vec_copy(&f, &view_position);
    vec_copy(&g, &view_position);
    *(u128_361BA8 *)&arg = tu;
    pvars = *(u8 **)(bolt + 0x68);
    __asm__("lqc2 %0, %1" : "=j"(cs) : "m"(*(vu0_v4 *)(pvars + 0x10)));
    __asm__("lqc2 %0, %1" : "=j"(M) : "m"(*(vu0_v4 *)pvars));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(M) : "j"(M), "j"(cs));
    __asm__("sqc2 %1, %0" : "=m"(along) : "j"(M));
    __asm__("lqc2 %0, %1" : "=j"(M) : "m"(f));
    __asm__("lqc2 %0, %1" : "=j"(T) : "m"(*(vu0_v4 *)pvars));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(T) : "j"(T), "j"(M));
    __asm__("sqc2 %1, %0" : "=m"(tail_side) : "j"(T));
    __asm__("lqc2 %0, %1" : "=j"(T) : "m"(g));
    __asm__("lqc2 %0, %1" : "=j"(M) : "m"(*(vu0_v4 *)(pvars + 0x10)));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(M) : "j"(M), "j"(T));
    __asm__("sqc2 %1, %0" : "=m"(head_side) : "j"(M));
    vec3_cross(&tail_side, &tail_side, &along);
    vec_set_length(&tail_side, &tail_side, D_L05_001DDA68_00363110);
    vec3_cross(&head_side, &head_side, &along);
    vec_set_length(&head_side, &head_side, D_L05_001DDA68_00363110);
    quad.r = fx_tex0(0x13);
    quad.k = 0x0000FF9000000260;
    quad.m = ((long)D_L05_001DDA70_00363110 << 32) | 0x48;
    quad.z = 0;
    quad.c[0] = quad.c[1] = quad.c[2] = quad.c[3] = sharpshooter_bolt_double_ribbon_color;
    pu = &quad.p[0].a;
    pv = &quad.p[0].b;
    for (i = 0; i < 4; i++) {
        pu[i * 2] = sharpshooter_bolt_quad_u[i * 2];
        pv[i * 2] = sharpshooter_bolt_quad_v[i * 2];
    }
    vec_sub_ba(&e, pvars, &tail_side);
    d = e;
    quad.v[0] = d;
    vec_add_ba(&e, pvars, &tail_side);
    d = e;
    quad.v[1] = d;
    vec_sub_ba(&e, pvars + 0x10, &head_side);
    d = e;
    quad.v[2] = d;
    vec_add_ba(&e, pvars + 0x10, &head_side);
    d = e;
    quad.v[3] = d;
    fx_quad_draw(&quad, 0, 0);
    quad.r = fx_tex0(0x17);
    quad.k = 0x0000FF9000000260;
    quad.m = 0x0000008000000048;
    quad.z = 0;
    fx_quad_draw(&quad, 0, 0);
}
/* localdecomp:end func_L05_00363110 */

/* localdecomp:start func_L05_00363330 */
extern void explosion_spawn(void *a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3,
                          f32 f12, f32 f13, f32 f14, f32 f15,
                          s32 s0, s32 s1, s32 s2, s32 s3, s32 s4, s32 s5, s32 s6, s32 s7,
                          s32 s8, s32 s9, s32 s10, s32 s11, s32 s12, s32 s13,
                          s32 s14, s32 s15, s32 s16, s32 s17);

/* Spawns the bolt's explosion at the point a0. */
void sharpshooter_bolt_explode(void *pos) {
    explosion_spawn(pos, 0, 5, 5, 5, 5, 5, 0, 0.45f, 0.0f, 0.0f, 0.0f,
                  0, 1, 1, 0, 0, 1, 0x10000, 0,
                  0x38D024, 0x38D024, 0x38D024, 0x38D024, 0x38D024, 0x38D024,
                  0x7F38D024, 0x2838D024, 0x38D024, 0);
}
/* localdecomp:end func_L05_00363330 */
