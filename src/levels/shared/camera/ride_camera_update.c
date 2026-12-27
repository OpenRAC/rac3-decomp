#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_001e0058.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/variants/levels/shared/camera/ride_camera_update.h"
#include "pvars/shared_camera.h"
#include "structs/moby.h"
#include "structs/shared_camera_records.h"
#include "vu0.h"
#include "structs/shared_effects_records.h"
#include "structs/tyhrranosis_records.h"
#include "structs/veldin_records.h"
#include "structs/globals_gameplay.h"
#include "structs/camera_types.h"
#include "structs/cuboid.h"
#include "structs/vehicles_types.h"

typedef struct {
    u8 unk_00[0x3C4];
    s16 texture_a;
    s16 texture_b;
    u8 unk_3C8[8];
    u8 kind;
    u8 hero_pushes;
    u8 count;
    u8 unk_3D3;
    f32 floor_z;
    f32 half_width;
    f32 half_height;
    u8 unk_3E0[0xC];
    s32 colour;
} V_3D41E8;
typedef struct {
    u8 unk_00[0x10];
    vu0_q unk_10;
    u8 unk_20[3];
    u8 unk_23;
    u8 unk_24[0xC];
    u8 unk_30;
    u8 unk_31;
    u16 unk_32;
    u16 unk_34;
    u8 unk_36[0x32];
    V_3D41E8 *unk_68;
    u8 unk_6C[0x10];
    u16 unk_7C;
    u8 unk_7E[0x42];
    u8 unk_C0[1];
} FlutterPiecesMoby;
typedef struct {
    u8 pad0[0x40];
    u8 mtx[0x15];
    u8 alpha;
    u8 pad56[0x60 - 0x56];
} Elem_003D4478;
typedef struct {
    Elem_003D4478 elem[10];
    u8 pad[0x3C4 - 0x3C0];
    s16 unk_3C4;
    s16 unk_3C6;
    u8 pad3C8[0x3D0 - 0x3C8];
    u8 mode;
    u8 pad3D1;
    u8 count;
    u8 pad3D3[0x3D8 - 0x3D3];
    f32 w;
    f32 h;
    u8 pad3E0[0x3EC - 0x3E0];
    u32 color;
} FlutterPiecesVars;
typedef struct {
    f32 v[4][4];
    u32 color[4];
    f32 uv[8];
    u8 pad[0x20];
} Quad_003D4478;
struct M_3D6FB0;
typedef struct {
    /* 0x00 */ struct M_3D6FB0 *arr[15];
    /* 0x3C */ s16 unk_3C;
    /* 0x3E */ u8 unk_3E[2];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ u8 unk_48;
    /* 0x49 */ u8 unk_49;
    /* 0x4A */ u8 unk_4A;
    /* 0x4B */ u8 unk_4B;
} V_3D6FB0;
typedef struct M_3D6FB0 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_q pos;
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ s16 unk_32;
    /* 0x34 */ u8 unk_34[0x34];
    /* 0x68 */ V_3D6FB0 *unk_68;
} M_3D6FB0;

/* localdecomp:start func_L01_003D0D48 */
#include "vu0.h"
#include "structs/hero.h"
typedef struct {
    /* 0x000 */ u8 pad0[0x50];
    /* 0x050 */ s32 camera_on;
    /* 0x054 */ f32 path_radius;
    /* 0x058 */ f32 blend;
    /* 0x05C */ u8 pad5C[0x140-0x5C];
    /* 0x140 */ vu0_v4 target;
    /* 0x150 */ vu0_v4 pad150;
    /* 0x160 */ vu0_v4 start_offset;
    /* 0x170 */ vu0_v4 start_angles;
} RideCameraVars;
extern RideCameraUpdateCamera *D_L01_001E2A90[];
extern vu0_v4 camera_transform_003D0D48[2];
extern struct Hero hero;
extern u8 hero_position[];
extern f32 ride_camera_fast_height,ride_camera_fast_distance,ride_camera_fast_pitch,ride_camera_behind_shift_scale,ride_camera_ahead_shift_scale,ride_camera_right_shift_scale,ride_camera_left_shift_scale,ride_camera_fast_speed,ride_camera_slow_speed,ride_camera_slow_height,ride_camera_slow_distance,ride_camera_slow_pitch,ride_camera_blend_rate;
__asm__(".extern D_L01_001DF288, 4");
__asm__(".extern D_L01_001DF28C, 4");
__asm__(".extern D_L01_001DF290, 4");
__asm__(".extern D_L01_001DF294, 4");
__asm__(".extern D_L01_001DF298, 4");
__asm__(".extern D_L01_001DF29C, 4");
__asm__(".extern D_L01_001DF2A0, 4");
__asm__(".extern D_L01_001DF2A4, 4");
__asm__(".extern D_L01_001DF2A8, 4");
__asm__(".extern D_L01_001DF2AC, 4");
__asm__(".extern D_L01_001DF2B0, 4");
__asm__(".extern D_L01_001DF2B4, 4");
__asm__(".extern D_L01_001DF2B8, 4");
/* Runs the scripted camera for the ride. When `enabled` changes it takes over from (or hands
   back) the player's camera; otherwise it places the camera behind and above the hero, choosing
   distance, height and pitch by the hero's speed and easing in from the starting view. */
void ride_camera_update(struct Moby *moby,RideCameraVars *vars,s32 enabled) {
    extern void camera_scripted_set(s32,void *,void *,s32,s32,s32);
    extern void camera_end_current(s32,s32);
    extern void ride_block_look(void *);
    extern f32 vec_length(void *);
    extern void vec_set_length(void *,void *,f32);
    extern f32 vec3_dot(void *,void *);
    extern void vec_scale(void *,void *,f32);
    extern void vec3_lerp(void *,void *,void *,f32);
    extern f32 angle_sub(f32,f32);
    extern f32 angle_add(f32,f32);
    extern void camera_scripted_set_position(s32,void *);
    extern void camera_scripted_set_angles(s32,void *);
    vu0_v4 to_target,forward,right,up,position,rotation;
    f32 back_distance,pitch,blend,height,reach_fraction,angle_step;
    if(vars->camera_on && D_L01_001E2A90[0]->mode!=5) vars->camera_on=0;
    if(vars->camera_on!=enabled) {
        if(enabled) {
            camera_scripted_set(0,&camera_transform_003D0D48[0],&camera_transform_003D0D48[1],1,0,0);
            vec_sub_ab(&vars->start_offset,&camera_transform_003D0D48[0],hero_position);
            vars->start_angles= camera_transform_003D0D48[1];
            vars->blend=0;
            ride_block_look(moby);
        } else camera_end_current(0,1);
        vars->camera_on=enabled;
        return;
    }
    if(hero.ground_clearance<ride_camera_slow_speed && !hero.ground_moby) {
        blend=0;
        pitch=ride_camera_slow_pitch*0.01745329238474369f;
        back_distance=ride_camera_slow_distance;
        height=ride_camera_slow_height;
    } else if(hero.ground_clearance<ride_camera_fast_speed && !hero.ground_moby) {
        blend=(hero.ground_clearance-ride_camera_slow_speed)/(ride_camera_fast_speed-ride_camera_slow_speed);
        pitch=(ride_camera_slow_pitch+(ride_camera_fast_pitch-ride_camera_slow_pitch)*blend)*0.01745329238474369f;
        back_distance=ride_camera_slow_distance+(ride_camera_fast_distance-ride_camera_slow_distance)*blend;
        height=ride_camera_slow_height+(ride_camera_fast_height-ride_camera_slow_height)*blend;
    } else {
        if(vars->blend<1.0f) {
            f32 x,step;
            ride_block_look(moby);
            x=ride_camera_blend_rate;
            step=(1.0f-vars->blend)*((x*0.6743000149726868f+x*0.436599999666214f*x)-x*0.10989999771118164f*x*x);
            if(step<0.002f) step=0.002f;
            vars->blend+=step;
            if(vars->blend>1.0f) vars->blend=1.0f;
            pitch=ride_camera_fast_pitch*0.01745329238474369f;
            blend=vars->blend;
            back_distance=ride_camera_fast_distance;
            height=ride_camera_fast_height;
        } else {
            ride_block_look(moby);
            blend=1.0f;
            pitch=ride_camera_fast_pitch*0.01745329238474369f;
            back_distance=ride_camera_fast_distance;
            height=ride_camera_fast_height;
        }
    }
    vec_sub_ba(&to_target,&vars->target,hero_position);
    { f32 target_distance=vec_length(&to_target);
    vec_set_length(&to_target,&to_target,1.0f);
    reach_fraction=target_distance/vars->path_radius*blend; }
    { f32 forward_amount=vec3_dot(&to_target,moby->matrix)*reach_fraction;
    if(forward_amount<0.0f) vec_scale(&forward,moby->matrix,back_distance+forward_amount*ride_camera_behind_shift_scale);
    else vec_scale(&forward,moby->matrix,back_distance+forward_amount*ride_camera_ahead_shift_scale); }
    { f32 right_amount=vec3_dot(&to_target,&moby->matrix[1])*reach_fraction;
    if(right_amount>=0.0f) vec_scale(&right,&moby->matrix[1],right_amount*ride_camera_right_shift_scale);
    else vec_scale(&right,&moby->matrix[1],right_amount*ride_camera_left_shift_scale); }
    vec_scale(&up,&moby->matrix[2],height);
    vec_add_ba(&position,&forward,&right);
    vec_add_ab(&position,&position,&up);
    if(vars->blend<1.0f) vec3_lerp(&position,&vars->start_offset,&position,vars->blend);
    vec_add_ab(&position,&position,hero_position);
    qzero(&rotation);
    rotation.y=pitch;
    rotation.z=moby->rotation.z;
    if(vars->blend<1.0f) {
        angle_step=angle_sub(rotation.x,vars->start_angles.x);
        rotation.x=angle_add(vars->start_angles.x,angle_step*vars->blend);
        angle_step=angle_sub(rotation.y,vars->start_angles.y);
        rotation.y=angle_add(vars->start_angles.y,angle_step*vars->blend);
        angle_step=angle_sub(rotation.z,vars->start_angles.z);
        rotation.z=angle_add(vars->start_angles.z,angle_step*vars->blend);
    }
    camera_scripted_set_position(0,&position);
    camera_scripted_set_angles(0,&rotation);
}
/* localdecomp:end func_L01_003D0D48 */

/* localdecomp:start func_L01_003D1210 */
#include "vu0.h"
__asm__(".extern D_L01_001E0058, 4");
extern f32 ride_soft_radius_fraction;
__asm__(".extern D_L01_001DF268, 4");
extern s32 moby_group_total;
extern u16 *moby_groups[];
extern u8 *moby_array_003D1210;
extern s32 frame_counter;
typedef struct {
    /* 0x000 */ u8 pad0[0x2C];
    /* 0x02C */ s32 group;
    /* 0x030 */ f32 progress;
    /* 0x034 */ u8 pad34[12];
    /* 0x040 */ s32 filter;
    /* 0x044 */ u8 pad44[16];
    /* 0x054 */ f32 radius;
    /* 0x058 */ u8 pad58[0x64];
    /* 0x0BC */ s32 retarget_frames[30];
    /* 0x134 */ f32 last_radius;
    /* 0x138 */ u8 pad138[8];
    /* 0x140 */ vu0_v4 path_point;
    /* 0x150 */ vu0_v4 last_path_point;
} RideGroupVars;
/* Keeps the hero within the path's radius of the current path point, horizontally, and carries
   him along as that point moves. Then, if the ride has a moby group, steers each member toward a
   spot ahead of the hero (closer to the path point as progress rises), each on its own random
   retarget timer. */
void ride_hero_and_group_update(struct Moby *moby, RideGroupVars *vars) {
    extern f32 vec_length(void *);
    extern void vec_set_length(vu0_v4 *, vu0_v4 *, f32);
    extern void vec_scale(f32 *, f32 *, f32);
    extern void vec3_lerp(void *, void *, void *, f32);
    extern void *class_vtable_get(s32, s32, s32);
    extern s32 rand_int(s32, s32);
    extern f32 rand_range(f32, f32);
    extern f32 rand_angle(void);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern f32 dist2_xy(void *, void *);
    vu0_v4 offset, correction, forward, goal, member_pos, member_goal, jitter;
    f32 scatter;
    f32 angle;
    GroupMemberMoveMethods *table;
    GroupMemberFilterMethods *filter;
    u16 *member;
    struct Moby *member_moby;
    s32 index;
    s32 group;
    vec_sub_ab(&offset, hero_position, &vars->path_point);
    offset.z = 0;
    {
        f32 dist = vec_length(&offset);
        f32 radius = vars->radius;
        if (dist > radius) {
            dist -= radius;
            vec_set_length(&correction, &offset, dist);
            vec_sub_ab(hero_position + 0x80, hero_position + 0x80, &correction);
        } else if (dist > radius * ride_soft_radius_fraction) {
            f32 falloff;
            dist -= radius * ride_soft_radius_fraction;
            falloff = dist / (radius * (1.0f - ride_soft_radius_fraction));
            dist = dist * falloff * falloff;
            vec_set_length(&correction, &offset, dist);
            vec_sub_ab(hero_position + 0x80, hero_position + 0x80, &correction);
        }
    }
    vec_sub_ba(&offset, &vars->path_point, &vars->last_path_point);
    offset.z = 0;
    vec_add_ab(hero_position + 0x80, hero_position + 0x80, &offset);
    {
        f32 radius = vars->radius;
        f32 ratio = radius / radius;
        vars->last_radius = radius;
        vars->last_path_point = vars->path_point;
        vec_sub_ba(&offset, &vars->path_point, hero_position);
        vec_scale((f32 *)&offset, (f32 *)&offset, 1.0f - ratio);
    }
    vec_sub_ab(hero_position + 0x80, hero_position + 0x80, &offset);
    if (vars->group == -1) return;
    table = class_vtable_get(0x1B78, 0, 16);
    vec_scale((f32 *)&forward, &moby->matrix[0].x, 4.0f);
    vec_add_ba(&forward, &forward, hero_position);
    {
        f32 blend = vars->progress;
        if (blend < 0.45f) {
            goal = forward;
        } else if (blend < 0.95f) {
            vec3_lerp(&goal, &forward, &vars->path_point, (blend - 0.45f) * 2.0f);
        } else {
            goal = vars->path_point;
        }
    }
    member = moby_groups[vars->group];
    index = 0;
    while ((u8)(group = vars->group) != 0xFF && group <= moby_group_total && member != 0 && ((s16)member[-1] >= 0 || member == moby_groups[group])) {
    member_moby = moby_array_003D1210 + ((*member & 0x7FFF) << 8);
    if (member_moby == 0) return;
    if (member_moby->state == 0xFE) {
        index++;
        goto next;
    }
    if (member_moby->state == 0xFD) {
        index++;
        goto next;
    }
    if (vars->filter != -1) {
        filter = class_vtable_get(member_moby->oclass, 1, 0x1C);
        if (filter == 0 || filter->test(member_moby) != 0) goto next;
    }
    if (vars->retarget_frames[index] == 0) {
        member_goal = goal;
        vars->retarget_frames[index] = frame_counter + rand_int(12, 25);
    } else if (vars->progress > 0.99f) {
        member_goal = goal;
    } else if (vars->retarget_frames[index] < frame_counter) {
        table->get(member_moby, &member_pos);
        if (vars->progress > 0.95f)
            scatter = 1.0f - (vars->progress - 0.95f) / 0.05f;
        else
            scatter = 1.0f;
        vec_sub_ab(&jitter, &goal, &member_pos);
        vec_scale((f32 *)&jitter, (f32 *)&jitter, 1.0f + rand_range(-0.2f, 0.3f) * scatter);
        vec_add_ab(&member_goal, &member_pos, &jitter);
        scatter *= rand_range(0.25f, 2.0f);
        angle = rand_angle();
        jitter.x = fast_cos(angle) * scatter;
        jitter.y = fast_sin(angle) * scatter;
        jitter.z = 0.0f;
        vec_add_ab(&member_goal, &member_goal, &jitter);
        member_goal.z = goal.z;
        vars->retarget_frames[index] = frame_counter + rand_int(37, 100);
    } else if (vars->retarget_frames[index] - 80 < frame_counter && dist2_xy(&member_pos, &goal) > 64.0f) {
        table->get(member_moby, &member_pos);
        if (vars->progress > 0.95f)
            scatter = 1.0f - (vars->progress - 0.95f) / 0.05f;
        else
            scatter = 1.0f;
        vec_sub_ab(&jitter, &goal, &member_pos);
        vec_scale((f32 *)&jitter, (f32 *)&jitter, 1.0f + rand_range(0.1f, 0.4f) * scatter);
        vec_add_ab(&member_goal, &member_pos, &jitter);
        scatter *= rand_range(0.5f, 2.5f);
        angle = rand_angle();
        jitter.x = fast_cos(angle) * scatter;
        jitter.y = fast_sin(angle) * scatter;
        jitter.z = 0.0f;
        vec_add_ab(&member_goal, &member_goal, &jitter);
        member_goal.z = goal.z;
        vars->retarget_frames[index] = frame_counter + rand_int(67, 133);
    } else {
    skip:
        index++;
        goto next;
    }
    table->set(member_moby, &member_goal);
    index++;
next:
    member++;
    }
}
/* localdecomp:end func_L01_003D1210 */

