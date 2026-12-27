#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_001e29e0.h"
#include "names/levels/single/d_l01_00221098.h"
#include "pvars/shared_ui.h"
#include "pvars/shared_weapons.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_ui_records.h"
#include "structs/pad.h"
#include "structs/ui_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_00373438 */
#include "vu0.h"

typedef struct {
    f32 u, v;
} HoloPulseBeamUv;

typedef struct {
    vu0_v4 v[4];
    s32 col[4];
    HoloPulseBeamUv uv[4];
    unsigned long unk_70, tag, unk_80, unk_88;
} HoloPulseBeamQuad;

extern f32 rand_range_signed(f32, f32);
extern unsigned long fx_tex0(s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void fx_quad_draw(void *, void *, s32);
extern vu0_v4 camera_position;
extern f32 holo_pulse_beam_uv_u[] __attribute__((section(".sdata")));
extern f32 holo_pulse_beam_uv_v[] __attribute__((section(".sdata")));
extern s32 holo_pulse_beam_blend_fix;
__asm__(".extern D_L01_001DD9D8, 4");
extern s32 holo_pulse_beam_colour;

typedef struct {
    /* 0x00 */ u8 pad_00[0x68];
    /* 0x68 */ u8 *unk_68;
} HoloPulseBeamDrawPulse;

__asm__(".extern D_L01_001DD9E0, 4");

/*
 * Draws a pulse as two camera-facing textured beams between the points at pvars+0 and pvars+0x10,
 * a wide one in a global color and a narrow grey one, with random width that shrinks after 32
 * frames. Level 1's copy of `bolt_draw_mp`'s routine: colour from a global, no size factor.
 */
void holo_pulse_beam_draw(HoloPulseBeamDrawPulse *pulse, vu0_v4 unused)
{
    struct HoloPulseVars *vars = pulse->unk_68;
    HoloPulseBeamQuad quad;
    vu0_v4 tail_side, head_side, beam_axis, t, corner;
    f32 width_scale = 0.65f;
    f32 age;
    s32 i, color;
    s32 j;

    age = vars->unk_38;
    if (age > 32.0f) {
        width_scale = (1.0f - (age - 32.0f) / 6.0f) * width_scale;
        if (width_scale < 0.001f)
            width_scale = 0.001f;
    }

    vec_sub_ba(&beam_axis, vars, &vars->previous_pos_10);
    vec_sub_ba(&tail_side, vars, &camera_position);
    vec_sub_ba(&head_side, &vars->previous_pos_10, &camera_position);
    vec3_cross(&tail_side, &tail_side, &beam_axis);
    vec_set_length(&tail_side, &tail_side, (rand_range_signed(0.1f, 0.3f) + 0.65f) * width_scale);
    vec3_cross(&head_side, &head_side, &beam_axis);
    vec_set_length(&head_side, &head_side, (rand_range_signed(0.1f, 0.3f) + 0.65f) * width_scale);
    quad.tag = fx_tex0(0x3E);
    quad.unk_80 = 0xFF9000000260UL;
    quad.unk_70 = 0;
    quad.unk_88 = ((unsigned long)holo_pulse_beam_blend_fix << 32) | 0x48;
    color = holo_pulse_beam_colour;
    quad.col[3] = color;
    quad.col[2] = color;
    quad.col[1] = color;
    quad.col[0] = color;
    for (i = 0; i < 4; i++) {
        quad.uv[i].u = holo_pulse_beam_uv_u[2 * i];
        quad.uv[i].v = holo_pulse_beam_uv_v[2 * i];
    }
    vec_sub_ba(&corner, vars, &tail_side);
    quad.v[0] = t = corner;
    vec_add_ba(&corner, vars, &tail_side);
    quad.v[1] = t = corner;
    vec_sub_ba(&corner, &vars->previous_pos_10, &head_side);
    quad.v[2] = t = corner;
    vec_add_ba(&corner, &vars->previous_pos_10, &head_side);
    quad.v[3] = t = corner;
    fx_quad_draw(&quad, 0, 0);

    vec_sub_ba(&beam_axis, vars, &vars->previous_pos_10);
    vec_sub_ba(&tail_side, vars, &camera_position);
    vec_sub_ba(&head_side, &vars->previous_pos_10, &camera_position);
    vec3_cross(&tail_side, &tail_side, &beam_axis);
    vec_set_length(&tail_side, &tail_side, (rand_range_signed(0.05f, 0.15f) + 0.325f) * width_scale);
    vec3_cross(&head_side, &head_side, &beam_axis);
    vec_set_length(&head_side, &head_side, (rand_range_signed(0.05f, 0.15f) + 0.325f) * width_scale);
    quad.tag = fx_tex0(0x3F);
    quad.unk_80 = 0xFF9000000260UL;
    quad.unk_70 = 0;
    quad.unk_88 = ((unsigned long)holo_pulse_beam_blend_fix << 32) | 0x48;
    quad.col[3] = 0x60DDDDDD;
    quad.col[2] = 0x60DDDDDD;
    quad.col[1] = 0x60DDDDDD;
    quad.col[0] = 0x60DDDDDD;
    for (j = 0; j < 4; j++) {
        quad.uv[j].u = holo_pulse_beam_uv_u[2 * j];
        quad.uv[j].v = holo_pulse_beam_uv_v[2 * j];
    }
    vec_sub_ba(&corner, vars, &tail_side);
    quad.v[0] = t = corner;
    vec_add_ba(&corner, vars, &tail_side);
    quad.v[1] = t = corner;
    vec_sub_ba(&corner, &vars->previous_pos_10, &head_side);
    quad.v[2] = t = corner;
    vec_add_ab(&corner, &vars->previous_pos_10, &head_side);
    quad.v[3] = t = corner;
    fx_quad_draw(&quad, 0, 0);
}
/* localdecomp:end func_L01_00373438 */

/* localdecomp:start func_L01_003738E0 */
/* Spawns the explosion effect of an Ultrashield pulse hit at `position`. */
void holo_pulse_hit_burst(void *position)
{
    extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32,
        f32, f32, f32, f32,
        s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
    explosion_spawn(position, 0, 5, 0, 5, 5, 0, 0,
        0.4f, 0.0f, 0.0f, 0.0f,
        0, 0, 0, 0, 0, 0, 0x10000, 0,
        0x00F78E38, 0x00F76300, 0x00FF7F40, 0x00FF2000,
        0x00FF8F00, 0x00FF6430, 0x7FFFA060, 0x28FF0000, 0x00FF6430, 0);
}
/* localdecomp:end func_L01_003738E0 */

/* localdecomp:start func_L01_003739B8 */
/* Does nothing. */
void holo_pulse_expire_stub(void) {

}
/* localdecomp:end func_L01_003739B8 */

/* localdecomp:start func_L01_003739C0 */
extern struct Hero hero;
extern u8 item_weapon_rows[];
extern u8 item_flags[];
extern u8 weapon_table_l01[][240];
extern struct Pad *hero_pad;
extern s32 rift_inducer_cooldown;
extern s32 rift_inducer_fire_count;
extern s32 rift_inducer_fired_last;
extern u8 rift_inducer_muzzle_offset_upgraded[] __attribute__((section(".sdata")));
extern u8 rift_inducer_muzzle_offset[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DDA10, 8");
__asm__(".extern D_L01_001DDA20, 8");
extern vu0_v4 camera_forward;
extern u8 rift_inducer_rumble[];


typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 scale;
} HoloPulseBeamDrawRecord;


/* Update for the Rift Inducer: tracks the lock-on or aim-assist target, spawns a rift when fire
   is pressed and the cooldown is over (sound 1; sound 5 without ammo) and manages its rumble. */
void rift_inducer_update(struct Moby *moby)
{
    extern void hero_change_state(s32,s32);
    extern s32 timer_tick(void *);
    extern void vec_rotate_by_matrix(void *,void *,void *);
    extern void vec_set_length(void *,void *,f32);
    extern u8 *gun_target(void *,void *,f32,f32,f32,f32,f32,s32);
    extern u8 *moby_damage_record(void *);
    extern void vec_scale(void *,void *,f32);
    extern s32 crosshair_colour(f32,f32);
    extern void reticle_marker_add(s32,void *,s32,s32,s32,s32,s32,f32,f32,f32,f32,f32,f32,f32);
    extern s32 ammo_use(s32,s32);
    extern void hero_fire_anim(s32);
    extern s32 rumble_start(void *,s32);
    extern f32 rand_range(f32,f32);
    extern s32 moby_play_sound(s32,s32,void *);
    extern s32 rift_spawn(void *,void *,void *,f32);
    extern void draw_callback_add(void (*)(u8 *),void *);
    extern void rift_fire_flash_draw(u8 *);
    extern void rift_fire_sparkles(struct Moby *);
    extern void hero_fire_stop(void);
    extern s32 ammo_get(s32);
    extern void rumble_stop(s32,s32);
    extern s32 rumble_step_active(s32,s32);
    vu0_v4 muzzle_pos,rift_velocity;
    struct RiftInducerVars *vars=moby->pvar;
    u8 *target;
    HoloPulseBeamDrawRecord *record;
    u8 level;
    u8 *weapon;
    u8 *level_row;
    u8 *tier_row;
    u8 *muzzle_out;
    if(moby->state==0) {
        moby->update_dist=255;
        rift_inducer_fire_count=0;
        vars->unk_58=-1;
        moby->state=1;
    }
    if(hero.state==1) hero_change_state(29,1);
    weapon=weapon_table_l01[item_weapon_rows[0x5F]];
    if(weapon[1]>=2)item_flags[0x5F]|=32;
    if(hero.lockon_target)hero.aimed_target=hero.lockon_target;
    timer_tick(&rift_inducer_cooldown);
    level_row=weapon_table_l01[item_weapon_rows[0x5F]];
    level=level_row[1];
    if(level==3)moby->bangles=7;
    if(level==2)moby->bangles=3;
    else if(level==1)moby->bangles=1;
    tier_row=weapon_table_l01[item_weapon_rows[0x5F]];
    if(tier_row[1]>=4)
        vec_rotate_by_matrix(&muzzle_pos,rift_inducer_muzzle_offset_upgraded,moby->matrix);
    else vec_rotate_by_matrix(&muzzle_pos,rift_inducer_muzzle_offset,moby->matrix);
    vec_add_ab(&muzzle_pos, &muzzle_pos, &moby->position);
    muzzle_out=&vars->from;
    *(vu0_q *)muzzle_out=*(vu0_q *)&muzzle_pos;
    vec_set_length(&vars->unk_40,&moby->matrix[1],-20.0f);
    vec_set_length(&vars->aim,&moby->matrix[1],-20.0f);
    vec_set_length(&vars->aim,&vars->aim,1.0f);
    if(hero.lockon_target)target=hero.aimed_target;
    else target=gun_target(&vars->from,&vars->aim,0.034906585f,0.034906585f,35.0f,0.05235988f,0.05235988f,1);
    if(target) {
        *(vu0_q *)&rift_velocity=*(vu0_q *)&((struct Moby *)target)->position;
        record=moby_damage_record(target);
        if(record) {
            vec_scale(&rift_velocity,target+0xE0,record->scale);
            vec_add_ba(&rift_velocity, &rift_velocity, target + 0x10);
        }
    }
    if(hero.state==29) {
        vec_set_length(&vars->aim,&camera_forward,20.0f);
        vec_add_ab(vars, &vars->aim, &muzzle_pos);
        reticle_marker_add(0,moby,crosshair_colour(1.0f,150.0f),0,33,-1,4,0.8f,0.0f,90.0f,0.5f,0.5f,40.0f,40.0f);
    } else {
        hero.crosshair_phase=0;
        hero.crosshair_alpha=0;
        vec_set_length(&vars->aim,hero.body_moby->matrix,20.0f);
        vec_add_ab(vars, &vars->aim, &muzzle_pos);
    }
    if((hero_pad->pressed&hero.item_slots[0].fire_button) ||
       ((hero_pad->held&8) && hero.state==29)) {
        rift_inducer_fire_count++;
        *(s32 *)&vars->unk_54=17;
        if(rift_inducer_cooldown<=0) {
            if(ammo_use(-1,1)) {
                rift_inducer_fired_last=1;
                hero_fire_anim(-1);
                vars->unk_58=rumble_start(rift_inducer_rumble,0);
                vec_set_length(&rift_velocity,&vars->aim,rand_range(60.0f,80.0f)*0.020000001f);
                moby_play_sound(1,0,moby);
                if(hero.look_cam_mode)
                    vec_set_length(&rift_velocity,&camera_forward,rand_range(60.0f,80.0f)*0.020000001f);
                rift_spawn(moby,&vars->from,&rift_velocity,0.5f);
                rift_inducer_cooldown=25;
                draw_callback_add(rift_fire_flash_draw,moby);
                rift_fire_sparkles(moby);
            } else if((hero_pad->pressed&hero.item_slots[0].fire_button) || rift_inducer_fired_last==1) {
                moby_play_sound(5,0,moby);
                rift_inducer_fired_last=0;
            }
        }
    } else {
        hero_fire_stop();
        if(vars->unk_54<=0)rift_inducer_fire_count=0;
    }
    if(!(hero_pad->held&hero.item_slots[0].fire_button) || !ammo_get(-1) || !hero.firing) {
        if(vars->unk_58<0)return;
        rumble_stop(vars->unk_58,0);
        vars->unk_58=-1;
    }
    if(vars->unk_58>0 && !rumble_step_active(vars->unk_58-1,0))
        vars->unk_58=-1;
}
/* localdecomp:end func_L01_003739C0 */

/* localdecomp:start func_L01_00373F78 */
extern s32 rift_fire_large_effects;
__asm__(".extern D_L01_001DDA44, 4");
extern RiftSprayTextureTable particle_type_textures;
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern vu0_v4 hero_fire_dir[];

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 unk_0C;
} HoloPulseBeamDrawData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_v4 pos;
} RiftFireSparklesVars;


