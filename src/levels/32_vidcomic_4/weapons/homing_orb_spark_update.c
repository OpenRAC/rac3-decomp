#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_4.h"
#include "structs/moby.h"
#include "structs/vidcomic_4_records.h"
#include "structs/sound.h"

/* declared by functions of L32_003C4E00.c, which this file was cut from */
void moby_set_state(void *, s32, s32);
void homing_orb_launch(void *);
extern s32 homing_orb_spark_emitter;
extern f32 homing_orb_base_radius;
extern s32 moby_state_entered(struct Moby *);
extern s32 timer_tick(void *);
extern u8 sound_slots_base[];

/* localdecomp:start func_L32_003C5280 */
extern void particle_emitter_update(void *, void *);
extern f32 cycle_phase_curve(s32, s32, s32, f32, f32, f32);
extern f32 lerp(f32, f32, f32);
extern s32 class_sound_play(s32, s32, s32, s32);
extern f32 angle_add(f32, f32);
extern void vidcomic_light_update(void *, void *, s32, f32, f32);
extern void moby_set_state(void *, s32, s32);
__asm__(".extern D_L32_001E25F8, 16");
extern s32 ring_boss_frame_counter;
__asm__(".extern D_L32_001DF9C0, 16");
extern s32 homing_orb_launch_frames;
__asm__(".extern D_L32_001DF3B8, 4");
extern s32 homing_orb_pulse_period;
__asm__(".extern D_L32_001DF3AC, 4");
extern f32 homing_orb_pulse_radius;
__asm__(".extern D_L32_001DF3A8, 4");
__asm__(".extern D_L32_001DF3A4, 4");
extern f32 homing_orb_light_size;
__asm__(".extern D_L32_001DF398, 4");
extern s32 homing_orb_launch_color;
__asm__(".extern D_L32_001DF3E8, 4");
extern f32 homing_orb_spin_speed;
__asm__(".extern D_L32_001DF428, 4");

/* State 3 of the orb, its launch: on entry sets a timer and emits particles, pulses the size,
   keeps its sound and light, and starts the chase when the timer ends. */
void homing_orb_launch(void *moby_ptr) {
    struct Moby *moby = moby_ptr;
    struct HomingOrbLaunchVars *pvars;
    struct SoundSlot *sound_slot;
    s32 slot;

    pvars = moby->pvar;
    if (moby_state_entered(moby) != 0) {
        pvars->unk_18 = homing_orb_launch_frames;
        particle_emitter_update(&homing_orb_spark_emitter, moby);
    }
    pvars->unk_10 = lerp(homing_orb_pulse_radius, homing_orb_base_radius,
        cycle_phase_curve(1, 0, 5, (f32)ring_boss_frame_counter, (f32)homing_orb_pulse_period, 1.0f));

    slot = pvars->sound;
    if (slot == -1) {
        pvars->sound = class_sound_play(10, 4, (s32)moby, 0x19D1);
    } else {
        sound_slot = sound_slots_base + (slot << 7);
        if (sound_slot->owner != moby || sound_slot->state == 0) {
            pvars->sound = class_sound_play(10, 4, moby, 0x19D1);
        }
    }
    vidcomic_light_update(&moby->position, pvars->light_handle, homing_orb_launch_color, homing_orb_light_size, homing_orb_light_size);
    pvars->angle = angle_add(pvars->angle, homing_orb_spin_speed);
    if (timer_tick(&pvars->unk_18) != 0) {
        moby_set_state(moby, 2, -1);
    }
}
/* localdecomp:end func_L32_003C5280 */