/* localdecomp:start func_L01_003D1848 */
f32 segment_closest_point(s32, s32, s32, void *);
extern s32 level_cuboids_l01;

/*
 * Projects the hero's position onto the segment between the ride's two cuboids: stores the closest
 * point, the fraction of the way along and the radius there (between +0x8 and +0xC).
 */
void ride_update_progress(s32 unused, struct RideUpdateProgressRecord *vars) {
    f32 progress;
    f32 start_radius;

    progress = segment_closest_point((void *)vars + 0x140, level_cuboids_l01 + ((vars->unk_00) << 7) + 0x30, level_cuboids_l01 + ((vars->unk_04) << 7) + 0x30, hero_position);
    start_radius = vars->start_radius;
    vars->progress = progress;
    vars->unk_54 = (f32) (start_radius + (((vars->unk_0C) - start_radius) * progress));
}
/* localdecomp:end func_L01_003D1848 */

/* localdecomp:start func_L01_003D18C0 */
extern void ride_particles_update_003D18C0(void);
extern void ride_particles_draw(struct Moby *);
extern void draw_callback_add(void *, s32);

/* When the ride has particles (+0x10 is not negative), updates them and queues their draw
   callback. */
void ride_particles_tick(s32 moby, s32 *vars) {
    if (vars[4] >= 0) {
        ride_particles_update_003D18C0();
        draw_callback_add(ride_particles_draw, moby);
    }
}
/* localdecomp:end func_L01_003D18C0 */

/* localdecomp:start func_L01_003D1900 */
__asm__(".extern D_L01_001DF2E0, 4");
__asm__(".extern D_L01_001DF2E4, 4");
__asm__(".extern D_L01_001DF2E8, 4");
__asm__(".extern D_L01_001DF2EC, 4");
__asm__(".extern D_L01_001DF2F0, 4");
__asm__(".extern D_L01_001DF2F4, 4");
typedef struct RideParticle {
    f32 pos[4];
    f32 radius, fade_in, angle, spin, opacity;
    s32 color;
    struct RideParticle *next;
} RideParticle;
extern f32 ride_particle_spin_min;
extern f32 ride_particle_spin_max;
extern f32 ride_particle_radius_min;
extern f32 ride_particle_radius_max;
extern f32 ride_particle_opacity_min;
extern f32 ride_particle_opacity_max;
/* Takes a particle off the free list, gives it the position, a random spin, size and color, and
   inserts it into the live list kept in ascending height order. Returns 0 when none is free. */
u8 *ride_particle_spawn(struct Moby *moby, struct RideParticlesRecord *vars, f32 *pos, f32 opacity) {
    extern f32 rand_angle(void);
    extern f32 rand_range_signed(f32, f32);
    extern f32 rand_range(f32, f32);
    extern s32 colour_lerp(s32, s32, f32);
    RideParticle *particle = vars->node_138;
    if (particle == 0) return 0;
    vars->node_138 = particle->next;
    *(vu0_q *)particle = *(vu0_q *)pos;
    particle->angle = rand_angle();
    particle->spin = rand_range_signed(ride_particle_spin_min * 0.017453292f * 0.020000001f, ride_particle_spin_max * 0.017453292f * 0.020000001f);
    particle->radius = rand_range(ride_particle_radius_min, ride_particle_radius_max);
    particle->opacity = rand_range(ride_particle_opacity_min, ride_particle_opacity_max) * opacity;
    particle->fade_in = 0.0f;
    particle->color = colour_lerp(vars->unk_14, vars->unk_18, rand_range(particle->fade_in, 1.0f));
    if (vars->node_13C) {
        RideParticle *other = vars->node_13C;
        if (particle->pos[2] < other->pos[2]) {
            particle->next = other;
            vars->node_13C = particle;
        } else {
            while (other->next && other->next->pos[2] < particle->pos[2]) other = other->next;
            particle->next = other->next;
            other->next = particle;
        }
    } else {
        vars->node_13C = particle;
        particle->next = 0;
    }
    return (u8 *)particle;
}
/* localdecomp:end func_L01_003D1900 */

/* localdecomp:start func_L01_003D1A50 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 pad[0x14];
    /* 0x14 */ f32 fade_in;
} Particle_003D1A50;
extern s32 ride_particle_batch_count;
extern f32 ride_particle_emit_interval;
__asm__(".extern D_L01_001DF2DC, 4");
__asm__(".extern D_L01_001DF300, 4");
/* Emits a batch of particles in an arc ahead of the moby's yaw around the path point, already
   faded in. Before the end of the path the batch is pushed back and down; then the next emission
   time is set. */
