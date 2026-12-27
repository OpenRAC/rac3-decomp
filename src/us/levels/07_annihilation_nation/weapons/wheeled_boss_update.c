#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"

extern void moby_anim_blend_us(void *, s32, s32, s32);

/* localdecomp:start func_U_L07_003B1010 */
#include "vu0.h"
extern void wheeled_boss_init_us(struct Moby *);
extern void wheeled_boss_update_common_us(struct Moby *);
extern s32 func_00382468(s32);
extern s32 sound_stream_queue_add(u8, s32, u8, s16);
extern void wheeled_boss_set_phase(struct Moby *, u8);
extern void walker_step_in_place(void *);
extern s32 timer_tick_short_us(void *);
extern void wheeled_boss_set_state_us(struct Moby *, s32);
extern void walker_step_facing_point(void *, void *);
extern void wheeled_boss_spin_wheels(struct Moby *, vu0_v4 *);
extern f32 dist2_xy(void *, void *);
extern void wheeled_boss_choose_attack_us(struct Moby *);
extern void wheeled_boss_sweep_arms_us(void *);
extern void wheeled_boss_flame_jets(void *, s16, f32);
extern void wheeled_boss_drive(struct Moby *, f32);
extern s32 moby_is_triggered(void *);
extern void moby_set_triggered(void *, s32);
extern s32 moby_state_entered(void *);
extern void wheeled_boss_raise_arms(struct Moby *);
extern s32 ball_damage_pushed_at_joint(void *, s32, f32, s32, f32, f32, s32, s32, s32);
extern void wheeled_boss_fire(struct Moby *);
extern void moby_set_state(void *, s32, s32);
/* Main update of a wheeled boss. Changes phase at 80, 50 and 25 percent health with a voice line,
   and runs its states: driving in, choosing the next attack, sweeping with flame jets, and firing
   volleys. */
