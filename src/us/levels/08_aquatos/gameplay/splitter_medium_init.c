#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/level_28.h"
#include "names/us/levels/shared.h"
#include "pvars/aquatos.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `splitter_medium_init` in
 * src/levels/08_aquatos/gameplay/splitter_medium_upkeep.c; cf. `amoeboid_large_init_us`.
 */
#include "vu0.h"

/* localdecomp:start func_L08_0039CB58 */
extern void mat3_from_euler_vu0_us(void *, void *);
extern f32 rand_angle_us(void);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_sounds_stop(void *, s32);
extern f32 raycast_down_height_us(void *, f32, s32, s32);

/* Initialises a walker moby: stores its position, sets its rotation basis and a random heading,
 * fills the vars with movement and turn limits via walker_set_params, then picks its state and
 * animation, or hides it when linked. */
s32 splitter_medium_init_us(struct Moby *self) {
    struct SplitterMediumVars *t;
    f32 f;
    f32 g;
    f32 h;
    u8 *pos;

    t = self->pvar;
    pos = &self->position;
    *(vu0_q *)&t->unk_1A0 = *(vu0_q *)pos;
    if ((s16)self->uid == 0) {
        t->moby_index = -1;
        t->moby_index2 = -1;
    }
    *(s32 *)&self->rotation.x = 0;
    *(s32 *)&self->rotation.y = 0;
    mat3_from_euler_vu0_us(self->matrix, &self->rotation);
    f = rand_angle_us();
    t->walker.radius = 0.5f;
    t->random_angle = f;
    t->walker.clearance = 0.25f;
    t->walker.step_up = 1.25f;
    t->walker.step_down = 1.5f;
    t->walker.max_slope = DEG_TO_RAD(90.0f);
    t->walker.turn_limit = DEG_TO_RAD(20.0f);
    t->walker.gravity = 0.00272222236f;
    walker_set_params(self, 0.00444444455f, 0.0666666701f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
    t->damage.look_distance = 0x14;
    t->damage.look_height = 0xE;
    if (t->damage.max_health == 0) {
        t->damage.max_health = 1;
        t->damage.health = 1.0f;
    }
    if (t->damage.damage == 0) {
        t->damage.damage = 5;
        t->damage.damage2 = 5;
        t->damage.damage3 = 5;
    }
    t->damage.aim_height = 0.5f;
    t->damage.suckable = 0;
    t->damage.hit_sound = 1;
    t->damage.riftable = 1;
    t->damage.life_state = 1;
    moby_set_state(self, 3, 0);
    if (self->cur_seq != 1) {
        moby_anim_blend_us(self, 1, 0, 0);
    }
    if (t->moby_index != -1 || t->moby_index2 != -1) {
        moby_set_state(self, 0xA, 4);
        self->mode_flags = (self->mode_flags | 0x41) & 0xEFFF;
        self->collision = 0;
        moby_sounds_stop(self, 1);
    } else if (t->unk_1C4 == 1) {
        g = raycast_down_height_us(pos, 0.5f, 0, 0);
        h = self->position.z;
        if (3.0f < h - g) {
            g = h;
        }
        self->position.z = g - 1.0f;
        self->collision = 0;
        self->mode_flags = (self->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(self, 1);
    }
    return 0;
}
/* localdecomp:end func_L08_0039CB58 */
