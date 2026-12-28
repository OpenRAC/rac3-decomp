#include "common.h"
#include "version.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001d7c50.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/variants/levels/shared/gameplay/bouncer_bomblet_spawn.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/enemy.h"
#include "structs/particle.h"

typedef struct {
    /* 0x000 */ u8 b[320];
} HydraChargeArcPoints;
typedef struct {
    /* 0x00 */ u8 b[160];
} HydraSparkArcPoints;

/* declarations from L01_0031C1D0.c, which this file followed until the cut at 0x0031E3B8 */
extern s32 timer_tick(s32);
extern void moby_remove(struct Moby *);
#include "vu0.h"
extern vu0_v4 camera_position;
#define CHK(m) ((m) != 0 && ((struct Moby *)(m))->pclass != 0 && ((struct Moby *)(m))->pclass->kind == 18)
#include "vu0.h"
extern struct Hero hero;
extern u8 item_weapon_rows[],item_flags[];
extern struct WeaponRow weapon_table_l01[];
#include "vu0.h"
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
#include "vu0.h"
#include "structs/pad.h"
#include "structs/shared_collision_records.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/sound.h"
#include "structs/globals_camera.h"
#include "structs/globals_render.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"
#include "structs/globals_gameplay.h"
extern u8 item_weapon_rows[];
extern void explosion_spawn(float, u8 *,
                              s32, s32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32, s32, s32, s32,
                              s32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                              float, float, float);
extern void vec3_cross(float *, float *, float *);
extern float rand_angle(void);
extern float rand_range(float, float);
extern void dir_from_angles(float *, float, float, float);
extern struct Moby *bouncer_bomblet_spawn(u8 *, float *, s32, s32, s32);
extern struct CollResult coll_result[];
extern s32 coll_line(void *, void *, s32, struct Moby *, s32);

/* localdecomp:start func_L01_0031E788 */

__asm__(".extern D_L01_001DC8A4, 4");
__asm__(".extern D_L01_001DC8A8, 4");
__asm__(".extern D_L01_001DC8B4, 4");
__asm__(".extern D_L01_001DC8B8, 4");
__asm__(".extern D_L01_001DC8C4, 4");
extern s32 bouncer_bomblet_life_min;
extern s32 bouncer_bomblet_life_max;
extern f32 bouncer_bomblet_model_scale;
extern f32 bouncer_bomblet_heavy_model_scale;
extern s32 bouncer_bomblet_arm_frames;
extern struct Moby *moby_spawn(s32, s32);
extern f32 rand_angle(void);
extern void mat3_from_euler_vu0(u8 *matrix, u8 *rotation);
extern void quaternion_from_axis_angle(f32 *out, u8 *axis, f32 angle);
extern s32 projectile_curve_acquire(struct Moby *moby, s32 a1, f32 x, f32 y, f32 z);
extern void moby_set_class(struct Moby *moby, s32 class_id);
extern void moby_update_bounds(struct Moby *moby);

/*
 * (position, velocity, index, heavy, annihilator): one of the Bouncer's bomblets (class 0xECE), or
 * of the Annihilator's V2-V4 mines (model class 0x1897 at 0.275 of its scale, 0.55 heavy): a life
 * of 240-360 frames and armed after 70 plus its index (both x 5/6 for PAL's 50 Hz, rounded), at a
 * random roll, spinning 3.6-7.2 degrees a frame.
 */
struct Moby *bouncer_bomblet_spawn(u8 *pos, f32 *velocity, s32 index, s32 heavy, s32 annihilator)
{
    struct Moby *bomblet = moby_spawn(0xECE, 0x80);
    struct BouncerBombletVars *vars;
    f32 spin;

    if (bomblet != 0) {
        s32 opaque = 0xFF;

        bomblet->state = 0;
        bomblet->draw_dist = opaque;
        bomblet->update_dist = opaque;
        vars = bomblet->pvar;
        *(vu0_q *)&bomblet->position = *(vu0_q *)pos;
        *(vu0_q *)&vars->velocity = *(vu0_q *)velocity;
        vars->life = (rand_int(bouncer_bomblet_life_min, bouncer_bomblet_life_max) * 5 + 2) / 6;
        bomblet->mode_flags |= 0x100; /* its matrix (+0xC0) drawn as set */
        bomblet->rotation.x = rand_angle();
        bomblet->rotation.y = rand_angle();
        bomblet->rotation.z = rand_angle();
        vars->annihilator = annihilator;
        mat3_from_euler_vu0(bomblet->matrix, &bomblet->rotation);
        spin = rand_range(0.06283186f, 0.12566371f);
        quaternion_from_axis_angle(vars->quat, &bomblet->matrix[1], spin);
        vars->heavy = heavy;
        vars->arm_frames = index + (bouncer_bomblet_arm_frames * 5 + 2) / 6;
        /* the moby's scale (+0x2C): x 1.5 heavy, else x 0.75 */
        if (heavy != 0) {
            bomblet->scale = bomblet->scale * bouncer_bomblet_heavy_model_scale;
        } else {
            bomblet->scale = bomblet->scale * bouncer_bomblet_model_scale;
        }
        vars->trail = projectile_curve_acquire(bomblet, 0, 1.0f, 1.0f, 1.0f);
        if (annihilator != 0) {
            /* the mine's model, scaled from its class's scale (class + 0x24) */
            moby_set_class(bomblet, 0x1897);
            if (heavy != 0) {
                bomblet->scale = bomblet->pclass->scale * 0.55f;
            } else {
                bomblet->scale = bomblet->pclass->scale * 0.275f;
            }
        }
        moby_update_bounds(bomblet);
    }
    return bomblet;
}
/* localdecomp:end func_L01_0031E788 */

/* localdecomp:start func_L01_0031E968 */
#include "vu0.h"
extern s32 level_custom_gravity[] __attribute__((section(".sdata")));
extern s32 gravity_cylinder_mode[] __attribute__((section(".sdata")));
extern s32 carry_platform;
extern struct Moby *hero_moby[];
extern void damage_queue(struct Moby *, ShotDamageHeaderView *);
typedef struct {
    vu0_q start, end, velocity;
    u8 *moby;
    BombletSweepOptions *options;
    s32 mode;
    f32 radius, factor0, factor1;
    s32 flags, unknown;
    s32 out90, out94;
    s32 field98;
    s32 pad9C;
} BombletMoveRequest;
typedef struct {
    union {
        f32 lane[4];
        vu0_q q;
    } dir __attribute__((aligned(16)));
    u8 *owner;
    u32 kind;
    u8 type, flag;
    u16 klass;
    f32 damage;
    s32 enabled;
} Dmg;
extern BombletSweepOptions bouncer_bomblet_sweep_options[];
extern u8 *ball_touched_mobys[];
extern f32 bouncer_bomblet_bounce_keep, bouncer_bomblet_radius, bouncer_bomblet_shadow_size, bouncer_bomblet_heavy_radius, bouncer_bomblet_heavy_shadow_size;
__asm__(".extern D_L01_001DC8A0, 4");
__asm__(".extern D_L01_001DC8AC, 4");
__asm__(".extern D_L01_001DC8B0, 4");
__asm__(".extern D_L01_001DC8BC, 4");
__asm__(".extern D_L01_001DC8C0, 4");
extern u8 *explosion_spawn_0031E968(float, u8 *,
                                      s32, s32, s32, s32, s32, s32, s32,
                                      s32, s32, s32, s32, s32, s32, s32,
                                      s32,
                                      s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                                      float, float, float);
/* Update of a Bouncer bomblet or Annihilator mine: it bounces under gravity, turns toward the
   nearest enemy within 7 units on a bounce, and explodes when its life ends, it meets a
   destroying surface, or once armed it has something in range. State 2 just removes it. */
