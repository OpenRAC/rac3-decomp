#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_001e29e0.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/variants/levels/shared/effects/hydra_charge_glow.h"
#include "pvars/shared_effects.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/pad.h"
#include "structs/sound.h"
#include "structs/globals_weapons.h"
#include "structs/effects_types.h"
#include "structs/particle.h"

typedef struct {
    /* 0x00 */ u8 pad[80];
    /* 0x50 */ s32 idx;
} HydraSoundVars;

/* localdecomp:start func_L01_00322F80 */
__asm__(".extern D_L01_001DC93C, 4");
extern s32 hydra_glow_light;
extern u8 zero_vector[8];
extern f32 rand_range(f32, f32);
extern s32 light_add_floats(void *pos, f32 radius, f32 x, f32 r, f32 g, f32 b);
extern void hydra_muzzle_glows(f32 *muzzle, u8 *zero, f32 charge);
extern void hydra_glare_spawn(f32 *muzzle);

/* hydra_charge_glow: the Spitting Hydra's muzzle look each frame at charge c: a light of
   radius 4c (made once; its slot is kept in `hydra_glow_light`, -1 for none), the glows sized
   by c, and from c 0.45 the glare. */
void hydra_charge_glow(struct Moby *gun, f32 *muzzle, f32 charge)
{
    u8 *vars = gun->pvar;

    if (hydra_glow_light == -1) {
        /* blue-white: r 0.1-0.35, g 0.35, b 0.75-1 */
        hydra_glow_light = light_add_floats(vars + 0x10, charge * 4.0f, 0.0f,
                                           rand_range(0.1f, 0.35f), 0.35f,
                                           rand_range(0.75f, 1.0f));
    }
    /* `zero_vector`, a zero vector, goes unused */
    hydra_muzzle_glows(muzzle, zero_vector, charge);
    if (0.45f <= charge) {
        hydra_glare_spawn(muzzle);
    }
}
/* localdecomp:end func_L01_00322F80 */

/* localdecomp:start func_L01_00323080 */
#include "vu0.h"
extern void rand_direction(void *, f32, f32);
extern void vec_set_length(f32 *, s32, f32);
extern void particle_spawn_ray(void *, void *, s32, f32);

/* Spawns the Spitting Hydra's glare: a ray particle just off the muzzle that moves back toward
   it. */
void hydra_glare_spawn(f32 *muzzle) {
    vu0_q position;
    vu0_q velocity;
    rand_direction(&position, 0.025f, 0.15f);
    vec_add_ba(&position, &position, muzzle);
    vec_sub_ab(&velocity, muzzle, &position);
    ((void (*)(void *, void *, f32))vec_set_length)(&velocity, &velocity, 0.015000001f);
    particle_spawn_ray(&position, &velocity, 0xC, 1.0f);
}
/* localdecomp:end func_L01_00323080 */

LINKER_REMNANT("asm/levels", func_L01_00323118);

/* localdecomp:start func_L01_00323120 */
extern u8 *hydra_glow_textures[];
extern s32 rand_below(s32);
extern f32 rand_range_signed(f32, f32);
extern struct Particle *particle_spawn_ember(f32 *pos, u8 *velocity, s32 life, s32 alpha, s32 rgb, s32 spin,
                             f32 size, f32 growth, f32 f14, f32 f15, f32 f16);

/*
 * The Spitting Hydra's muzzle glows sized by its charge, each frame with even odds: a 0x2C of 6 x
 * the charge in (0x20, 0x40, 0x90) at alpha 6 with particle type 0x5C's texture 1, and one of 2.4
 * x the charge in (0x20, 0x40, 0x80) at 0x7F with its texture 0, jittered +-0.04, half added and
 * half blended.
 */
