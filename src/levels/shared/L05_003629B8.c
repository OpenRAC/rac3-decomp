#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

#include "vu0.h"
/* localdecomp:start func_L05_003629B8 */
typedef int Q_3629B8 __attribute__((mode(TI)));
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V_3629B8;
typedef struct { V_3629B8 origin, pos, dir; u8 pad30[4]; float distance, age, damage; } P_3629B8;
typedef struct { u8 pad[0x68]; P_3629B8 *p; u8 pad6c[0xaa - 0x6c]; s16 kind; u8 padac[12]; void *owner; } M_3629B8;
typedef struct { u8 pad[0x18]; M_3629B8 *obj; u8 gap[4]; V_3629B8 pos; } HitGlobal_3629B8;
typedef struct { u8 pad[0x1a]; u16 kind; u8 rest[0x14]; } Hit_3629B8;
extern float D_L05_001DDA40, D_L05_001DDA44, D_L05_001DDA48, D_L05_001DDA4C, D_L05_001DDA50, D_L05_001DDA54, D_L05_001DDA58;
extern int D_L05_001DDA5C, D_L05_001DDA60;
__asm__(".extern D_L05_001DDA40,4");
__asm__(".extern D_L05_001DDA44,4");
__asm__(".extern D_L05_001DDA48,4");
__asm__(".extern D_L05_001DDA4C,4");
__asm__(".extern D_L05_001DDA50,4");
__asm__(".extern D_L05_001DDA54,4");
__asm__(".extern D_L05_001DDA58,4");
__asm__(".extern D_L05_001DDA5C,4");
__asm__(".extern D_L05_001DDA60,4");
extern M_3629B8 *D_L05_001EA6D8[];
extern HitGlobal_3629B8 D_L05_001EA6C0[];
extern void func_L05_00362EE0(u8 *);
extern void func_0038CF68(void *, void *, float);
extern float func_0038CF38(void *, void *);
extern void func_L01_00446760(void *, M_3629B8 *, int, float, void *);
extern void func_L01_004CB320(void);
extern void func_L01_004CB358(void);
extern int func_003D3CB0(void *, void *, int, void *, void *);
extern int func_L01_00456250(void *);
extern void func_L05_00363330_003629B8(void *, int);
extern void func_L01_00456230(void *, int);
extern void func_003C2880(void *);
extern int func_00382468(int);
extern float func_003824E0(float, float);
extern u8 *func_L01_0046A938(void *, void *, int, float, float);
extern void func_L01_00404A10(void *, void *);

/* Update for the Sharpshooter's bolt. The head flies out for a while, then the tail catches up,
   damaging what the line between them hits; on a hit or when its time is up it explodes and is
   removed. */