void bouncer_bomblet_update(struct Moby *bomblet) {
    extern void gravity_direction(u8 *, f32 *, s32);
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(u8 *, u8 *);
    extern void projectile_curve_update(s32, void *, s32);
    extern void projectile_gravity(u8 *, void *, f32);
    extern s32 shot_bounce_resolve(BombletMoveRequest *, s32);
    extern s32 material_class(s32);
    extern void quat_rotate_vec(void *, void *, void *);
    extern s32 ball_damage(void *, s32, void *, void *, f32);
    extern s32 moby_is_class_500_to_540(void *);
    extern struct DamageRecord *moby_damage_record(void *);
    extern f32 vec_distance(void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern f32 vec3_dot(void *, void *);
    extern f32 vec_length(void *);
    extern void vec_set_length(void *, void *, f32);
    extern void vec3_cross(float *, float *, float *);
    extern f32 rand_range_signed(f32, f32);
    extern f32 rand_range(f32, f32);
    extern void quaternion_from_axis_angle(f32 *, u8 *, f32);
    extern s32 moby_play_sound(s32, s32, struct Moby *);
    extern s32 timer_tick_short(void *);
    extern void weapon_acid_mod(void *, s32, s32);
    extern void projectile_curve_release(s32);
    extern void moby_remove(struct Moby *);
    extern void blob_shadow_add(struct Moby *, f32);
    f32 normal[4] __attribute__((aligned(16)));
    f32 old_position[4] __attribute__((aligned(16)));
    struct BouncerBombletVars *vars = bomblet->pvar;
    f32 scale;

    gravity_direction(&bomblet->position, normal, 1);
    if (hero_ground_carry_check()) {
        vec_copy_unless_flag(&bomblet->position, &bomblet->position);
    }
    switch (bomblet->state) {
    case 0: {
        BombletSweepOptions opt;
        BombletMoveRequest move;
        s32 hit_result, surface, burst, n, i;
        f32 radius;
        f32 range;
        f32 factor;
        *(vu0_q *)old_position = *(vu0_q *)&bomblet->position;
        vec_add_ab(&bomblet->position, &bomblet->position, &vars->velocity);
        projectile_curve_update(vars->trail, &vars->velocity, 0);
        projectile_gravity(&bomblet->position, &vars->velocity, 0.0058400002f);
        opt = bouncer_bomblet_sweep_options[0];
        factor = 1.5f;
        radius = bouncer_bomblet_radius;
        if (vars->heavy != 0) {
            radius = bouncer_bomblet_heavy_radius;
        }
        move.start = *(vu0_q *)old_position;
        move.end = *(vu0_q *)&bomblet->position;
        move.velocity = *(vu0_q *)&vars->velocity;
        move.moby = bomblet;
        move.options = &opt;
        move.mode = 3;
        move.radius = radius;
        move.factor0 = (bouncer_bomblet_bounce_keep - 1.0f) * 1.2f + 1.0f;
        move.factor1 = factor;
        move.flags = 0;
        move.unknown = 0;
        move.field98 = 0;
        hit_result = shot_bounce_resolve(&move, -1);
        surface = material_class(move.out94);
        *(vu0_q *)&bomblet->position = move.end;
        *(vu0_q *)&vars->velocity = move.velocity;
        quat_rotate_vec(bomblet->matrix, bomblet->matrix, vars->quat);
        quat_rotate_vec(&bomblet->matrix[1], &bomblet->matrix[1], vars->quat);
        quat_rotate_vec(&bomblet->matrix[2], &bomblet->matrix[2], vars->quat);
        if (hit_result > 0) {
            s32 count, k, idx;
            f32 ang;
            {
                f32 v[4] __attribute__((aligned(16)));
                f32 q[4] __attribute__((aligned(16)));
                f32 a[4] __attribute__((aligned(16)));
                f32 b[4] __attribute__((aligned(16)));
                f32 c[4] __attribute__((aligned(16)));
                f32 e[4] __attribute__((aligned(16)));
                count = ball_damage(&bomblet->position, 1, hero_moby[0], 0, 7.0f);
                idx = -1;
                if (count != 0) {
                    f32 best = 10000.0f;
                    for (k = 0; k < count; k++) {
                        struct Moby *o = ball_touched_mobys[k];
                        struct DamageRecord *hp;
                        f32 d;
                        if (o->in_view == 0) continue;
                        if (moby_is_class_500_to_540(o) != 0) continue;
                        hp = moby_damage_record(o);
                        if (hp == 0) continue;
                        if (hp->health <= 0.0f) continue;
                        if (o == 0) continue;
                        if (o->pclass == 0) continue;
                        if (o->pclass->kind != 5) continue;
                        d = vec_distance(&o->position, &bomblet->position);
                        if (d < best) {
                            best = d;
                            idx = k;
                        }
                    }
                    if (idx >= 0) {
                        struct Moby *o = ball_touched_mobys[idx];
                        struct DamageRecord *hp = moby_damage_record(o);
                        f32 speed;
                        *(vu0_q *)v = *(vu0_q *)&o->position;
                        if (level_custom_gravity[0] != 0) {
                            vec_scale(q, &o->matrix[2], hp->aim_height);
                            vec_add_ab(v, v, q);
                        } else {
                            v[2] += hp->aim_height;
                        }
                        vec_scale(q, normal, vec3_dot(normal, &vars->velocity));
                        vec_sub_ab(a, &vars->velocity, q);
                        speed = vec_length(a);
                        if (speed != 0.0f) {
                            f32 dot;
                            vec_sub_ab(b, v, &bomblet->position);
                            dot = vec3_dot(b, normal);
                            vec_scale(c, normal, dot);
                            vec_sub_ab(e, b, c);
                            if (speed < 0.080000006f) speed = 0.080000006f;
                            vec_set_length(e, e, speed);
                            vec_add_ab(&vars->velocity, e, q);
                        }
                    }
                }
                *(vu0_q *)v = *(vu0_q *)&vars->velocity;
                v[2] = 0.0f;
                vec3_cross(v, v, normal);
                vec_set_length(v, v, 1.0f);
                ang = rand_range_signed(0.0f, 0.5235988f);
                if (fabs_asm(ang) < 0.00001f) {
                    quaternion_from_axis_angle(q, (u8 *)normal, ang);
                    quat_rotate_vec(v, v, q);
                }
                quaternion_from_axis_angle(vars->quat, (u8 *)v, rand_range(0.06283185631036758f, 0.12566371262073517f));
                moby_play_sound(0, 0, bomblet);
            }
        }
        {
            Dmg dmg;
            dmg.owner = bomblet;
            dmg.kind = 0x01030000;
            dmg.damage = (weapon_table_l01 + item_weapon_rows[0x13])->damage;
            if (vars->annihilator != 0) {
                dmg.damage = (weapon_table_l01 + item_weapon_rows[0x3F])->damage * 0.1f;
            }
            burst = 0;
            dmg.enabled = 1;
            dmg.dir.q = *(vu0_q *)&vars->velocity;
            range = 2.0f;
            vec_set_length(dmg.dir.lane, dmg.dir.lane, 1.0f);
            dmg.type = 3;
            dmg.dir.lane[3] = 5627.9248046875f;
            dmg.flag = 1;
            dmg.klass = bomblet->oclass;
            if (vars->heavy != 0) {
                range = 7.0f;
            }
            if (timer_tick_short(&vars->life) || (hit_result > 0 && (surface == 1 || surface == 2))) {
                burst = 1;
            } else if (vars->arm_frames == 0) {
                n = ball_damage(&bomblet->position, 1, hero_moby[0], 0, range);
                for (i = 0; i < n; i++) {
                    struct Moby *o = ball_touched_mobys[i];
                    struct DamageRecord *hp = moby_damage_record(o);
                    s32 immune = moby_is_class_500_to_540(o);
                    if (immune == 0) {
                        if (hp == 0) continue;
                        if (!(0.0f < hp->health)) continue;
                        if (hp->hit_delay != 0) continue;
                    }
                    if (vars->annihilator == 0 && o != 0) {
                        s32 k = o->oclass;
                        if (k == 0x19DF || k == 0x19F1 || k == 0x1BC5 || k == 0x1A18 || k == 0x1A1C ||
                            k == 0x1A1F || k == 0x1A13 || k == 0x1666 || k == 0x1AFD || k == 0x1A0A ||
                            k == 0x16CB || k == 0x1BD9) {
                            dmg.damage *= 0.5f;
                        }
                    }
                    damage_queue(o, (ShotDamageHeaderView *)&dmg);
                    burst = 1;
                    if (immune == 0) {
                        if (vars->heavy != 0) {
                            weapon_acid_mod(o, 0xA6, (s32)bomblet->parent);
                        } else {
                            weapon_acid_mod(o, 0x13, (s32)bomblet->parent);
                        }
                    }
                    break;
                }
            } else {
                if (--vars->arm_frames < 0) {
                    vars->arm_frames = 0;
                }
            }
        }
        if (burst) {
            moby_play_sound(1, 0, bomblet);
            scale = 0.6f;
            if (vars->heavy != 0) scale = 1.2f;
            if (vars->annihilator != 0 && vars->heavy != 0) scale = 1.0f;
            explosion_spawn_0031E968(scale, &bomblet->position, 0, 6, 5, 6, 8, 10, 0,
                0, 0, 0, 0, 0, 0, 0,
                carry_platform,
                0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0,
                0.0f, 0.0f, 0.0f);
            projectile_curve_release(vars->trail);
            moby_remove(bomblet);
            return;
        }
        break;
    }
    case 2:
        projectile_curve_release(vars->trail);
        moby_remove(bomblet);
        return;
    }
    scale = bouncer_bomblet_shadow_size;
    if (vars->heavy != 0) {
        scale = bouncer_bomblet_heavy_shadow_size;
    }
    if (level_custom_gravity[0] == 0 && gravity_cylinder_mode[0] == 0) {
        blob_shadow_add(bomblet, scale);
    }
}
/* localdecomp:end func_L01_0031E968 */

/* localdecomp:start func_L01_0031F258 */
/* Marks a Bouncer bomblet or Annihilator mine for removal (state 2). */
void bouncer_bomblet_discard(struct Moby *bomblet) {
    bomblet->state = 2;
}
/* localdecomp:end func_L01_0031F258 */

/* localdecomp:start func_L01_0031F268 */
/* Update of a flash effect: follows the moby at pvars+0x3C if there is one, counts down and
   queues the draw callback, removing itself when its time ends. */
void flash_effect_update(struct Moby *moby) {
    extern void moby_carry_pose(struct Moby *, s32, void *, void *, void *, void *);
    extern s32 timer_tick_short(void *);
    extern void draw_callback_add_0031F268(void *, struct Moby *);
    extern void flash_effect_draw(void);
    extern void moby_remove(struct Moby *);
    struct FlashEffectVars2 *vars = moby->pvar;
    if (vars->platform) {
        moby_carry_pose(moby, vars->platform, &moby->position, &moby->rotation, &moby->position, &moby->rotation);
    }
    if (!timer_tick_short(vars)) {
        timer_tick_short(vars->unk_04);
        draw_callback_add_0031F268(flash_effect_draw, moby);
    } else {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L01_0031F268 */

/* localdecomp:start func_L01_0031F2E8 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ s16 frames_left;
    /* 0x02 */ s16 duration;
    /* 0x04 */ s16 flare_frames;
    /* 0x06 */ s16 pad6;
    /* 0x08 */ f32 size_start;
    /* 0x0C */ f32 size_end;
    /* 0x10 */ f32 fade;
    /* 0x14 */ s32 pad14;
    /* 0x18 */ s32 glow;
    /* 0x1C */ s32 background;
    /* 0x20 */ u8 pad20[0x18];
    /* 0x38 */ s32 show_flare;
} FlashEffectVars;
typedef struct {
    /* 0x00 */ f32 position[4][4];
    /* 0x40 */ u32 color[4];
    /* 0x50 */ f32 uv[8];
    /* 0x70 */ u8 pad[0x20];
} __attribute__((aligned(16))) Packet;
extern struct ScreenState screen_state;
extern s32 D_001D545C_sda;
__asm__(".extern D_001D545C_sda, 4");
extern s32 current_view_index;
extern struct CameraTransform camera_transform[];
/* Draw callback of the flash effect: a white screen flash on the first frames, a
   screen-distortion quad that grows in and out, and a small fading flare placed just in front of
   the camera toward the effect. */
void flash_effect_draw(struct Moby *moby) {
    extern void packet_set_gs_register(s32, s32);
    extern void fx_screen_rect(s32, s32, s32, s32, unsigned long);
    extern void distortion_quad_draw(u8 *, s32, f32, f32, f32, f32, f32, s32);
    extern void gravity_direction(u8 *, f32 *, s32);
    extern s32 fx_quad_setup_0031F2E8(void *, s32, s32, s32);
    extern void vec_set_length(void *, void *, f32);
    extern void vec3_cross_0031F2E8(f32 *, f32 *, f32 *);
    extern void fx_quad_draw_0031F2E8(void *, s32, s32);
    Packet quad;
    f32 normal[4], direction[4], scaled[4], center[4], side[4], up[4], corner[4];
    struct FlashEffectVars *vars = moby->pvar;
    f32 alpha;
    u32 color;
    if (vars->duration - vars->frames_left < 2 && vars->flare_frames != 0 && vars->background != 0) {
        packet_set_gs_register(0x42, 0x48);
        fx_screen_rect(0, screen_state.height, 0, screen_state.width, (s32)0x80808080);
    }
    if (vars->glow != 0) {
        if (vars->duration - vars->frames_left < 10) {
            f32 blend = (vars->duration - vars->frames_left) / 10.0f;
            distortion_quad_draw(&moby->position, 0x3B, vars->size_start + (vars->size_end - vars->size_start) * blend, 0.5f, 0.0f, 0.0f, 0.0f, 0);
        } else if ((u16)(vars->frames_left - 46) < 4) {
            f32 blend = (vars->frames_left - 45) / 10.0f;
            distortion_quad_draw(&moby->position, 0x3B, vars->size_start + (vars->size_end - vars->size_start) * blend, 0.5f, 0.0f, 0.0f, 0.0f, 0);
        }
    }
    if (vars->flare_frames != 0 && D_001D545C_sda != 13 && D_001D545C_sda != 16 && vars->show_flare != 0) {
        gravity_direction(&moby->position, normal, 1);
        alpha = vars->flare_frames * vars->fade;
        fx_quad_setup_0031F2E8(&quad, 11, 4, 128);
        alpha *= 255.0f;
        color = ((s32)alpha << 24) | 0xFFFFFF;
        quad.color[0] = quad.color[1] = quad.color[2] = quad.color[3] = color;
        quad.uv[0] = 0.0f;
        quad.uv[1] = 0.0f;
        quad.uv[2] = 0.0f;
        quad.uv[3] = 1.0f;
        quad.uv[4] = 1.0f;
        quad.uv[5] = 0.0f;
        quad.uv[6] = 1.0f;
        quad.uv[7] = 1.0f;
        vec_sub_ba(direction, &moby->position, &camera_transform[current_view_index]);
        vec_set_length(scaled, direction, 0.1f);
        vec_add_ba(center, &camera_transform[current_view_index], scaled);
        vec3_cross_0031F2E8(side, direction, normal);
        vec_set_length(side, side, 0.075f);
        vec3_cross_0031F2E8(up, side, direction);
        vec_set_length(up, up, 0.075f);
        vec_add_ab(corner, center, up);
        vec_add_ab(quad.position[0], corner, side);
        vec_sub_ab(quad.position[1], corner, side);
        vec_sub_ab(corner, center, up);
        vec_add_ab(quad.position[2], corner, side);
        vec_sub_ab(quad.position[3], corner, side);
        fx_quad_draw_0031F2E8(&quad, 0, 0);
    }
}
/* localdecomp:end func_L01_0031F2E8 */

/* localdecomp:start func_L01_0031F688 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ f32 u, v;
} DistortionQuadUv;
typedef struct {
    vu0_v4 v[4];
    u32 col[4];
    DistortionQuadUv uv[4];
    long unk_70, unk_78, unk_80, unk_88;
} DistortionQuad;

extern struct CameraTransform camera_transform_0031F688[];
extern vu0_v4 billboard_quad_corners[4];
extern void fx_quad_setup(void *, s32, s32, s32);
extern void matrix_multiply(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);
extern void fx_quad_draw_0031F688(void *, s32, s32);
extern void world_to_screen_uv(void *, f32 *, f32 *);
extern void packet_set_gs_register(s32, unsigned long);

/* Draws a camera-facing quad of effect texture tex at pos, moved lift toward the camera, then
   draws it again with texture coordinates taken from the screen behind it, which distorts the
   view. jitter randomly offsets those coordinates; shrink samples toward the center. */
void distortion_quad_draw(void *pos, s32 tex, f32 size, f32 lift, f32 roll, f32 unused, f32 jitter, s32 shrink) {
    DistortionQuad quad;
    vu0_v4 to_camera;
    vu0_v4 e;
    vu0_v4 f;
    vu0_v4 center;
    vu0_v4 z;
    vu0_v4 c;
    vu0_v4 t;
    vu0_v4 w;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    struct CameraTransform *cam;

    fx_quad_setup(&quad, tex, 1, 0x80);
    quad.unk_88 = 0x800000004A;
    quad.col[3] = 0x80808080;
    quad.col[2] = 0x80808080;
    quad.col[1] = 0x80808080;
    quad.col[0] = 0x80808080;
    quad.uv[0].u = 0.0f;
    quad.uv[0].v = 0.0f;
    quad.uv[1].u = 0.0f;
    quad.uv[1].v = 1.0f;
    quad.uv[2].u = 1.0f;
    quad.uv[2].v = 0.0f;
    quad.uv[3].u = 1.0f;
    quad.uv[3].v = 1.0f;
    center = *(vu0_v4 *)pos;
    vec_sub_ba(&to_camera, &camera_transform_0031F688[current_view_index], &center);
    vec_set_length(&to_camera, &to_camera, 1.0f);
    cam = &camera_transform_0031F688[current_view_index];
    vec3_cross(&e, &to_camera, &cam->unk_1D0);
    vec_set_length(&e, &e, 1.0f);
    vec3_cross(&f, &e, &to_camera);
    if (roll != 0.0f) {
        *(vu0_q *)&z = 0;
        z.x = roll;
        mat3_from_euler_vu0(&c, &z);
        matrix_multiply(&to_camera, &to_camera, &c);
    }
    vec_scale(&z, &to_camera, lift);
    vec_add_ab(&center, &center, &z);
    for (i = 0; i < 4; i++) {
        vec_scale(&quad.v[i], &billboard_quad_corners[i], size);
        vec4_transform(&quad.v[i], &quad.v[i], &to_camera);
    }
    packet_set_gs_register(0x47, 0x31001);
    fx_quad_draw_0031F688(&quad, 0, 0);
    if (shrink != 0) {
        c = quad.v[0];
        for (k = 1; k < 4; k++) {
            vec_add_ba(&c, &c, &quad.v[k]);
        }
        vec_scale(&c, &c, 0.25f);
        for (j = 0; j < 4; j++) {
            vec_sub_ba(&t, &quad.v[j], &c);
            vec_scale(&t, &t, 0.8f);
            vec_add_ab(&t, &c, &t);
            world_to_screen_uv(&t, &quad.uv[j].u, &quad.uv[j].v);
            /* BUG: a random number below 1 is always 0, here and below. */
            if (rand_below(1) == 0) {
                quad.uv[j].u += rand_range(-jitter, jitter);
                quad.uv[j].v += rand_range(-jitter, jitter);
            }
            if (1.0f < quad.uv[j].u) {
                quad.uv[j].u = 1.0f;
            } else if (quad.uv[j].u < 0.0f) {
                quad.uv[j].u = 0.0f;
            }
            if (1.0f < quad.uv[j].v) {
                quad.uv[j].v = 1.0f;
            } else if (quad.uv[j].v < 0.0f) {
                quad.uv[j].v = 0.0f;
            }
        }
    } else {
        for (n = 0; n < 4; n++) {
            world_to_screen_uv(&quad.v[n], &quad.uv[n].u, &quad.uv[n].v);
            if (rand_below(1) == 0) {
                quad.uv[n].u += rand_range(-jitter, jitter);
                quad.uv[n].v += rand_range(-jitter, jitter);
            }
            if (1.0f < quad.uv[n].u) {
                quad.uv[n].u = 1.0f;
            } else if (quad.uv[n].u < 0.0f) {
                quad.uv[n].u = 0.0f;
            }
            if (1.0f < quad.uv[n].v) {
                quad.uv[n].v = 1.0f;
            } else if (quad.uv[n].v < 0.0f) {
                quad.uv[n].v = 0.0f;
            }
        }
    }
    fx_quad_setup(&quad, -1, 1, 0x80);
    quad.unk_88 = 0x8000000054;
    packet_set_gs_register(0x47, 0x33001);
    fx_quad_draw_0031F688(&quad, 0, 0);
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L01_0031F688 */

/* localdecomp:start func_L01_0031FBC0 */
extern void bouncing_bomb_move(struct Moby *a0);
extern struct Particle *particle_spawn_follow_sparkle(u8 *a0, s32 a1, s32 a2, s32 a3);
extern void bouncing_bomb_tint(struct Moby *a0);
extern f32 angle_add(f32, f32);

/* Update of a bouncing bomb in state 0: moves it, adds a sparkle that follows it, spins it and
   sets its tint. */
void bouncing_bomb_update(struct Moby *moby) {
    struct Particle *sparkle;

    if (moby->state == 0) {
        bouncing_bomb_move(moby);
        sparkle = particle_spawn_follow_sparkle(&moby->position, 12, 0, 0);
        if (sparkle != 0) {
            sparkle->size = 157500.0f;
        }
        moby->rotation.x = angle_add(moby->rotation.x, 0.041887905f);
        moby->rotation.y = angle_add(moby->rotation.y, 0.15707964f);
        bouncing_bomb_tint(moby);
    }
}
/* localdecomp:end func_L01_0031FBC0 */

/* localdecomp:start func_L01_0031FC60 */
typedef union {
    vu0_q q;
    f32 radius[4];
} HydraArcEnd;
/*
 * Ticks the timer at pvars+0x10 and tints the moby: gray while the timer is at 25, turning red as
 * it runs down to 0.
 */
void bouncing_bomb_tint(struct Moby *moby) {
    extern s32 timer_tick(s32);
    HydraArcEnd color;
    struct BouncingBombTintVars *vars = moby->pvar;
    f32 t;
    f32 r, g, b;
    u32 packed_green, packed_blue_green;
    if (vars != 0) {
        color.q = 0;
        color.radius[0] = 128.0f;
        color.radius[1] = 128.0f;
        color.radius[2] = 128.0f;
        color.radius[3] = 255.0f;
        timer_tick((s32)&vars->unk_10);
        t = (f32)vars->unk_10 / 25.0f;
        r = (color.radius[0] - 255.0f) * t + 255.0f;
        g = (color.radius[1] - 64.0f) * t + 64.0f;
        b = (color.radius[2] - 64.0f) * t + 64.0f;
        packed_green = ((s32)g << 8) | 0xFF000000;
        packed_blue_green = ((s32)b << 16) | packed_green;
        moby->glow_color = packed_blue_green | (s32)r;
    }
}
/* localdecomp:end func_L01_0031FC60 */

/* localdecomp:start func_L01_0031FD50 */
/* Moves a bouncing bomb under gravity and bounces it off walls and mobys, ignoring its owner and
   classes 0x109E and 0x109F. It explodes and is removed when its fuse ends or it has nearly
   stopped. */
void bouncing_bomb_move(struct Moby *moby) {
    extern s32 coll_sphere_push(void *, f32, s32, void *);
    extern s32 class_sound_play(s32, s32, void *, s32);
    extern void vec_reflect(void *, void *, void *);
    extern f32 vec_length(void *);
    BouncerBombletSpawnView old, drag, correction;
    vu0_q p, z, a, r;
    struct BouncingBombVars *vars = moby->pvar;
    struct CollResult *collision;
    struct LobbedItem11ShotHit *hit;
    BouncerBombletSpawnView *prev;

    if (vars == 0) {
        return;
    }
    prev = &old;
    old.q = *(vu0_q *)&moby->position;
    __asm__("lqc2 %0, %1" : "=j"(p) : "m"(moby->position));
    __asm__("vmr32.xyzw %0, vf0" : "=j"(z));
    __asm__("lqc2 %0, %1" : "=j"(a) : "m"(vars->unk_00));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(a), "j"(p));
    __asm__("sqc2 %1, %0" : "=m"(moby->position) : "j"(r));
    __asm__("sqc2 %1, %0" : "=m"(drag) : "j"(z));
    vec_scale(&drag, &drag, 0.0044f);
    vec_sub_ab(vars, vars, &drag);
    if (coll_sphere_push(&moby->position, 0.1f, 0, moby)) {
        class_sound_play(2, 0, moby, moby->oclass);
        collision = (struct CollResult *)coll_result;
        hit = collision->moby;
        if (hit != 0) {
            goto hit_test;
        }
        goto reflect;
    } else if (coll_line(prev, &moby->position, 0x10, moby, 0)) {
        class_sound_play(2, 0, moby, moby->oclass);
        collision = (struct CollResult *)coll_result;
        hit = collision->moby;
        if (hit != 0) {
        hit_test:
            if ((u32)(hit->oclass - 0x109E) < 2) {
                goto finish;
            }
            if (hit == moby->parent) {
                goto finish;
            }
        reflect:
            moby->position = collision->corrected;
            vec_reflect(vars, vars, &collision->normal);
            vars->unk_00.z += vars->unk_00.z;
            vec_scale(vars, vars, 0.25000003f);
        } else {
            moby->position = collision->pos;
            vec_set_length(correction.f, (&collision->normal), 0.1f);
            vec_add_ab(&moby->position, &moby->position, &correction);
            vec_reflect(vars, vars, &collision->normal);
            vars->unk_00.z += vars->unk_00.z;
            vec_scale(vars, vars, 0.25000003f);
        }
    }
finish:
    if (timer_tick((s32)&vars->unk_10[8]) || vec_length(vars) < 0.010000001f) {
        class_sound_play(1, 0, moby, moby->oclass);
        explosion_spawn(1.5f, &moby->position, 1, 10, 10, 10, 10, 30, 0,
                          0, 1, 0, 0, 0, 0, 0x10001, 0, 0x804020, 0x806040, 0x407FFF, 0x20FF,
                          0x8FFF, 0x3064FF, 0x7F804020, 0x28802020, 0xFF6020, 0,
                          0.0f, vars->burst_color, 2.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L01_0031FD50 */

/* localdecomp:start func_L01_00320088 */
#include "vu0.h"
typedef struct {
    vu0_v4 aim_end;
    vu0_v4 muzzle;
    vu0_v4 unk_20;
    vu0_v4 aim_direction;
    u8 pad40[4];
    s32 fire_timer;
    u8 pad48[8];
    s32 aim_sound_slot;
    s32 rumble;
} HydraVars;

__asm__(".extern D_L01_001DC974, 4");
__asm__(".extern D_L01_001DC94C, 4");
__asm__(".extern D_L01_001DC940, 4");
__asm__(".extern D_L01_001DC984, 4");
__asm__(".extern D_L01_001DC98C, 4");
__asm__(".extern D_L01_001DC93C, 4");
__asm__(".extern D_L01_001DC970, 4");
__asm__(".extern D_L01_001DC988, 4");
__asm__(".extern D_L01_001DC944, 4");
extern s32 D_L01_001DC974;
extern s32 hydra_fire_frames;
extern s32 hydra_arc_count;
extern s32 hydra_mark_color;
extern s32 hydra_short_press_count;
extern s32 hydra_glow_light;
extern s32 hydra_firing;
extern s32 D_L01_001DC988;
extern f32 hydra_arc_lift;
extern s32 hydra_charge_frames_00320088;
extern s32 hydra_fire_glow_alpha_00320088;
extern f32 hydra_fire_glow_size_00320088;
extern f32 D_L01_001E1820_00320088;
extern s32 D_L01_001E1824_00320088;
extern s32 frame_counter;
extern u16 D_001A82EC[];
extern u8 sound_slots_base[];
extern vu0_v4 camera_forward[];
extern HydraTargetFilter D_L01_001DC990[];
extern u8 hydra_fire_rumble[];
extern vu0_v4 hydra_charge_arc_points_00320088[][20];
extern vu0_v4 hydra_spark_arc_points_00320088[][10];
extern vu0_v4 hydra_arc_control_points_00320088[];
extern vu0_v4 hydra_arc_ends_00320088[];
extern u8 *hydra_target_list_00320088[] __attribute__((section(".sdata")));
extern s32 hydra_arc_start_delays_00320088[] __attribute__((section(".sdata")));
extern s32 D_L01_001E17F8_00320088[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E1800_00320088[] __attribute__((section(".sdata")));
extern vu0_v4 coll_hit_point_l01_00320088;
extern u8 hero_position[];
extern s32 game_mode_current;
extern struct Pad *hero_pad;

/* Update of the Spitting Hydra. Holding fire charges it while it shows arcs and collects up to 3
   to 7 targets (by level); once charged for 20 frames, the release fires the spit arcs at them
   and strikes. Releasing earlier only cancels. */
void hydra_update(struct Moby *gun) {
    extern void hydra_targets_clear();
    extern s32 help_show(s32, s32);
    extern s32 hero_change_state(s32, s32);
    extern void moby_anim_blend_flags(void *, s32, s32, s32, s32);
    extern void moby_point_position(void *, s32, void *);
    extern s32 light_remove(s32);
    extern u8 *gun_target(void *, void *, f32, f32, f32, f32, f32, s32);
    extern void rumble_stop(s32, s32);
    extern void sound_stop(s32);
    extern s32 game_mode_in_cutscene(void);
    extern s32 ammo_get(s32);
    extern void hydra_charge_glow(void *, void *, f32);
    extern void moby_anim_blend(void *, s32, s32, s32);
    extern s32 sound_slot_active_for_moby(void *, s32);
    extern void vec_rotate_axis(void *, void *, void *, f32);
    extern void vec_cubic(f32 *, void *, void *, void *, void *, f32);
    extern void rand_direction(void *, f32, f32);
    extern void draw_callback_add(void *, void *);
    extern void hydra_charge_draw(struct Moby *);
    extern void hydra_fire_draw(struct Moby *);
    extern s32 zero_qwords(void *, s32);
    extern u8 *gun_aim_target(void *, void *, f32, f32, f32, void *, s32, s32, s32, f32, f32, s32, void *, s32,
                                 s32, s32);
    extern s32 hydra_target_count();
    extern s32 hydra_target_add(struct HydraTargetAddRecord *);
    extern s32 hydra_has_target(void);
    extern void hydra_marks_draw();
    extern void hero_fire_anim(s32);
    extern s32 rumble_start(void *, s32);
    extern s32 ammo_use(s32, s32);
    extern f32 vec_length(void *);
    extern void hydra_arc_ends_set(struct Moby *);
    extern void hydra_spit_strike(struct SoldierLink *);
    extern void hydra_arc_points_update(struct Moby *);
    extern u8 *lightning_bolt_spawn(s32, s32, void *, void *, s32);
    extern s32 ball_damage(void *, f32, s32, void *, s32);
    HydraVars *vars = *(HydraVars **)&gun->pvar;
    vu0_v4 at;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    s32 seen_count;
    s32 upgrade_level;
    u8 *aim_target;
    struct SoundSlot *sound_slot;
    f32 charge;
    s32 i, j, k2, k4, k5;

    upgrade_level = ((HydraWeaponRow *)((s32)weapon_table_l01 + item_weapon_rows[0x47] * 0xF0))->level;
    if (upgrade_level == 0) {
        hydra_fire_frames = 30;
        hydra_arc_count = 3;
    } else if (upgrade_level == 1) {
        hydra_fire_frames = 30;
        hydra_arc_count = 4;
    } else if (upgrade_level == 2) {
        hydra_fire_frames = 35;
        hydra_arc_count = 5;
    } else if (upgrade_level == 3) {
        hydra_fire_frames = 35;
        hydra_arc_count = 6;
    } else if (upgrade_level >= 4) {
        hydra_fire_frames = 40;
        hydra_arc_count = 7;
    }
    if (D_L01_001DC974 != 0) {
        hydra_arc_count = 1;
    }
    if (gun->state == 0) {
        gun->update_dist = 0xFF;
        hydra_charge_frames_00320088 = 0;
        gun->state = 1;
        hydra_mark_color = 0x7F40FF40;
        hydra_targets_clear(gun);
    }
    if (D_001A82EC[0] == 0 && ((HydraWeaponRow *)((s32)weapon_table_l01 + item_weapon_rows[0x47] * 0xF0))->level == 0) {
        help_show(0xCA4, 0x67);
    }
    if (hydra_short_press_count >= 8) {
        help_show(0x1519, 0x124);
        hydra_short_press_count = 0;
    }
    if (hero.state == 1) {
        hero_change_state(0x1D, 1);
    }
    if (gun->prev_seq == gun->cur_seq && (gun->anim_flags & 2)) {
        moby_anim_blend_flags(gun, 1, 0, 2, 0);
    }
    {
        s32 lv = ((HydraWeaponRow *)((s32)weapon_table_l01 + item_weapon_rows[0x47] * 0xF0))->level;
        if (lv == 2) {
            *(s16 *)&gun->bangles = 3;
        } else if (lv == 1) {
            *(s16 *)&gun->bangles = 1;
        } else if ((u32)lv > 2) {
            *(s16 *)&gun->bangles = 7;
        }
    }
    moby_point_position(gun, 0, &at);
    *(vu0_q *)&vars->muzzle = *(vu0_q *)&at;
    if (hydra_glow_light != -1) {
        light_remove(hydra_glow_light);
        hydra_glow_light = -1;
    }
    if (hero.state == 0x1D || hero.look_cam_mode != 0) {
        *(vu0_q *)&vars->aim_direction = *(vu0_q *)camera_forward;
    } else {
        vars->aim_direction = hero.body_moby->matrix[0];
    }
    aim_target = gun_target(&vars->muzzle, &vars->aim_direction, 0.34906584f, 0.95993108f, 10.0f, 0.78539819f, 0.61086524f, 1);
    if (hydra_charge_frames_00320088 == 0) {
        if (vars->rumble >= 0) {
            rumble_stop(vars->rumble, 0);
            vars->rumble = -1;
        }
        if (vars->aim_sound_slot != -1) {
            sound_slot = sound_slots_base + vars->aim_sound_slot * 0x80;
            if (sound_slot->owner == gun && sound_slot->state != 0) {
                sound_stop(vars->aim_sound_slot);
            }
        }
        vars->aim_sound_slot = -1;
    }
    if (game_mode_current == 6 || game_mode_in_cutscene() || hero.state == 0x65 || hero.state == 0x74) {
        if (vars->aim_sound_slot != -1) {
            sound_slot = sound_slots_base + vars->aim_sound_slot * 0x80;
            if (sound_slot->owner == gun && sound_slot->state != 0) {
                sound_stop(vars->aim_sound_slot);
            }
        }
        vars->aim_sound_slot = -1;
    }
    if (!ammo_get(-1) && hydra_firing == 0 && hydra_charge_frames_00320088 == 0 &&
        (hero_pad->pressed & hero.item_slots[0].fire_button)) {
        moby_play_sound(3, 0, gun);
        D_L01_001E1824_00320088 = 0;
    }
    if ((hero_pad->held & hero.item_slots[0].fire_button) && ammo_get(-1) && hydra_firing == 0 &&
        hero.no_firing == 0 && game_mode_current == 0 && hero.state != 0x74) {
        s32 n;
        s32 have;

        hydra_charge_frames_00320088++;
        if (hydra_charge_frames_00320088 > 150) {
            hydra_charge_frames_00320088 = 150;
        }
        vars->fire_timer = hydra_fire_frames;
        if (hero.no_firing == 0) {
            f32 k;

            charge = (f32)hydra_charge_frames_00320088 * 0.007f;
            if (0.7f < charge) {
                charge = 0.7f;
            }
            hydra_charge_glow(gun, &at, charge);
            if (gun->cur_seq != 2) {
                moby_anim_blend(gun, 2, 0, 0);
            }
            if (!sound_slot_active_for_moby(gun, vars->aim_sound_slot)) {
                if (game_mode_current == 0 && hero.state != 0x74) {
                    vars->aim_sound_slot = moby_play_sound(2, 4, gun);
                }
            }
            if (hydra_charge_frames_00320088 >= 5) {
                if (frame_counter & 1) {
                    s32 i;
                    for (i = 0; i < 2; i++) {
                        a = hero.body_moby->matrix[2];
                        vec_rotate_axis(&a, &a, &vars->aim_direction, rand_range(-180.0f, 180.0f) * 0.017453292f);
                        vec_set_length(&a, (s32)&a, rand_range(1.0f, 4.0f) + charge);
                        vec_add_ab(&a, &vars->muzzle, &a);
                        if (hero.state == 0x1D || hero.look_cam_mode != 0) {
                            *(vu0_q *)&b = *(vu0_q *)camera_forward;
                        } else {
                            b = hero.body_moby->matrix[0];
                        }
                        vec_set_length(&b, (s32)&b, -rand_range(1.0f, 4.0f) + charge);
                        vec_add_ab(&b, &vars->muzzle, &b);
                        moby_point_position(gun, 1, &c);
                                                for (j = 0; j < 20; j++) {
                            k = j * 0.05f;
                            if (j == 19) {
                                k = 1.0f;
                            }
                            vec_cubic(&hydra_charge_arc_points_00320088[i][j].x, &vars->muzzle, &c, &a, &b, k);
                            hydra_charge_arc_points_00320088[i][j].x += rand_range(-0.05f, 0.05f);
                            hydra_charge_arc_points_00320088[i][j].y += rand_range(-0.05f, 0.05f);
                            hydra_charge_arc_points_00320088[i][j].z += rand_range(-0.05f, 0.05f);
                                                    }
                    }
                }
                if (hydra_charge_frames_00320088 >= 20 && upgrade_level >= 2) {
                    for (i = 0; i < 2; i++) {
                        a = hero.body_moby->matrix[2];
                        vec_rotate_axis(&a, &a, &vars->aim_direction, rand_range(-180.0f, 180.0f) * 0.017453292f);
                        vec_set_length(&a, (s32)&a, rand_range(1.0f, 4.0f) + charge);
                        vec_add_ab(&a, &vars->muzzle, &a);
                        if (timer_tick((s32)&D_L01_001E17F8_00320088[i]) && hero.state != 7 &&
                            hero.state != 0xB && hero.state != 0xE && hero.state != 0x14) {
                            rand_direction(&b, 3.0f, 3.0f);
                            vec_add_ab(&b, &b, &vars->muzzle);
                            if (coll_line(&vars->muzzle, &b, 0x10, hero.body_moby, 0)) {
                                D_L01_001E1800_00320088[i] = coll_hit_point_l01_00320088;
                            } else {
                                vu0_v4 *cp = &c;
                                f32 r = rand_range(-70.0f, 70.0f);
                                if (hero.state == 0x1D || hero.look_cam_mode != 0) {
                                    vec_rotate_axis(cp, camera_forward, camera_forward + 2,
                                                  r * 0.017453292f);
                                } else {
                                    vec_rotate_axis(cp, hero.body_moby->matrix, &hero.body_moby->matrix[2], r * 0.017453292f);
                                }
                                vec_set_length(&c, (s32)&c, 3.0f);
                                vec_add_ab(&D_L01_001E1800_00320088[i], &hero_position, &c);
                            }
                            D_L01_001E17F8_00320088[i] = (rand_int(15, 25) * 5 + 2) / 6;
                        } else {
                            vec_sub_ba(&b, &D_L01_001E1800_00320088[i], &vars->muzzle);
                            vec_set_length(&b, (s32)&b, rand_range(1.0f, 4.0f) + charge);
                            vec_add_ab(&b, &vars->muzzle, &b);
                                                        for (j = 0; j < 10; j++) {
                                k = j * 0.1f;
                                if (j == 9) {
                                    k = 1.0f;
                                }
                                vec_cubic(&hydra_spark_arc_points_00320088[i][j].x, &vars->muzzle, &D_L01_001E1800_00320088[i], &a, &b, k);
                                hydra_spark_arc_points_00320088[i][j].x += rand_range(-0.04f, 0.04f);
                                hydra_spark_arc_points_00320088[i][j].y += rand_range(-0.04f, 0.04f);
                                hydra_spark_arc_points_00320088[i][j].z += rand_range(-0.04f, 0.04f);
                                                            }
                        }
                    }
                }
                draw_callback_add(hydra_charge_draw, gun);
            }
        }
        {
            u8 **list = &a;
            zero_qwords(list, 0x20);
            *(HydraTargetFilter *)&c = D_L01_001DC990[0];
            if (hero.state == 0x1D || hero.look_cam_mode != 0) {
                vec_set_length(&vars->aim_direction, camera_forward, 32.0f);
            } else {
                vec_set_length(&vars->aim_direction, (s32)(hero.body_moby->matrix), 32.0f);
            }
            vec_set_length(&vars->aim_direction, (s32)&vars->aim_direction, 1.0f);
            gun_aim_target(&vars->muzzle, &vars->aim_direction, 0.34906584f, 0.34906584f, 32.0f, &seen_count, list, 8, 0,
                              0.34906584f, 0.34906584f, 0, &c, 1, -1, 0);
            n = 15;
            if ((u32)(upgrade_level - 2) < 2) {
                n = 12;
            } else if (upgrade_level >= 4) {
                n = 10;
            }
            if (seen_count > 0 && (hydra_charge_frames_00320088 % n == 0 || hydra_charge_frames_00320088 == 150)) {
                if (seen_count > 8) {
                    seen_count = 8;
                }
                for (k2 = 0; k2 < seen_count; k2++) {
                    have = hydra_target_count(gun);
                    if ((upgrade_level == 0 && have >= 3) || (upgrade_level == 1 && have >= 4) || (upgrade_level == 2 && have >= 5) ||
                        (upgrade_level == 3 && have >= 6) || (upgrade_level == 4 && have >= 7)) {
                        break;
                    }
                    if (hydra_target_add(list[k2])) {
                        moby_play_sound(0, 0, gun);
                        break;
                    }
                }
            }
        }
        if (hydra_has_target()) {
            hydra_marks_draw(gun, 0x7F40FF40);
        }
        return;
    }
    if (hydra_charge_frames_00320088 >= 20 && D_L01_001DC988 == 0) {
        if (vars->fire_timer == hydra_fire_frames) {
            f32 ang;
            f32 len;
            s32 small;
            s32 mid;

            hero_fire_anim(-1);
            vars->rumble = rumble_start(hydra_fire_rumble, 0);
            ammo_use(-1, 1);
            hydra_short_press_count = -1;
            D_L01_001E1824_00320088 = 1;
            moby_play_sound(1, 0, gun);
            if (vars->aim_sound_slot != -1) {
                sound_slot = sound_slots_base + vars->aim_sound_slot * 0x80;
                if (sound_slot->owner == gun && sound_slot->state != 0) {
                    sound_stop(vars->aim_sound_slot);
                }
            }
            vars->aim_sound_slot = -1;
            hydra_firing = 1;
            if (hero.state == 0x1D || hero.look_cam_mode != 0) {
                vec_set_length(&vars->aim_direction, camera_forward, 32.0f);
            } else {
                vec_set_length(&vars->aim_direction, (s32)(hero.body_moby->matrix), 32.0f);
            }
            vec_add_ba(&vars->aim_end, &vars->aim_direction, &at);
            small = (u32)upgrade_level < 2;
            *(vu0_q *)&vars->unk_20 = *(vu0_q *)&vars->muzzle;
            vars->unk_20.z += hydra_arc_lift;
            vec_sub_ab(&vars->unk_20, &vars->unk_20, &vars->muzzle);
            if (small) {
                ang = -107.0f;
            } else if ((u32)(upgrade_level - 2) < 2) {
                ang = -80.0f;
            } else {
                ang = -60.0f;
            }
            vec_rotate_axis(&vars->unk_20, &vars->unk_20, &vars->aim_direction, ang * 0.017453292f);
            len = vec_length(&vars->unk_20);
            D_L01_001E1820_00320088 = 0.2f;
            if (hydra_has_target()) {
                D_L01_001E1820_00320088 = rand_range(0.05f, 0.1f);
            }
            for (i = 0; i < hydra_arc_count; i++) {
                f32 s;

                if (small) {
                    ang += 107.0f;
                    s = len * D_L01_001E1820_00320088;
                } else if ((u32)(upgrade_level - 2) < 2) {
                    ang += 52.5f;
                    s = len * D_L01_001E1820_00320088;
                } else {
                    s = len * 0.35f;
                    ang += 30.0f;
                }
                vec_set_length(&vars->unk_20, (s32)&vars->unk_20, s);
                vec_rotate_axis(&hydra_arc_control_points_00320088[i], &vars->unk_20, &vars->aim_direction, ang * 0.017453292f);
                vec_add_ba(&hydra_arc_control_points_00320088[i], &vars->muzzle, &hydra_arc_control_points_00320088[i]);
            }
            for (k4 = 0; k4 < hydra_arc_count; k4++) {
                /* Per-level arms with the same delay: jump2 cross-jumps them after reload and only the
                 * compare stays (retail's unused sltiu $s2). rac2 precedent for equal arms merged at jump2:
                 * src/levels/08_tabora/L08_002BE8E8.c. */
                if (small) {
                    hydra_arc_start_delays_00320088[k4] = k4 * 2 + rand_below(8);
                } else if ((u32)(upgrade_level - 2) < 2) {
                    hydra_arc_start_delays_00320088[k4] = k4 * 2 + rand_below(8);
                } else {
                    hydra_arc_start_delays_00320088[k4] = k4 * 2 + rand_below(8);
                }
            }
            {
                for (k5 = 1; k5 >= 0; k5--) {
                    D_L01_001E17F8_00320088[k5] = 0;
                }
            }
            hydra_arc_ends_set(gun);
            hydra_fire_glow_alpha_00320088 = 90;
            hydra_fire_glow_size_00320088 = 0.01f;
            if (hero.state == 0x1D || hero.look_cam_mode != 0) {
                vec_scale(&a, camera_forward, 10.0f);
            } else {
                vec_scale(&a, hero.body_moby->matrix, 10.0f);
            }
            vec_scale(&b, &hero.body_moby->matrix[2], 1.5f);
            vec_add_ba(&a, &hero.pos, &a);
            vec_add_ab(&a, &b, &a);
            lightning_bolt_spawn(aim_target, 0x804020, &a, gun, 0);
        }
        if (vars->fire_timer >= 5 && D_L01_001DC974 == 0) {
            hydra_charge_glow(gun, &at, 0.7f);
        }
        if (D_L01_001DC974 == 0) {
            if (vars->fire_timer == 0x1B) {
                hydra_spit_strike(gun);
            }
            if (frame_counter % 3 != 0) {
                hydra_arc_points_update(gun);
            }
            draw_callback_add(hydra_fire_draw, gun);
        }
        timer_tick((s32)&vars->fire_timer);
    } else if ((u32)(hydra_charge_frames_00320088 - 1) < 19) {
        if (hydra_short_press_count != -1) {
            hydra_short_press_count++;
        }
        moby_play_sound(5, 0, gun);
    } else if (hydra_charge_frames_00320088 >= 20 && D_L01_001DC988 != 0) {
        if (hydra_has_target()) {
            hero_fire_anim(-1);
            vars->rumble = rumble_start(hydra_fire_rumble, 0);
            moby_play_sound(1, 0, gun);
            if (vars->aim_sound_slot != -1) {
                sound_slot = sound_slots_base + vars->aim_sound_slot * 0x80;
                if (sound_slot->owner == gun && sound_slot->state != 0) {
                    sound_stop(vars->aim_sound_slot);
                }
            }
            vars->aim_sound_slot = -1;
            hydra_firing = 1;
            hydra_arc_ends_set(gun);
            for (i = 0; i < hydra_arc_count; i++) {
                struct HydraTargetList *t = hydra_target_list_00320088[i];

                ((HydraDirectDamage *)&a)->dir = *(vu0_q *)&hydra_arc_ends_00320088[i];
                lightning_bolt_spawn((s32)t, 0x804020, &a, gun, 0);
                ((HydraDirectDamage *)&a)->unk_20 = 1;
                ((HydraDirectDamage *)&a)->owner = gun;
                vec_sub_ba(&a, &hydra_arc_ends_00320088[i], &gun->position);
                vec_set_length(&a, (s32)&a, 1.0f);
                a.w = 5627.9248046875f;
                ((HydraDirectDamage *)&a)->oclass = *(u16 *)&gun->oclass;
                ((HydraDirectDamage *)&a)->unk_18 = 3;
                ((HydraDirectDamage *)&a)->unk_19 = 2;
                {
                    s32 off = item_weapon_rows[0x47] * 0xF0;

                    ((HydraDirectDamage *)&a)->damage = ((HydraWeaponRow *)((s32)weapon_table_l01 + off))->damage;
                }
                ((HydraDirectDamage *)&a)->flags = 0x410000;
                vec_set_length(&a, (s32)&a, 0.5f);
                ball_damage(&hydra_arc_ends_00320088[i], 1.0f, 1, hero.body_moby, (s32)&a);
            }
        }
        if (vars->fire_timer >= 5 && D_L01_001DC974 == 0) {
            hydra_charge_glow(gun, &at, 0.7f);
        }
        timer_tick((s32)&vars->fire_timer);
    }
    if (vars->fire_timer <= 0) {
        D_L01_001DC974 = 0;
        hydra_charge_frames_00320088 = 0;
        hydra_firing = 0;
        hydra_targets_clear(gun);
        D_L01_001DC988 = 0;
        hydra_mark_color = 0x7F40FF40;
    }
    if (hydra_charge_frames_00320088 < 20 && D_L01_001DC974 == 0) {
        hydra_firing = 0;
        hydra_targets_clear(gun);
        hydra_charge_frames_00320088 = 0;
        D_L01_001DC988 = 0;
        hydra_mark_color = 0x7F40FF40;
    }
}
/* localdecomp:end func_L01_00320088 */

/* localdecomp:start func_L01_00321608 */

__asm__(".extern D_L01_001DC940, 4");
extern HydraArcEnd hydra_arc_ends[];
extern struct HydraTargetList *hydra_target_take(u8 *gun);
extern void target_mark_draw(void *at, struct Moby *target, s32 flag);

/*
 * Sets the ends of the Spitting Hydra's spit arcs (the level's number, `hydra_arc_count`) at the
 * point in the gun's vars, 32 u along the aim; where `hydra_target_take` picks a target it gets
 * the target mark, and an end with none is jittered up to 0.2 on each axis.
 */
void hydra_arc_ends_set(struct Moby *gun)
{
    HydraArcEnd *vars = gun->pvar;
    u8 *target;
    s32 i;

    for (i = 0; i < hydra_arc_count; i++) {
        target = hydra_target_take(gun);
        if (target != 0) {
            target_mark_draw(vars, target, 0);
        }
        hydra_arc_ends[i].q = vars->q;
        if (target == 0) {
            hydra_arc_ends[i].radius[0] += rand_range(-0.2f, 0.2f);
            hydra_arc_ends[i].radius[1] += rand_range(-0.2f, 0.2f);
            hydra_arc_ends[i].radius[2] += rand_range(-0.2f, 0.2f);
        }
    }
}
/* localdecomp:end func_L01_00321608 */

/* localdecomp:start func_L01_00321710 */
#include "vu0.h"
extern HydraArcEnd hydra_arc_control_points[];
__asm__(".extern D_L01_001DC940, 4");
extern f32 hydra_arc_tangent_scale;
__asm__(".extern D_L01_001DC948, 4");
extern f32 hydra_arc_jitter;
__asm__(".extern D_L01_001DC978, 4");
extern void vec_cubic(f32 *, void *, void *, void *, void *, f32);
/* Rebuilds the points of each spit arc: 16 along a cubic curve from the muzzle to the arc's end,
   each randomly jittered. */
void hydra_arc_points_update(struct Moby *gun) {
    extern u8 hydra_spit_arc_points[];
    u8 *vars = gun->pvar;
    s32 i;
    s32 j;
    vu0_v4 tangent;
    f32 *point;
    f32 t_param;
    for (i = 0; i < hydra_arc_count; i++) {
        vec_sub_ba(&tangent, &hydra_arc_ends[i], vars + 0x10);
        vec_set_length(&tangent, &tangent, hydra_arc_tangent_scale);
        vec_add_ab(&tangent, &hydra_arc_ends[i], &tangent);
        point = (f32 *)((u8 *)hydra_spit_arc_points + i * 0x100);
        for (j = 0; j < 16; j++) {
            t_param = j * 0.0625f;
            if (j == 15) {
                /* BUG: both branches do the same. */
                if (hydra_arc_jitter) {
                    t_param = 1.0f;
                } else {
                    t_param = 1.0f;
                }
            }
            vec_cubic(point, vars + 0x10, &hydra_arc_ends[i], &hydra_arc_control_points[i], &tangent, t_param);
            point[0] += rand_range(-hydra_arc_jitter, hydra_arc_jitter);
            point[1] += rand_range(-hydra_arc_jitter, hydra_arc_jitter);
            point[2] += rand_range(-hydra_arc_jitter, hydra_arc_jitter);
            point += 4;
        }
    }
}
/* localdecomp:end func_L01_00321710 */

/* localdecomp:start func_L01_003218A8 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ vu0_v4 pos;
    /* 0x10 */ u8 pad10[0x38];
    /* 0x48 */ f32 phase;
} Vars;
extern s32 hydra_arc_count_003218A8;
extern u8 *hydra_target_list[] __attribute__((section(".sdata")));
extern vu0_v4 camera_position_003218A8[];
extern s32 hydra_mark_color, D_L01_001DC97C;
__asm__(".extern D_L01_001DC940_003218A8, 4");
__asm__(".extern D_L01_001DC984, 4");
__asm__(".extern D_L01_001DC97C, 4");
/* Draws a target mark on every held Spitting Hydra target that is alive, visible and within 60
   degrees of the view, shrinking with distance. The newest one gets a different color. */
void hydra_marks_draw(struct Moby *gun) {
    extern f32 angle_add(f32, f32);
    extern void target_mark_draw(void *, struct Moby *, s32);
    extern void vec_set_length(void *, void *, f32);
    extern f32 vec3_dot(void *, void *);
    extern f32 vec_distance(void *, void *);
    extern void reticle_marker_add(s32, u8 *, s32, Vars *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    Vars *vars = gun->pvar;
    s32 i;
    vu0_v4 delta;
    f32 distance_ratio;
    vars->phase = angle_add(vars->phase, DEG_TO_RAD(2.0f));
    for (i = 0; i < hydra_arc_count_003218A8; i++) {
        struct Moby *target = hydra_target_list[i];
        if (target == 0 || target->state == 0xFE || target->state == 0xFD || (target->mode_flags & 2) || !target->in_view) continue;
        target_mark_draw(vars, target, 0);
        vec_sub_ab(&delta, vars, &(camera_position_003218A8[0]));
        vec_set_length(&delta, &delta, 1.0f);
        if (vec3_dot(camera_position_003218A8 + 2, &delta) > 0.5f) {
            distance_ratio = vec_distance(camera_position_003218A8, vars) / 150.0f;
            if (i == hydra_arc_count_003218A8 - 1) hydra_mark_color = 0x7F2040FF;
            reticle_marker_add(0, gun, hydra_mark_color, vars, D_L01_001DC97C, -1, 4,
                fabs_asm(0.9f - distance_ratio * 0.65f), -vars->phase, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        }
    }
}
/* localdecomp:end func_L01_003218A8 */

/* localdecomp:start func_L01_00321A80 */
#include "vu0.h"
extern u8 hero_gravity_down[];
extern u8 *particle_type_textures[];
extern vu0_v4 coll_hit_point_l01;
__asm__(".extern D_L01_001DC940, 4");
/* Strike of the Spitting Hydra's spit arcs: for each arc end within 60 units whose line from the
   gun hits something, it deals the weapon's damage and throws smoke and embers there. */
void hydra_spit_strike(struct SoldierLink *gun) {
    extern f32 vec_distance_squared(void *, void *);
    extern struct Particle *particle_spawn_smoke(void *, f32, f32, f32, f32, s32, void *, u32, s32);
    extern s32 ball_damage_pushed(u8 *, f32 *, s32, s32, s32, s32, f32, f32, f32);
    extern f32 fast_atan2(f32, f32);
    extern void vec_scale(void *, void *, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 angle_add(f32, f32);
    extern struct Particle *particle_spawn_ember(f32 *, f32 *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    HydraSpitDamage hit;
    vu0_v4 delta;
    f32 velocity[4] __attribute__((aligned(16)));
    f32 position[4] __attribute__((aligned(16)));
    HydraArcEnd *arc_end;
    struct WeaponRow *weapon;
    struct CollResult *collision;
    struct HydraSpitStrikeParticle *particle;
    struct HydraSpitStrikeRecord *vars;
    u8 *ratchet_moby;
    s32 i;
    s32 j;
    s32 spin;
    f32 camera_heading;
    f32 size;
    f32 speed;
    f32 elevation;

    for (i = 0; i < hydra_arc_count; i++) {
        arc_end = &hydra_arc_ends[i];
        hit.owner = gun;
        hit.flags = 0x410000;
        hit.damage = weapon_table_l01[item_weapon_rows[0x47]].damage;
        hit.enabled = 1;
        vec_sub_ba(hit.vector, arc_end, &gun->home);
        vec_set_length(hit.vector, hit.vector, 0.7f);
        hit.class_id = gun->class_id;
        hit.vector[3] = 5627.9248046875f;
        hit.kind = 1;
        hit.subtype = 1;
        if (vec_distance_squared(&gun->home, arc_end) < 3600.0f &&
            coll_line(&gun->home, arc_end, 0, ratchet_moby = (u8 *)hero.body_moby, (s32)&hit) != 0) {
            weapon = &weapon_table_l01[item_weapon_rows[0x47]];
            if (((HydraChargeWeaponRow *)weapon)->unk_01 >= 4) {
                ball_damage_pushed(gun, arc_end->radius, 0x410000, 0, 1, 0, 2.0f, weapon->damage, 0.0f);
            } else {
                ball_damage_pushed(gun, arc_end->radius, 0x410000, 0, 1, 0, 1.0f, weapon->damage, 0.0f);
            }
            vec_sub_ab(&delta, &camera_position, &coll_hit_point_l01);
            camera_heading = fast_atan2(delta.x, delta.y);
            collision = (struct CollResult *)coll_result;
            for (j = 0; j < 20; j++) {
                vec_scale(velocity, hero_gravity_down, -(rand_range(0.2f, 3.0f) * 0.020000001415610313f));
                spin = rand_range_signed(1.0f, 2.0f);
                size = rand_range(0.3f, 0.75f) * 210000.0f;
                position[0] = collision->pos.x + rand_range_signed(0.0f, 0.2f);
                position[1] = collision->pos.y + rand_range_signed(0.0f, 0.2f);
                position[2] = collision->pos.z + rand_range_signed(0.0f, 0.2f);
                particle = particle_spawn_smoke(position, 0.0f, 1.0f, 1.01f, size, spin, velocity, 0x7F202020, 0);
                if (particle != 0) {
                    particle->unk_03 = 0x44;
                    particle->unk_0A = 75;
                    vars = particle->unk_20;
                    particle->unk_09 = 0x44;
                    vars->unk_1C = 4.0f;
                    vars->unk_04 = 3;
                    vars->unk_0A = 0x30;
                    vars->unk_0B = particle->unk_0A;
                }
                speed = rand_range(1.0f, 2.0f);
                elevation = rand_range(0.0f, 1.3962634f);
                size = angle_add(camera_heading, rand_range_signed(0.0f, 1.3962634f));
                dir_from_angles(velocity, speed * 0.020000001415610313f, size, elevation);
                position[0] = collision->pos.x + rand_range_signed(0.0f, 0.1f);
                position[1] = collision->pos.y + rand_range_signed(0.0f, 0.1f);
                position[2] = collision->pos.z + rand_range_signed(0.0f, 0.1f);
                size = rand_range(0.25f, 0.7f) * 210000.0f;
                particle = particle_spawn_ember(position, velocity, 25, 127, 0x7FFF8040, spin, size, 500.0f, 1.0f, 0.0f, 0.0f);
                if (particle != 0) {
                    particle->unk_02 = particle_type_textures[0x61][6];
                }
            }
        }
    }
}
/* localdecomp:end func_L01_00321A80 */

/* localdecomp:start func_L01_00321F88 */
extern struct DamageRecord *moby_damage_record(struct Moby *);
/* Adds obj to the Spitting Hydra's list of seven targets if it is alive, visible and not already
   held. Returns 1 if it was added. */
s32 hydra_target_add(struct HydraTargetAddRecord *target) {
    s32 i;
    s32 j;
    for (i = 0; i < 7; i++) {
        struct DamageRecord *health = moby_damage_record(target);
        if (hydra_target_list[i] == target) return 0;
        if (target == 0) return 0;
        if (target->unk_20 == 0xFE) return 0;
        if (target->unk_20 == 0xFD) return 0;
        if (health == 0) return 0;
        if (health->health <= 0.0f) return 0;
        if (target->unk_34 & 2) return 0;
        if (target->unk_31 == 0) return 0;
    }
    for (j = 0; j < 7; j++) {
        if (hydra_target_list[j] == 0) {
            hydra_target_list[j] = target;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00321F88 */

/* localdecomp:start func_L01_003220A0 */
/* Returns how many targets the Spitting Hydra holds. */
s32 hydra_target_count(void)
{
    s32 count = 0;
    s32 i;
    u8 **slot = hydra_target_list;
    for (i = 6; i >= 0; i--) {
        if (*slot != 0) count++;
        slot++;
    }
    return count;
}
/* localdecomp:end func_L01_003220A0 */

/* localdecomp:start func_L01_003220D0 */
extern s32 hydra_target_list_last;

/* Empties the Spitting Hydra's target list. */
void hydra_targets_clear(void) {
    s32 i = 6;
    s32 *slot = &hydra_target_list_last;
    for (; i >= 0; i--) {
        *slot-- = 0;
    }
}
/* localdecomp:end func_L01_003220D0 */

/* localdecomp:start func_L01_00322100 */
/* Takes the first held target off the list and returns it, or returns 0 if there is none or it
   has since died or been hidden. */
struct HydraTargetList *hydra_target_take(u8 *gun) {
    s32 i;
    struct HydraTargetList *target;
    for (i = 0; i < 7; i++) {
        target = hydra_target_list[i];
        if (target != 0) {
            hydra_target_list[i] = 0;
            if (target->unk_20 == 0xFE) goto invalid;
            if (target->unk_20 == 0xFD) goto invalid;
            if (target->unk_34 & 2) goto invalid;
            if (target->unk_31 != 0) goto valid;
invalid:
            return 0;
valid:
            return target;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00322100 */

/* localdecomp:start func_L01_00322180 */
/* Returns 1 if the Spitting Hydra holds any target. */
s32 hydra_has_target(void)
{
    s32 i;
    for (i = 0; i < 7; i++) {
        if (hydra_target_list[i] != 0) return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00322180 */

/* localdecomp:start func_L01_003221B8 */

extern s32 hydra_charge_frames;
extern s32 D_L01_001DBCA0;
extern u8 lightning_bolt_weapon_row[];
extern HydraChargeArcPoints hydra_charge_arc_points[];
extern HydraSparkArcPoints hydra_spark_arc_points[];
extern void hydra_arc_strip_draw(void *, s32, s32, u32, f32, f32, u32, s32, void *, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x44];
    /* 0x44 */ s32 unk_44;
} HydraChargeDrawVars;


/* Draw callback while the Spitting Hydra charges: two arc strips at the muzzle, and from level 2
   two more shorter ones that spark against the world, all brighter the longer the charge. */
void hydra_charge_draw(struct Moby *gun) {
    s32 blend_alpha;
    s32 i;
    f32 width;

    s32 t;
    RETURN_IF_REMOVED(gun);
    blend_alpha = hydra_charge_frames / 2;
    t = ((HydraChargeDrawVars *)gun->pvar)->unk_44;
    D_L01_001DBCA0 |= 1;
    if (t != 0) {
        for (i = 0; i < 2; i++) {
            width = rand_range(0.025f, 0.03f);
            hydra_arc_strip_draw(&hydra_charge_arc_points[i], 20, blend_alpha, 0x7F7F7F, width, rand_range(1.5f, 2.5f), 0xFF2020, 0, gun, 0, 1);
        }
        if (hydra_charge_frames >= 20 && (((HydraChargeWeaponRow *)&weapon_table_l01) + lightning_bolt_weapon_row[0])->unk_01 >= 2) {
            for (i = 0; i < 2; i++) {
                width = rand_range(0.015f, 0.02f);
                hydra_arc_strip_draw(&hydra_spark_arc_points[i], 10, blend_alpha, 0xFF7F7F7F, width, rand_range(1.2f, 1.8f), 0xFFFF2020, 0, gun, 1, 0);
            }
        }
    }
}
/* localdecomp:end func_L01_003221B8 */

/* localdecomp:start func_L01_00322398 */
typedef struct {
    /* 0x00 */ u8 b[256];
} HydraSpitArc;
extern HydraSpitArc hydra_spit_arc_points[];
extern s32 hydra_arc_start_delays[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DC940, 4");
__asm__(".extern D_L01_001DC974, 4");
extern s32 hydra_fire_glow_alpha;
extern f32 hydra_fire_glow_size;
/* Draw callback while the Spitting Hydra fires: the spit arcs whose start delays have run out,
   plus two fading, growing glows at the muzzle. */
void hydra_fire_draw(struct Moby *gun) {
    extern s32 timer_tick(s32);
    extern f32 rand_range(f32, f32);
    extern void hydra_arc_strip_draw(void *, s32, s32, u32, f32, f32, u32, s32, void *, s32, s32);
    extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);
    struct FlashEffectVars2 *vars;
    s32 i;
    f32 width;

    RETURN_IF_REMOVED(gun);
    vars = gun->pvar;
    if (vars->unk_44 != 0) {
        for (i = 0; i < hydra_arc_count; i++) {
            if (timer_tick((s32)&hydra_arc_start_delays[i])) {
                width = rand_range(0.05f, 0.06f);
                hydra_arc_strip_draw(&hydra_spit_arc_points[i], 16, 79, 0x7F7F7F, width,
                                  rand_range(3.0f, 5.0f), 0xFF2020, 0, gun, 0, 0);
            }
        }
        if (D_L01_001DC974 == 0) {
            fx_billboard(vars->unk_10, 61, (hydra_fire_glow_alpha << 24) | 0xC82032, 1, hydra_fire_glow_size, 0.08f, 0.0f);
            fx_billboard(vars->unk_10, 61, (hydra_fire_glow_alpha << 24) | 0xC82032, 1, hydra_fire_glow_size * 2.0f, 0.08f, 0.0f);
            hydra_fire_glow_size += 0.35f;
            hydra_fire_glow_alpha -= 6;
            if (hydra_fire_glow_alpha < 0) hydra_fire_glow_alpha = 0;
        }
    }
}
/* localdecomp:end func_L01_00322398 */

/* localdecomp:start func_L01_00322570 */
/* Fills a textured quad packet with its default corners (a square in the y/z plane), texture
   coordinates and clamp setting. */
void arc_quad_init(struct ArcQuadRecord2 *quad)
{
    quad->unk_80 = 0xFF9000000260;
    quad->unk_70 = 0;
    quad->unk_50 = 0.0f;
    quad->unk_54 = 0.0f;
    quad->unk_58 = 1.0f;
    quad->unk_5C = 0.0f;
    quad->unk_60 = 0.0f;
    quad->unk_64 = 1.0f;
    quad->unk_68 = 1.0f;
    quad->unk_6C = 1.0f;
    quad->unk_08 = -1.0f;
    quad->unk_18 = 1.0f;
    quad->unk_28 = -1.0f;
    quad->unk_38 = 1.0f;
    quad->unk_04 = -1.0f;
    quad->unk_24 = 1.0f;
    quad->unk_34 = 1.0f;
    quad->unk_00 = 0.0f;
    quad->unk_10 = 0.0f;
    quad->unk_20 = 0.0f;
    quad->unk_30 = 0.0f;
    quad->unk_0C = 1.0f;
    quad->unk_1C = 1.0f;
    quad->unk_14 = -1.0f;
    quad->unk_2C = 1.0f;
    quad->unk_3C = 1.0f;
}
/* localdecomp:end func_L01_00322570 */

