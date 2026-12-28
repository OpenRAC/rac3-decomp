#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "pvars/holostar_studios_clank.h"
#include "structs/moby.h"

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ u8 pad8[8];
    /* 0x10 */ vu0_q pos;
} StraightShooterVars;

/* localdecomp:start func_L23_003A9A80 */
#include "vu0.h"
#include "structs/hero.h"
extern struct Hero hero_us;
extern s32 frame_counter_holostar;
__asm__(".extern D_L23_001DECC0, 16");
extern struct Moby *coll_hit_moby_holostar[];
extern f32 dist2_xy(void *, void *);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 fast_atan2_us(f32, f32);
extern void angle_approach(void *a0, f32 f12, f32 f13, f32 f14, f32 f15, void *a1, s32 a2);
extern f32 angle_between_us(f32, f32);
extern s32 moby_state_entered(struct Moby *);
extern void draw_callback3_add(void *, struct Moby *);
extern s32 timer_tick_us(void *);
void straight_shooter_check_destroy(struct Moby *self);
void straight_shooter_init(struct Moby *self);
void straight_shooter_fire(struct Moby *self);
void straight_shooter_explode(struct Moby *self);
void straight_shooter_mark_draw(u8 *self);

/*
 * Update of a second kind of stationary enemy, the same as `homing_shooter_update` except that it
 * holds its saved position while idle and fires shots that do not home.
 */
void straight_shooter_update(struct Moby *self)
{
    struct StraightShooterVars *v = self->pvar;
    vu0_v4 t;
    u8 *pos;
    f32 ang;

    if (self->state != 4)
        straight_shooter_check_destroy(self);
    switch (self->state) {
    case 0:
        straight_shooter_init(self);
        break;
    case 1:
        if ((frame_counter_holostar & 0xF) == (((s32)self >> 8) & 0xF)) {
            if (dist2_xy(&self->position, &hero_us.pos) < 800.0f) {
                t = *(vu0_v4 *)&self->position;
                t.z += 1.5f;
                if (coll_line_us(&t, &hero_us.pickup_point, 0, self, 0) == 0 ||
                    coll_hit_moby_holostar[0] == hero_us.body_moby)
                    moby_set_state(self, 2, -1);
            }
        }
        self->position = v->home_position;
        break;
    case 2:
        ang = fast_atan2_us(hero_us.pos.x - self->position.x, hero_us.pos.y - self->position.y);
        angle_approach(&self->rotation.z, ang, DEG_TO_RAD(6.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(6.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME, &v->yaw_speed, 0);
        self->position = v->home_position;
        if (dist2_xy(&self->position, &hero_us.pos) > 800.0f)
            moby_set_state(self, 1, -1);
        if (angle_between_us(self->rotation.z, ang) < DEG_TO_RAD(5.0f)) {
            if (fabs_asm(v->yaw_speed) < (DEG_TO_RAD(2.5f) * NTSC_FRAME_TIME)) {
                v->yaw_speed = 0.0f;
                moby_set_state(self, 3, -1);
            }
        }
        break;
    case 3:
        if (moby_state_entered(self) != 0)
            straight_shooter_fire(self);
        pos = &self->position;
        *(vu0_q *)pos = *(vu0_q *)&v->home_position;
        if (v->cooldown <= 0) {
            if (coll_line_us(pos, &hero_us.body_center, 0, self, 0) != 0 &&
                coll_hit_moby_holostar[0] != hero_us.body_moby)
                moby_set_state(self, 1, -1);
            else
                moby_set_state(self, 2, -1);
        }
        break;
    case 4:
        if (moby_state_entered(self) != 0) {
            straight_shooter_explode(self);
            self->collision = 0;
            self->mode_flags |= 0x41;
        }
        draw_callback3_add(straight_shooter_mark_draw, self);
        return;
    }
    (self->state_time)++;
    timer_tick_us(v);
}
/* localdecomp:end func_L23_003A9A80 */