void wheeled_boss_update_us(struct Moby *self) {
    vu0_q stack[6];
    vu0_q *dst, *src;
    struct WheeledBossVars *p;
    u8 *position;
    s32 i;
    if (self->state == 0) wheeled_boss_init_us(self);
    wheeled_boss_update_common_us(self);
    p = self->pvar;
    switch (self->behavior) {
    case 0:
        if (p->damage.health < (f32)p->damage.max_health * 0.8f) {
            if (func_00382468(2)) {
                sound_stream_queue_add(18, (s32)self, 0, 120);
                p->unk_66B |= 1;
            } else {
                sound_stream_queue_add(19, (s32)self, 0, 120);
                p->unk_66B |= 2;
            }
            wheeled_boss_set_phase(self, 1);
            p->unk_668 = 255;
        }
        break;
    case 1:
        if (p->damage.health < (f32)p->damage.max_health * 0.5f) {
            sound_stream_queue_add(21, (s32)self, 0, 120);
            wheeled_boss_set_phase(self, 2);
            p->unk_668 = 255;
        }
        break;
    case 2:
        if (p->damage.health < (f32)p->damage.max_health * 0.25f) {
            if (p->unk_66B & 1) {
                sound_stream_queue_add(19, (s32)self, 0, 120);
                p->unk_66B |= 2;
            } else {
                sound_stream_queue_add(18, (s32)self, 0, 120);
                p->unk_66B |= 1;
            }
            wheeled_boss_set_phase(self, 3);
            p->unk_668 = 255;
        }
        break;
    }
    switch (self->state) {
    case 1: break;
    case 2:
        walker_step_in_place(self);
        if (timer_tick_short_us(p->unk_19E)) wheeled_boss_set_state_us(self, 3);
        break;
    case 3:
        wheeled_boss_set_state_us(self, 4);
        break;
    case 4:
        position = &self->position;
        dst = stack;
        src = (vu0_q *)&p->unk_1AF[385];
        i = 5;
        do {
            *dst++ = *src++;
        } while (--i >= 0);
        walker_step_facing_point(self, (u8 *)p->controller + 0x10);
        wheeled_boss_spin_wheels(self, (vu0_v4 *)stack);
        if (dist2_xy(position, (u8 *)p->controller + 0x10) < 484.0f) {
            p->unk_1AE = 1;
            wheeled_boss_set_state_us(self, 5);
        }
        break;
    case 5:
        wheeled_boss_choose_attack_us(self);
        break;
    case 6:
        if (timer_tick_short_us(&p->timer_664)) {
            if (timer_tick_short_us(&p->timer_660) ||
                dist2_xy(&self->position, &p->target_info.position) < 196.0f) {
                wheeled_boss_set_state_us(self, 7);
                break;
            }
        }
        wheeled_boss_drive(self, 13.0f);
        break;
    case 7:
        wheeled_boss_sweep_arms_us(self);
        wheeled_boss_flame_jets(self, (s16)self->state_time, 1.0f);
        ++self->state_time;
        wheeled_boss_drive(self, 8.0f);
        if (moby_is_triggered(self)) {
            if (!p->timer_66E) {
                if (func_00382468(20)) sound_stream_queue_add(22, (s32)self, 0, 120);
                else sound_stream_queue_add(26, (s32)self, 0, 120);
                p->timer_66E = func_00382468(200) + 400;
            }
            wheeled_boss_set_state_us(self, 8);
        } else {
            if (p->timer_660 == -1 || !timer_tick_short_us(&p->timer_660)) break;
            if (self->behavior == 3) moby_set_triggered(self, 1);
            wheeled_boss_set_state_us(self, 8);
        }
        break;
    case 8:
        wheeled_boss_sweep_arms_us(self);
        wheeled_boss_flame_jets(self, -1, (f32)p->timer_660 / 50.0f);
        if (timer_tick_short_us(&p->timer_660)) {
            if (moby_is_triggered(self)) wheeled_boss_set_state_us(self, 12);
            else wheeled_boss_set_state_us(self, 5);
        }
        break;
    case 9:
        if (timer_tick_short_us(&p->timer_664)) {
            if (timer_tick_short_us(&p->timer_660) ||
                dist2_xy(&self->position, &p->target_info.position) > 144.0f) {
                wheeled_boss_set_state_us(self, 10);
                break;
            }
        }
        wheeled_boss_drive(self, 13.0f);
        break;
    case 10:
        if (moby_state_entered(self)) {
            if (!p->timer_66C) {
                if ((*(unsigned long *)&p->unk_668 & 0xC000000) == 0xC000000)
                    p->unk_66B &= 0xF3;
                if ((*(unsigned long *)&p->unk_668 & 0xC000000) == 0x4000000 ||
                    func_00382468(2)) {
                    sound_stream_queue_add(24, (s32)self, 0, 120);
                    p->unk_66B |= 8;
                } else {
                    sound_stream_queue_add(23, (s32)self, 0, 120);
                    p->unk_66B |= 4;
                }
                p->timer_66C = func_00382468(300) + 600;
            }
            if (p->unk_667 == 2) p->unk_667 = 1;
            else if (p->unk_667 == 1) p->unk_667 = 2;
        }
        walker_step_in_place(self);
        wheeled_boss_raise_arms(self);
        ball_damage_pushed_at_joint(self, 13, 1.5f, 1, (f32)p->damage.damage2, 1.5f, 0, 1, 0);
        if (self->anim_flags & 2) {
            wheeled_boss_fire(self);
            --p->unk_666;
            wheeled_boss_set_state_us(self, 11);
        }
        break;
    case 11: {
        f32 size, range;
        walker_step_in_place(self);
        wheeled_boss_raise_arms(self);
        size = 1.5f;
        range = 1.5f;
        ball_damage_pushed_at_joint(self, 13, size, 1, (f32)p->damage.damage2, range, 0, 1, 0);
        if (self->anim_flags & 2) {
            if (!p->unk_666) {
                ++p->unk_668;
                wheeled_boss_set_state_us(self, 5);
            } else if (moby_is_triggered(self)) {
                ++p->unk_668;
                wheeled_boss_set_state_us(self, 12);
            } else {
                if (self->cur_seq != 4) moby_anim_blend_us(self, 4, 0, 0);
                moby_set_state(self, 10, -1);
            }
        }
        break;
    }
    case 12:
        wheeled_boss_drive(self, 17.0f);
        wheeled_boss_raise_arms(self);
        if (self->anim_flags & 2) wheeled_boss_set_state_us(self, 5);
        break;
    }
}
/* localdecomp:end func_U_L07_003B1010 */