void func_L05_003629B8(M_3629B8 *bolt) {
    V_3629B8 trace_from;
    V_3629B8 push;
    Hit_3629B8 damage_info;
    V_3629B8 behind_head;
    V_3629B8 tail_step;
    P_3629B8 *pvars = bolt->p;
    int did_hit;
    HitGlobal_3629B8 *g;
    V_3629B8 *point;
    V_3629B8 *dst;
    u8 *particle;
    float damage;
    pvars->age += 1.0f;
    if (pvars->age > 2.0f) trace_from = pvars->pos;
    else trace_from = pvars->origin;
    damage = pvars->damage;
    if (pvars->age < D_L05_001DDA48) {
        pvars->distance += D_L05_001DDA40 * 0.020000001f;
        func_0038CF68(&pvars->pos, &pvars->dir, pvars->distance);
        func_0038CF68(&push, &pvars->dir, 0.080000006f);
        func_L01_00446760(&damage_info, bolt, 0x10001, damage, &push);
        damage_info.kind = bolt->kind;
        vec_add_ba(&pvars->pos, &pvars->origin, &pvars->pos);
        func_0038CF68(&behind_head, &pvars->dir, -(D_L05_001DDA40 * 0.020000001f));
        vec_add_ab(&behind_head, &behind_head, &pvars->pos);
        func_L01_004CB320();
        did_hit = func_003D3CB0(&trace_from, &pvars->pos, 0, bolt, &damage_info);
        if (did_hit && D_L05_001EA6D8[0] && D_L05_001EA6D8[0]->kind == 0x186d && ((u8 *)D_L05_001EA6D8[0])[0x20] != 2 && ((u8 *)D_L05_001EA6D8[0])[0x20] != 5) ((u8 *)D_L05_001EA6D8[0])[0x20] = 4;
        func_L01_004CB358();
        if (did_hit && (g = D_L05_001EA6C0, g->obj != bolt->owner) && (!g->obj || g->obj->kind != 0x1625)) goto impact;
    } else if (pvars->age >= D_L05_001DDA48 && pvars->age < D_L05_001DDA4C) {
        if (func_0038CF38(&pvars->origin, &pvars->pos) > D_L05_001DDA40 * 0.020000001f) {
            pvars->distance += D_L05_001DDA40 * 0.020000001f;
            func_0038CF68(&pvars->pos, &pvars->dir, pvars->distance);
            func_0038CF68(&push, &pvars->dir, 0.080000006f);
            func_L01_00446760(&damage_info, bolt, 0x10001, damage, &push);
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
            func_0038CF68(&behind_head, &pvars->dir, -(D_L05_001DDA40 * 0.020000001f));
            vec_add_ab(&behind_head, &behind_head, point);
            func_L01_004CB320();
            did_hit = func_003D3CB0(&trace_from, point, 0, bolt, &damage_info);
            if (did_hit && D_L05_001EA6D8[0] && D_L05_001EA6D8[0]->kind == 0x186d && ((u8 *)D_L05_001EA6D8[0])[0x20] != 2 && ((u8 *)D_L05_001EA6D8[0])[0x20] != 5) ((u8 *)D_L05_001EA6D8[0])[0x20] = 4;
            func_L01_004CB358();
            if (did_hit && (g = D_L05_001EA6C0, g->obj != bolt->owner) && (!g->obj || g->obj->kind != 0x1625)) {
impact:
                point = &g->pos;
                pvars->pos = *point;
                if (!func_L01_00456250(bolt)) {
                    func_L05_00363330_003629B8(point, 20);
                    func_L01_00456230(bolt, 1);
                }
                func_003C2880(bolt);
                return;
            }
            func_0038CF68(dst, &pvars->dir, D_L05_001DDA44 * 0.020000001f);
            vec_add_ab(&pvars->origin, &pvars->origin, &tail_step);
        } else return;
    } else {
        goto expired;
    }
    if (!func_00382468(D_L05_001DDA60)) {
        float f = func_003824E0(D_L05_001DDA50, D_L05_001DDA54);
        particle = func_L01_0046A938(&pvars->pos, 0, D_L05_001DDA5C, f, D_L05_001DDA58 * 210000.0f);
        if (particle) particle[1] = 0;
    }
    func_L01_00404A10(func_L05_00362EE0, bolt);
    return;
expired:
    func_L05_00363330_003629B8(&pvars->pos, 20);
    func_003C2880(bolt);
}
/* localdecomp:end func_L05_003629B8 */

/* localdecomp:start func_L05_00362E38 */
extern char *func_003C24B0(int, int);

/* Spawns the Sharpshooter's bolt (class 0x16F1) for owner, starting at *a, heading along *b and
   doing f damage. Returns the new moby, or 0. */
