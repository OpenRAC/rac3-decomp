#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "pvars/holostar_studios_clank.h"
#include "structs/moby.h"


/* localdecomp:start func_L23_003A91E8 */
#include "vu0.h"
#include "structs/hero.h"
extern struct Hero hero_us;
extern f32 dist2_xy(void *, void *);
extern void moby_set_state(void *, s32, s32);
void homing_shooter_check_destroy(struct Moby *self);
void homing_shooter_init(struct Moby *a0);
void homing_shooter_fire(struct Moby *self);
void homing_shooter_explode(struct Moby *a0);
extern s32 frame_counter_holostar;
__asm__(".extern D_L23_001DECC0, 16");
extern struct Moby *coll_hit_moby_holostar[];
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void walker_step_in_place();
extern f32 fast_atan2_us(f32, f32);
extern void angle_approach(void *a0, f32 f12, f32 f13, f32 f14, f32 f15, void *a1, s32 a2);
extern f32 angle_between_us(f32, f32);
extern s32 moby_state_entered(struct Moby *);
extern void draw_callback3_add(void *, struct Moby *);
extern s32 timer_tick_us(void *);
void homing_shooter_mark_draw(u8 *self);

/* Update of a stationary enemy that fires homing shots: it waits until it has a clear line to the
   hero, turns to face him, fires, and pauses before aiming again. When it is destroyed it only
   queues its mark on the ground. */
void homing_shooter_update(struct Moby *self)
{
    struct HomingShooterVars *v = self->pvar;
    vu0_v4 p;
    f32 ang;
    u8 *pos;

    if (self->state != 4)
        homing_shooter_check_destroy(self);
    switch (self->state) {
    case 0:
        homing_shooter_init(self);
        break;
    case 1:
        if ((frame_counter_holostar & 0xF) == (((s32)self >> 8) & 0xF) &&
            dist2_xy(&self->position, &hero_us.pos) < 800.0f) {
            p = *(vu0_v4 *)&self->position;
            p.z += 1.5f;
            if (coll_line_us(&p, &hero_us.pickup_point, 0, self, 0) == 0 || coll_hit_moby_holostar[0] == hero_us.body_moby)
                moby_set_state(self, 2, -1);
        }
        walker_step_in_place(self);
        break;
    case 2:
        ang = fast_atan2_us(hero_us.pos.x - self->position.x, hero_us.pos.y - self->position.y);
        angle_approach(&self->rotation.z, ang, DEG_TO_RAD(6.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(6.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME, &v->top, 0);
        self->position = v->position;
        if (dist2_xy(&self->position, &hero_us.pos) > 800.0f)
            moby_set_state(self, 1, -1);
        if (angle_between_us(self->rotation.z, ang) < DEG_TO_RAD(5.0f)) {
            if (fabs_asm(v->top) < (DEG_TO_RAD(2.5f) * NTSC_FRAME_TIME)) {
                v->top = 0.0f;
                moby_set_state(self, 3, -1);
            }
        }
        break;
    case 3:
        if (moby_state_entered(self) != 0)
            homing_shooter_fire(self);
        pos = &self->position;
        *(vu0_q *)pos = *(vu0_q *)&v->position;
        if (v->unk_00 <= 0) {
            if (coll_line_us(pos, &hero_us.body_center, 0, self, 0) != 0 && coll_hit_moby_holostar[0] != hero_us.body_moby)
                moby_set_state(self, 1, -1);
            else
                moby_set_state(self, 2, -1);
        }
        break;
    case 4:
        if (moby_state_entered(self) != 0) {
            homing_shooter_explode(self);
            self->collision = 0;
            self->mode_flags |= 0x41;
        }
        draw_callback3_add(homing_shooter_mark_draw, self);
        return;
    }
    self->state_time += 1;
    timer_tick_us(v);
}
/* localdecomp:end func_L23_003A91E8 */
