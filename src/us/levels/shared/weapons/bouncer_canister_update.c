#include "names/us/levels/data_01.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0031D510 (src/levels/shared/L01_0031C1D0.c). */
#include "common.h"

typedef struct {
    u8 pad[104];
    s32 f68;
} Moby_0031BEF0;
typedef struct {
    u8 pad0[0x6C];
    f32 f6C;
    u8 pad70[0x80];
} WeaponDamageRow;
typedef struct {
    u8 pad0[0x24];
    u8 *x24;
    u8 pad28[0xC];
    u16 h34;
} ShotHitMoby;

/* localdecomp:start func_L01_0031D0B0 */
#include "vu0.h"
typedef int Q_0031D510 __attribute__((mode(TI)));
typedef struct { u8 b[8]; } Opt_0031D510;
typedef struct {
    Q_0031D510 start, end, velocity;
    u8 *hit;
    Opt_0031D510 *options;
    s32 mode;
    f32 radius, factor0, factor1;
    s32 flags, unknown;
    s32 out90, out94;
    s32 field98;
    s32 pad9C;
} CanisterSweepRequest;
typedef struct {
    f32 dir[4];
    u8 *owner;
    u32 kind;
    u8 type, flag;
    u16 klass;
    f32 power;
    s32 enabled;
} CanisterDamageRecord;
extern Opt_0031D510 bouncer_canister_sweep_options_us[];
extern u8 item_weapon_rows_us[];
extern WeaponDamageRow weapon_table_l01_us[];
extern Q_0031D510 coll_resolved_position_us[];
extern ShotHitMoby *hero_moby[];
extern u8 zero_vector_us_l01[8];
extern s32 level_custom_gravity_us[] __attribute__((section(".sdata")));
extern s32 gravity_cylinder_mode[] __attribute__((section(".sdata")));
extern f32 bouncer_canister_bounce_keep_us, bouncer_canister_radius_us, bouncer_canister_hit_radius_us, bouncer_canister_heavy_radius_scale_us, bouncer_canister_heavy_hit_radius_us, bouncer_canister_roll_damping_us;
extern s32 bouncer_canister_roll_time_us;
__asm__(".extern D_L01_001DC8B0, 4");
__asm__(".extern D_L01_001DC8B8, 4");
__asm__(".extern D_L01_001DC8C0, 4");
__asm__(".extern D_L01_001DC8C4, 4");
__asm__(".extern D_L01_001DC8CC, 4");
__asm__(".extern D_L01_001DC8D0, 4");
__asm__(".extern D_L01_001DC8D4, 4");
void bouncer_canister_update_us(u8 *obj) {
    extern void func_003BFC18(u8 *, f32 *, s32);
    extern u8 *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, u32, s32);
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(u8 *, u8 *);
    extern void projectile_curve_update(s32, u8 *, s32);
    extern void projectile_gravity(u8 *, u8 *, f32);
    extern s32 func_00388398(s32);
    extern void func_003BEB58(void *, void *, void *, f32);
    extern s32 shot_bounce_resolve(CanisterSweepRequest *, s32);
    extern s32 material_class(s32);
    extern void func_00389118(void *, void *, void *);
    extern void func_00388830(f32 *, s32, f32);
    extern s32 func_003CF790(void *, s32, void *, void *, f32);
    extern void func_00388758(float *, float *, float *);
    extern f32 func_0037E250(f32, f32);
    extern void func_003BF2F8(f32 *, u8 *, f32);
    extern s32 func_0039FE80(s32, s32, u8 *);
    extern void moby_gravity_up(u8 *, f32 *, s32);
    extern f32 func_00388730(void *, void *);
    extern void func_003886E8(void *, void *, f32);
    extern void bouncer_canister_burst_us(u8 *);
    extern void func_003BD360(Moby_0031BEF0 *);
    extern void blob_shadow_add(u8 *, f32);
    f32 normal[4] __attribute__((aligned(16)));
    f32 a[4] __attribute__((aligned(16)));
    f32 b[4] __attribute__((aligned(16)));
    f32 c[4] __attribute__((aligned(16)));
    CanisterSweepRequest move;
    CanisterDamageRecord dmg;
    f32 axis[4] __attribute__((aligned(16)));
    f32 along[4] __attribute__((aligned(16)));
    u8 *vars = *(u8 **)(obj + 0x68);
    f32 scale;

    func_003BFC18(obj + 0x10, normal, 1);
    if (hero_ground_carry_check()) {
        vec_copy_unless_flag(obj + 0x10, obj + 0x10);
    }
    switch (obj[0x20]) {
    case 0: {
        s32 res;
        f32 radius;
        f32 factor;
        u8 *pos;
        *(Q_0031D510 *)a = *(Q_0031D510 *)(obj + 0x10);
        vec_add_ab(obj + 0x10, obj + 0x10, vars);
        projectile_curve_update(*(s32 *)(vars + 0x30), vars, 0);
        projectile_gravity(obj + 0x10, vars, 0.00405555591f);
        func_00388398((s32)(vars + 0x28));
        if (*(s32 *)(vars + 0x28) != 0) {
            s32 i;
            for (i = 0; i < 3; i++) {
                s32 life;
                f32 size;
                s32 sign;
                u8 *p;
                *(Q_0031D510 *)c = *(Q_0031D510 *)(obj + 0x10);
                func_003BEB58(b, a, c, (f32)i * 0.3333f);
                life = func_0037E1D8(6);
                sign = func_0037E1D8(2);
                size = (f32)*(s32 *)(vars + 0x28) / 50.0f * 65000.0f;
                p = particle_spawn_smoke_us((u8 *)b, 0.025f, 1.0f, 1.0f, size + 10000.0f,
                    sign ? -life : life, (f32 *)zero_vector_us_l01, 0x80808080, 1);
                if (p != 0) {
                    u8 *q = p + 0x20;
                    *(s16 *)(p + 0xA) = 50;
                    *(s32 *)(q + 4) = 2;
                    q[0xA] = 0x7F;
                    q[0xB] = p[0xA];
                }
            }
        }
        {
            *(Opt_0031D510 *)b = bouncer_canister_sweep_options_us[0];
            factor = 1.5f;
            if ((f32)*(s32 *)(vars + 0x24) == 3.0f) {
                factor = 0.0f;
            }
            radius = bouncer_canister_hit_radius_us;
            if (*(s32 *)(vars + 0x2C) != 0) {
                radius = bouncer_canister_heavy_hit_radius_us;
            }
            move.start = *(Q_0031D510 *)a;
            move.end = *(Q_0031D510 *)(obj + 0x10);
            move.velocity = *(Q_0031D510 *)vars;
            move.hit = obj;
            move.options = (Opt_0031D510 *)b;
            move.mode = 2;
            move.radius = radius;
            move.factor0 = bouncer_canister_bounce_keep_us;
            move.factor1 = factor;
            move.flags = 0;
            move.unknown = 0;
            move.field98 = 0;
            res = shot_bounce_resolve(&move, -1);
            {
                s32 r = material_class(move.out94);
                if (res > 0 && (r == 1 || r == 2)) {
                    bouncer_canister_burst_us(obj);
                    func_003BD360((Moby_0031BEF0 *)obj);
                    return;
                }
            }
            pos = obj + 0x10;
            *(Q_0031D510 *)pos = move.end;
            *(Q_0031D510 *)vars = move.velocity;
            func_00389118(obj + 0xC0, obj + 0xC0, vars + 0x10);
            func_00389118(obj + 0xD0, obj + 0xD0, vars + 0x10);
            func_00389118(obj + 0xE0, obj + 0xE0, vars + 0x10);
            dmg.kind = 0x01030000;
            dmg.owner = obj;
            dmg.enabled = 1;
            dmg.power = (weapon_table_l01_us + item_weapon_rows_us[0x13])->f6C;
            *(Q_0031D510 *)dmg.dir = *(Q_0031D510 *)vars;
            func_00388830(dmg.dir, (s32)dmg.dir, 1.0f);
            dmg.dir[3] = 5627.9248046875f;
            dmg.type = 3;
            dmg.klass = *(u16 *)(obj + 0xAA);
            dmg.flag = 1;
            if (func_003CF790(pos, 1, hero_moby[0], &dmg, radius + 0.5f)) {
                bouncer_canister_burst_us(obj);
                func_003BD360((Moby_0031BEF0 *)obj);
                return;
            }
            if (res > 0) {
                *(Q_0031D510 *)c = *(Q_0031D510 *)vars;
                c[2] = 0.0f;
                func_00388758(c, c, normal);
                func_00388830(c, (s32)c, 1.0f);
                func_003BF2F8((f32 *)(vars + 0x10), (u8 *)c, func_0037E250(0.0523598827f, 0.104719765f));
                func_0039FE80(1, 0, obj);
                *(s32 *)(vars + 0x24) += 1;
                if (*(s32 *)(vars + 0x24) >= 4) {
                    f32 speed;
                    f32 dot;
                    *(Q_0031D510 *)(obj + 0x10) = coll_resolved_position_us[0];
                    obj[0x20] = 1;
                    speed = bouncer_canister_radius_us * 0.0523598827f;
                    *(s32 *)(vars + 0x20) = bouncer_canister_roll_time_us;
                    if (*(s32 *)(vars + 0x2C) != 0) {
                        speed *= bouncer_canister_heavy_radius_scale_us;
                    }
                    moby_gravity_up(obj, axis, 1);
                    dot = func_00388730(axis, vars);
                    func_003886E8(along, axis, dot);
                    vec_sub_ab(vars, vars, along);
                    func_00388830((f32 *)vars, (s32)vars, speed);
                    *(Q_0031D510 *)(vars + 0x10) = *(Q_0031D510 *)c;
                    *(f32 *)(vars + 0x1C) = 0.0523598827f;
                }
            }
        }
        break;
    }
    case 1: {
        f32 drag;
        vec_add_ba(obj + 0x10, obj + 0x10, vars);
        func_003BF2F8(a, vars + 0x10, *(f32 *)(vars + 0x1C));
        func_00389118(obj + 0xC0, obj + 0xC0, a);
        func_00389118(obj + 0xD0, obj + 0xD0, a);
        func_00389118(obj + 0xE0, obj + 0xE0, a);
        drag = bouncer_canister_roll_damping_us;
        *(f32 *)(vars + 0x1C) *= drag;
        func_003886E8(vars, vars, drag);
        if (func_00388398((s32)(vars + 0x20))) {
            bouncer_canister_burst_us(obj);
            func_003BD360((Moby_0031BEF0 *)obj);
            return;
        }
        break;
    }
    case 2:
        func_003BD360((Moby_0031BEF0 *)obj);
        return;
    }
    scale = bouncer_canister_radius_us;
    if (*(s32 *)(vars + 0x2C) != 0) {
        scale *= bouncer_canister_heavy_radius_scale_us;
    }
    if (level_custom_gravity_us[0] == 0 && gravity_cylinder_mode[0] == 0) {
        blob_shadow_add(obj, scale);
    }
    return;
}
/* localdecomp:end func_L01_0031D0B0 */