void *func_L05_00362E38(char *owner, u128_t *origin, u128_t *direction, float damage)
{
    float origin_copy[4] __attribute__((aligned(16)));
    float direction_copy[4] __attribute__((aligned(16)));
    char *bolt;
    char *pvars;

    *(u128_t *)origin_copy = *origin;
    *(u128_t *)direction_copy = *direction;
    bolt = func_003C24B0(0x16F1, 0x80);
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
extern void func_L05_00362F30_00362EE0(u8 *a0, u128_361BA8 *a1);
extern void func_L05_00363110_00362EE0(u8 *a0, u128_361BA8 *a1);
/* Draw callback for the Sharpshooter's bolt: draws its two ribbon layers. */
void func_L05_00362EE0(u8 *bolt) {
    u128_361BA8 origin;
    u128_361BA8 *pvars = *(u128_361BA8 **)(bolt + 104);
    origin = *pvars;
    func_L05_00362F30_00362EE0(bolt, &origin);
    origin = *pvars;
    func_L05_00363110_00362EE0(bolt, &origin);
}
/* localdecomp:end func_L05_00362EE0 */



/* localdecomp:start func_L05_00362F30 */
#include "vu0.h"
typedef struct { f32 a; f32 b; } P_00362F30;
typedef struct {
    vu0_v4 v[4];
    s32 c[4];
    P_00362F30 p[4];
    long z;
    long r;
    long k;
    long m;
} S_00362F30;
extern vu0_v4 D_L05_001E2680_00362F30;
__asm__(".extern D_L05_001E2680_00362F30, 16");
extern f32 D_L05_001DDA80[2];
extern f32 D_L05_001DDA84[2];
extern f32 D_L05_001DDA64_00362F30;
__asm__(".extern D_L05_001DDA64_00362F30, 4");
extern s32 D_L05_001DDA6C_00362F30;
__asm__(".extern D_L05_001DDA6C_00362F30, 4");
extern s32 D_L05_001DDA74_00362F30;
__asm__(".extern D_L05_001DDA74_00362F30, 4");
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern long func_00389598(s32);
extern void func_003D2DA0(void *, s32, s32);

/* Draws one camera-facing textured quad (effect texture 0xE) stretched between the bolt's tail
   and head. */
void func_L05_00362F30(u8 *bolt, u128_361BA8 *origin) {
    vu0_v4 arg;
    S_00362F30 quad;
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
    vec_copy(&f, &D_L05_001E2680_00362F30);
    vec_copy(&g, &D_L05_001E2680_00362F30);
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
    func_0038CE90(&tail_side, &tail_side, &along);
    func_0038CF68(&tail_side, &tail_side, D_L05_001DDA64_00362F30);
    func_0038CE90(&head_side, &head_side, &along);
    func_0038CF68(&head_side, &head_side, D_L05_001DDA64_00362F30);
    quad.r = func_00389598(0xE);
    quad.k = 0x0000FF9000000260;
    quad.m = ((long)D_L05_001DDA6C_00362F30 << 32) | 0x48;
    quad.z = 0;
    quad.c[0] = quad.c[1] = quad.c[2] = quad.c[3] = D_L05_001DDA74_00362F30;
    pu = &quad.p[0].a;
    pv = &quad.p[0].b;
    for (i = 0; i < 4; i++) {
        pu[i * 2] = D_L05_001DDA80[i * 2];
        pv[i * 2] = D_L05_001DDA84[i * 2];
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
    func_003D2DA0(&quad, 0, 0);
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
extern vu0_v4 D_L05_001E2680;
__asm__(".extern D_L05_001E2680, 16");
extern f32 D_L05_001DDA80[2];
extern f32 D_L05_001DDA84[2];
extern f32 D_L05_001DDA68_00363110;
__asm__(".extern D_L05_001DDA68_00363110, 4");
extern s32 D_L05_001DDA70_00363110;
__asm__(".extern D_L05_001DDA70_00363110, 4");
extern s32 D_L05_001DDA78;
__asm__(".extern D_L05_001DDA78, 4");
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern long func_00389598(s32);
extern void func_003D2DA0(void *, s32, s32);

/* Draws the bolt's second quad between tail and head, once with effect texture 0x13 and again
   with texture 0x17 blended differently. */
void func_L05_00363110(u8 *bolt, u128_361BA8 *origin) {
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
    vec_copy(&f, &D_L05_001E2680);
    vec_copy(&g, &D_L05_001E2680);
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
    func_0038CE90(&tail_side, &tail_side, &along);
    func_0038CF68(&tail_side, &tail_side, D_L05_001DDA68_00363110);
    func_0038CE90(&head_side, &head_side, &along);
    func_0038CF68(&head_side, &head_side, D_L05_001DDA68_00363110);
    quad.r = func_00389598(0x13);
    quad.k = 0x0000FF9000000260;
    quad.m = ((long)D_L05_001DDA70_00363110 << 32) | 0x48;
    quad.z = 0;
    quad.c[0] = quad.c[1] = quad.c[2] = quad.c[3] = D_L05_001DDA78;
    pu = &quad.p[0].a;
    pv = &quad.p[0].b;
    for (i = 0; i < 4; i++) {
        pu[i * 2] = D_L05_001DDA80[i * 2];
        pv[i * 2] = D_L05_001DDA84[i * 2];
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
    func_003D2DA0(&quad, 0, 0);
    quad.r = func_00389598(0x17);
    quad.k = 0x0000FF9000000260;
    quad.m = 0x0000008000000048;
    quad.z = 0;
    func_003D2DA0(&quad, 0, 0);
}
/* localdecomp:end func_L05_00363110 */

/* localdecomp:start func_L05_00363330 */
extern void func_L01_003303B8(void *a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3,
                          f32 f12, f32 f13, f32 f14, f32 f15,
                          s32 s0, s32 s1, s32 s2, s32 s3, s32 s4, s32 s5, s32 s6, s32 s7,
                          s32 s8, s32 s9, s32 s10, s32 s11, s32 s12, s32 s13,
                          s32 s14, s32 s15, s32 s16, s32 s17);

/* Spawns the bolt's explosion at the point a0. */
void func_L05_00363330(void *pos) {
    func_L01_003303B8(pos, 0, 5, 5, 5, 5, 5, 0, 0.45f, 0.0f, 0.0f, 0.0f,
                  0, 1, 1, 0, 0, 1, 0x10000, 0,
                  0x38D024, 0x38D024, 0x38D024, 0x38D024, 0x38D024, 0x38D024,
                  0x7F38D024, 0x2838D024, 0x38D024, 0);
}
/* localdecomp:end func_L05_00363330 */
