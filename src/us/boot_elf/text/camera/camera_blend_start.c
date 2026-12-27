#include "common.h"
#include "names/us/boot_elf.h"
#include "structs/boot_elf_records.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_camera.h"
#include "structs/camera_types.h"

/*
 * NTSC-U version of `camera_blend_start` in
 * src/boot_elf/text/camera/camera_blend_to_hero_relative.c: (boot_elf).
 */
extern struct CameraViewSlots camera_view_slots_us[];
extern void vec_set_length(s32 a, s32 b, f32 x);
extern void camera_blend_orbit_setup();

/* localdecomp:start func_U_00383C18 */
/* Sets up the current blend for the player of camera cam. A newly requested blend (state 1)
   records cam's pose as the target of its mode; a change of mode on a running blend converts the
   stored pose. The blend is then marked running, and the pending progress values (mode 0) or the
   frame count (modes 1 and 2) are set. */
void camera_blend_start_boot_us(struct Moby *obj) {
    extern void camera_blend_to_hero_relative(s32);
    extern void camera_blend_pose_from_world(s32);
    extern void camera_blend_pose_to_world(s32);
    extern void vec_set_length(s32, s32, f32);
    extern void camera_blend_orbit_setup();
    extern void matrix_rotation_to_quaternion(void *, void *);
    vu0_q v[3];
    s32 idx = *(s32 *)&obj->prev_state;
    struct CameraViewRecord *p = (struct CameraViewRecord *)&camera_view_slots_us[idx];
    CameraBlendStartStateUs *s = (CameraBlendStartStateUs *)&p->unk_244[92];
    if (s->state == 1) {
        if (s->mode == 0) {
            *(vu0_q *)&p->centre=*(vu0_q *)&obj->update_dist;
            matrix_rotation_to_quaternion(p->quat,obj);
        } else if (s->mode == 2) {
            *(vu0_q *)&p->centre2=*(vu0_q *)&obj->update_dist;
            matrix_rotation_to_quaternion(&p->quat_370,obj);
            camera_blend_to_hero_relative(idx);
        } else {
            vec_set_length((s32)&v[0],p->unk_240+0xC0,1.0f);
            vec_set_length((s32)&v[1],p->unk_240+0xD0,1.0f);
            vec_set_length((s32)&v[2],p->unk_240+0xE0,1.0f);
            camera_blend_orbit_setup(p->unk_310,(u8 *)obj+0x30,p->unk_50+0x30,&v[0],&v[1],&v[2]);
            matrix_rotation_to_quaternion(&p->quat_350,obj);
            p->quat_370=p->quat_350;
        }
    } else {
        if (s->mode==2) {
            camera_blend_pose_from_world(idx);
            camera_blend_to_hero_relative(idx);
        } else if (s->mode==1) {
            camera_blend_pose_from_world(idx);
            p->quat_350=p->quat_370;
        } else if (s->mode==0) {
            camera_blend_pose_to_world(idx);
        }
    }
    s->state=3;
    s->previous=s->mode;
    if(s->mode==0) {
        CameraBlendProgress *a=&s->a;
        a->unk_10=a->unk_1C;
        a->unk_14=a->unk_18;
        a->unk_1C=0;
        s->unk_40=s->unk_50;
        s->a.unk_00=a->unk_0C;
        a->unk_0C=0;
        a->unk_04=a->unk_08;
        s->unk_30=s->unk_60;
    } else {
        CameraBlendTiming *r=&s->r;
        r->counter++;
        r->ticks=r->counter;
        r->rate=1.0f/r->ticks;
    }
}
/* localdecomp:end func_U_00383C18 */
