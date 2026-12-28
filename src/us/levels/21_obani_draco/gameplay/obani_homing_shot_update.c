#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_21.h"
#include "names/us/levels/shared.h"
#include "pvars/obani_draco.h"
#include "structs/moby.h"

#include "vu0.h"
#include "vu0.h"
#include "structs/obani_draco_records.h"
extern void moby_remove_us(void *);
extern void vec_scale_us(void *,void *,float);
extern void damage_info_fill_unpushed(void *,void *,int,float);
extern int coll_line_us(void *,void *,int,void *,void *);

/* localdecomp:start func_L21_003AF770 */
extern s32 moby_state_entered(void *);
extern void moby_play_sound_us(s32, s32, void *);
extern void class_sounds_stop(s32, void *);
extern f32 vec3_dot_us(void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern void ball_damage_us(void *, s32, void *, void *, f32);
extern void draw_callback_add(void *, void *);
void obani_homing_shot_draw_us(u8 *arg0);
extern f32 obani_homing_shot_probe_drop_us; __asm__(".extern D_L21_001DE2A0, 4");


/* Update of a homing shot: turns its heading slightly toward the target while the target is
   ahead, moves it, sweeps for hits and queues its draw. Removes it after 300 frames. */
void obani_homing_shot_update_us(struct Moby *self) {
    struct ObaniHomingShotVars *p;
    vu0_v4 start;
    vu0_v4 low;
    vu0_v4 d;
    u8 buf[0x30];
    f32 f;

    p = self->pvar;
    if (moby_state_entered(self)) {
        moby_play_sound_us(0, 4, self);
    }
    p->timer++;
    if (p->timer > 0x12C) {
        class_sounds_stop(0, self);
        moby_remove_us(self);
        return;
    }
    start = self->position;
    vec_sub_ba(&d, (u8 *)p->target + 0x10, &self->position);
    if (vec3_dot_us(self->matrix, &d) > 0.0f) {
        f = angle_sub_us(fast_atan2_us(((struct Moby *)p->target)->position.x - self->position.x,
                                        ((struct Moby *)p->target)->position.y - self->position.y),
                          self->rotation.z);
        if (f > (DEG_TO_RAD(15.0f) * NTSC_FRAME_TIME)) {
            f = DEG_TO_RAD(15.0f) * NTSC_FRAME_TIME;
        } else if (f < -(DEG_TO_RAD(15.0f) * NTSC_FRAME_TIME)) {
            f = -(DEG_TO_RAD(15.0f) * NTSC_FRAME_TIME);
        }
        self->rotation.z = angle_add_us(self->rotation.z, f);
    }
    p->velocity = self->matrix[0];
    vec_scale_us(&p->velocity, &p->velocity, p->unk_2C);
    vec_add_ba(&self->position, &p->velocity, &self->position);
    damage_info_fill_unpushed(buf, self, 0x10001, p->damage);
    coll_line_us(&start, &self->position, 0x10, self->parent, buf);
    low = self->position;
    low.z -= obani_homing_shot_probe_drop_us;
    ball_damage_us(&low, 0, self->parent, buf, 0.5f);
    draw_callback_add(obani_homing_shot_draw_us, self);
}
/* localdecomp:end func_L21_003AF770 */