/* localdecomp:start func_L32_003C53A0 */
#include "vu0.h"
extern f32 homing_orb_spark_size_min, homing_orb_spark_size_max;
extern u8 homing_orb_spark_blend;
extern s32 homing_orb_spark_texture_indices[2];
extern u8 *homing_orb_spark_texture_list[];
extern s32 homing_orb_spark_spin_range,homing_orb_spark_drift_frames_min,homing_orb_spark_drift_frames_max;
extern f32 homing_orb_spark_drift_speed_min,homing_orb_spark_drift_speed_max,homing_orb_spark_hero_pull_center,homing_orb_spark_hero_pull_edge,homing_orb_spark_explode_speed;
extern s32 homing_orb_spark_color_period,homing_orb_spark_color_a_from,homing_orb_spark_color_a_to,homing_orb_spark_color_b_from,homing_orb_spark_color_b_to;
extern vu0_v4 hero_position;
__asm__(".extern D_L32_001DF9C0, 16");
__asm__(".extern D_L32_001DF3B8, 4");
__asm__(".extern D_L32_001DF3E8, 4");
__asm__(".extern D_L32_001DF404, 4");
__asm__(".extern D_L32_001DF400, 4");
__asm__(".extern D_L32_001DF3F8, 1");
__asm__(".extern D_L32_001DF410, 8");
__asm__(".extern D_L32_001DF3FC, 4");
__asm__(".extern D_L32_001DF3D4, 4");
__asm__(".extern D_L32_001DF3D0, 4");
__asm__(".extern D_L32_001DF3CC, 4");
__asm__(".extern D_L32_001DF3C8, 4");
__asm__(".extern D_L32_001DF3C4, 4");
__asm__(".extern D_L32_001DF3C0, 4");
__asm__(".extern D_L32_001DF3F4, 4");
__asm__(".extern D_L32_001DF420, 4");
__asm__(".extern D_L32_001DF3D8, 4");
__asm__(".extern D_L32_001DF3DC, 4");
__asm__(".extern D_L32_001DF3E0, 4");
__asm__(".extern D_L32_001DF3E4, 4");
typedef struct HomingOrbSparkInfo {
    u8 *owner;
    s32 w;
    s16 unk_08;
    u16 unk_0A;
    s16 unk_0C;
    s16 unk_0E;
    f32 angle;
    f32 unk_14;
    f32 position_x;
    f32 position_z;
} HomingOrbSparkInfo;
typedef struct HomingOrbSparkParticle {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    s32 color;
    u8 unk_08;
    u8 unk_09;
    u16 counter;
    f32 unk_0C;
    vu0_v4 pos;
} HomingOrbSparkParticle;
/* Particle update for the sparks swirling around the homing orb. Each one wanders within the
   orb's radius and is drawn toward the hero's side while the orb launches or chases, falls
   inward as it explodes, and cycles between colors. */