void ride_particles_emit(struct Moby *moby,struct RideParticlesRecord *vars) {
    extern void vec_scale(void *,void *,f32);
    extern f32 rand_range(f32,f32);
    extern f32 angle_add(f32,f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern u8 *ride_particle_spawn(struct Moby *,struct RideParticlesRecord *,f32 *,f32);
    vu0_v4 point,offset;
    f32 radius,angle;
    s32 i;
    Particle_003D1A50 *particle;
    s32 next_frame;
    if(vars->unk_10<0) return;
    if(vars->progress<1.0f) {
        qzero(&offset);
        vec_scale(&offset,moby->matrix,-5.0f);
        offset.z-=5.0f;
    }
    for(i=0;i<ride_particle_batch_count;) {
        radius=rand_range(0.0f,1.0f);
        radius=(1.0f-radius*radius*radius)* vars->unk_54*2.0f+5.0f;
        angle=angle_add(moby->rotation.z,rand_range(-0.9599310756f,0.9599310756f));
        point.x=fast_cos(angle)*radius;
        point.y=fast_sin(angle)*radius;
        point.z=0.0f;
        vec_add_ba(&point,&point,&vars->unk_140);
        point.z+=rand_range(-12.0f,2.0f);
        if(vars->progress<1.0f) vec_add_ab(&point,&point,&offset);
        particle=(Particle_003D1A50 *)ride_particle_spawn(moby,vars,(f32 *)&point,1.0f);
        if(!particle) break;
        i++;
        particle->fade_in=1.0f;
    }
    next_frame=frame_counter+((s32)ride_particle_emit_interval*5+2)/6;
    vars->unk_20=12.0f;
    vars->next_frame=next_frame;
}
/* localdecomp:end func_L01_003D1A50 */

/* localdecomp:start func_L01_003D1C60 */
#include "vu0.h"
__asm__(".extern D_L01_001DF334, 4");
__asm__(".extern D_L01_001DF32C, 4");
__asm__(".extern D_L01_001DF330, 4");
__asm__(".extern D_L01_001DF338, 4");
__asm__(".extern D_L01_001DF33C, 4");
__asm__(".extern D_L01_001DF300, 4");
extern f32 ride_prefill_side_offset;
extern f32 ride_prefill_angle_min;
extern f32 ride_prefill_angle_max;
extern f32 ride_prefill_height_min;
extern f32 ride_prefill_height_max;

typedef struct {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ f32 unk_14;
} RideCameraUpdateParticle;

/*
 * Fills the air at the cuboid named with up to 160 fully faded-in particles, spread around the
 * moby's yaw and offset along its right axis.
 */
void ride_particles_prefill(struct Moby *moby, struct RideParticlesRecord *vars)
{
    extern void vec_scale(f32 *, f32 *, f32);
    extern f32 rand_range(f32, f32);
    extern f32 angle_add(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern u8 *ride_particle_spawn(struct Moby *, struct RideParticlesRecord *, f32 *, f32);
    f32 position[4], centre[4];
    f32 r, radius, angle;
    s32 i;
    RideCameraUpdateParticle *particle;
    if(vars->unk_10<0) return;
    vec_scale(centre,&moby->matrix[1].x,ride_prefill_side_offset);
    vec_add_ab(centre,centre,(void *)((vars->unk_64<<7)+level_cuboids_l01+0x30));
    for(i=0;i<160;i++) {
        r=rand_range(0.05f,1.0f);
        radius=(1.0f-r*r*r)*vars->unk_54*2.0f+5.0f;
        r=rand_range(ride_prefill_angle_min*0.017453292f,ride_prefill_angle_max*0.017453292f);
        angle=angle_add(moby->rotation.z,r);
        position[0]=fast_cos(angle)*radius;
        position[1]=fast_sin(angle)*radius;
        position[2]=0.0f;
        position[2]+=rand_range(ride_prefill_height_min,ride_prefill_height_max);
        vec_add_ab(position,position,centre);
        particle=ride_particle_spawn(moby,vars,position,1.0f);
        if(particle==0) break;
        particle->unk_14=1.0f;
    }
    vars->next_frame=frame_counter+(((s32)ride_particle_emit_interval*5+2)/6);
    vars->unk_20=12.0f;
}
/* localdecomp:end func_L01_003D1C60 */

/* localdecomp:start func_L01_003D1E30 */
#include "vu0.h"
extern struct Hero hero_003D1E30;
extern vu0_v4 camera_transform_003D1E30;
extern f32 ride_particle_fade_in_step, ride_particle_emit_interval_003D1E30, ride_particle_mid_interval, ride_particle_end_interval;
extern f32 ride_particle_mid_progress, ride_particle_end_progress, ride_particle_min_height, ride_particle_spawn_opacity_start, ride_particle_spawn_opacity_end;
__asm__(".extern D_L01_001DF2F8, 4");
__asm__(".extern D_L01_001DF300_003D1E30, 4");
__asm__(".extern D_L01_001DF304, 4");
__asm__(".extern D_L01_001DF308, 4");
__asm__(".extern D_L01_001DF30C, 4");
__asm__(".extern D_L01_001DF310, 4");
__asm__(".extern D_L01_001DF314, 4");
__asm__(".extern D_L01_001DF318, 4");
__asm__(".extern D_L01_001DF31C, 4");
/* Recycles particles that have risen above the camera and spins and fades in the rest. While the
   hero is in state 0xB0 it also spawns one below the camera at intervals that depend on progress
   along the path. */
void ride_particles_update(struct Moby *moby, struct RideParticlesRecord *vars) {
    extern f32 angle_add(f32, f32);
    extern f32 rand_range(f32, f32);
    extern f32 rand_angle(void);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern void vec_scale_003D1E30(void *, void *, f32);
    extern u8 *ride_particle_spawn_003D1E30(struct Moby *, struct RideParticlesRecord *, f32 *, f32);
    vu0_v4 position, forward;
    struct RideParticlesRecord2 *prev = 0;
    struct RideParticlesRecord2 *node = vars->node_13C;
    f32 progress, fraction, opacity, radius, roll;
    s32 delay;
    while (node) {
        if (node->unk_08 > camera_transform_003D1E30.z) {
            if (prev) prev->node = node->node;
            else vars->node_13C = node->node;
            node->node = vars->node_138;
            vars->node_138 = node;
            if (prev) node = prev->node;
            else node = vars->node_13C;
        } else {
            node->angle = angle_add(node->angle, node->angle2);
            if (node->unk_14 < 1.0f) {
                node->unk_14 += ride_particle_fade_in_step;
                if (node->unk_14 > 1.0f) node->unk_14 = 1.0f;
            }
            prev = node;
            node = node->node;
        }
    }
    if (hero_003D1E30.state != 0xB0) return;
    if (frame_counter < vars->next_frame) return;
    progress = vars->progress;
    if (progress > ride_particle_end_progress) return;
    if (progress < ride_particle_mid_progress) {
        fraction = progress / ride_particle_mid_progress;
        delay = ((s32)(ride_particle_emit_interval_003D1E30 + (ride_particle_mid_interval - ride_particle_emit_interval_003D1E30) * fraction) * 5 + 2) / 6;
    } else {
        fraction = (progress - ride_particle_mid_progress) / (ride_particle_end_progress - ride_particle_mid_progress);
        delay = ((s32)(ride_particle_mid_interval + (ride_particle_end_interval - ride_particle_mid_interval) * fraction) * 5 + 2) / 6;
    }
    opacity = ride_particle_spawn_opacity_start + (ride_particle_spawn_opacity_end - ride_particle_spawn_opacity_start) * fraction;
    vars->next_frame = frame_counter + delay;
    if (vars->unk_20 < 40.0f) {
        vars->unk_20 += 0.5f;
        if (vars->unk_20 > 40.0f) vars->unk_20 = 40.0f;
    }
    roll = rand_range(0.0f, 1.0f);
    radius = (1.0f - roll*roll*roll)*10.0f + 5.0f;
    position.x = fast_cos(rand_angle()) * radius;
    position.y = fast_sin(rand_angle()) * radius;
    position.z = 0.0f;
    vec_add_ba(&position, &position, &camera_transform_003D1E30);
    position.z -= rand_range(vars->unk_20, vars->unk_20 + 8.0f);
    vec_scale_003D1E30(&forward, moby->matrix, 8.0f);
    vec_add_ab(&position, &forward, &position);
    if (((Cuboid *)level_cuboids_l01)[vars->unk_04].position.z + ride_particle_min_height < position.z)
        ride_particle_spawn_003D1E30(moby, vars, (f32 *)&position, opacity);
}
/* localdecomp:end func_L01_003D1E30 */

/* localdecomp:start func_L01_003D2158 */
extern s32 D_0016C580[];
extern u8 D_L01_0023ACC0[];
extern u8 D_L01_001D98B0[] __attribute__((section(".sdata")));
extern u8 D_L01_001D98C0[] __attribute__((section(".sdata")));
extern u8 D_L01_001D98D0[] __attribute__((section(".sdata")));
extern u8 D_L01_001D98E0[] __attribute__((section(".sdata")));
extern u8 D_L01_001D98F0[] __attribute__((section(".sdata")));
extern u8 D_L01_001D9900[] __attribute__((section(".sdata")));
extern u8 D_L01_001D9910[] __attribute__((section(".sdata")));
extern f32 D_L01_001D9920;


__asm__(".extern D_L01_001D9920, 16");
/*
 * Puts the moby in D_0016C580 at the position and angles of the cuboid named; when +0x60 is set,
 * also hooks a layer on one of its joints and turns it -80 degrees. Then passes the moby and a set
 * of tables to `front_moby_wobble_init`.
 */
void ride_held_moby_place(s32 unused, struct RideHeldMobyPlaceVars *vars) {
    extern void mat3_from_euler_vu0(void *, void *);
    extern void fill_words(s32, s32, s32);
    extern void joint_layer_hook(void *, s32, s32);
    extern void quat_from_axis_rotation(void *, s32, f32);
    extern void front_moby_wobble_init(void *, void *, void *, void *, void *, void *, void *, void *, void *, void *, void *);
    Cuboid *cuboid = (u8 *)level_cuboids_l01 + (vars->unk_64 << 7);
    ((ShipSetPoseTyhrranosisData *)D_0016C580[0])->unk_10 = *(vu0_q *)&cuboid->position;
    ((ShipSetPoseTyhrranosisData *)D_0016C580[0])->unk_F0 = *(vu0_q *)&cuboid->angles;
    mat3_from_euler_vu0((u8 *)D_0016C580[0] + 0xC0, (u8 *)D_0016C580[0] + 0xF0);
    if (vars->unk_60) {
        fill_words((s32)((u8 *)vars + 0x70), 0, 0x40);
        joint_layer_hook((void *)D_0016C580[0], 0, (s32)((u8 *)vars + 0x70));
        quat_from_axis_rotation((u8 *)vars + 0x80, 1, -1.3962634f);
    }
    D_L01_001D9920 = ((struct ShipSetPoseTyhrranosisRecord *)D_0016C580[0])->unk_10.z;
    front_moby_wobble_init((void *)D_0016C580[0], D_L01_0023ACC0, 0, 0,
                 D_L01_001D98E0, D_L01_001D98F0, D_L01_001D98B0, D_L01_001D9910,
                 D_L01_001D9900, D_L01_001D98C0, D_L01_001D98D0);
}
/* localdecomp:end func_L01_003D2158 */

/* localdecomp:start func_L01_003D2278 */
extern void moby_remove_joint_layer(s32, void *);

/*
 * When +0x60 is set, calls `moby_remove_joint_layer` on the moby in D_0016C580 with the joint
 * layer (probably unhooking it).
 */
void ride_held_moby_layer_remove(s32 unused, struct RideHeldMobyPlaceVars *vars) {
    if (vars->unk_60) {
        moby_remove_joint_layer(D_0016C580[0], (u8 *)vars + 112);
    }
}
/* localdecomp:end func_L01_003D2278 */

/* localdecomp:start func_L01_003D22A8 */
extern s32 ride_look_block_frames;
__asm__(".extern D_L01_001DF320, 4");
extern s32 no_look_timer[];
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
/* Sets the no-look timer (a frame count rescaled by 5/6) and calls message_slot_show on slot 0
   with text 0, probably to keep that slot clear. */
void ride_block_look(void *unused) {
    no_look_timer[0] = (ride_look_block_frames * 5 + 2) / 6;
    message_slot_show(0, 5, 0, 1, 0, 0, 0);
}
/* localdecomp:end func_L01_003D22A8 */


/* localdecomp:start func_L01_003D2300 */
typedef struct Node_003D2300 {
    f32 x, y, z, padC;
    f32 radius;
    f32 alpha;
    f32 angle;
    f32 pad1C;
    f32 scale;
    u32 color;
    struct Node_003D2300 *next;
} Node_003D2300;
typedef struct {
    /* 0x000 */ u8 pad[0x10];
    /* 0x010 */ u8 *texture;
    /* 0x014 */ u8 pad14[0x128];
    /* 0x13C */ Node_003D2300 *head;
} RideParticleDrawVars;
extern f32 D_L01_001DF2FC_003D2300;
__asm__(".extern D_L01_001DF2FC_003D2300, 4");
extern f32 D_L01_001DF340_003D2300[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DF340_003D2300, 4");
extern f32 D_L01_001DF360_003D2300[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DF360_003D2300, 4");
extern f32 D_L01_001DF344_003D2300[] __attribute__((section(".sdata")));
extern f32 D_L01_001DF364_003D2300[] __attribute__((section(".sdata")));
extern f32 ride_particle_quad_positions[] __attribute__((section(".sdata")));
extern f32 D_L01_001E2304[] __attribute__((section(".sdata")));
extern f32 D_L01_001E2308[] __attribute__((section(".sdata")));
extern u32 ride_particle_quad_colors[] __attribute__((section(".sdata")));
extern f32 ride_particle_quad_uvs[] __attribute__((section(".sdata")));
extern f32 D_L01_001E2344[] __attribute__((section(".sdata")));
extern f32 camera_transform[];
/* Draws each node of the list as a quad: radius-scaled cos/sin axes at the node's angle and a
   quarter turn later, its alpha faded out when `camera_transform`[2] (the camera's z) is less than
   D_L01_001DF2FC_003D2300 u above the node. */
void ride_particles_draw(struct Moby *moby) {
    extern void packet_set_gs_register(long, unsigned long);
    extern long fx_tex0(void *);
    extern void fx_strip_vu1_setup(void);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern f32 angle_add(f32, f32);
    extern void fx_strip(s32, void *, void *, void *, s32);
    RideParticleDrawVars *vars = moby->pvar;
    Node_003D2300 *node;
    f32 axis_a[4], axis_b[4];
    f32 height_below_camera, fade, angle;
    u32 color;
    s32 i;
    packet_set_gs_register(8, 0);
    packet_set_gs_register(20, 0xFF9000000260UL);
    packet_set_gs_register(71, 0x513F1);
    packet_set_gs_register(6, fx_tex0(vars->texture + 0x64));
    packet_set_gs_register(66, 0x8000000044UL);
    fx_strip_vu1_setup();
    for (i = 0; i < 4; i++) {
        ride_particle_quad_uvs[i * 2] = D_L01_001DF340_003D2300[i * 2];
        D_L01_001E2344[i * 2] = D_L01_001DF344_003D2300[i * 2];
    }
    for (node = vars->head; node != 0; node = node->next) {
        height_below_camera = camera_transform[2] - node->z;
        if (height_below_camera < D_L01_001DF2FC_003D2300) {
            fade = height_below_camera / D_L01_001DF2FC_003D2300;
            if (fade < 0.01f) continue;
        } else {
            fade = 1.0f;
        }
        color = node->color + ((s32)(node->scale * node->alpha * fade * 127.0f) << 24);
        axis_a[0] = fast_cos(node->angle) * node->radius;
        axis_a[1] = fast_sin(node->angle) * node->radius;
        axis_a[2] = 0.0f;
        angle = angle_add(node->angle, 1.5707964f);
        axis_b[0] = fast_cos(angle) * node->radius;
        axis_b[1] = fast_sin(angle) * node->radius;
        axis_b[2] = 0.0f;
        for (i = 0; i < 4; i++) {
            ride_particle_quad_colors[i] = color;
            ride_particle_quad_positions[i * 3] = node->x + axis_a[0] * D_L01_001DF360_003D2300[i * 2] + axis_b[0] * D_L01_001DF364_003D2300[i * 2];
            D_L01_001E2304[i * 3] = node->y + axis_a[1] * D_L01_001DF360_003D2300[i * 2] + axis_b[1] * D_L01_001DF364_003D2300[i * 2];
            D_L01_001E2308[i * 3] = node->z;
        }
        fx_strip(4, ride_particle_quad_positions, ride_particle_quad_colors, ride_particle_quad_uvs, 1);
    }
    packet_set_gs_register(71, 0x5360B);
}
/* localdecomp:end func_L01_003D2300 */

/* localdecomp:start func_L01_003D25D8 */
#include "vu0.h"
#include "structs/hero.h"
extern f32 ride_stray_forward_min;
__asm__(".extern D_L01_001DF380, 4");
extern f32 ride_stray_forward_max;
__asm__(".extern D_L01_001DF384, 4");
extern f32 ride_stray_side_min;
__asm__(".extern D_L01_001DF388, 4");
extern f32 ride_stray_side_max;
__asm__(".extern D_L01_001DF38C, 4");
extern f32 ride_stray_drop_min;
__asm__(".extern D_L01_001DF390, 4");
extern f32 ride_stray_drop_max;
__asm__(".extern D_L01_001DF394, 4");
extern f32 ride_aimed_shot_distance;
__asm__(".extern D_L01_001DF398, 4");
extern f32 ride_aimed_shot_pitch_limit;
__asm__(".extern D_L01_001DF39C, 4");
extern f32 ride_aimed_spread_min;
__asm__(".extern D_L01_001DF3A0, 4");
extern f32 ride_aimed_spread_max;
__asm__(".extern D_L01_001DF3A4, 4");
extern f32 ride_stray_spread_min;
__asm__(".extern D_L01_001DF3A8, 4");
extern f32 ride_stray_spread_max;
__asm__(".extern D_L01_001DF3AC, 4");
extern f32 ride_shot_yaw_spread_min;
__asm__(".extern D_L01_001DF3B0, 4");
extern f32 ride_shot_yaw_spread_max;
__asm__(".extern D_L01_001DF3B4, 4");

/* Fires one shot from the moby through the shot class's spawn method. Aimed at the hero it goes
   toward a cuboid-relative point with spread; aimed elsewhere (or at nothing) it starts ahead of
   the moby with a random offset. Shots that would start below the floor are dropped or raised to
   it. */
void ride_fire_shot(struct Moby *moby,struct RideFireShotVars *vars,void *target)
{
    extern f32 vec_length_xy(void *);
    extern f32 fast_atan2(f32,f32);
    extern f32 angle_between(f32,f32);
    extern f32 angle_add(f32,f32);
    extern void mat3_from_euler_vu0(void *,void *);
    extern void vec_set_length(void *,void *,f32);
    extern void vec_scale(f32 *,f32 *,f32);
    extern f32 rand_range(f32,f32);
    extern f32 rand_range_signed(f32,f32);
    extern void *class_vtable_get(s32,s32,s32);
    vu0_v4 position,rot,velocity,matrix[3],delta,angles,ratchet;
    f32 floor_z,off_angle,pitch,spread,limit;
    floor_z=((Cuboid *)level_cuboids_l01)[vars->level_cuboids_l_index].position.z+vars->unk_3C;
    if(target==hero.body_moby && vars->unk_5C!=-1) {
        vec_sub_ba(&delta,(void *)((vars->unk_5C<<7)+level_cuboids_l01+0x30),&hero.pos);
        pitch=fast_atan2(vec_length_xy(&delta),delta.z);
        off_angle=angle_between(camera_transform[5],-pitch);
        if(ride_aimed_shot_pitch_limit*0.017453292f<off_angle) {
            qzero(&angles);
            angles.y=angle_add(camera_transform[5],ride_aimed_shot_pitch_limit);
            angles.z=fast_atan2(delta.x,delta.y);
            mat3_from_euler_vu0(matrix,&angles);
            *(vu0_q *)&delta=*(vu0_q *)matrix;
        }
        vec_set_length(&delta,&delta,ride_aimed_shot_distance);
        vec_add_ba(&position,&delta,&hero.pos);
        spread=rand_range(ride_aimed_spread_min*0.017453292f,ride_aimed_spread_max*0.017453292f);
        limit=ride_aimed_shot_pitch_limit*0.017453292f;
        if(limit*0.3f<off_angle) spread*= (off_angle-limit*0.3f)/(limit*0.7f);
    } else {
        vec_scale((f32 *)&position,&moby->matrix[0].x,rand_range(ride_stray_forward_min,ride_stray_forward_max));
        pitch=rand_range_signed(ride_stray_side_min,ride_stray_side_max);
        if(target==hero.body_moby) pitch*=0.25f;
        vec_scale((f32 *)&delta,&moby->matrix[1].x,pitch);
        __asm__("lqc2 $vf1, %0\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf2, $vf2, $vf1\n\tlqc2 $vf1, %3\n\tsqc2 $vf1, %1\n\tsqc2 $vf2, %0\n\tlqc2 $vf1, %0\n\tlqc2 $vf2, %1\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
            : "+m"(position), "=m"(ratchet) : "m"(delta), "m"(hero.pos) : "vf1","vf2");
        if(target && target!=hero.body_moby)
            position.z-=rand_range(ride_stray_drop_min,ride_stray_drop_max)*0.5f;
        else position.z-=rand_range(ride_stray_drop_min,ride_stray_drop_max);
        if(target==hero.body_moby)
            spread=rand_range(ride_aimed_spread_min*0.017453292f,ride_aimed_spread_max*0.017453292f);
        else spread=rand_range(ride_stray_spread_min*0.017453292f,ride_stray_spread_max*0.017453292f);
    }
    if(position.z<floor_z) {
        if(hero.pos.z-floor_z<64.0f) return;
        if(target==hero.body_moby && ride_aimed_shot_distance*0.3f<floor_z-position.z) return;
        position.z=floor_z;
    }
    qzero(&rot);
    rot.y=spread;
    if(target)
        rot.z=angle_add(moby->rotation.z,rand_range(ride_shot_yaw_spread_min*0.017453292f,ride_shot_yaw_spread_max*0.017453292f));
    else
        rot.z=angle_add(moby->rotation.z,(rand_range(ride_shot_yaw_spread_min*0.017453292f,ride_shot_yaw_spread_max*0.017453292f)+3.1415927f)*0.5f);
    mat3_from_euler_vu0(matrix,&rot);
    vec_scale((f32 *)&velocity,(f32 *)matrix,0.36f);
    (*(s32 (**)(void *,void *,void *,void *,f32))class_vtable_get(7556,0,4))(moby,target,&position,&velocity,(f32)vars->shot_damage);
}
/* localdecomp:end func_L01_003D25D8 */

/* localdecomp:start func_L01_003D2A18 */
extern s32 hero_moby __attribute__((section(".data")));
typedef struct {
    u8 pad0[0x30];
    f32 progress;         /* 0x30 */
    u8 pad1[4];           /* 0x34 */
    s32 shot_timer;       /* 0x38 */
    u8 pad2[0xB4];        /* 0x3C */
    f32 key_progress[4];  /* 0xF0 */
    s32 key_intervals[4]; /* 0x100 */
} RideHeroShotVars;

/* While progress lies between the first and last keys (or the timer is still running), fires at
   the hero and sets the delay to the next shot, interpolated from the four progress/interval
   keys. */
void ride_fire_at_hero(void *moby, void *data) {
    RideHeroShotVars *vars = data;
    extern s32 timer_tick(s32 *);
    s32 i;

    if (vars->shot_timer == 0) {
        if (vars->progress < vars->key_progress[0]) return;
        if (vars->key_progress[3] < vars->progress) return;
    } else if (!timer_tick(&vars->shot_timer)) {
        return;
    }
    ride_fire_shot(moby, vars, (void *)hero_moby);
    for (i = 1; i < 4; i++) {
        if (vars->progress < vars->key_progress[i]) {
            f32 key_start = vars->key_progress[i - 1];
            s32 interval_start = vars->key_intervals[i - 1];
            s32 interval_change = vars->key_intervals[i] - interval_start;
            s32 interval = (s32)((f32)interval_change * ((vars->progress - key_start) / (vars->key_progress[i] - key_start))) + interval_start;
            vars->shot_timer = (interval * 5 + 2) / 6;
            break;
        }
    }
}
/* localdecomp:end func_L01_003D2A18 */

/* localdecomp:start func_L01_003D2B50 */
extern u8 *moby_array[] __attribute__((section(".sdata")));
extern u8 *moby_array_003D2B50;

typedef struct {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ s32 linked_index;
} RideThinGroupVars;

__asm__(".extern D_L01_001E0058, 4");
__asm__(".extern D_L01_001E001C_003D2B50, 4");
static inline s32 state_003D2B50(u8 *m) { return m[0x20]; }
/*
 * Counts the group members still alive. When there are more than the number, at progress set by
 * the keys it either fires a shot at the first eligible member or, once late, deals a member's
 * linked moby 9999 damage.
 */
void ride_thin_group(void *moby, struct RideFireShotVars *state)
{
    extern Callbacks *class_vtable_get(s32, s32, s32);
    extern s32 timer_tick(s32 *);
    extern void damage_queue_add_unpushed(u8 *, void *, s32, u8 *, f32);
    extern void ride_fire_shot(struct Moby *, struct RideFireShotVars *, void *);
    struct RideFireShotVars *vars=state;
    u16 *member=moby_groups[vars->moby_group_index];
    s32 alive=0;
    s32 key;
    f32 *thresholds;
    s32 linked_index;
    u8 *linked_moby;
    s32 status;
    struct Moby *member_moby;
    Callbacks *methods;
    for (; (vars->moby_group_index&255)!=255 && vars->moby_group_index<=moby_group_total && member &&
         ((s16)member[-1]>=0 || member==moby_groups[vars->moby_group_index]); member++) {
        member_moby=(struct Moby *)(moby_array[0]+((*member&0x7FFF)<<8));
        if (!member_moby) break;
        status=state_003D2B50((u8 *)member_moby);
        if (status==254) continue;
        if (status==253) continue;
        if (vars->unk_40!=-1) {
            methods=class_vtable_get(member_moby->oclass,1,28);
            if (!methods || methods->test(member_moby)) continue;
        }
        alive++;
    }
    vars->alive=alive;
    if (!alive || alive<=vars->unk_E4) return;
    if (vars->unk_EC!=0 && !timer_tick((s32 *)((u8 *)vars+0xEC)) &&
        (vars->unk_EC>=22 || vars->unk_30<vars->unk_E0)) return;
    thresholds=(f32 *)((u8 *)vars+0xD0);
    key=5-vars->alive;
    if (vars->unk_30<*(f32 *)((s32)thresholds+(key<<2))) {
        vars->unk_EC=5;
        return;
    }
    goto dispatch;
kill_child:
    linked_moby=moby_array_003D2B50+(linked_index<<8);
    damage_queue_add_unpushed(linked_moby,moby,0x10001,linked_moby+0x10,9999.0f);
    return;
dispatch:
    if ((key<4 && *(f32 *)((s32)thresholds+((key+1)<<2))<=vars->unk_30) || 0.95f<vars->unk_30) {
        for (member=moby_groups[vars->moby_group_index]; (vars->moby_group_index&255)!=255 &&
             vars->moby_group_index<=moby_group_total && member &&
             ((s16)member[-1]>=0 || member==moby_groups[vars->moby_group_index]); member++) {
            member_moby=(struct Moby *)(moby_array[0]+((*member&0x7FFF)<<8));
            if (!member_moby) return;
            status=state_003D2B50((u8 *)member_moby);
        if (status==254) continue;
        if (status==253) continue;
            if (vars->unk_40!=-1) {
                methods=class_vtable_get(member_moby->oclass,1,28);
                if (!methods || methods->test(member_moby)) continue;
            }
            linked_index=((RideThinGroupVars *)member_moby->pvar)->linked_index;
            if (linked_index!=-1) goto kill_child;
        }
    } else {
        for (member=moby_groups[vars->moby_group_index]; (vars->moby_group_index&255)!=255 &&
             vars->moby_group_index<=moby_group_total && member &&
             ((s16)member[-1]>=0 || member==moby_groups[vars->moby_group_index]); member++) {
            member_moby=(struct Moby *)(moby_array[0]+((*member&0x7FFF)<<8));
            if (!member_moby) break;
            status=state_003D2B50((u8 *)member_moby);
        if (status==254) continue;
        if (status==253) continue;
            if (vars->unk_40!=-1) {
                methods=class_vtable_get(member_moby->oclass,1,28);
                if (!methods || methods->test(member_moby)) continue;
            }
            ride_fire_shot(moby,state,member_moby);
            break;
        }
        vars->unk_EC=67;
    }
}
/* localdecomp:end func_L01_003D2B50 */

/* localdecomp:start func_L01_003D2F58 */
typedef struct {
    /* 0x000 */ u8 pad[0x30];
    /* 0x030 */ f32 progress;
    /* 0x034 */ u8 pad34[0x44-0x34];
    /* 0x044 */ s32 shot_timer;
    /* 0x048 */ u8 pad48[0x110-0x48];
    /* 0x110 */ f32 key_progress[4];
    /* 0x120 */ s32 key_intervals[4];
} RideStrayShotVars;
/* Like the hero-aimed volley but with its own timer and keys, and no target: fires stray shots
   and sets the delay to the next from the four progress/interval keys. */
void ride_fire_stray(void *moby, void *data) {
    extern s32 timer_tick(s32 *);
    extern void ride_fire_shot(struct Moby *, struct RideFireShotVars *, void *);
    RideStrayShotVars *vars = data;
    s32 i;
    if (vars->shot_timer == 0) {
        if (vars->progress < vars->key_progress[0]) return;
        if (vars->progress > vars->key_progress[3]) return;
    } else {
        if (!timer_tick(&vars->shot_timer)) return;
    }
    ride_fire_shot(moby, vars, 0);
    for (i = 1; i < 4; i++) {
        if (vars->progress < vars->key_progress[i]) {
            s32 interval = (s32)((f32)(vars->key_intervals[i] - vars->key_intervals[i-1]) *
                ((vars->progress - vars->key_progress[i-1]) / (vars->key_progress[i] - vars->key_progress[i-1]))) + vars->key_intervals[i-1];
            vars->shot_timer = (interval * 5 + 2) / 6;
            break;
        }
    }
}
/* localdecomp:end func_L01_003D2F58 */

/* localdecomp:start func_L01_003D3090 */
extern void ride_fire_at_hero(void *, void *);
extern void ride_thin_group(void *, struct RideFireShotVars *);
extern void ride_fire_stray(void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x34];
    /* 0x34 */ s32 unk_34;
} RideCameraUpdateVars;


/* When +0x34 is set, runs the ride's three attacks: shots at the hero, shots at or damage to
   group members, and stray shots. */
void ride_attacks_update(struct Moby *moby, RideCameraUpdateVars *vars) {
    if (vars->unk_34 != 0) {
        ride_fire_at_hero(moby, vars);
        ride_thin_group(moby, vars);
        ride_fire_stray(moby, vars);
    }
}
/* localdecomp:end func_L01_003D3090 */

/* localdecomp:start func_L01_003D30E8 */
/* Returns true while the live group count is above the number. */
int ride_group_above_minimum(struct Moby *moby) {
    struct RideGroupAboveMinimumVars *vars = moby->pvar;
    return vars->unk_E8 > vars->unk_E4;
}
/* localdecomp:end func_L01_003D30E8 */

/* localdecomp:start func_L01_003D3100 */
typedef struct {
    u8 unk_00[0xB0];
    s32 unk_B0;
    u8 unk_B4[0x168 - 0xB4];
    u8 unk_168[0x18];
    s32 idle_timer;
    u8 unk_184[4];
    s32 life_timer;
} QwackDuckVars;
typedef struct {
    u8 unk_00[0x10];
    vu0_v4 pos;
    u8 state;
    u8 unk_21[0x21];
    u8 unk_42;
    u8 unk_43[5];
    f32 anim_speed;
    u8 unk_4C[0x14];
    u8 unk_60;
    u8 unk_61[7];
    QwackDuckVars *vars;
    u8 unk_6C[0x10];
    s16 unk_7C;
    u8 unk_7E[0x42];
    vu0_v4 unk_C0;
    u8 unk_D0[0x20];
    vu0_v4 unk_F0;
} QwackDuckMoby;
typedef struct {
    u8 unk_00[1];
    u8 gun_level;
    u8 pad_02[0x44];
    s16 next_row;
    u8 pad_48[0xa8];
} R_003D3100;
extern struct CollResult coll_result;
extern R_003D3100 weapon_table_l01[];
extern u8 item_weapon_rows[];
extern void *carry_platform;
extern s32 gravity_cylinder_mode;
extern s32 level_custom_gravity;
extern void mat4_from_mat3(void *, void *);
extern void matrix_to_angles(void *, void *);
extern void moby_carry_pose(void *, s32, void *, void *, void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern s32 damage_queue_get(void *, s32, s32);
extern s32 timer_tick(s32 *);
extern void qwack_duck_end(void *);
extern f32 fast_atan2(f32, f32);
extern void blob_shadow_add(void *, f32);
extern void moby_set_state(struct Moby *, s32, s32);
extern f32 rand_range(f32, f32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 anim_frame_reached(void *, f32);
extern s32 moby_play_sound(s32, s32, void *);
extern void qwack_duck_egg_lay(struct Moby *);
extern f32 angle_add(f32, f32);
extern f32 angle_between(f32, f32);
extern void moby_yaw_turn_towards(void *, f32, f32, void *, f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern void vec_set_length_003D3100(vu0_v4 *, vu0_v4 *, f32);
extern s32 walker_step(void *, void *, f32);
extern void raycast_to_gravity_center_front(void *, void *, s32, s32, f32);
extern s32 collision_hit_material(void);
extern void moby_gravity_up(void *, void *, s32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);

/* Updates a duck: rides moving platforms and reacts to hits, then by state waddles, idles, turns
   away from the hero, lays eggs (gun level 1 to 3) and checks the ground, ending in a puff of
   feathers when its timer runs out, the hero hurts it or it touches bad ground. */
void qwack_duck_update(QwackDuckMoby *duck)
{
    QwackDuckVars *vars = duck->vars;
    vu0_v4 a, b;
    f32 angle_to_hero, roll;
    s32 hit;

    if (duck->state != 0 && carry_platform != 0) {
        f32 mtx[16];
        {
        mat4_from_mat3(mtx, &duck->unk_C0);
        matrix_to_angles(mtx, &a);
        moby_carry_pose(duck, (s32)carry_platform, &duck->pos, &a, &duck->pos, &b);
        mat3_from_euler_vu0(&duck->unk_C0, &b);
        duck->unk_F0 = b;
        }
    }
    hit = damage_queue_get(duck, 0x8010000, 0);
    if (timer_tick(&vars->life_timer) || hit) {
        qwack_duck_end(duck);
    }
    if (((R_003D3100 *)((u8 *)weapon_table_l01 + item_weapon_rows[0x8F] * 0xF0))->gun_level >= 2) {
        duck->unk_7C = 3;
    }
    angle_to_hero = fast_atan2(duck->pos.x - hero.pos.x, duck->pos.y - hero.pos.y);
    if (hero.gravity_boots_on == 0 && level_custom_gravity == 0) {
        blob_shadow_add(duck, 0.4f);
    }
    switch (duck->state) {
    case 0:
        moby_set_state((u8 *)duck, 1, -1);
        break;
    case 1:
        if (duck->unk_60 & 2) {
            roll = rand_range(0.0f, 100.0f);
            if (0.0f <= roll && roll < 20.0f) moby_anim_blend(duck, 0, 0, 8);
            if (20.0f <= roll && roll < 40.0f) moby_anim_blend(duck, 1, 0, 8);
            if (40.0f <= roll && roll < 100.0f) moby_anim_blend(duck, 2, 0, 8);
        }
        if (anim_frame_reached(duck, 15.0f) && duck->unk_42 == 2) {
            u8 gun_level = ((R_003D3100 *)((u8 *)weapon_table_l01 + item_weapon_rows[0x8F] * 0xF0))->gun_level;
            if (gun_level != 0) {
                if (gun_level < 4) {
                    moby_play_sound(0, 0, duck);
                    qwack_duck_egg_lay((u8 *)duck);
                }
            }
        }
        if (duck->unk_42 == 2) {
            moby_yaw_turn_towards(duck, angle_add(duck->unk_F0.z, 3.1415927f), 0.0004886922f, vars->unk_168, 0.0006283186f, 0.03141593f);
        }
        if (vec_distance_xy(&duck->pos, hero_position) < 2.0f && gravity_cylinder_mode == 0 && level_custom_gravity == 0) {
            moby_set_state((u8 *)duck, 2, -1);
            moby_anim_blend(duck, 3, 0, 8);
            duck->anim_speed = 0.75f;
        }
        if (timer_tick(&vars->idle_timer) && gravity_cylinder_mode == 0 && level_custom_gravity == 0) {
            if (rand_below(2)) {
                moby_set_state((u8 *)duck, 5, -1);
                vars->idle_timer = (rand_int(400, 600) * 5 + 2) / 6;
                moby_anim_blend(duck, 3, 0, 8);
                duck->anim_speed = 0.75f;
            } else {
                moby_set_state((u8 *)duck, 6, -1);
                vars->idle_timer = (rand_int(180, 360) * 5 + 2) / 6;
                moby_anim_blend(duck, 4, 0, 8);
            }
        }
        break;
    case 6:
        if (duck->unk_60 & 2) {
            moby_anim_blend(duck, 4, 0, 8);
        }
        if (timer_tick(&vars->idle_timer)) {
            moby_set_state((u8 *)duck, 1, -1);
            vars->idle_timer = (rand_int(120, 600) * 5 + 2) / 6;
            moby_anim_blend(duck, rand_below(2), 0, 8);
        }
        break;
    case 5:
        if (duck->unk_60 & 2) {
            moby_anim_blend(duck, 3, 0, 8);
            duck->anim_speed = 0.75f;
        }
        if (vec_distance_xy(&duck->pos, hero_position) < 2.0f) {
            moby_set_state((u8 *)duck, 2, -1);
            duck->anim_speed = 0.1f;
            moby_anim_blend(duck, 3, 0, 8);
        }
        if (timer_tick(&vars->idle_timer)) {
            moby_set_state((u8 *)duck, 1, -1);
            vars->idle_timer = (rand_int(400, 600) * 5 + 2) / 6;
        }
        {
            vu0_v4 c;
            moby_yaw_turn_towards(duck, angle_add(duck->unk_F0.z, rand_range(-45.0f, 45.0f) * 0.017453292f), 0.00020943953f, vars->unk_168, 0.0006283186f, 0.015707964f);
            vec_set_length_003D3100(&b, &duck->unk_C0, 10.0f);
            vec_add_ba(&a, &duck->pos, &b);
            c = duck->pos;
            walker_step(duck, &a, duck->unk_F0.z);
            if (vars->unk_B0 >= 10) {
                moby_yaw_turn_towards(duck, angle_add(duck->unk_F0.z, 3.1415927f), 0.00055850536f, vars->unk_168, 0.0006283186f, 0.015707964f);
            }
        }
        break;
    case 2:
        if (vec_distance_xy(&duck->pos, hero_position) < 2.0f) {
            vu0_v4 c;
            moby_yaw_turn_towards(duck, angle_add(duck->unk_F0.z, rand_range(-30.0f, 30.0f) * 0.017453292f), 0.00020943953f, vars->unk_168, 0.0006283186f, 0.015707964f);
            vec_set_length_003D3100(&b, &duck->unk_C0, 10.0f);
            vec_add_ba(&a, &duck->pos, &b);
            c = duck->pos;
            walker_step(duck, &a, duck->unk_F0.z);
            if (vars->unk_B0 >= 10) {
                moby_yaw_turn_towards(duck, angle_add(duck->unk_F0.z, 3.1415927f), 8.377581e-05f, vars->unk_168, 0.0006283186f, 0.015707964f);
            } else if (angle_between(angle_to_hero, duck->unk_F0.z) > 0.5235988f) {
                moby_yaw_turn_towards(duck, angle_to_hero, 0.00055850536f, vars->unk_168, 0.0006283186f, 0.015707964f);
            }
        } else {
            duck->anim_speed = 1.0f;
            moby_set_state((u8 *)duck, 1, -1);
        }
        break;
    case 9:
        raycast_to_gravity_center_front(&duck->pos, &duck->pos, 0, 0, 0.5f);
        {
            s32 material = collision_hit_material();
            if (material > 0 && material != 10 && material != 7 && gravity_cylinder_mode == 0) {
                qwack_duck_end(duck);
                return;
            }
        }
        moby_set_state((u8 *)duck, 8, -1);
        break;
    case 4:
        {
            vu0_v4 d, e, f;
            moby_gravity_up(duck, &d, 0);
            vec_set_length_003D3100(&d, &d, 4.0f);
            vec_add_ba(&e, &duck->pos, &d);
            vec_set_length_003D3100(&d, &d, -1.0f);
            vec_add_ba(&f, &duck->pos, &d);
            if (coll_line(&f, &e, 0, duck, 0) && (void *)coll_result.moby != hero.body_moby) {
                duck->pos = coll_result.pos;
            }
        }
        {
            s32 material = collision_hit_material();
            if (material > 0 && material != 10 && material != 7 && gravity_cylinder_mode == 0) {
                qwack_duck_end(duck);
                return;
            }
        }
        if (level_custom_gravity != 0) {
            moby_set_state((u8 *)duck, 8, -1);
        } else {
            moby_set_state((u8 *)duck, 0, -1);
        }
        if (duck->unk_60 & 2) {
            roll = rand_range(0.0f, 100.0f);
            if (0.0f <= roll && roll < 20.0f) moby_anim_blend(duck, 0, 0, 8);
            if (20.0f <= roll && roll < 40.0f) moby_anim_blend(duck, 1, 0, 8);
            if (40.0f <= roll && roll < 100.0f) moby_anim_blend(duck, 2, 0, 8);
        }
        if (anim_frame_reached(duck, 15.0f) && duck->unk_42 == 2) {
            u8 gun_level = ((R_003D3100 *)((u8 *)weapon_table_l01 + item_weapon_rows[0x8F] * 0xF0))->gun_level;
            if (gun_level != 0) {
                if (gun_level < 4) {
                    moby_play_sound(0, 0, duck);
                    qwack_duck_egg_lay((u8 *)duck);
                }
            }
        }
        if (timer_tick(&vars->life_timer)) {
            qwack_duck_end(duck);
            return;
        }
        break;
    case 7:
    case 8:
        if (duck->unk_60 & 2) {
            roll = rand_range(0.0f, 100.0f);
            if (0.0f <= roll && roll < 20.0f) moby_anim_blend(duck, 0, 0, 8);
            if (20.0f <= roll && roll < 40.0f) moby_anim_blend(duck, 1, 0, 8);
            if (40.0f <= roll && roll < 100.0f) moby_anim_blend(duck, 2, 0, 8);
        }
        if (anim_frame_reached(duck, 15.0f) && duck->unk_42 == 2) {
            u8 gun_level = ((R_003D3100 *)((u8 *)weapon_table_l01 + item_weapon_rows[0x8F] * 0xF0))->gun_level;
            if (gun_level != 0) {
                if (gun_level < 4) {
                    moby_play_sound(0, 0, duck);
                    qwack_duck_egg_lay((u8 *)duck);
                }
            }
        }
        if (timer_tick(&vars->life_timer)) {
            qwack_duck_end(duck);
            return;
        }
        break;
    }
    if (gravity_cylinder_mode == 0 && level_custom_gravity == 0) {
        vu0_v4 t;
        s32 material;
        t = duck->pos;
        t.z += 0.5f;
        duck->pos.z = raycast_down_height_front(&t, 0, 0, 0.5f);
        material = collision_hit_material();
        if (material > 0 && material != 10 && material != 7 && material != 2 && gravity_cylinder_mode == 0) {
            qwack_duck_end(duck);
        }
    }
}
/* localdecomp:end func_L01_003D3100 */

/* localdecomp:start func_L01_003D3CF8 */
#include "vu0.h"
/*
 * Lays an egg: throws it backward and upward from just above the duck with a random angle and
 * speed, sets the delay, and copies the duck's +0xB8 to the egg.
 */
void qwack_duck_egg_lay(struct Moby *duck)
{
    extern void gravity_up(u8 *, f32 *);
    extern void vec_set_length(vu0_v4 *, vu0_v4 *, f32);
    extern void vec3_cross(void *, void *, void *);
    extern f32 rand_range(f32, f32);
    extern f32 angle_add(f32, f32);
    extern void dir_from_angles(void *, f32, f32, f32);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern s32 rand_int(s32, s32);
    extern u8 *duck_egg_spawn(void *, void *, s32, s32, s32);
    vu0_v4 basis[3], side, velocity, position;
    struct QwackDuckEggLayVars *vars = duck->pvar;
    f32 heading, elevation, speed;
    struct Moby *egg;
    gravity_up(&duck->position, (f32 *)&basis[2]);
    side.x = basis[2].z;
    side.y = basis[2].z;
    side.z = -(basis[2].x + basis[2].y);
    vec_set_length(&basis[0], &side, 1.0f);
    vec3_cross(&basis[1], &basis[0], &basis[2]);
    basis[0].w = basis[1].w = basis[2].w = 0.0f;
    speed = rand_range(160.0f, 200.0f);
    heading = angle_add(duck->rotation.z, speed * 0.017453292f);
    elevation = rand_range(0.17453292f, 0.87266463f);
    speed = rand_range(2.0f, 5.0f);
    dir_from_angles(&velocity, speed * 0.020000001f, heading, elevation);
    velocity.w = 0.0f;
    vec_rotate_by_matrix(&velocity, &velocity, basis);
    vars->unk_18C = (rand_int(60, 120) * 5 + 2) / 6;
    gravity_up(&duck->position, (f32 *)&position);
    vec_set_length(&position, &position, 0.75f);
    vec_add_ba(&position, &duck->position, &position);
    egg = duck_egg_spawn(&position, &velocity, 0, 0, 0);
    if (egg != 0) egg->parent = (s32)duck->parent;
}
/* localdecomp:end func_L01_003D3CF8 */

/* localdecomp:start func_L01_003D3EE0 */
#include "vu0.h"
#include "structs/hero.h"
extern s32 gravity_cylinder_mode_003D3EE0;
__asm__(".extern D_L01_001D6740_003D3EE0, 16");
extern s32 level_custom_gravity_003D3EE0;
__asm__(".extern D_L01_001D673C_003D3EE0, 16");
extern vu0_v4 camera_position;
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern s32 qwack_duck_skill_count_003D3EE0;
__asm__(".extern D_L01_001D67B0_003D3EE0, 16");
extern s32 qwack_duck_skill_count;
/* Turns an enemy into a duck: spawns class 0x1BC3 at its place, sets up the duck's walker and
   timers, registers it in the duck list, gives the kill credit and removes the enemy. Returns
   the duck, or 0 when no moby is free. */
u8 *qwack_duck_spawn(struct QwackDuckEnemy *enemy) {
    extern struct Moby *moby_spawn(s32,s32);
    extern f32 rand_range(f32,f32);
    extern s32 rand_int(s32,s32);
    extern f32 rand_angle(void);
    extern void mat4_from_mat3(void *,void *);
    extern void matrix_to_angles(void *,void *);
    extern s32 collision_hit_material(void);
    extern void vec_set_length(vu0_v4 *,vu0_v4 *,f32);
    extern void vec3_cross(void *,void *,void *);
    extern void walker_set_params(void *,f32,f32,f32,f32);
    extern void duck_list_add(s32 *);
    extern u8 *moby_damage_record(void *);
    extern void skill_point_award(s32);
    extern void moby_killed(void *,s32,s32);
    extern void moby_remove(struct Moby *);
    extern void moby_update_bounds(void *);
    union {f32 matrix[16];vu0_v4 row[4];} work;
    f32 matrix2[16];
    struct Moby *duck=(struct Moby *)moby_spawn(0x1BC3,0x200);
    struct QwackDuckVars *vars;
    u8 *enemy_record;
    if(duck) {
        duck->update_dist=127;
        duck->draw_dist=127;
        duck->in_view=1;
        vars=duck->pvar;
        duck->anim_speed=rand_range(0.85f,1.15f);
        duck->scale=((struct QwackDuckSpawnRecord *)duck->pclass)->unk_24*0.9f;
        duck->mode_flags|=0x20;
        *(vu0_q *)&duck->position=*(vu0_q *)&enemy->rotation;
        if(gravity_cylinder_mode_003D3EE0 || level_custom_gravity_003D3EE0) {
            mat4_from_mat3(work.matrix,enemy->unk_C0);
            matrix_to_angles(work.matrix,(u8 *)duck+0xF0);
        } else if(collision_hit_material()==2 || hero.gravity_boots_on) {
            u8 *rot=(u8 *)duck+0xF0;
            work.row[0]=enemy->unk_E0;
            vec_set_length(&work.row[0],&work.row[0],-1.0f);
            vec_sub_ba(&work.row[1],&camera_position,&enemy->rotation);
            vec_set_length(&work.row[1],&work.row[1],1.0f);
            vec3_cross(&work.row[1],&work.row[1],&work.row[0]);
            vec3_cross(&work.row[2],&work.row[1],&work.row[0]);
            duck->matrix[0]=work.row[2];
            duck->matrix[1]=work.row[1];
            duck->matrix[2]=work.row[0];
            duck->rotation=enemy->rotation;
            mat4_from_mat3(matrix2,(u8 *)duck+0xC0);
            matrix_to_angles(matrix2,rot);
        } else {
            qzero((u8 *)duck+0xF0);
            duck->rotation.z=rand_angle();
        }
        vars->unk_166=0;
        vars->unk_164=rand_int(100,250);
        vars->unk_180=500;
        vars->unk_184=25;
        vars->unk_188=375;
        vars->unk_16C=0;
        if(hero.gravity_boots_on) duck->state=7;
        else if(level_custom_gravity_003D3EE0) {
            duck->state=9;
            vars->unk_188=1083;
        } else {
            vars->unk_188=1167;
            duck->state=4;
        }
        vars->unk_00=&vars->unk_68[184];
        vars->unk_129=1;
        vars->unk_1C=&vars->unk_30;
        vars->unk_64=0.5f;
        vars->unk_34=0.25f;
        vars->unk_30=0.45f;
        vars->unk_60=2.094395160675049f;
        vars->unk_5C=0.003920000046491623f;
        vars->unk_38=0.75f;
        vars->unk_3C=1.0f;
        vars->unk_40=1.5707963705062866f;
        walker_set_params(duck,0.000800000037997961f,0.015000000596046448f,0.005026548635214567f,0.25132742524147034f);
        duck_list_add((s32 *)duck);
        duck->collision=((struct QwackDuckSpawnRecord *)duck->pclass)->collision;
        vars->unk_178=4.0f;
        vars->unk_170=-1;
        enemy_record=moby_damage_record(enemy);
        if(enemy_record)enemy_record[0x17]=143;
        if(level_current==5 && enemy->unk_AA==0x19DB) {
            s32 n=qwack_duck_skill_count_003D3EE0+1;
            qwack_duck_skill_count=n;
            if(n>=15)skill_point_award(7);
        }
        if(duck->mode_flags&0x1000)moby_killed(enemy,0,3);
        if(enemy_record && enemy_record[0xE]==1)enemy_record[0xE]=2;
        else moby_remove(enemy);
        moby_update_bounds(duck);
    }
    return (u8 *)duck;
}
/* localdecomp:end func_L01_003D3EE0 */

/* localdecomp:start func_L01_003D42D0 */
#include "vu0.h"
extern s32 qwack_duck_v4_count;
extern vu0_v4 game_camera[];
/* Ends a duck: plays its sound, scatters smoke puffs, particles and feathers, takes it out of
   the duck list and removes it. */
void qwack_duck_end(void *duck_ptr) {
    extern f32 rand_range(f32, f32);
    extern f32 rand_angle(void);
    extern void dir_from_angles(void *, f32, f32, f32);
    extern s32 rand_int(s32, s32);
    extern void particle_spawn_growing_puff(void *, void *, s32, s32, s32, f32);
    extern f32 fast_atan2(f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 angle_add(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern void particle_spawn_fluttering_scrap(void *, void *, s32);
    extern void flutter_burst_spawn(FlutterPiecesMoby *, s32, s32, s32, s32, f32, f32);
    extern void flutter_piece_spawn(void *, void *, void *);
    extern void duck_list_remove(void *);
    extern void moby_remove(struct Moby *);
    vu0_v4 velocity, position;
    s32 i, j, k;
    f32 yaw, speed, pitch;
    f32 a_0, r_1;
    struct QwackDuckEndRecord *duck = duck_ptr;
    if (duck) moby_play_sound(1, 0, duck);
    for (i = 0; i < 25 - qwack_duck_v4_count; i++) {
        speed = rand_range(0.0f, 0.37f);
        yaw = rand_angle();
        pitch = rand_angle();
        dir_from_angles(&position, speed, yaw, pitch);
        position.z += rand_range(0.35f, 0.6f);
        vec_add_ba(&position, &position, &duck->unk_10);
        speed = rand_range(0.0030000002589076757f, 0.024000002071261406f);
        yaw = rand_angle();
        pitch = rand_angle();
        dir_from_angles(&velocity, speed, yaw, pitch);
        particle_spawn_growing_puff(&position, &velocity, 0x4F7F7F7F, 0x202020, rand_int(25, 47), 150000.0f);
    }
    for (j = 0; j < 30 - qwack_duck_v4_count; j++) {
        yaw = fast_atan2(game_camera[20].x - duck->unk_10.x, game_camera[20].y - duck->unk_10.y);
        rand_range_signed(1.0f, 2.0f);
        velocity.x = duck->unk_10.x + rand_range_signed(0.0f, 0.15f);
        velocity.y = duck->unk_10.y + rand_range_signed(0.0f, 0.15f);
        velocity.z = duck->unk_10.z + rand_range_signed(0.0f, 0.15f);
        speed = rand_range(3.0f, 7.0f);
        pitch = rand_range_signed(0.0f, 2.6179938316345215f);
        speed *= 0.020000001415610313f;
        yaw = angle_add(yaw, pitch);
        position.x = fast_cos(yaw) * speed;
        position.y = fast_sin(yaw) * speed;
        position.z = 0.0f;
        position.z = rand_range(5.0f, 10.0f) * 0.020000001415610313f;
        particle_spawn_fluttering_scrap(&velocity, &position, 142);
    }
    flutter_burst_spawn((FlutterPiecesMoby *)duck, 78, 79, 10, 1, 1.5f, 1.2f);
    for (k = 9; k >= 0; k--) {
        speed = rand_range(0.0f, 0.35f);
        a_0 = rand_angle();
        pitch = rand_angle();
        dir_from_angles(&position, speed, a_0, pitch);
        position.z += 0.25f;
        vec_add_ba(&position, &position, &duck->unk_10);
        r_1 = rand_range(0.06000000238418579f, 0.12000000476837158f);
        yaw = rand_angle();
        dir_from_angles(&velocity, r_1, yaw, 1.2217304706573486f);
        velocity.z = rand_range(3.0f, 5.0f) * 0.020000001415610313f;
        flutter_piece_spawn(duck, &position, &velocity);
    }
    qwack_duck_v4_count--;
    duck_list_remove(duck);
    moby_remove(duck);
}
/* localdecomp:end func_L01_003D42D0 */

/* localdecomp:start func_L01_003D4718 */
extern s32 duck_list[1];

/* Returns 1 when all 12 duck list slots are taken, otherwise 0. */
int duck_list_full(void)
{
    int i = 0;
    s32 *slot = duck_list;

    for (; i < 12; i++, slot++) {
        if (*slot == 0)
            return 0;
    }
    return 1;
}
/* localdecomp:end func_L01_003D4718 */

/* localdecomp:start func_L01_003D4750 */
/* Clears the duck's entry from the 12-slot duck list. */
void duck_list_remove(void *duck) {
    int i = 0;
    s32 *slot = duck_list;
    for (; i < 12; i++, slot++) {
        if (*slot == (s32)duck) {
            *slot = 0;
            return;
        }
    }
}
/* localdecomp:end func_L01_003D4750 */

/* localdecomp:start func_L01_003D4788 */
extern s32 duck_list_full(void);
extern void duck_list_remove(void *);

/* Adds a duck to the 12-slot duck list; when the list is full, ends a random duck and takes its
   slot. */
void duck_list_add(s32 *duck) {
    s32 i;
    s32 **slot;
    if (((s32 (*)(s32 *))duck_list_full)(duck) == 0) {
        for (i = 0; i < 12; i++) {
            if (((s32 **)duck_list)[i] == 0) {
                ((s32 **)duck_list)[i] = duck;
                return;
            }
        }
    } else {
        slot = &((s32 **)duck_list)[rand_below(12)];
        qwack_duck_end(*slot);
        duck_list_remove(*slot);
        *slot = duck;
    }
}
/* localdecomp:end func_L01_003D4788 */

/* localdecomp:start func_L01_003D4828 */
#include "vu0.h"
extern u8 *hydra_glow_textures __attribute__((section(".data")));
extern s32 weapon_upgrade_flags[] __attribute__((section(".sdata")));
/* Follows its owner, sparking. When +0xBC is set and the hero comes within 10, it raises the
   hero's held item one level (with the upgrade sequence for the last level) and removes itself. */
void level_up_sparkle_update(struct Moby *moby) {
    extern u8 zero_vector_003D4828;
    extern s32 rand_below(s32);
    extern f32 rand_range_signed(f32, f32);
    extern u8 *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern void rand_direction(void *, f32, f32);
    extern void vec_set_length_003D4828(vu0_v4 *, vu0_v4 *, f32);
    extern u8 *particle_spawn_ray(void *, void *, s32, f32);
    extern f32 vec_distance_xy(void *, void *);
    extern s32 weapon_max_level(s32);
    extern void weapon_upgrade_start(s32, s32);
    extern void weapon_level_message(s32);
    extern void weapon_level_up(s32, s32);
    extern void weapon_upgrade_fx_spawn(void);
    extern void moby_remove(struct Moby *);
    vu0_v4 position, jitter, origin, delta;
    u8 *particle;
    s32 item, max_level;
    R_003D3100 *rows;
    f32 duration = 105000.0f;
    if ((u8 *)moby->parent)
        moby->position = moby->parent->position;
    position = moby->position;
    position.z += 0.5f;
    if (rand_below(2)) {
        particle = particle_spawn_ember(&position, &zero_vector_003D4828, 12, 6, 0x409020,
            (s32)rand_range_signed(1.0f,-1.0f),420000.0f,500.0f,1.0f,0.0f,0.0f);
        if (particle) particle[2] = hydra_glow_textures[1];
    }
    jitter.x = position.x + rand_range_signed(0.0f,0.04f);
    jitter.y = position.y + rand_range_signed(0.0f,0.04f);
    jitter.z = position.z + rand_range_signed(0.0f,0.04f);
    particle = particle_spawn_ember(&jitter,&zero_vector_003D4828,12,127,0x408020,
        (s32)rand_range_signed(1.0f,-1.0f),duration*2.4f,500.0f,1.0f,0.0f,0.0f);
    if (particle) {
        particle[3] = rand_below(2) ? 72 : 68;
        particle[2] = hydra_glow_textures[0];
    }
    rand_direction(&origin,0.025f,0.15f);
    vec_add_ab(&origin,&origin,&position);
    vec_sub_ab(&delta,&position,&origin);
    vec_set_length_003D4828(&delta,&delta,0.015000001f);
    particle_spawn_ray(&origin,&delta,12,1.0f);
    if (moby->class_byte && vec_distance_xy(&moby->position,hero_position)<10.0f) {
        item = ((struct HeroPosition *)hero_position)->unk_11A8;
        if (item != 9) {
            max_level = weapon_max_level(item);
            rows = weapon_table_l01;
            if (rows[item_weapon_rows[item]].gun_level != max_level) {
                if (rows[item_weapon_rows[item]].gun_level == max_level-1 && item != 127) {
                    weapon_upgrade_flags[1] = 1;
                    weapon_upgrade_start(item,(&rows[item_weapon_rows[item]])->next_row);
                    weapon_level_message((&rows[item_weapon_rows[item]])->next_row);
                    weapon_upgrade_flags[1] = 0;
                } else {
                    weapon_level_up(item,0);
                    weapon_level_message(item);
                    weapon_upgrade_fx_spawn();
                }
                moby_remove(moby);
            }
        }
    }
}
/* localdecomp:end func_L01_003D4828 */

/* localdecomp:start func_L01_003D4BB0 */

extern struct Moby *moby_spawn(s32, s32);

/*
 * Spawns a moby of class 0x1BC6 at the source's position with the source as its owner. Returns it,
 * or 0.
 */
struct Moby *upgrade_pickup_spawn(struct Moby *owner) {
    struct Moby *moby = moby_spawn(7110, 128);
    if (moby != 0) {
        moby->position = owner->position;
        moby->update_dist = 64;
        moby->parent = owner;
    }
    return moby;
}
/* localdecomp:end func_L01_003D4BB0 */

/* localdecomp:start func_L01_003D4C00 */
/* Empty. */
void moby_empty_update_13(void) {

}
/* localdecomp:end func_L01_003D4C00 */

/* localdecomp:start func_L01_003D4C08 */
typedef struct {
    u8 pad0[0x20];
    u32 color0, color1, color2, color3;
    u8 pad30[0xC0 - 0x30];
    s32 timer, delay;
    u8 *end_moby;
    u8 padCC[4];
    u8 *start_moby;
    u8 padD4[0xE0 - 0xD4];
} ArcRecord;
typedef struct {
    ArcRecord arcs[3];
    RideCameraUpdateArcStyle *style;
    s32 count;
} ArcEffectVars;
__asm__(".extern D_L01_001DF3C0, 4");
__asm__(".extern D_L01_001DF3B8, 4");
__asm__(".extern D_L01_001DF3BC, 4");
extern RideCameraUpdateArcStyle arc_style __attribute__((section(".sdata")));
extern u32 arc_core_color;
extern u32 arc_edge_color;
/* Spawns an effect moby holding up to three jagged arcs, each between a pair of consecutive live
   mobys taken from the list. `mode` picks the colors; `ticks` is the re-strike delay and `scale`
   the width. */
u8 *arc_effect_spawn(s32 count, u8 **mobys, s32 mode, s32 max_arcs, s32 ticks, f32 scale) {
    extern struct Moby *moby_spawn(s32, s32);
    extern void moby_sounds_stop(u8 *, s32);
    struct Moby *effect;
    s32 arc = 0;
    s32 limit;
    ArcEffectVars *vars;
    s32 index;
    s32 accepted;
    ArcRecord *arc_record;
    struct Moby *moby;
    effect = (struct Moby *)moby_spawn(0x1BE6, 0x2B0);
    if (effect != 0) {
        vars = *(ArcEffectVars **)&effect->pvar;
        *(u16 *)&effect->draw_dist = 255;
        effect->update_dist = 255;
        effect->state = 0;
        vars->style = &arc_style;
        vars->style->height = scale * 0.02f;
        vars->style->width = scale * 0.05f;
        limit = max_arcs < 4 ? max_arcs : 3;
        vars->count = limit;
        index = 0;
        accepted = 0;
        while (accepted < count && arc < vars->count) {
            moby = mobys[index];
            if (moby == 0 || moby->state == 0xFE || moby->state == 0xFD || (moby->mode_flags & 2)) goto next;
            arc_record = &vars->arcs[arc];
            if (arc_record->start_moby == 0) {
                arc_record->start_moby = moby;
                switch (mode) {
                case 1: arc_core_color = 0xFF0086FF; arc_edge_color = 0x200057FF; break;
                case 4: arc_core_color = 0xFFEB86C9; arc_edge_color = 0x20BA008D; break;
                case 5: arc_core_color = 0xFFBEDB6B; arc_edge_color = 0x200057FF; break;
                case 2: arc_core_color = 0xFFD1C0FF; arc_edge_color = 0x204500FF; break;
                case 3:
                default: arc_core_color = 0xFFE6925B; arc_edge_color = 0x20A40032; break;
                }
                {
                    ArcRecord *color = &vars->arcs[arc];
                    color->color0 = arc_core_color;
                    color->color2 = arc_edge_color;
                    color->color1 = arc_core_color;
                    color->color3 = arc_edge_color;
                }
            } else {
                arc_record->end_moby = moby;
                arc_record->delay = (ticks * 5 + 2) / 6;
                arc_record->timer = (ticks * 5 + 2) / 6;
                arc++;
            }
            accepted++;
next:
            index++;
        }
        effect->collision = 0;
        effect->mode_flags = (effect->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop((u8 *)effect, 1);
    }
    return (u8 *)effect;
}
/* localdecomp:end func_L01_003D4C08 */

/* localdecomp:start func_L01_003D4E70 */
extern void jagged_curve_draw(u8 *, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0xC0];
    /* 0xC0 */ s32 unk_C0;
    /* 0xC4 */ u8 pad_C4[0x1C];
} RideCameraUpdateVarEntry2;

/* Draw callback: draws each arc whose timer is running with the shared curve style. */
void arc_effect_draw(struct Moby *effect) {
    s32 i;
    struct ArcVars *vars = effect->pvar;
    for (i = 0; i < vars->unk_2A4; i++) {
        if (((RideCameraUpdateVarEntry2 *)vars)[i].unk_C0 > 0) {
            jagged_curve_draw((u8 *)vars + i * 224, vars->unk_2A0);
        }
    }
}
/* localdecomp:end func_L01_003D4E70 */

/* localdecomp:start func_L01_003D4EE0 */
/* Writes the world position of the local point of the moby's pvars. */
void moby_pvar_point_world(void *out, struct Moby *moby) {
    vec_rotate_by_matrix(out, (u8 *)moby->pvar + 0x20, moby->matrix);
    vec_add_ba(out, out, &moby->position);
}
/* localdecomp:end func_L01_003D4EE0 */

/* localdecomp:start func_L01_003D4F30 */
#include "vu0.h"
typedef struct {
    u8 pad_00[0x10];
    vu0_v4 contact2;
    u32 color0;
    u8 pad24[4];
    u32 color1;
    u8 pad2c[0x84];
    vu0_v4 contact;
    s32 timer;
    s32 delay;
    s32 end_moby;
    u8 padcc[4];
    u8 *start_moby;
    u8 tail[0xC];
} Row_003D4F30;
extern vu0_v4 coll_hit_point_l01[];
/* Updates one arc: its start follows the first moby; when the timer expires it may latch the end
   onto nearby world geometry, throwing sparks if the contact moved far. The end otherwise
   follows the second moby, and the handles wobble. */
void arc_update(struct Moby *effect, s32 index)
{
    extern void moby_pvar_point_world_003D4F30(void *, u8 *);
    extern s32 coll_sphere_push(void *, f32, s32, u8 *);
    extern f32 vec_distance(void *, void *);
    extern f32 rand_range(f32, f32);
    extern void vec_set_length_003D4F30(void *, void *, f32);
    extern void rand_direction(void *, f32, f32);
    extern s32 rand_int(s32, s32);
    extern void particle_spawn_moving_ray(void *, void *, s32, f32, f32, f32, f32, s32, s32, s32, s32);
    extern void curve_handles_wobble(void *, s32);
    extern s32 timer_tick(s32 *);
    vu0_v4 last_contact, spark_dir, spark_velocity;
    struct ArcVars *arcs = effect->pvar;
    s32 i;
    moby_pvar_point_world_003D4F30(&((Row_003D4F30 *)arcs)[index], ((Row_003D4F30 *)arcs)[index].start_moby);
    if (((Row_003D4F30 *)arcs)[index].timer <= 0) {
        if (coll_sphere_push(&((Row_003D4F30 *)arcs)[index], 4.0f, 0, ((Row_003D4F30 *)arcs)[index].start_moby)) {
            last_contact = ((Row_003D4F30 *)arcs)[index].contact;
            ((Row_003D4F30 *)arcs)[index].contact = coll_hit_point_l01[0];
            ((Row_003D4F30 *)arcs)[index].end_moby = 0;
            ((Row_003D4F30 *)arcs)[index].timer = ((Row_003D4F30 *)arcs)[index].delay;
            if (vec_distance(&last_contact, &((Row_003D4F30 *)arcs)[index].contact) > 1.6f) {
                vec_set_length_003D4F30(&spark_dir, &coll_hit_point_l01[2], rand_range(1.5f, 1.7f) * 0.020000001f);
                for (i = 0; i < 5; i++) {
                    rand_direction(&spark_velocity, 0.03f, 0.045f);
                    vec_add_ab(&spark_velocity, &spark_velocity, &spark_dir);
                    particle_spawn_moving_ray(&((Row_003D4F30 *)arcs)[index].contact, &spark_velocity, (rand_int(20, 30) * 5 + 2) / 6,
                        0.07f, 0.25f, 0.6f, 0.5f, ((Row_003D4F30 *)arcs)[index].color0, ((Row_003D4F30 *)arcs)[index].color1, 0, 0);
                }
            }
        }
    }
    if (((Row_003D4F30 *)arcs)[index].end_moby == 0) (&((Row_003D4F30 *)arcs)[index])->contact2 = ((Row_003D4F30 *)arcs)[index].contact;
    else moby_pvar_point_world_003D4F30((u8 *)&((Row_003D4F30 *)arcs)[index] + 0x10, (u8 *)((Row_003D4F30 *)arcs)[index].end_moby);
    if (vec_distance(&((Row_003D4F30 *)arcs)[index], (u8 *)&((Row_003D4F30 *)arcs)[index] + 0x10) > 2.8f) ((Row_003D4F30 *)arcs)[index].timer = 0;
    else ((Row_003D4F30 *)arcs)[index].timer = ((Row_003D4F30 *)arcs)[index].delay;
    curve_handles_wobble(&((Row_003D4F30 *)arcs)[index], arcs->unk_2A0);
    if (((Row_003D4F30 *)arcs)[index].timer > 0) timer_tick(&((Row_003D4F30 *)arcs)[index].timer);
}
/* localdecomp:end func_L01_003D4F30 */

/* localdecomp:start func_L01_003D5198 */
extern void draw_callback_add_003D5198(void *, s32);
extern void moby_remove(struct Moby *);
extern void moby_set_state(struct Moby *, int, int);
extern void arc_update_003D5198(struct Moby *, int);
extern void arc_effect_draw(struct Moby *);

/* Updates the arc effect: each arc whose mobys are still alive is updated and drawn; a dead one
   sets state 1, and the moby is removed on the next frame. */
void arc_effect_update(struct Moby *effect) {
    struct ArcVars *vars = effect->pvar;
    struct ArcEffectArc *arc;
    struct Moby *end;
    int i;

    if (effect->state == 0) {
        for (i = 0; i < vars->unk_2A4; i++) {
            arc = (u8 *)vars + i * 224;
            end = arc->unk_D0;
            if (end == 0) {
                goto kill;
            }
            if (end->state == 254) {
                goto kill;
            }
            if (end->state == 253) {
                goto kill;
            }
            if (end->mode_flags & 2) {
                goto kill;
            }
            end = arc->unk_C8;
            if (end == 0) {
                goto ok;
            }
            if (end->state == 254) {
                goto kill;
            }
            if (end->state == 253) {
                goto kill;
            }
            if (!(end->mode_flags & 2)) {
                goto ok;
            }
        kill:
            moby_set_state(effect, 1, -1);
            continue;
        ok:
            arc_update_003D5198(effect, i);
            ((void (*)(void (*)(u8 *), u8 *))draw_callback_add_003D5198)(arc_effect_draw, effect);
        }
    } else {
        moby_remove(effect);
    }
}
/* localdecomp:end func_L01_003D5198 */

/* localdecomp:start func_L01_003D52A8 */
extern vu0_v4 D_L01_001D66E0 __attribute__((section(".sdata")));
extern void vec_scale(void *, void *, f32);
extern f32 angle_wrap(f32);
extern f32 fast_sin(f32);
extern void flutter_hero_push(vu0_v4 *);
extern void flutter_pieces_draw(struct Moby *);
extern void draw_callback2_add(void *, void *);


/* Updates the fluttering pieces (feathers in the duck burst). Each is launched, hangs from an
   anchor swinging as it sinks, settles and fades; the moby is removed when all are done. */
void flutter_pieces_update(struct Moby *moby) {
    vu0_v4 origin, temp;
    s32 i = 0, finished;
    struct FlutterPiecesVars *vars = moby->pvar;
    origin = moby->position;
    origin.w = vars->unk_3D8 * 3.0f;
    finished = 0;
    for (; i < vars->unk_3D2 && i < 10; i++) {
        f32 swing_rate = ((RideCameraUpdateVarEntry *)vars)[i].swing_rate;
        f32 swing_size = ((RideCameraUpdateVarEntry *)vars)[i].unk_4C;
        f32 fall_speed = ((RideCameraUpdateVarEntry *)vars)[i].unk_1C;
        switch (((u8 *)vars)[i * 0x60 + 0x54]) {
        case 0: {
            struct FlutterPiecesPiece *piece = (u8 *)vars + i * 0x60;
            piece->angle = fast_atan2(piece->unk_10.x, piece->unk_10.y);
            piece->unk_44 = 3.1415927f;
            piece->unk_54 = 1;
            piece->timer = (rand_int(10, 20) * 5 + 2) / 6;
            break;
        }
        case 1: {
            struct FlutterPiecesPiece *piece;
            vec_add_ab((u8 *)vars + i * 0x60, (u8 *)vars + i * 0x60, (u8 *)vars + i * 0x60 + 0x10);
            piece = (u8 *)vars + i * 0x60;
            vec_scale(&piece->unk_10, &piece->unk_10, 0.90400004f);
            if (timer_tick(&piece->timer)) {
                vec_scale(&temp, &piece->unk_30, -swing_size);
                vec_add_ab(&piece->point, &temp, piece);
                piece->point.z -= swing_size * 0.5f;
                piece->unk_58 = 1.5707964f;
                piece->unk_5C = 3.1415927f / (swing_rate + swing_rate);
                piece->unk_54 = 2;
                piece->timer = 1000;
            }
            break;
        }
        case 2: {
            f32 angle, sine, height, vertical, linear;
            struct FlutterPiecesPiece *piece;
            ((RideCameraUpdateVarEntry *)vars)[i].unk_28 -= fall_speed;
            /* +0x5C counts frames, so this is the swing phase. */
            angle = angle_wrap(((RideCameraUpdateVarEntry *)vars)[i].unk_5C * swing_rate);
            sine = fast_sin(angle);
            linear = sine * 3.0f;
            if (sine >= 0.0f) {
                height = swing_size * (sqrt_asm(sine) + linear) * 0.25f;
            } else {
                height = swing_size * (-sqrt_asm(-sine) + linear) * 0.25f;
            }
            piece = (u8 *)vars + i * 0x60;
            vertical = swing_size * sine * sine * (piece->unk_58 / 1.5707964f) * 0.5f;
            piece->unk_44 = -(piece->unk_58 * sine + 1.5707964f);
            piece->angle = -(piece->unk_58 * fast_sin(angle_wrap((piece->unk_5C * swing_rate) * 2.0f)) + 1.5707964f);
            if (vars->unk_3D1) flutter_hero_push(&piece->point);
            vec_scale(&temp, &D_L01_001D66E0, vertical);
            vec_add_ab(piece, &temp, &piece->point);
            vec_scale(&temp, &piece->unk_30, height);
            vec_add_ab(piece, &temp, piece);
            if (fabs_asm(angle) < 0.1f) piece->unk_58 = rand_range(30.0f, 60.0f) * 0.017453292f;
            if (piece->unk_00.z < vars->unk_3D4 || timer_tick(&piece->timer)) {
                piece->unk_54 = 3;
                piece->timer = 50;
            }
            break;
        }
        case 3: {
            struct FlutterPiecesPiece *piece = (u8 *)vars + i * 0x60;
            piece->unk_44 = (piece->unk_44 + 1.5707964f) * 0.94f - 1.5707964f;
            piece->unk_55 = ((f32)piece->timer / 50.0f) * 127.0f;
            if (timer_tick(&piece->timer)) {
                piece->timer = 0;
                piece->unk_54 = 4;
            }
            break;
        }
        case 4:
            finished++;
            break;
        }
        {
            struct FlutterPiecesPiece *piece = (u8 *)vars + i * 0x60;
            piece->unk_00.w = swing_rate;
            piece->swing_size = swing_size;
            piece->unk_10.w = fall_speed;
            piece->unk_5C += 1.0f;
        }
    }
    moby_set_state(moby, 1, -1);
    if (finished == vars->unk_3D2) {
        moby_set_state(moby, 4, -1);
        moby_remove(moby);
    } else if (moby->state != 0 && moby->state != 4) {
        draw_callback2_add(flutter_pieces_draw, moby);
    }
}
/* localdecomp:end func_L01_003D52A8 */

/* localdecomp:start func_L01_003D57E8 */
#include "vu0.h"
/* Pushes a point aside when the hero passes within 3.5 of it, by an amount that grows with his
   movement and closeness. */
void flutter_hero_push(vu0_v4 *point) {
    extern f32 vec3_dot(vu0_v4 *, vu0_v4 *);
    extern f32 vec_length_xy(vu0_v4 *);
    extern void vec_set_length(vu0_v4 *, vu0_v4 *, f32);
    vu0_v4 from_hero, hero_motion;
    f32 alignment, dist, strength, z;
    vec_sub_ba(&from_hero, point, hero_position + 0x60);
    vec_sub_ab(&hero_motion, hero_position, hero_position + 0x2260);
    if (from_hero.z < 0.0f) { from_hero.z *= 0.05f; }
    if (from_hero.z < 0.0f) { z = from_hero.z * 0.02f; } else { z = 0.005f; }
    from_hero.z = z;
    alignment = vec3_dot(&from_hero, &hero_motion);
    dist = vec_length_xy(&from_hero);
    if (3.5f - dist > 0.0f) {
        if (alignment > -0.5f && alignment < 0.0f) { alignment = -0.5f; }
        if (alignment < 0.1f && alignment >= 0.0f) { alignment = 0.1f; }
        strength = (3.5f - dist) / 3.5f;
        dist = vec_length_xy(&hero_motion);
        vec_set_length(&from_hero, &from_hero, dist * strength * 1.6f * alignment);
        vec_add_ab(point, point, &from_hero);
    }
}
/* localdecomp:end func_L01_003D57E8 */

/* localdecomp:start func_L01_003D59C0 */
/* Each record address is an inline argument built in one register (index * sizeof + vars, retail's
 * per-store mul_acc sums); record is formed after the first random call, so 0x60 lives in $s0.
 * Integer record address as entry_00319718 (`level_up_arcs_draw`); inline parameter copy as
 * qcopy_00348A98 (`flux_trail_tube_add`). */
static __inline__ vu0_v4 *rec_vec_003D59C0(u32 addr, s32 off) { return (vu0_v4 *)(addr + off); }
typedef struct {
    /* 0x00 */ vu0_v4 pos;
    /* 0x10 */ vu0_v4 vel;
    /* 0x20 */ vu0_v4 anchor;
    /* 0x30 */ vu0_v4 swing_dir;
    /* 0x40 */ vu0_v4 angles;
    /* 0x50 */ s32 timer;
    /* 0x54 */ u8 phase;
    /* 0x55 */ u8 alpha;
    /* 0x56 */ u8 unk_56[2];
    /* 0x58 */ s32 tilt;
    /* 0x5C */ s32 age;
} FlutterPiece;
/* Initializes piece `index`: a random launch velocity and start position (by kind: a sideways
   burst, or scattered within `radius`), and its random swing rate, fall speed and swing size. */
void flutter_piece_init(FlutterPiecesMoby *moby, s32 index, void *position, void *matrix,
                       f32 launch_speed, f32 radius, f32 swing_rate, f32 swing_size, f32 fall_speed) {
    extern f32 rand_range(f32, f32);
    extern s32 rand_below(s32);
    extern void random_vector_xy(void *, f32);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern void vec_set_length(vu0_v4 *, vu0_v4 *, f32);
    vu0_v4 velocity, point;
    V_3D41E8 *vars = moby->unk_68;
    FlutterPiece *record;
    f32 f;
    switch (vars->kind) {
    case 1:
        velocity.x = rand_range(2.0f, 4.0f) * launch_speed * 0.0200000014f;
        velocity.y = rand_range(3.0f, vars->count + 4.0f) * launch_speed * 0.0200000014f * 0.5f;
        if (rand_below(2)) velocity.y = -velocity.y;
        velocity.z = rand_range(0, 1.0f) * 0.0200000014f;
        *(vu0_q *)&point = *(vu0_q *)position;
        break;
    case 2: case 3: case 4:
        random_vector_xy(&velocity, launch_speed * 4.0f * 0.0200000014f);
        velocity.z = rand_range(0, 4.0f) * 0.0200000014f;
        random_vector_xy(&point, radius);
        point.z = rand_range(0, radius * 0.25f);
        vec_add_ba(&point, &point, position);
        break;
    }
    vec_rotate_by_matrix(&velocity, &velocity, matrix);
    *rec_vec_003D59C0(index * sizeof(FlutterPiece) + (u32)vars, 0x0) = point;
    *rec_vec_003D59C0(index * sizeof(FlutterPiece) + (u32)vars, 0x20) = point;
    *rec_vec_003D59C0(index * sizeof(FlutterPiece) + (u32)vars, 0x30) = velocity;
    *rec_vec_003D59C0(index * sizeof(FlutterPiece) + (u32)vars, 0x10) = velocity;
    *rec_vec_003D59C0(index * sizeof(FlutterPiece) + (u32)vars, 0x40) = ((struct Moby *)moby)->rotation;
    f = rand_range(swing_rate * 0.75f, swing_rate * 1.25f);
    record = (FlutterPiece *)(index * sizeof(FlutterPiece) + (u32)vars);
    record->pos.w = f * 2.0f * 3.14159274f / 50.3333321f;
    record->vel.w = rand_range(fall_speed * 0.75f, fall_speed * 2.0f);
    record->angles.w = rand_range(swing_size * 0.5f, swing_size * 1.5f);
    record->timer = 0;
    record->phase = 0;
    record->age = 0;
    record->tilt = 0;
    record->swing_dir.z = 0;
    record->alpha = 0x7F;
    vec_set_length(&record->swing_dir, &record->swing_dir, 1.0f);
}
/* localdecomp:end func_L01_003D59C0 */

/* localdecomp:start func_L01_003D5C98 */
extern void flutter_piece_init(FlutterPiecesMoby *, s32, void *, void *, f32, f32, f32, f32, f32);

/* Spawns up to 10 fluttering pieces at `pos`, oriented by the source moby. Kind 0 shows the
   moby's own model; other kinds are drawn as quads with one of two textures. Returns the new
   moby, or 0. */
FlutterPiecesMoby *flutter_pieces_spawn(FlutterPiecesMoby *source, vu0_q *pos, s32 count, s32 kind, s32 texture_a, s32 texture_b, u8 hero_pushes,
                        f32 swing_rate, f32 swing_size, f32 fall_speed, f32 launch_speed, f32 radius) {
    FlutterPiecesMoby *moby = ((FlutterPiecesMoby * (*)(s32, s32))moby_spawn)(7181, 1008);
    if (moby) {
        V_3D41E8 *vars;
        s32 i;
        vars = moby->unk_68;
        moby->unk_30 = source->unk_30;
        moby->unk_32 = source->unk_30;
        moby->unk_10 = *pos;
        ((void (*)(FlutterPiecesMoby *, s32, s32))moby_set_state)(moby, 0, -1);
        vars->hero_pushes = hero_pushes;
        vars->kind = kind;
        vars->count = count;
        vars->floor_z = raycast_down_height_front(pos, 0, 0, 0.5f) + 0.1f;
        if (vars->kind == 1) {
            vars->colour = rand_below(2) ? 0x7F205050 : 0x7F50A0A0;
        }
        for (i = 0; i < count && i < 10; i++) {
            flutter_piece_init(moby, i, pos, source->unk_C0, launch_speed, radius, swing_rate, swing_size, fall_speed);
        }
        if (kind == 0) {
            moby->unk_23 = 127;
            moby->unk_31 = 1;
            moby->unk_34 &= ~1;
            moby->unk_7C = (1 << rand_below(4)) - 0x8000;
        } else {
            moby->unk_31 = 0;
            moby->unk_34 |= 1;
            vars->texture_a = texture_a;
            vars->texture_b = texture_b;
            vars->half_width = rand_range(0.06f, 0.1f) * launch_speed;
            vars->half_height = rand_range(0.06f, 0.1f) * launch_speed;
        }
    }
    return moby;
}
/* localdecomp:end func_L01_003D5C98 */

/* localdecomp:start func_L01_003D5ED0 */
extern void vec_rotate_by_matrix(void *, void *, void *);

/* Transforms the local point (x, y, z) by a matrix and adds a center, writing the result to the
   third argument. */
void point_from_local(void *centre, void *matrix, f32 *out, f32 x, f32 y, f32 z) {
    out[0] = x;
    out[1] = y;
    out[2] = z;
    vec_rotate_by_matrix(out, out, matrix);
    vec_add_ba(out, out, centre);
}
/* localdecomp:end func_L01_003D5ED0 */

/* localdecomp:start func_L01_003D5F28 */


extern void fx_quad_setup(Quad_003D4478 *, s32, s32, s32);
extern void point_from_local(void *, void *, f32 *, f32, f32, f32);
extern void fx_quad_draw(Quad_003D4478 *, s32, s32);

/* Draw callback: draws each fluttering piece as a textured quad oriented by its angles, tinted
   by kind and faded by its alpha. */
void flutter_pieces_draw(struct Moby *moby) {
    Quad_003D4478 quad;
    u8 matrix[48];
    FlutterPiecesVars *vars;
    Elem_003D4478 *piece;
    u32 color;
    s32 odd;
    s32 i;

    vars = moby->pvar;
    for (i = 0; i < vars->count && i < 10; i++) {
        piece = &vars->elem[i];
        odd = i % 2;
        quad.uv[0] = 0.0f;
        quad.uv[1] = 0.0f;
        quad.uv[2] = 0.0f;
        quad.uv[3] = 1.0f;
        quad.uv[4] = 1.0f;
        quad.uv[5] = 0.0f;
        quad.uv[6] = 1.0f;
        quad.uv[7] = 1.0f;
        switch (vars->mode) {
        case 1:
            color = vars->color;
            break;
        case 2:
            color = odd ? 0x7F00E7B9 : 0x7F297E38;
            break;
        case 3:
            rand_below(2);
            color = 0x7F54F6D9;
            break;
        default:
            color = 0x7F808080;
            break;
        }
        color &= 0xFFFFFF;
        color += piece->alpha << 24;
        quad.color[3] = color;
        quad.color[2] = color;
        quad.color[1] = color;
        quad.color[0] = color;
        fx_quad_setup(&quad, odd ? vars->unk_3C4 : vars->unk_3C6, 0, 128);
        mat3_from_euler_vu0(matrix, vars->elem[i].mtx);
        point_from_local(piece, matrix, quad.v[0], 0.0f, vars->w, -vars->h);
        point_from_local(piece, matrix, quad.v[1], 0.0f, vars->w, vars->h);
        point_from_local(piece, matrix, quad.v[2], 0.0f, -vars->w, -vars->h);
        point_from_local(piece, matrix, quad.v[3], 0.0f, -vars->w, vars->h);
        fx_quad_draw(&quad, 0, 0);
    }
}
/* localdecomp:end func_L01_003D5F28 */

/* localdecomp:start func_L01_003D6158 */
extern void moby_point_local(void *, void *, f32, f32, f32);
extern FlutterPiecesMoby *flutter_pieces_spawn(FlutterPiecesMoby *o, vu0_q *pos, s32 n, s32 mode, s32 a, s32 b, u8 c, f32 f0, f32 f1, f32 f2, f32 f3, f32 f4);
/* Bursts `count` quad pieces with textures `texture_a` and `texture_b` from a point 0.35 ahead
   of the moby at height `height`, launched at speed `launch_speed`. */
void flutter_burst_spawn(FlutterPiecesMoby *source, s32 texture_a, s32 texture_b, s32 count, s32 unused, f32 launch_speed, f32 height) {
    vu0_q position;

    moby_point_local(source, &position, 0.35f, 0.0f, height);
    flutter_pieces_spawn(source, &position, count, 1, texture_a, texture_b, 1, 0.2f, 1.0f, 0.004f, launch_speed, 0.0f);
}
/* localdecomp:end func_L01_003D6158 */

/* localdecomp:start func_L01_003D6218 */
typedef struct {
    /* 0x00 */ vu0_q velocity;
    /* 0x10 */ u8 spin[16];
    /* 0x20 */ s16 fuse_timer;
    /* 0x22 */ s16 arm_timer;
    /* 0x24 */ s32 big;
    /* 0x28 */ s32 curve_slot;
} Data_003D6218;
typedef struct {
    /* 0x00 */ u8 pad0[16];
    /* 0x10 */ vu0_q position;
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 pad21[11];
    /* 0x2C */ f32 scale;
    /* 0x30 */ u8 opacity;
    /* 0x31 */ u8 pad31;
    /* 0x32 */ s16 group;
    /* 0x34 */ u16 flags;
    /* 0x36 */ u8 pad36[0x68-0x36];
    /* 0x68 */ Data_003D6218 *data;
    /* 0x6C */ u8 pad6C[0xC0-0x6C];
    /* 0xC0 */ u8 matrix[0x30];
    /* 0xF0 */ f32 rotation[4];
} QwackDuckEggMoby;
extern s32 qwack_egg_arm_frames;
__asm__(".extern D_L01_001DF424, 4");
/* Spawns an egg (class 0x1C59) with the given velocity and a random tumble and fuse. `arm_delay`
   adds to the frames before it can touch targets, and `big` selects the big blast. Returns it,
   or 0. */
u8 *duck_egg_spawn(void *position, void *velocity, s32 arm_delay, s32 big, s32 unused) {
    extern struct Moby *moby_spawn(s32, s32);
    extern s32 rand_int(s32, s32);
    extern f32 rand_angle(void);
    extern void mat3_from_euler_vu0(void *, void *);
    extern f32 rand_range(f32, f32);
    extern void quaternion_from_axis_angle(void *, void *, f32);
    extern s32 projectile_curve_acquire(void *, s32, f32, f32, f32);
    extern void moby_update_bounds(void *);
    QwackDuckEggMoby *egg = (QwackDuckEggMoby *)moby_spawn(0x1C59, 0x80);
    Data_003D6218 *vars;
    if (egg) {
        egg->state = 0;
        egg->opacity = egg->group = 255;
        vars = egg->data;
        egg->position = *(vu0_q *)position;
        vars->velocity = *(vu0_q *)velocity;
        vars->fuse_timer = (rand_int(360, 500) * 5 + 2) / 6;
        egg->flags |= 0x100;
        egg->rotation[0] = rand_angle();
        egg->rotation[1] = rand_angle();
        egg->rotation[2] = rand_angle();
        mat3_from_euler_vu0(egg->matrix, egg->rotation);
        { f32 speed = rand_range(0.05235987901687622f, 0.10471975803375244f);
        quaternion_from_axis_angle(vars->spin, egg->matrix + 0x10, speed); }
        vars->big = big;
        vars->arm_timer = arm_delay + (qwack_egg_arm_frames * 5 + 2) / 6;
        egg->scale *= 0.25f;
        vars->curve_slot = projectile_curve_acquire(egg, 0, 1.0f, 1.0f, 1.0f);
        moby_update_bounds(egg);
    }
    return (u8 *)egg;
}
/* localdecomp:end func_L01_003D6218 */

/* localdecomp:start func_L01_003D6398 */
#include "structs/weapon.h"
typedef struct {
    vu0_v4 velocity;
    vu0_v4 spin;
    s16 fuse_timer;
    s16 arm_timer;
    s32 big;
    s32 curve_slot;
} QwackDuckEggVars;
typedef struct {
    /* 0x00 */ s32 w[3];
} Options_003D6398;
extern Options_003D6398 qwack_egg_sweep_options;
extern f32 D_L01_001DF400;
__asm__(".extern D_L01_001DF400, 4");
extern f32 qwack_egg_sweep_radius;
__asm__(".extern D_L01_001DF40C, 4");
extern f32 D_L01_001DF410;
__asm__(".extern D_L01_001DF410, 4");
extern f32 D_L01_001DF420;
__asm__(".extern D_L01_001DF420, 4");
/* A weapon projectile's update (34 places): in flight it moves, spins and sweeps for collisions,
 * steers toward the nearest enemy when its weapon row's level is 2 or more, and explodes on a hit;
 * at that level it also trails particles every frame. */
void qwack_duck_egg_update(struct Moby *moby) {
    extern void gravity_direction(void *, void *, s32);
    extern void vec_copy_unless_flag(void *, void *);
    extern void projectile_curve_update(s32, void *, s32);
    extern f32 vec_length(void *);
    extern void vec_set_length(void *, void *, f32);
    extern void projectile_gravity(void *, void *, f32);
    extern s32 shot_bounce_resolve(EggSweepQuery *, s32);
    extern s32 material_class(s32);
    extern void quat_rotate_vec(void *, void *, void *);
    extern u8 *moby_damage_record(void *);
    extern s32 moby_is_class_500_to_540(void *);
    extern f32 vec_distance(void *, void *);
    extern f32 vec3_dot(void *, void *);
    extern void vec3_cross(void *, void *, void *);
    extern f32 rand_range_signed(f32, f32);
    extern void quaternion_from_axis_angle(void *, void *, f32);
    extern s32 timer_tick_short(void *);
    extern void damage_queue(void *, void *);
    extern void projectile_curve_release(s32);
    extern void gravity_up(void *, void *);
    extern s32 ball_damage(void *, s32, void *, s32, f32);
    extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern u8 *particle_spawn_smoke(void *, s32, void *, u32, s32, f32, f32, f32, f32);
    extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32,
                                 s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                                 s32, s32);
    extern u8 *ball_touched_mobys[];
    extern u8 *particle_type_textures[];
    vu0_v4 up;
    vu0_v4 previous_pos;
    struct QwackDuckEggVars *vars = moby->pvar;

    gravity_direction(&moby->position, &up, 1);
    vec_copy_unless_flag(&moby->position, &moby->position);
    if (moby->state == 0) {
        {
            Options_003D6398 options;
            EggSweepQuery move;
            s32 hits, surface, explode;
            f32 radius;

            previous_pos = moby->position;
            vec_add_ab(&moby->position, &moby->position, &vars->velocity);
            projectile_curve_update(vars->curve_slot, vars, 0);
            vec_set_length(&vars->velocity, &vars->velocity, vec_length(&vars->velocity) * 0.995f);
            projectile_gravity(&moby->position, &vars->velocity, 0.00584f);
            options = qwack_egg_sweep_options;
            move.start = *(vu0_q *)&previous_pos;
            move.end = *(vu0_q *)&moby->position;
            move.velocity = *(vu0_q *)&vars->velocity;
            move.options = options.w;
            move.mode = 3;
            move.radius = qwack_egg_sweep_radius;
            move.factor0 = (D_L01_001DF400 - 1.0f) * 1.2f + 1.0f;
            move.factor1 = 1.5f;
            move.unk_5C = 0.09f;
            move.hit = moby;
            move.flags = 0;
            move.unknown = 0;
            move.unk_58 = 1;
            move.unk_50 = 1;
            hits = shot_bounce_resolve(&move, -1);
            surface = material_class(move.material);
            *(vu0_q *)&moby->position = move.end;
            *(vu0_q *)&vars->velocity = move.velocity;
            quat_rotate_vec(moby->matrix, moby->matrix, vars->quat);
            quat_rotate_vec(&moby->matrix[1], &moby->matrix[1], vars->quat);
            quat_rotate_vec(&moby->matrix[2], &moby->matrix[2], vars->quat);
            if (hits > 0) {
                if ((weapon_table_l01 + item_weapon_rows[0x8F])->gun_level >= 2) {
                    s32 n = ball_damage(&moby->position, 1, (void *)hero_moby, 0, 7.0f);
                    s32 best = -1;
                    if (n != 0) {
                        f32 nearest = 10000.0f;
                        s32 i;
                        for (i = 0; i < n; i++) {
                            struct Moby *t = ball_touched_mobys[i];
                            struct QwackDuckEggRecord *h;
                            if (t->in_view != 0 && !moby_is_class_500_to_540(t) && (h = moby_damage_record(t)) != 0 &&
                                !(h->unk_00 <= 0.0f) && t != 0 && (u8 *)t->pclass != 0 &&
                                t->pclass->kind == 5) {
                                f32 d = vec_distance(&t->position, &moby->position);
                                if (d < nearest) {
                                    nearest = d;
                                    best = i;
                                }
                            }
                        }
                        if (best >= 0) {
                            struct Moby *t = ball_touched_mobys[best];
                            struct QwackDuckEggRecord *h = moby_damage_record(t);
                            vu0_v4 axis, turn, side, to, part, aim;
                            f32 len;
                            axis = t->position;
                            if (level_custom_gravity) {
                                vec_scale(&turn, &t->matrix[2], h->scale);
                                vec_add_ab(&axis, &axis, &turn);
                            } else {
                                axis.z += h->scale;
                            }
                            vec_scale(&turn, &up, vec3_dot(&up, &vars->velocity));
                            vec_sub_ab(&side, &vars->velocity, &turn);
                            len = vec_length(&side);
                            if (len != 0.0f) {
                                f32 dot;
                                vec_sub_ba(&to, &axis, &moby->position);
                                dot = vec3_dot(&to, &up);
                                vec_scale(&part, &up, dot);
                                vec_sub_ab(&aim, &to, &part);
                                if (len < 0.080000006f) {
                                    len = 0.080000006f;
                                }
                                vec_set_length(&aim, &aim, len);
                                vec_add_ab(&vars->velocity, &aim, &turn);
                            }
                        }
                    }
                }
                {
                vu0_v4 axis, turn;
                f32 angle, speed;
                axis = vars->velocity;
                axis.z = 0.0f;
                vec3_cross(&axis, &axis, &up);
                vec_set_length(&axis, &axis, 1.0f);
                angle = rand_range_signed(0.0f, 0.5235988f);
                if (fabs_asm(angle) < 1e-05f) {
                    quaternion_from_axis_angle(&turn, &up, angle);
                    quat_rotate_vec(&axis, &axis, &turn);
                }
                speed = ((f32)vars->fuse_timer + 1.0f) * 0.017453292f * 0.020000001f;
                quaternion_from_axis_angle(vars->quat, &axis, rand_range(speed, speed));
                moby_play_sound(0, 0, moby);
                if (vec_length(&vars->velocity) <= 0.010000001f) {
                    vars->fuse_timer = 0;
                }
                }
            }
            {
                EggHitDamage hit;
                hit.owner = moby;
                hit.flags = 0x01030000;
                hit.unk_20 = 1;
                explode = 0;
                hit.damage = ((struct WeaponRow *)(weapon_table_l01 + item_weapon_rows[0x8F]))->damage;
                hit.dir = vars->velocity;
                vec_set_length(&hit.dir, &hit.dir, 1.0f);
                hit.kind = 3;
                hit.dir.w = 5627.925f;
                hit.count = 1;
                hit.oclass = moby->oclass;
                radius = 2.0f;
                if (vars->big) {
                    radius = 8.0f;
                }
                if (timer_tick_short(&vars->fuse_timer) || (hits > 0 && (u32)(surface - 1) < 2)) {
                    explode = 1;
                } else if (vars->arm_timer == 0) {
                    s32 n = ball_damage(&moby->position, 1, (void *)hero_moby, 0, radius);
                    s32 i;
                    for (i = 0; i < n; i++) {
                        struct Moby *t = ball_touched_mobys[i];
                        struct QwackDuckEggRecord *h = moby_damage_record(t);
                        if (moby_is_class_500_to_540(t) || (h != 0 && 0.0f < h->unk_00 && h->unk_06 == 0)) {
                            s16 c = t->oclass;
                            if (c != 0x189B && c != 0x1BC3) {
                                damage_queue(t, &hit);
                                explode = 1;
                                break;
                            }
                        }
                    }
                } else {
                    if (--vars->arm_timer < 0) {
                        vars->arm_timer = 0;
                    }
                }
                if (explode) {
                    moby_play_sound(1, 0, moby);
                    explosion_spawn(&moby->position, 0, 5, 5, 5, 10, 0, 3, 0.3f, 0.0f, 0.0f, 0.0f,
                                      0, 0, 0, 0, 0, 0, 0x10000, (s32)carry_platform, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                                      0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                    projectile_curve_release(vars->curve_slot);
                    moby_remove(moby);
                    return;
                }
            }
        }
    }
    {
        f32 scale = D_L01_001DF410;
        if (vars->big) {
            scale = D_L01_001DF420;
        }
        if (!level_custom_gravity && !gravity_cylinder_mode) {
            blob_shadow_add(moby, scale);
        }
    }
    if ((weapon_table_l01 + item_weapon_rows[0x8F])->gun_level >= 2) {
        vu0_v4 vel;
        struct ExplosionEffectsRecord2 *p;
        s32 i;
        for (i = 0; i < 1; i++) {
            u32 color;
            u8 *q;
            previous_pos = moby->position;
            previous_pos.x += rand_range(-0.02f, 0.02f);
            previous_pos.y += rand_range(-0.02f, 0.02f);
            previous_pos.z += rand_range(-0.02f, 0.02f);
            gravity_up(&moby->position, &vel);
            vec_scale(&vel, &vel, rand_range(0.4f, 1.0f) * 0.020000001f);
            if (rand_below(4)) {
                color = rand_int(0x40, 0x64) | 0x5F404000;
            } else {
                /* BUG: the limits are the wrong way round, so this gives 150 to 198. */
                color = (rand_int(0x96, 0x64) << 16) | 0x5F002C2C;
            }
            q = particle_spawn_sprite(&previous_pos, &vel, (rand_int(10, 15) * 5 + 2) / 6, color, 1, 0x4F, 0,
                                  58800.0f, 27299.998f, 0.0f, 0);
            if (q != 0) {
                q[2] = *particle_type_textures[0x5B];
            }
        }
        gravity_up(&moby->position, &vel);
        vec_scale(&vel, &vel, rand_range(0.4f, 1.0f) * 0.020000001f);
        previous_pos.x += rand_range(-0.02f, 0.02f);
        previous_pos.y += rand_range(-0.02f, 0.02f);
        previous_pos.z += rand_range(-0.02f, 0.02f);
        {
            s32 count = rand_below(5) + 1;
            f32 size = rand_range(0.25f, 0.4f) * 210000.0f;
            p = particle_spawn_smoke(&previous_pos, count, &vel, rand_int(0x40, 0x50) | 0x404000, 0, 0.0f, 0.99f, 0.995f, size);
        }
        if (p != 0) {
            p->unk_03 = rand_below(2) ? 0x44 : 0x48;
            p->unk_0A = 2;
        }
    }
}
/* localdecomp:end func_L01_003D6398 */

/* localdecomp:start func_L01_003D6F10 */
typedef struct {
    /* 0x00 */ vu0_v4 up;
    /* 0x10 */ vu0_v4 side;
    /* 0x20 */ vu0_v4 points[8];
    /* 0xA0 */ f32 radius;
    /* 0xA4 */ u8 padA4[0x1A];
    /* 0xBE */ u8 own_gravity;
} BlastPointVars;
extern const vu0_v4 zero_vector;
extern vu0_v4 coll_hit_normal;
/* Picks eight points for the explosion, within its radius (the first three within half of it):
   on the ground below the moby, or, in the other gravity mode, around the local up axis. Each
   point's w holds its distance. */
void explosion_place_points(struct Moby *moby) {
    extern f32 raycast_down_height_front(void *, s32, s32, f32);
    extern void vec_set_length(void *, void *, f32);
    extern f32 rand_range(f32, f32);
    extern f32 rand_angle(void);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern f32 vec3_dot(void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern void vec_rotate_axis(void *, void *, void *, f32);
    vu0_v4 offset;
    vu0_v4 position;
    vu0_v4 normal;
    BlastPointVars *vars = moby->pvar;
    f32 half_radius = vars->radius * 0.5f;
    f32 radius, angle, ground_z;
    s32 i;
    s32 j;
    if (vars->own_gravity == 0) {
        ground_z = raycast_down_height_front(&moby->position, 0, 0, 3.0f);
        vec_set_length(&vars->up, &coll_hit_normal, 1.0f);
        vars->up.w = ground_z;
        for (i = 0; i < 8; i++) {
            if (i < 3) radius = rand_range(0.0f, half_radius);
            else radius = rand_range(half_radius, vars->radius);
            angle = rand_angle();
            qzero(&offset);
            offset.x = fast_cos(angle) * radius;
            offset.y = fast_sin(angle) * radius;
            vec_add_ba(&vars->points[i], &offset, &moby->position);
            { f32 height = vars->up.w;
            vars->points[i].w = radius;
            vars->points[i].z = height; }
        }
    } else {
        vu0_q c, p, n, pq;
        pq = *(vu0_q *)&moby->position;
        __asm__("lqc2 %0, %1" : "=j"(c) : "i"(&zero_vector));
        *(vu0_q *)&position = pq;
        __asm__("lqc2 %0, %1" : "=j"(p) : "m"(position));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(n) : "j"(c), "j"(p));
        __asm__("sqc2 %1, %0" : "=m"(normal) : "j"(n));
        vec_scale(&normal, &vars->up, vec3_dot(&vars->up, &normal));
        vec_add_ba(&normal, &position, &normal);
        { vu0_q c2, n2, r2;
            __asm__("lqc2 %0, %1" : "=j"(c2) : "i"(&zero_vector));
            __asm__("lqc2 %0, %1" : "=j"(n2) : "m"(normal));
            __asm__("vsub.xyz %0, %1, %2" : "=j"(r2) : "j"(c2), "j"(n2));
            __asm__("sqc2 %1, %0" : "=m"(normal) : "j"(r2));
        }
        vec_set_length(&normal, &normal, 1.0f);
        vars->side = normal;
        for (j = 0; j < 8; j++) {
            qzero(&offset);
            vec_rotate_axis(&offset, &normal, &vars->up, rand_angle());
            if (j < 3) radius = rand_range(0.0f, half_radius);
            else radius = rand_range(half_radius, vars->radius);
            vec_scale(&offset, &offset, radius);
            vec_add_ab(&vars->points[j], &offset, &moby->position);
            vars->points[j].w = radius;
        }
    }
}
/* localdecomp:end func_L01_003D6F10 */
