#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"

/* declared by functions of L32_003C4E00.c, which this file was cut from */
void moby_set_state(void *, s32, s32);
void homing_orb_launch(void *);
extern s32 homing_orb_spark_emitter;
extern f32 homing_orb_base_radius;
extern s32 moby_state_entered(u8 *);
extern s32 timer_tick(void *);
extern u8 sound_slots_base[];

/* localdecomp:start func_L32_003C5280 */
extern s32 moby_state_entered(u8 *);
extern void particle_emitter_update(void *, void *);
extern f32 cycle_phase_curve(s32, s32, s32, f32, f32, f32);
extern f32 lerp(f32, f32, f32);
extern s32 class_sound_play(s32, s32, s32, s32);
extern f32 angle_add(f32, f32);
extern s32 timer_tick(void *);
extern void vidcomic_light_update(void *, void *, s32, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern u8 sound_slots_base[];
extern s32 homing_orb_spark_emitter;
__asm__(".extern D_L32_001E25F8, 16");
extern s32 ring_boss_frame_counter;
__asm__(".extern D_L32_001DF9C0, 16");
extern s32 homing_orb_launch_frames;
__asm__(".extern D_L32_001DF3B8, 4");
extern s32 homing_orb_pulse_period;
__asm__(".extern D_L32_001DF3AC, 4");
extern f32 homing_orb_pulse_radius;
__asm__(".extern D_L32_001DF3A8, 4");
extern f32 homing_orb_base_radius;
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
    u8 *moby = moby_ptr;
    u8 *pvars;
    u8 *sound_slot;
    s32 slot;

    pvars = *(u8 **)(moby + 0x68);
    if (moby_state_entered(moby) != 0) {
        *(s32 *)(pvars + 0x18) = homing_orb_launch_frames;
        particle_emitter_update(&homing_orb_spark_emitter, moby);
    }
    *(f32 *)(pvars + 0x10) = lerp(homing_orb_pulse_radius, homing_orb_base_radius,
        cycle_phase_curve(1, 0, 5, (f32)ring_boss_frame_counter, (f32)homing_orb_pulse_period, 1.0f));

    slot = *(s32 *)(pvars + 0x20);
    if (slot == -1) {
        *(s32 *)(pvars + 0x20) = class_sound_play(10, 4, (s32)moby, 0x19D1);
    } else {
        sound_slot = sound_slots_base + (slot << 7);
        if (*(s32 *)(sound_slot + 0xDC) != (s32)moby || *(u8 *)(sound_slot + 0xD0) == 0) {
            *(s32 *)(pvars + 0x20) = class_sound_play(10, 4, (s32)moby, 0x19D1);
        }
    }
    vidcomic_light_update(moby + 0x10, pvars + 0x14, homing_orb_launch_color, homing_orb_light_size, homing_orb_light_size);
    *(f32 *)(pvars + 0x1C) = angle_add(*(f32 *)(pvars + 0x1C), homing_orb_spin_speed);
    if (timer_tick(pvars + 0x18) != 0) {
        moby_set_state(moby, 2, -1);
    }
}
/* localdecomp:end func_L32_003C5280 */