void homing_orb_spark_update(HomingOrbSparkParticle *particle,HomingOrbSparkInfo *info) {
    extern void rand_direction(void *,f32,f32);
    extern s32 rand_int(s32,s32);
    extern f32 rand_range(f32,f32);
    extern s32 timer_tick_short(void *);
    extern f32 angle_wrap_front(f32);
    extern void follow_coordinate_delta(void *,void *,f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern f32 vec_length(void *);
    extern void vec_set_length(void *,void *,f32);
    extern void vec_rotate_axis(void *,void *,void *,f32);
    extern f32 vec_distance(void *,void *);
    extern s32 colour_lerp(s32,s32,f32);
    struct Moby *owner;
    struct HomingOrbSparkVars *pvars;
    s32 emitter;
    vu0_v4 offset,turned,to_hero,step;
    f32 length,phase,weight;
    s32 c1,c2,color;
    if (!info) return;
    owner=info->owner;
    emitter=info->w;
    pvars=owner->pvar;
    if (!owner || !pvars || !emitter) return;
    if (info->unk_0A&1) {
        rand_direction(&particle->pos,0.0f,pvars->length);
        vec_add_ba(&particle->pos, &particle->pos, &owner->position);
        particle->color=homing_orb_launch_color;
        info->unk_0C=0;
        info->position_x=owner->position.x;
        info->position_z=owner->position.z;
        particle->unk_08=rand_int(0,255);
        particle->unk_0C=rand_range(homing_orb_spark_size_min,homing_orb_spark_size_max);
        particle->unk_03=homing_orb_spark_blend;
        { s32 i=homing_orb_spark_texture_indices[rand_int(0,2)]; particle->unk_02=homing_orb_spark_texture_list[0][i]; }
    }
    { s32 k=homing_orb_spark_spin_range; particle->unk_08=(particle->unk_08+(info->unk_0E%(k*2)-k))%256; }
    if (timer_tick_short(&info->unk_0C)) {
        if (owner->state==2 || owner->state==3) {
            info->unk_0C=rand_int(homing_orb_spark_drift_frames_min,homing_orb_spark_drift_frames_max);
            info->angle=angle_wrap_front(rand_range(0.0f,6.2831855f));
            info->unk_14=rand_range(homing_orb_spark_drift_speed_min,homing_orb_spark_drift_speed_max);
        }
    }
    if (owner->state==2 || owner->state==3) {
        particle->counter+=1;
    }
    if (owner->state==2 || owner->state==3) {
        {
            follow_coordinate_delta(&particle->pos,&info->position_x,owner->position.x);
            follow_coordinate_delta(&particle->pos.z,&info->position_z,owner->position.z);
            step.x=fast_cos(info->angle)*info->unk_14;
            step.z=fast_sin(info->angle)*info->unk_14;
            step.y=0;
            vec_add_ab(&particle->pos, &particle->pos, &step);
            vec_sub_ba(&offset, &particle->pos, &owner->position);
            if (vec_length(&offset)<pvars->length) length=vec_length(&offset);
            else length=pvars->length;
            vec_set_length(&offset,&offset,length);
            vec_add_ba(&particle->pos, &owner->position, &offset);
            vec_sub_ab(&to_hero, &hero_position, &owner->position);
            vec_set_length(&to_hero,&to_hero,1.0f);
            vec_sub_ba(&offset, &particle->pos, &owner->position);
            vec_rotate_axis(&turned,&offset,&to_hero,lerp(homing_orb_spark_hero_pull_center,homing_orb_spark_hero_pull_edge,vec_length(&offset)/ pvars->length));
            vec_add_ab(&particle->pos, &owner->position, &turned);
        }
    } else if (owner->state==1) {
        {
            vec_sub_ba(&offset, &particle->pos, &owner->position);
            vec_set_length(&offset,&offset,homing_orb_spark_explode_speed);
            vec_add_ab(&particle->pos, &particle->pos, &offset);
        }
    }
    weight=(f32)(u8)info->unk_0E*0.00390625f;
    phase=(f32)(ring_boss_frame_counter%homing_orb_spark_color_period)/(f32)homing_orb_spark_color_period+vec_distance(&particle->pos,&owner->position)/ pvars->length;
    phase-=cvtsw_asm(cvtws_asm(phase));
    c1=colour_lerp(homing_orb_spark_color_a_from,homing_orb_spark_color_a_to,weight);
    c2=colour_lerp(homing_orb_spark_color_b_from,homing_orb_spark_color_b_to,weight);
    color=colour_lerp(c2,c1,fast_sin(angle_wrap_front(phase*6.2831855f))*0.5f+0.5f);
    if (owner->state==3) {
        s32 c3=colour_lerp(color,homing_orb_launch_color,(f32)pvars->unk_18/(f32)homing_orb_launch_frames);
        particle->color=c3;
        particle->color=(c3&0xffffff)|((s32)((f32)(homing_orb_launch_frames-pvars->unk_18)*128.0f/(f32)homing_orb_launch_frames)<<24);
    } else if (owner->state==2) {
        particle->color=(color&0xffffff)|0x80000000;
    } else if (owner->state==1) {
        particle->color=color;
        particle->color=(color&0xffffff)|((s32)((f32)(s16)particle->counter*128.0f/(f32)info->unk_08)<<24);
    }
}
/* localdecomp:end func_L32_003C53A0 */
