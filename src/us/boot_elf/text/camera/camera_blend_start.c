#include "common.h"
#include "names/us/boot_elf.h"

/* NTSC-U counterpart of func_00383C10 (boot_elf). */
typedef struct { u8 pad0[0x50]; void *f50; u8 pad54[0x460 - 0x54]; } CameraViewSlot;
extern CameraViewSlot camera_view_slots_us[];
extern void vec_set_length(s32 a, s32 b, f32 x);
extern void vec_set_length(s32 a, s32 b, f32 x);
extern void camera_blend_orbit_setup();
typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_U_00383C18 */
typedef struct { f32 f0,f4,f8,fC,f10,f14,f18,f1C; } CameraBlendProgress;
typedef struct { s32 pad[3]; s32 ticks; f32 rate; s32 counter; } CameraBlendTiming;
typedef struct { s16 state; u8 previous, mode; u8 pad[12]; CameraBlendProgress a; u128_t q30,q40,q50,q60; CameraBlendTiming r; } CameraBlendStartStateUs;
void camera_blend_start_boot_us(u8 *obj) {
    extern void camera_blend_to_hero_relative(s32);
    extern void camera_blend_pose_from_world(s32);
    extern void camera_blend_pose_to_world(s32);
    extern void vec_set_length(s32, s32, f32);
    extern void camera_blend_orbit_setup();
    extern void matrix_rotation_to_quaternion(void *, void *);
    u128_t v[3];
    s32 idx = *(s32 *)(obj+0x94);
    u8 *p = (u8 *)&camera_view_slots_us[idx];
    CameraBlendStartStateUs *s = (CameraBlendStartStateUs *)(p+0x2A0);
    if (s->state == 1) {
        if (s->mode == 0) {
            *(u128_t *)(p+0x2F0)=*(u128_t *)(obj+0x30);
            matrix_rotation_to_quaternion(p+0x300,obj);
        } else if (s->mode == 2) {
            *(u128_t *)(p+0x360)=*(u128_t *)(obj+0x30);
            matrix_rotation_to_quaternion(p+0x370,obj);
            camera_blend_to_hero_relative(idx);
        } else {
            vec_set_length((s32)&v[0],*(s32 *)(p+0x240)+0xC0,1.0f);
            vec_set_length((s32)&v[1],*(s32 *)(p+0x240)+0xD0,1.0f);
            vec_set_length((s32)&v[2],*(s32 *)(p+0x240)+0xE0,1.0f);
            camera_blend_orbit_setup(p+0x310,obj+0x30,*(s32 *)(p+0x50)+0x30,&v[0],&v[1],&v[2]);
            matrix_rotation_to_quaternion(p+0x350,obj);
            *(u128_t *)(p+0x370)=*(u128_t *)(p+0x350);
        }
    } else {
        if (s->mode==2) {
            camera_blend_pose_from_world(idx);
            camera_blend_to_hero_relative(idx);
        } else if (s->mode==1) {
            camera_blend_pose_from_world(idx);
            *(u128_t *)(p+0x350)=*(u128_t *)(p+0x370);
        } else if (s->mode==0) {
            camera_blend_pose_to_world(idx);
        }
    }
    s->state=3;
    s->previous=s->mode;
    if(s->mode==0) {
        CameraBlendProgress *a=&s->a;
        a->f10=a->f1C;
        a->f14=a->f18;
        a->f1C=0;
        s->q40=s->q50;
        s->a.f0=a->fC;
        a->fC=0;
        a->f4=a->f8;
        s->q30=s->q60;
    } else {
        CameraBlendTiming *r=&s->r;
        r->counter++;
        r->ticks=r->counter;
        r->rate=1.0f/r->ticks;
    }
}
/* localdecomp:end func_U_00383C18 */