/* localdecomp:start func_L32_003C53A0 */
#include "vu0.h"
typedef struct Vec_003C53A0 { f32 x,y,z,w; } __attribute__((aligned(16))) Vec_003C53A0;
extern f32 homing_orb_spark_size_min, homing_orb_spark_size_max;
extern u8 homing_orb_spark_blend;
extern s32 homing_orb_spark_texture_indices[2];
extern u8 *homing_orb_spark_texture_list[];
extern s32 homing_orb_spark_spin_range,homing_orb_spark_drift_frames_min,homing_orb_spark_drift_frames_max;
extern f32 homing_orb_spark_drift_speed_min,homing_orb_spark_drift_speed_max,homing_orb_spark_hero_pull_center,homing_orb_spark_hero_pull_edge,homing_orb_spark_explode_speed;
extern s32 homing_orb_spark_color_period,homing_orb_spark_color_a_from,homing_orb_spark_color_a_to,homing_orb_spark_color_b_from,homing_orb_spark_color_b_to;
extern Vec_003C53A0 hero_position;
extern s32 ring_boss_frame_counter;
__asm__(".extern D_L32_001DF9C0, 16");
extern s32 homing_orb_launch_frames;
__asm__(".extern D_L32_001DF3B8, 4");
extern s32 homing_orb_launch_color;
__asm__(".extern D_L32_001DF3E8, 4");
extern f32 lerp(f32, f32, f32);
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
    s16 f8;
    u16 fA;
    s16 fC;
    s16 fE;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
} HomingOrbSparkInfo;
typedef struct HomingOrbSparkParticle {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    s32 f4;
    u8 f8;
    u8 f9;
    u16 fA;
    f32 fC;
    Vec_003C53A0 pos;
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
    u8 *owner,*pvars;
    s32 emitter;
    Vec_003C53A0 offset,turned,to_hero,step;
    f32 length,phase,weight;
    s32 c1,c2,color;
    if (!info) return;
    owner=info->owner;
    emitter=info->w;
    pvars=*(u8 **)(owner+0x68);
    if (!owner || !pvars || !emitter) return;
    if (info->fA&1) {
        rand_direction(&particle->pos,0.0f,*(f32 *)(pvars+0x10));
        vec_add_ba(&particle->pos, &particle->pos, owner+0x10);
        particle->f4=homing_orb_launch_color;
        info->fC=0;
        info->f18=*(f32 *)(owner+0x10);
        info->f1C=*(f32 *)(owner+0x18);
        particle->f8=rand_int(0,255);
        particle->fC=rand_range(homing_orb_spark_size_min,homing_orb_spark_size_max);
        particle->f3=homing_orb_spark_blend;
        { s32 i=homing_orb_spark_texture_indices[rand_int(0,2)]; particle->f2=homing_orb_spark_texture_list[0][i]; }
    }
    { s32 k=homing_orb_spark_spin_range; particle->f8=(particle->f8+(info->fE%(k*2)-k))%256; }
    if (timer_tick_short(&info->fC)) {
        if (owner[0x20]==2 || owner[0x20]==3) {
            info->fC=rand_int(homing_orb_spark_drift_frames_min,homing_orb_spark_drift_frames_max);
            info->f10=angle_wrap_front(rand_range(0.0f,6.2831855f));
            info->f14=rand_range(homing_orb_spark_drift_speed_min,homing_orb_spark_drift_speed_max);
        }
    }
    if (owner[0x20]==2 || owner[0x20]==3) {
        particle->fA+=1;
    }
    if (owner[0x20]==2 || owner[0x20]==3) {
        {
            follow_coordinate_delta(&particle->pos,&info->f18,*(f32 *)(owner+0x10));
            follow_coordinate_delta(&particle->pos.z,&info->f1C,*(f32 *)(owner+0x18));
            step.x=fast_cos(info->f10)*info->f14;
            step.z=fast_sin(info->f10)*info->f14;
            step.y=0;
            vec_add_ab(&particle->pos, &particle->pos, &step);
            vec_sub_ba(&offset, &particle->pos, owner+0x10);
            if (vec_length(&offset)<*(f32 *)(pvars+0x10)) length=vec_length(&offset);
            else length=*(f32 *)(pvars+0x10);
            vec_set_length(&offset,&offset,length);
            vec_add_ba(&particle->pos, owner+0x10, &offset);
            vec_sub_ab(&to_hero, &hero_position, owner+0x10);
            vec_set_length(&to_hero,&to_hero,1.0f);
            vec_sub_ba(&offset, &particle->pos, owner+0x10);
            vec_rotate_axis(&turned,&offset,&to_hero,lerp(homing_orb_spark_hero_pull_center,homing_orb_spark_hero_pull_edge,vec_length(&offset)/ *(f32 *)(pvars+0x10)));
            vec_add_ab(&particle->pos, owner+0x10, &turned);
        }
    } else if (owner[0x20]==1) {
        {
            vec_sub_ba(&offset, &particle->pos, owner+0x10);
            vec_set_length(&offset,&offset,homing_orb_spark_explode_speed);
            vec_add_ab(&particle->pos, &particle->pos, &offset);
        }
    }
    weight=(f32)(u8)info->fE*0.00390625f;
    phase=(f32)(ring_boss_frame_counter%homing_orb_spark_color_period)/(f32)homing_orb_spark_color_period+vec_distance(&particle->pos,owner+0x10)/ *(f32 *)(pvars+0x10);
    phase-=cvtsw_asm(cvtws_asm(phase));
    c1=colour_lerp(homing_orb_spark_color_a_from,homing_orb_spark_color_a_to,weight);
    c2=colour_lerp(homing_orb_spark_color_b_from,homing_orb_spark_color_b_to,weight);
    color=colour_lerp(c2,c1,fast_sin(angle_wrap_front(phase*6.2831855f))*0.5f+0.5f);
    if (owner[0x20]==3) {
        s32 c3=colour_lerp(color,homing_orb_launch_color,(f32)*(s32 *)(pvars+0x18)/(f32)homing_orb_launch_frames);
        particle->f4=c3;
        particle->f4=(c3&0xffffff)|((s32)((f32)(homing_orb_launch_frames-*(s32 *)(pvars+0x18))*128.0f/(f32)homing_orb_launch_frames)<<24);
    } else if (owner[0x20]==2) {
        particle->f4=(color&0xffffff)|0x80000000;
    } else if (owner[0x20]==1) {
        particle->f4=color;
        particle->f4=(color&0xffffff)|((s32)((f32)(s16)particle->fA*128.0f/(f32)info->f8)<<24);
    }
}
/* localdecomp:end func_L32_003C53A0 */