void hydra_muzzle_glows(f32 *muzzle, u8 *zero, f32 charge)
{
    f32 size = charge * 210000.0f;
    f32 at[4];
    struct Particle *glow;

    /* spun +-1, growing 500 (/ 210000) a frame */
    if (rand_below(2) != 0) {
        glow = particle_spawn_ember(muzzle, zero_vector, 12, 6, 0x904020,
                                 (s32)rand_range_signed(1.0f, -1.0f), size * 6.0f, 500.0f,
                                 1.0f, 0.0f, 2.0f);
        if (glow != 0) {
            glow->texture = hydra_glow_textures[0][1];
        }
    }
    /* the second jittered up to 0.04 either way */
    at[0] = muzzle[0] + rand_range_signed(0.0f, 0.04f);
    at[1] = muzzle[1] + rand_range_signed(0.0f, 0.04f);
    at[2] = muzzle[2] + rand_range_signed(0.0f, 0.04f);
    if (rand_below(2) != 0) {
        glow = particle_spawn_ember(at, zero_vector, 12, 0x7F, 0x804020,
                                 (s32)rand_range_signed(1.0f, -1.0f), size * 2.4f, 500.0f,
                                 1.0f, 0.0f, 2.0f);
        if (glow != 0) {
            glow->blend = rand_below(2) != 0 ? 0x48 : 0x44;
            glow->texture = hydra_glow_textures[0][0];
        }
    }
}
/* localdecomp:end func_L01_00323120 */

/* localdecomp:start func_L01_00323300 */
extern u8 sound_slots_base[];
extern void sound_stop(s32);
/* Stops the Spitting Hydra's looping aim sound, if its sound slot still belongs to this gun. */
void hydra_loop_sound_stop(struct Moby *gun) {
    HydraSoundVars *vars = gun->pvar;
    s32 slot_index = vars->idx;
    if (slot_index != -1) {
        struct SoundSlot *sound_slot = sound_slots_base + slot_index * 128;
        if (sound_slot->owner == gun && sound_slot->state != 0) sound_stop(slot_index);
    }
    vars->idx = -1;
}
/* localdecomp:end func_L01_00323300 */

/* localdecomp:start func_L01_00323368 */
#include "vu0.h"
extern struct Hero hero;
extern vu0_v4 camera_position;
extern struct Pad *hero_pad;
extern s32 game_mode_current;
extern s32 n90_fire_delay;
extern s32 n90_held_shot_count;
extern s32 n90_empty_sound_pending;
extern s32 n90_barrel_side;
__asm__(".extern D_L01_001DCA00, 4");
extern f32 n90_left_muzzle_offset;
extern f32 n90_right_muzzle_offset;
__asm__(".extern D_L01_001DC9A0, 4");
__asm__(".extern D_L01_001DC9B0, 4");
extern vu0_v4 camera_forward;
extern u8 n90_fire_rumble[];
/* Update of the N90: aims at the target in the reticle, and while fire is held shoots bullets
   from alternating barrels with muzzle effects, rumble and ammo use. */
