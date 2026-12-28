#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

extern void moby_set_state(u8 *, s32, s32);

/* localdecomp:start func_L03_00397D10 */
#include "vu0.h"
extern void challenge_spawner_init(u8 *);
extern void approach_eased_us(f32 *, void *, f32, f32, f32, f32);
extern void sound_stop_us(s32);
extern s32 class_sound_play(s32, s32, u8 *, s32);
extern void challenge_spawner_flame_us(void *);
extern void challenge_spawner_glow(void *);
extern s32 timer_tick_short_us(void *);
extern void challenge_spawner_release_us(void *);
extern s32 rand_int_us(s32, s32);
extern void challenge_spawner_dust_us(void *);
extern void draw_callback3_add(void *, u8 *);
extern void challenge_spawner_draw_us(void *);
extern f32 angle_add_us(f32, f32);
extern s32 set_random_clear_bit(u8 *, s32);
extern f32 angle_wrap_us(f32);
extern f32 fast_sin_us(f32);
extern f32 fast_cos_us(f32);
extern f32 rand_range_us(f32, f32);
extern void spawn_blue_burst_us(void *);

/*
 * Steps a boss-like moby: runs a phase switch (rise, fire loop with sounds and timers, retract) on
 * the byte and a second attack switch on byte +0x20 that spawns projectiles around it via
 * `spawn_blue_burst_us`.
 */
void challenge_spawner_update_us(struct Moby *self) {
    struct Moby *a = self;
    FadeOutOnTriggerUpdateChallengeSpawnerVars *s;
    challenge_spawner_init(self);
    s = a->pvar;
    switch (a->behavior) {
    case 1:
        break;
    case 2:
        approach_eased_us((&self->position.z), s->vel, s->target2, 0.002222222276031971f, 0.002222222276031971f, 0.13333334028720856f);
        if (self->position.z <= s->target2) {
            sound_stop_us(s->sound_slot);
            s->mask = 0;
            s->timer = 120;
            s->sound_slot2 = class_sound_play(1, 4, self, 0x18EC);
            moby_set_state(self, 1, 3);
        }
        break;
    case 3:
        challenge_spawner_flame_us(self);
        if (s->timer < 0 && (s->timer % 4) == 0) challenge_spawner_glow(self);
        if (timer_tick_short_us(&s->timer)) {
            challenge_spawner_release_us(self);
            s->mask2 = 0;
            s->timer = 120;
            s->timer2 = (rand_int_us(-3, 3) + 20);
            s->sound_slot = class_sound_play(0, 4, self, 0x18EC);
            moby_set_state(self, 2, 4);
        }
        break;
    case 4: {
        int done = 1;
        timer_tick_short_us(&s->timer);
        if (s->timer > 0) {
            challenge_spawner_dust_us(self);
            done = 0;
        }
        if (self->position.z < s->target) {
            approach_eased_us((&self->position.z), s->vel, s->target, 0.00027777778450399637f, 0.00027777778450399637f, 0.06666667014360428f);
            done = 0;
        }
        if (done) {
            sound_stop_us(s->sound_slot2);
            s->sound_slot2 = -1;
            sound_stop_us(s->sound_slot);
            moby_set_state(self, 0, 1);
        }
        break;
    }
    }
    switch (a->state) {
    case 0:
        break;
    case 1:
        draw_callback3_add(challenge_spawner_draw_us, self);
        break;
    case 2:
        s->angle = angle_add_us(s->angle, DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME);
        draw_callback3_add(challenge_spawner_draw_us, self);
        if (timer_tick_short_us(&s->timer2)) {
            set_random_clear_bit(&s->mask, 4);
            if (s->mask == 15) {
                s->timer2 = (rand_int_us(-3, 3) + 20);
                moby_set_state(self, 3, -1);
            } else {
                s->timer2 = (rand_int_us(-3, 3) + 20);
            }
        }
        break;
    case 3:
        s->angle = angle_add_us(s->angle, DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME);
        draw_callback3_add(challenge_spawner_draw_us, self);
        if (timer_tick_short_us(&s->timer2)) {
            s32 r = set_random_clear_bit(&s->mask2, 4);
            if (r != -1) {
                vu0_v4 p;
                vu0_v4 v;
                vu0_v4 w;
                f32 ang = angle_wrap_us(s->angle + (f32)r * DEG_TO_RAD(90.0f));
                p = a->position;
                *(vu0_q *)&w = 0;
                p.z += 1.7f;
                w.x = s->unk_70 * fast_sin_us(ang);
                w.y = s->unk_70 * fast_cos_us(ang);
                v = w;
                vec_add_ab(&v, &p, &v);
                v.z = rand_range_us(s->target2, p.z);
                spawn_blue_burst_us(&v);
            }
            if (s->mask2 == 15) {
                s->timer2 = (rand_int_us(-3, 3) + 30);
                moby_set_state(self, 4, -1);
            } else {
                s->timer2 = (rand_int_us(-3, 3) + 20);
            }
        }
        break;
    case 4:
        draw_callback3_add(challenge_spawner_draw_us, self);
        if (timer_tick_short_us(&s->timer2)) {
            vu0_v4 p;
            p = a->position;
            p.z += 1.7f;
            spawn_blue_burst_us(&p);
            sound_stop_us(s->sound_slot2);
            s->sound_slot2 = -1;
            moby_set_state(self, 0, -1);
        }
        break;
    }
}
/* localdecomp:end func_L03_00397D10 */
