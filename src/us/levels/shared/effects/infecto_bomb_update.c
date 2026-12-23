#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0038F728 (src/levels/shared/L01_0038EB80.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_0038E3A0 */
typedef int u128_390A40 __attribute__((mode(TI)));
typedef struct {
    u128_390A40 rotation;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
} InfectoBurstVars;
typedef struct {
    u8 pad_0[0x10];
    u128_390A40 position;
    s8 state;
    u8 pad_21[0x30 - 0x21];
    u8 unk_30;
    u8 pad_31[0x68 - 0x31];
    InfectoBurstVars *vars;
} InfectoBurstMoby;


typedef struct {
    vu0_q start, end, velocity;
    u8 *hit;
    s32 *options;
    s32 mode;
    f32 radius, factor0, factor1;
    s32 flags, unknown;
    u8 pad50[8];
    s32 field58;
    u8 pad5C[4];
} CollSweepMove;
extern s32 level_custom_gravity_us;
__asm__(".extern D_L01_001D673C, 16");
extern u8 *hero_moby[];
extern vu0_q coll_hit_point_us_l01[];
extern u8 zero_vector_us_l01[8];
__asm__(".extern D_L01_001DE020, 4");
__asm__(".extern D_L01_001DE024, 4");
extern f32 D_L01_001DE020 __attribute__((section(".sdata")));
extern f32 D_L01_001DE024 __attribute__((section(".sdata")));
void infecto_bomb_update_us(u8 *obj) {
    extern void blob_shadow_add(void *, f32);
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(void *, void *);
    extern void infecto_bomb_particles_us(u8 *);
    extern s32 func_0037E1D8(s32);
    extern void gravity_up(void *, void *);
    extern void func_00388830(void *, void *, f32);
    extern s32 func_003CE740(void *, void *, s32, void *, s32);
    extern void infecto_bomb_ground_gas(vu0_v4 *);
    extern void func_003BFC18(void *, void *, s32);
    extern void carry_vector_if_platform(void *, void *);
    extern void projectile_curve_update(s32, void *, s32);
    extern void projectile_gravity(void *, void *, f32);
    extern s32 shot_bounce_resolve(CollSweepMove *, s32);
    extern u8 *func_0037E0B8(void *);
    extern void func_003886E8(f32 *, f32 *, f32);
    extern s32 func_0039FE80(s32, s32, void *);
    extern f32 func_0037E2A8(void);
    extern f32 func_0037E250(f32, f32);
    extern s32 func_0037E208(s32, s32);
    extern f32 func_00388960(f32);
    extern f32 func_00388978(f32);
    extern u8 *particle_spawn_gas_cloud(void *, u32, u32, f32, f32, s32);
    extern InfectoBurstMoby *infecto_burst_spawn_us(u128_390A40 *, u128_390A40 *);
    extern void projectile_curve_release(s32);
    extern void func_003BD360(u8 *);
    extern f32 func_00389380(f32, f32);
    vu0_v4 old;
    s32 options[2];
    vu0_v4 direction;
    CollSweepMove move;
    vu0_v4 point, normal, offset;
    u8 *vars = *(u8 **)(obj + 0x68);
    blob_shadow_add(obj, 1.0f);
    if (hero_ground_carry_check()) vec_copy_unless_flag(obj + 0x10, obj + 0x10);
    switch (obj[0x20]) {
    case 0:
        obj[0x20] = 1;
    case 1:
        infecto_bomb_particles_us(obj);
        if (!level_custom_gravity_us && !hero_ground_carry_check() && func_0037E1D8(2)) {
            gravity_up(obj + 0x10, &direction);
            func_00388830(&direction, &direction, -5.0f);
            vec_add_ba(&direction, (obj + 0x10), &direction);
            if (func_003CE740(obj + 0x10, &direction, 0, hero_moby[0], 0)) infecto_bomb_ground_gas((vu0_v4 *)coll_hit_point_us_l01);
        }
        old = *(vu0_v4 *)(obj + 0x10);
        func_003BFC18(&old, &direction, 1);
        vec_add_ab((obj + 0x10), (obj + 0x10), vars);
        vec_copy_unless_flag(obj + 0x10, obj + 0x10);
        carry_vector_if_platform(vars, vars);
        projectile_curve_update(*(s32 *)(vars + 0x34), vars, 0);
        projectile_gravity(obj + 0x10, vars, 0.00333333341f);
        options[0] = 0;
        options[1] = 0xCE3;
        move.start = *(vu0_q *)&old;
        move.end = *(vu0_q *)(obj + 0x10);
        move.velocity = *(vu0_q *)vars;
        move.hit = obj;
        move.options = options;
        move.mode = 2;
        move.radius = 0.25f;
        move.factor0 = D_L01_001DE020;
        move.factor1 = D_L01_001DE024;
        move.flags = 0;
        move.unknown = 0;
        move.field58 = 0;
        if (shot_bounce_resolve(&move, -1) == 2) obj[0x20] = 2;
        *(vu0_q *)(obj + 0x10) = move.end;
        *(vu0_q *)vars = move.velocity;
        *(vu0_q *)(vars + 0x20) = move.start;
        if (move.hit && ((*(u8 **)(move.hit + 0x24))[0x46] == 5 ||
            (*(u8 **)(move.hit + 0x24))[0x46] == 9 || (*(u16 *)(move.hit + 0x34) & 0x4000))) {
            u8 *info = func_0037E0B8(move.hit);
            gravity_up(move.hit + 0x10, &normal);
            *(vu0_q *)&point = *(vu0_q *)(obj + 0x10);
            if (info) {
                func_003886E8((f32 *)&offset, (f32 *)&normal, *(f32 *)(info + 0x10));
                vec_add_ab(&point, &point, &offset);
            }
            func_003886E8((f32 *)&normal, (f32 *)&normal, -3.0f);
            obj[0x20] = 2;
            vec_add_ab(&normal, &normal, &point);
            *(vu0_q *)(obj + 0x10) = coll_hit_point_us_l01[0];
            *(vu0_q *)(vars + 0x20) = coll_hit_point_us_l01[2];
            func_00388830(vars + 0x20, vars + 0x20, 1.0f);
            if (func_003CE740(&point, &normal, 6, move.hit, 0)) {
                *(vu0_q *)(obj + 0x10) = coll_hit_point_us_l01[0];
                *(vu0_q *)(vars + 0x20) = coll_hit_point_us_l01[2];
                func_00388830(vars + 0x20, vars + 0x20, 1.0f);
            }
        }
        break;
    case 2:
        func_0039FE80(0, 0, obj);
        if (!level_custom_gravity_us && !hero_ground_carry_check()) {
            s32 i;
            for (i = 0; i < 1; i++) {
                f32 angle = func_0037E2A8();
                f32 radius = func_0037E250(0, 0.6f);
                f32 size = func_0037E250(0, 1.5f);
                f32 lifetime = func_0037E250(1.5f, 5.5f);
                s32 alpha = func_0037E208(100, 160);
                direction.x = func_00388960(angle) * radius;
                direction.y = func_00388978(angle) * radius;
                direction.z = 0;
                vec_add_ba(&direction, &direction, (obj + 0x10));
                particle_spawn_gas_cloud(&direction, 0x30305020, 0x182810, size, lifetime, alpha);
                }
        }
        {
            InfectoBurstMoby *burst = infecto_burst_spawn_us((u128_390A40 *)(obj + 0x10), (u128_390A40 *)zero_vector_us_l01);
            *(s32 *)((u8 *)burst + 0xB8) = *(s32 *)(vars + 0x30);
        }
        projectile_curve_release(*(s32 *)(vars + 0x34));
        func_003BD360(obj);
        return;
    }
    *(f32 *)(obj + 0xF0) = func_00389380(*(f32 *)(obj + 0xF0), *(f32 *)(vars + 0x10));
    *(f32 *)(obj + 0xF4) = func_00389380(*(f32 *)(obj + 0xF4), *(f32 *)(vars + 0x14));
    blob_shadow_add(obj, 0.2f);
    if (*(f32 *)(obj + 0x10) < 2.0f || *(f32 *)(obj + 0x10) > 1021.0f ||
        *(f32 *)(obj + 0x14) < 2.0f || *(f32 *)(obj + 0x14) > 1021.0f ||
        *(f32 *)(obj + 0x18) < 2.0f || *(f32 *)(obj + 0x18) > 1021.0f) {
        projectile_curve_release(*(s32 *)(vars + 0x34));
        func_003BD360(obj);
    }
}
/* localdecomp:end func_L01_0038E3A0 */