void n90_update(struct Moby *gun) {
    extern void n90_muzzle_draw();
    extern u8 *AcquireEntitySlot(struct Moby *, s32, s32 *);
    extern u8 *align_l01_up_16(u8 *);
    extern void moby_anim_blend_flags(struct Moby *, s32, s32, s32, s32);
    extern void timer_tick_seconds(void *);
    extern u8 *gun_target(void *, void *, f32, f32, f32, f32, f32, s32);
    extern void target_mark_draw(void *, u8 *, s32);
    extern f32 vec_distance(void *, void *);
    extern f32 angle_add(f32, f32);
    extern s32 crosshair_colour(f32, f32);
    extern s32 ammo_use(s32, s32);
    extern void hero_fire_anim(s32, u8 *);
    extern void moby_anim_blend(struct Moby *, s32, s32, s32);
    extern s32 rumble_start(void *, s32);
    extern f32 rand_range(f32, f32);
    extern s32 moby_play_sound(s32, s32, struct Moby *);
    extern u8 *entity_slot_data(s32, s32);
    extern void hero_change_state(s32, s32);
    extern void n90_bullet_spawn(void *, struct Moby *, u8 *);
    extern void draw_callback_add(void *, struct Moby *);
    extern void n90_muzzle_flames_spawn(struct Moby *);
    extern void hero_fire_stop(void);
    extern s32 ammo_get(s32);
    extern void rumble_stop(s32, s32);
    extern s32 rumble_step_active(s32, s32);
    extern void reticle_marker_add(s32, struct Moby *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    vu0_v4 muzzle_left, muzzle_right, point;
    struct N90Vars *vars = gun->pvar;
    u8 *target;
    u8 *P;
    u8 *ratchet;
    s32 idx;
    s32 slot_found, i;
    f32 f20;
    if (gun->state == 0) {
        gun->update_dist = 0xFF;
        n90_held_shot_count = 0;
        vars->unk_58 = -1;
        gun->state = 1;
        idx = (s32)AcquireEntitySlot(gun, 0, &slot_found);
        vars->unk_5A = idx;
        if (slot_found == 0) {
            u8 *p = entity_slot_data(gun->oclass, (s16)idx);
            s32 v = (s32)align_l01_up_16(p + 0x40);
            for (i = 0; i < 16; i++) {
                ((s32 *)p)[i] = v;
                v += 0x280;
            }
        }
    }
    if (hero.state == 1) hero_change_state(0x1D, 1);
    if (gun->prev_seq == gun->cur_seq) {
        if (gun->anim_flags & 2) moby_anim_blend_flags(gun, 1, 0, 2, 0);
    }
    timer_tick_seconds(vars->unk_50);
    vec_rotate_by_matrix(&muzzle_left, &n90_left_muzzle_offset, gun->matrix);
    vec_add_ab(&muzzle_left, &muzzle_left, &gun->position);
    *(vu0_v4 *)&vars->position = muzzle_left;
    vec_rotate_by_matrix(&muzzle_right, &n90_right_muzzle_offset, gun->matrix);
    vec_add_ab(&muzzle_right, &muzzle_right, &gun->position);
    *(vu0_v4 *)&vars->muzzle_right = muzzle_right;
    vec_set_length(&vars->unk_40, &gun->matrix[1], -20.0f);
    vec_set_length(&vars->aim, hero.body_moby->matrix, 1.0f);
    target = gun_target(&vars->position, &vars->aim, 0.052359879f, 0.052359879f, 35.0f, 0.7853982f, 0.610865235f, 0);
    if (target) {
        target_mark_draw(&point, target, 0);
        vec_sub_ba(&vars->aim, &point, &vars->position);
        vec_set_length(&vars->aim, &vars->aim, 20.0f);
        vec_add_ab(vars, &vars->aim, &muzzle_left);
        if (hero.state != 0x1D && hero.look_cam_mode == 0) {
            f20 = vec_distance(&camera_position, &point) / 150.0f;
            vars->angle = angle_add(vars->angle, 0.0349065848f);
            f20 = f20 * 0.65f;
            reticle_marker_add(0, gun, 0xFF0FFF0F, &point, 0x26, -1, 4,
                              fabs_asm(0.9f - f20), -vars->angle, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            hero.aimed_target = target;
        }
    }
    if (hero.state == 0x1D || hero.look_cam_mode != 0) {
        vec_set_length(&vars->aim, &camera_forward, 20.0f);
        vec_add_ba(vars, &vars->aim, &muzzle_left);
        reticle_marker_add(0, gun, crosshair_colour(0.99f, 150.0f), 0, 0x56, -1, 4,
                          0.75f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        hero.aimed_target = target;
    } else {
        if (!target) {
            vec_set_length(&vars->aim, hero.body_moby->matrix, 20.0f);
            vec_add_ab(vars, &vars->aim, &muzzle_left);
        }
        hero.crosshair_phase = 0;
        hero.crosshair_alpha = 0;
    }
    if ((hero.no_firing == 0 && game_mode_current == 0 && hero.item_slots[0].ticks >= 0x13 && gun->prev_seq < 2
         && (hero_pad->held & hero.item_slots[0].fire_button))
        || ((hero_pad->held & 8) && hero.state == 0x1D)) {
        /* one shot more and the 17-frame hold; the do-while block keeps retail's order (it forms
           &`n90_fire_delay` only after both stores) */
        do {
            n90_held_shot_count = n90_held_shot_count + 1;
            vars->unk_54 = 0x11;
        } while (0);
        if (timer_tick((s32)&n90_fire_delay)) {
            if (ammo_use(-1, 1)) {
                f20 = 3.0f;
                hero_fire_anim(-1, (u8 *)hero_pad);
                gun->anim_speed = f20;
                if (gun->cur_seq != 2) moby_anim_blend(gun, 2, 0, 0);
                gun->anim_speed = f20;
                n90_empty_sound_pending = 1;
                vars->unk_58 = rumble_start(n90_fire_rumble, 0);
                vec_set_length(&point, &vars->aim, rand_range(60.0f, 80.0f) * 0.020000001f);
                moby_play_sound(3, 0, gun);
                if (n90_barrel_side) {
                    n90_bullet_spawn(&vars->muzzle_right, gun, target);
                    n90_barrel_side = 0;
                } else {
                    n90_bullet_spawn(&vars->position, gun, target);
                    n90_barrel_side = 1;
                }
                n90_fire_delay = 8;
                draw_callback_add(n90_muzzle_draw, gun);
                n90_muzzle_flames_spawn(gun);
            } else {
                if ((hero_pad->pressed & hero.item_slots[0].fire_button) || n90_empty_sound_pending == 1) {
                    moby_play_sound(4, 0, gun);
                    n90_empty_sound_pending = 0;
                }
            }
        }
    } else {
        s32 t;
        hero_fire_stop();
        t = vars->unk_54;
        n90_fire_delay = 0;
        if (t <= 0) n90_held_shot_count = 0;
    }
    if ((hero_pad->held & hero.item_slots[0].fire_button) == 0 || ammo_get(-1) == 0
        || hero.firing == 0) {
        if (vars->unk_58 < 0) return;
        rumble_stop(vars->unk_58, 0);
        vars->unk_58 = -1;
    }
    {
        s32 h = vars->unk_58;
        if (h > 0) {
            if (rumble_step_active(h - 1, 0) == 0) vars->unk_58 = -1;
        }
    }
}
/* localdecomp:end func_L01_00323368 */

/* localdecomp:start func_L01_00323A18 */
#include "vu0.h"
extern struct ParticleTypeTextures particle_type_textures[];
extern s32 n90_barrel_side_00323A18;
__asm__(".extern D_L01_001DCA00_00323A18, 4");
extern s32 n90_large_muzzle_flash;
__asm__(".extern D_L01_001DC9E0, 4");
/* Spawns the N90's muzzle flame at the barrel that just fired: nine pairs of flame particles
   stepping along the gun. */
void n90_muzzle_flames_spawn(struct Moby *gun) {
    extern void vec_scale(void *, void *, f32);
    extern f32 rand_range_signed(f32, f32);
    extern s32 rand_below(s32);
    extern struct Particle *particle_spawn_flame(void *, u8 *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
    N90MuzzleFlamesSpawnView pos, delta, step, jitter;
    struct N90Vars *vars = gun->pvar;
    f32 size, spread;
    s32 i, spin;
    struct Particle *flame;
    if (n90_barrel_side_00323A18) pos.q = *(vu0_q *)&vars->position;
    else pos.q = *(vu0_q *)&vars->muzzle_right;
    vec_scale(&delta, &gun->matrix[1], -0.1f);
    vec_add_ba(&pos, &pos, &delta);
    vec_scale(&step, &gun->matrix[2], 0.15f);
    vec_add_ab(&pos, &pos, &step);
    vec_scale(&step, &gun->matrix[2], -0.033333335f);
    if (n90_large_muzzle_flash) { size = 0.2f; spread = 0.15f; }
    else { size = 0.175f; spread = 0.1f; }
    for (i = 0; i < 9; i++) {
        jitter.f[0] = pos.f[0] + rand_range_signed(0.0f, spread);
        jitter.f[1] = pos.f[1] + rand_range_signed(0.0f, spread);
        jitter.f[2] = pos.f[2] + rand_range_signed(0.0f, spread);
        spin = rand_below(255);
        particle_spawn_flame(&jitter, zero_vector, 3, 0x808080, spin, 127, 127,
                          size * 210000.0f, size * 210000.0f, 0.0f, 1);
        flame = particle_spawn_flame(&pos, zero_vector, 3, 0x203080, spin, 16, 16,
                             262500.0f, 262500.0f, 0.0f, 1);
        if (flame) flame->texture = *particle_type_textures[0].texture;
        vec_add_ab(&pos, &pos, &step);
    }
}
/* localdecomp:end func_L01_00323A18 */

/* localdecomp:start func_L01_00323C68 */
#include "vu0.h"
typedef struct {
    N90MuzzleFlamesSpawnView vertices[4];
    u32 color[4];
    s32 unk_50, unk_54, unk_58;
    f32 unk_5C, unk_60;
    s32 unk_64;
    f32 unk_68, unk_6C;
    u8 tail[0x20];
} N90FlashQuad;
extern s32 n90_large_muzzle_flash_00323C68;
__asm__(".extern D_L01_001DC9E0_00323C68, 4");
extern s32 n90_barrel_side_00323C68;
__asm__(".extern D_L01_001DCA00_00323C68, 4");
/* Draws the N90's muzzle flash quad at the barrel that just fired, oriented along the gun, with
   a random size. */
void n90_muzzle_flash_draw(struct N90MuzzleGun *gun) {
    extern f32 rand_range_00323C68(f32, f32);
    extern void vec_set_length(f32 *, s32, f32);
    extern void vec3_cross(f32 *, f32 *, f32 *);
    extern void vec_rotate_by_matrix_00323C68(f32 *, f32 *, f32 *);
    extern void fx_quad_setup(void *, s32, s32, s32);
    extern void fx_quad_draw(void *, f32 *, s32);
    N90MuzzleFlamesSpawnView basis[4];
    N90FlashQuad quad;
    N90MuzzleFlamesSpawnView offset;
    u8 *vars = gun->unk_68;
    f32 half_width, length;
    s32 i;
    if (n90_large_muzzle_flash_00323C68) {
        half_width = rand_range_00323C68(0.75f, 0.95f);
        length = rand_range_00323C68(2.0f, 2.5f);
    } else {
        half_width = rand_range_00323C68(0.275f, 0.475f);
        length = rand_range_00323C68(1.0f, 1.3f);
    }
    vec_set_length(basis[0].f, (s32)(vars + 0x40), -1.0f);
    vec_sub_ba(&basis[1], &camera_position, &gun->unk_10);
    vec3_cross(basis[2].f, basis[1].f, basis[0].f);
    vec_set_length(basis[2].f, (s32)&basis[2], half_width);
    vec_set_length(basis[0].f, (s32)&basis[0], length);
    basis[0].f[3] = 0.0f;
    basis[1].f[3] = 0.0f;
    basis[2].f[3] = 0.0f;
    if (n90_large_muzzle_flash_00323C68) fx_quad_setup(&quad, 63, 1, 128);
    else fx_quad_setup(&quad, 62, 1, 128);
    quad.unk_50 = 0;
    quad.unk_5C = 1.0f;
    quad.unk_60 = 1.0f;
    quad.unk_68 = 1.0f;
    quad.unk_6C = 1.0f;
    quad.unk_54 = 0;
    quad.unk_58 = 0;
    quad.unk_64 = 0;
    for (i = 0; i < 4; i++) {
        qzero(&quad.vertices[i]);
        quad.vertices[i].f[0] = i < 2 ? 0.0f : 1.0f;
        quad.vertices[i].f[1] = 0.0f;
        quad.vertices[i].f[2] = (i & 1) ? 1.0f : -1.0f;
        quad.vertices[i].f[3] = 1.0f;
        quad.color[i] = 0x7FFFFFFF;
    }
    {
        f32 y = -1.0f;
        if (n90_large_muzzle_flash_00323C68) y = -2.0f;
        offset.q = 0;
        offset.f[1] = y;
    }
    vec_rotate_by_matrix_00323C68(basis[3].f, offset.f, &gun->unk_C0.x);
    if (n90_barrel_side_00323C68) vec_add_ba(&basis[3], &basis[3], vars + 0x10);
    else vec_add_ba(&basis[3], &basis[3], vars + 0x20);
    basis[3].f[3] = 1.0f;
    fx_quad_draw(&quad, basis[0].f, 0);
    fx_quad_draw(&quad, basis[0].f, 0);
    fx_quad_draw(&quad, basis[0].f, 0);
    fx_quad_draw(&quad, basis[0].f, 0);
    fx_quad_draw(&quad, basis[0].f, 0);
    fx_quad_draw(&quad, basis[0].f, 0);
}
/* localdecomp:end func_L01_00323C68 */

/* localdecomp:start func_L01_00323F38 */
__asm__(".extern D_L01_001DCA00, 4");
/* Draw callback for the N90's muzzle: while the hold timer at pvars+0x54 runs, draws the flash
   quad and glows at the barrel that just fired. */
void n90_muzzle_draw(struct N90MuzzleGun *gun) {
    extern s32 timer_tick(s32);
    extern void n90_muzzle_flash_draw(struct N90MuzzleGun *);
    extern f32 rand_angle(void);
    extern f32 rand_range(f32,f32);
    extern void fx_billboard(u8 *,s32,u32,s32,f32,f32,f32);
    u8 *vars=gun->unk_68;
    u8 *muzzle;
    if (timer_tick((s32)(vars+0x54))) return;
    n90_muzzle_flash_draw(gun);
    if (n90_barrel_side) {
        muzzle=vars+0x10;
        fx_billboard(muzzle,49,0x3F204090,1,0.75f,0.0f,rand_angle());
        fx_billboard(muzzle,49,0x3F204090,1,0.75f,0.0f,rand_angle());
        fx_billboard(muzzle,11,0x3F204090,1,0.75f,0.08f,0.0f);
        fx_billboard(muzzle,65,0x3F909090,1,0.94f,0.0f,rand_range(30.0f,60.0f)*DEG_TO_RAD(1.0f));
    } else {
        muzzle=vars+0x20;
        fx_billboard(muzzle,49,0x3F204090,1,0.75f,0.0f,rand_angle());
        fx_billboard(muzzle,49,0x3F204090,1,0.75f,0.0f,rand_angle());
        fx_billboard(muzzle,11,0x3F204090,1,0.75f,0.08f,0.0f);
        fx_billboard(muzzle,65,0x3F909090,1,0.94f,0.0f,rand_range(30.0f,60.0f)*DEG_TO_RAD(1.0f));
    }
}
/* localdecomp:end func_L01_00323F38 */

LINKER_REMNANT("asm/levels", func_L01_00324160);

/* localdecomp:start func_L01_00324180 */
extern u8 D_L01_002AF298[];

/* When index is 0, stores 0x6C in out_size and returns the table at D_L01_002AF298; otherwise
   returns 0. */
u8 *func_L01_00324180(s32 a0, s32 index, s32 *out_size) {
    if (index == 0) {
        *out_size = 0x6C;
        return D_L01_002AF298;
    }
    return 0;
}
/* localdecomp:end func_L01_00324180 */
