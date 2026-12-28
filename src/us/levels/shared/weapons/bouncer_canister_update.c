#include "names/us/levels/data_01.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"
#include "common.h"
#include "structs/weapon.h"
#include "structs/weapons_types.h"


/* localdecomp:start func_L01_0031D0B0 */
#include "vu0.h"
typedef struct {
    vu0_q start, end, velocity;
    u8 *hit;
    BouncerCanisterUpdateView *options;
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
extern BouncerCanisterUpdateView bouncer_canister_sweep_options_us[];
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern vu0_q coll_resolved_position_us[];
extern struct Moby *hero_moby[];
extern u8 zero_vector_us_l01[8];
extern s32 level_custom_gravity_us[] __attribute__((section(".sdata")));
extern s32 gravity_cylinder_mode[] __attribute__((section(".sdata")));
extern f32 bouncer_canister_bounce_keep_us, bouncer_canister_radius_us, bouncer_canister_hit_radius_us, bouncer_canister_heavy_radius_scale_us, bouncer_canister_heavy_hit_radius_us, bouncer_canister_roll_damping_us;
extern s32 bouncer_canister_roll_time_us;

typedef struct {
    /* 0x00 */ u8 pad_00[0xA];
    /* 0x0A */ s16 unk_0A;
} BouncerCanisterUpdateData;

__asm__(".extern D_L01_001DC8B0, 4");
__asm__(".extern D_L01_001DC8B8, 4");
__asm__(".extern D_L01_001DC8C0, 4");
__asm__(".extern D_L01_001DC8C4, 4");
__asm__(".extern D_L01_001DC8CC, 4");
__asm__(".extern D_L01_001DC8D0, 4");
__asm__(".extern D_L01_001DC8D4, 4");
/* Update of a Bouncer canister: it flies under gravity, bounces, rolls after its fourth touch and
   bursts when the roll timer ends, or at once when it meets a target or a destroying surface.
   State 2 just removes it. */
void bouncer_canister_update_us(struct Moby *obj) {
    extern void gravity_direction_us(u8 *, f32 *, s32);
    extern u8 *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, u32, s32);
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(u8 *, u8 *);
    extern void projectile_curve_update(s32, struct BouncerCanisterVars *, s32);
    extern void projectile_gravity(u8 *, struct BouncerCanisterVars *, f32);
    extern s32 timer_tick_us(s32);
    extern void math_lerp_vec4_us(void *, void *, void *, f32);
    extern s32 shot_bounce_resolve(CanisterSweepRequest *, s32);
    extern s32 material_class(s32);
    extern void quat_rotate_vec_us(void *, void *, void *);
    extern void vec_set_length_us(f32 *, s32, f32);
    extern s32 ball_damage_us(void *, s32, void *, void *, f32);
    extern void vec3_cross_us(float *, float *, float *);
    extern f32 rand_range_us(f32, f32);
    extern void quaternion_from_axis_angle_us(f32 *, u8 *, f32);
    extern s32 moby_play_sound_us(s32, s32, struct Moby *);
    extern void moby_gravity_up(struct Moby *, f32 *, s32);
    extern f32 vec3_dot_us(void *, void *);
    extern void vec_scale_us(void *, void *, f32);
    extern void bouncer_canister_burst_us(struct Moby *);
    extern void moby_remove_us(struct Moby *);
    extern void blob_shadow_add(struct Moby *, f32);
    f32 normal[4] __attribute__((aligned(16)));
    f32 a[4] __attribute__((aligned(16)));
    f32 b[4] __attribute__((aligned(16)));
    f32 c[4] __attribute__((aligned(16)));
    CanisterSweepRequest move;
    CanisterDamageRecord dmg;
    f32 axis[4] __attribute__((aligned(16)));
    f32 along[4] __attribute__((aligned(16)));
    struct BouncerCanisterVars *vars = obj->pvar;
    f32 scale;

    gravity_direction_us(&obj->position, normal, 1);
    if (hero_ground_carry_check()) {
        vec_copy_unless_flag(&obj->position, &obj->position);
    }
    switch (obj->state) {
    case 0: {
        s32 res;
        f32 radius;
        f32 factor;
        u8 *pos;
        *(vu0_q *)a = *(vu0_q *)&obj->position;
        vec_add_ab(&obj->position, &obj->position, vars);
        projectile_curve_update(vars->curve, vars, 0);
        projectile_gravity(&obj->position, vars, 0.00405555591f);
        timer_tick_us((s32)(&vars->unk_28));
        if (vars->unk_28 != 0) {
            s32 i;
            for (i = 0; i < 3; i++) {
                s32 life;
                f32 size;
                s32 sign;
                u8 *p;
                *(vu0_q *)c = *(vu0_q *)&obj->position;
                math_lerp_vec4_us(b, a, c, (f32)i * 0.3333f);
                life = rand_below_us(6);
                sign = rand_below_us(2);
                {
                    f32 part = (f32)vars->unk_28 / 50.0f;
                    size = part * 65000.0f;
                }
                p = particle_spawn_smoke_us(b, 0.025f, 1.0f, 1.0f, size + 10000.0f,
                    sign ? -life : life, zero_vector_us_l01, 0x80808080, 1);
                if (p != 0) {
                    struct BouncerCanisterRecord *q = p + 0x20;
                    ((BouncerCanisterUpdateData *)p)->unk_0A = 50;
                    q->unk_04 = 2;
                    q->unk_0A = 0x7F;
                    q->unk_0B = p[0xA];
                }
            }
        }
        {
            *(BouncerCanisterUpdateView *)b = bouncer_canister_sweep_options_us[0];
            factor = 1.5f;
            if ((f32)vars->counter == 3.0f) {
                factor = 0.0f;
            }
            radius = bouncer_canister_hit_radius_us;
            if (vars->heavy != 0) {
                radius = bouncer_canister_heavy_hit_radius_us;
            }
            move.start = *(vu0_q *)a;
            move.end = *(vu0_q *)&obj->position;
            move.velocity = *(vu0_q *)&vars->velocity;
            move.hit = obj;
            move.options = (BouncerCanisterUpdateView *)b;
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
                    moby_remove_us(obj);
                    return;
                }
            }
            pos = &obj->position;
            *(vu0_q *)pos = move.end;
            *(vu0_q *)&vars->velocity = move.velocity;
            quat_rotate_vec_us(obj->matrix, obj->matrix, &vars->unk_10);
            quat_rotate_vec_us(&obj->matrix[1], &obj->matrix[1], &vars->unk_10);
            quat_rotate_vec_us(&obj->matrix[2], &obj->matrix[2], &vars->unk_10);
            dmg.kind = 0x01030000;
            dmg.owner = obj;
            dmg.enabled = 1;
            dmg.power = (weapon_table_l01_us + item_weapon_rows_us[0x13])->damage;
            *(vu0_q *)dmg.dir = *(vu0_q *)&vars->velocity;
            vec_set_length_us(dmg.dir, (s32)dmg.dir, 1.0f);
            dmg.dir[3] = 5627.9248046875f;
            dmg.type = 3;
            dmg.klass = obj->oclass;
            dmg.flag = 1;
            if (ball_damage_us(pos, 1, hero_moby[0], &dmg, radius + 0.5f)) {
                bouncer_canister_burst_us(obj);
                moby_remove_us((struct Moby *)obj);
                return;
            }
            if (res > 0) {
                *(vu0_q *)c = *(vu0_q *)&vars->velocity;
                c[2] = 0.0f;
                vec3_cross_us(c, c, normal);
                vec_set_length_us(c, (s32)c, 1.0f);
                quaternion_from_axis_angle_us(&vars->unk_10.x, (u8 *)c, rand_range_us(DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME));
                moby_play_sound_us(1, 0, obj);
                vars->counter += 1;
                if (vars->counter >= 4) {
                    f32 speed;
                    f32 dot;
                    *(vu0_q *)&obj->position = coll_resolved_position_us[0];
                    obj->state = 1;
                    speed = bouncer_canister_radius_us * (DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME);
                    vars->unk_20 = bouncer_canister_roll_time_us;
                    if (vars->heavy != 0) {
                        speed *= bouncer_canister_heavy_radius_scale_us;
                    }
                    moby_gravity_up(obj, axis, 1);
                    dot = vec3_dot_us(axis, vars);
                    vec_scale_us(along, axis, dot);
                    vec_sub_ab(vars, vars, along);
                    vec_set_length_us((f32 *)vars, (s32)vars, speed);
                    *(vu0_q *)&vars->unk_10 = *(vu0_q *)c;
                    vars->unk_10.w = DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME;
                }
            }
        }
        break;
    }
    case 1: {
        f32 drag;
        vec_add_ba(&obj->position, &obj->position, vars);
        quaternion_from_axis_angle_us(a, &vars->unk_10, vars->unk_10.w);
        quat_rotate_vec_us(obj->matrix, obj->matrix, a);
        quat_rotate_vec_us(&obj->matrix[1], &obj->matrix[1], a);
        quat_rotate_vec_us(&obj->matrix[2], &obj->matrix[2], a);
        drag = bouncer_canister_roll_damping_us;
        vars->unk_10.w *= drag;
        vec_scale_us(vars, vars, drag);
        if (timer_tick_us((s32)(&vars->unk_20))) {
            bouncer_canister_burst_us(obj);
            moby_remove_us((struct Moby *)obj);
            return;
        }
        break;
    }
    case 2:
        moby_remove_us((struct Moby *)obj);
        return;
    }
    scale = bouncer_canister_radius_us;
    if (vars->heavy != 0) {
        scale *= bouncer_canister_heavy_radius_scale_us;
    }
    if (level_custom_gravity_us[0] == 0 && gravity_cylinder_mode[0] == 0) {
        blob_shadow_add(obj, scale);
    }
    return;
}
/* localdecomp:end func_L01_0031D0B0 */