/* Rift Inducer firing spray: twelve pairs of still flames down a column from above the gun, then
   25 fire streaks in a fan. */
void rift_fire_sparkles(struct Moby *moby) {
    extern void vec_scale(void *, void *, f32);
    extern f32 rand_range_signed(f32, f32);
    extern s32 rand_below(s32);
    extern s32 rand_int(s32, s32);
    extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void vec_rotate_axis(void *, void *, void *, f32);
    extern f32 rand_range(f32, f32);
    extern f32 angle_add(f32, f32);
    extern struct Particle *particle_spawn_fire_streak(void *, void *);
    extern void quaternion_from_axis_angle(void *, void *, f32);
    extern void quat_rotate_vec(void *, void *, void *);
    vu0_v4 pos;
    vu0_v4 offset;
    vu0_v4 step;
    vu0_v4 point;
    vu0_v4 spin_quat;
    vu0_v4 spray_dir;
    vu0_v4 axis;
    vu0_v4 streak_velocity;
    f32 spread, size, angle;
    s32 i = 0, j = 0, roll;
    struct Particle *streak;
    u8 *flame_a, *flame_b;

    pos = ((RiftFireSparklesVars *)moby->pvar)->pos;
    vec_scale(&offset, &moby->matrix[1], -0.15f);
    vec_add_ba(&pos, &pos, &offset);
    vec_scale(&step, &moby->matrix[2], 0.3f);
    vec_add_ab(&pos, &pos, &step);
    vec_scale(&step, &moby->matrix[2], -0.033333335f);
    if (rift_fire_large_effects) {
        size = 0.4f;
        spread = 0.3f;
    } else {
        size = 0.175f;
        spread = 0.1f;
    }
    for (i = 0; i < 12; i++) {
        point.x = pos.x + rand_range_signed(0.0f, spread);
        point.y = pos.y + rand_range_signed(0.0f, spread);
        point.z = pos.z + rand_range_signed(0.0f, spread);
        roll = rand_below(255);
        flame_a = particle_spawn_flame(&point, zero_vector, (rand_int(7, 12) * 5 + 2) / 6, 0x808080, roll,
                                  127, 127, size * 210000.0f, size * 210000.0f, 0.0f, 1);
        if (flame_a) flame_a[2] = particle_type_textures.b[1];
        flame_b = particle_spawn_flame(&pos, zero_vector, (rand_int(7, 12) * 5 + 2) / 6, 0x203080, roll,
                                   16, 16, 472500.0f, 472500.0f, 0.0f, 1);
        if (flame_b) flame_b[2] = particle_type_textures.a[0];
        vec_add_ab(&pos, &pos, &step);
    }
    point = pos;
    *(vu0_q *)&axis = 0;
    axis.x = 0.3f;
    axis.y = -1.0f;
    axis.w = 1.0f;
    vec_rotate_axis(&axis, hero_fire_dir, hero_fire_dir + 1, 0.34906584f);
    spray_dir = axis;
    angle = 0.0f;
    for (j = 0; j < 25; j++) {
        angle = angle_add(angle, rand_range(0.0f, 0.62831855f));
        vec_scale(&streak_velocity, &spray_dir, rand_range(0.120000005f, 0.36f));
        streak = particle_spawn_fire_streak(&point, &streak_velocity);
        if (streak) {
            HoloPulseBeamDrawData *p = &streak->data.fire_streak.velocity;
            vec_scale(&streak_velocity, &spray_dir, 0.75f);
            vec_add_ab(&streak->position, &point, &streak_velocity);
            streak->data.fire_streak.tail = point;
            p->unk_0C = 2.0f;
            streak->position.w = 0.05f;
            streak->data.fire_streak.tail.w = 0.5f;
            streak->color = 0x507F7F7F;
            *(u32 *)&streak->size = 0x507F7FFF;
        }
        if (fabs_asm(angle) > 0.00001f) {
            quaternion_from_axis_angle(&spin_quat, hero_fire_dir, angle);
            quat_rotate_vec(&spray_dir, &axis, &spin_quat);
        }
    }
}
/* localdecomp:end func_L01_00373F78 */
