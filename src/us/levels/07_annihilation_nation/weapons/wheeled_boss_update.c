#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

extern void func_003BE4F0(void *, s32, s32, s32);

/* localdecomp:start func_U_L07_003B1010 */
#include "vu0.h"
extern void wheeled_boss_init(u8 *);
extern void wheeled_boss_update_common(u8 *);
extern s32 func_00382468(s32);
extern s32 sound_stream_queue_add(u8, s32, u8, s16);
extern void wheeled_boss_set_phase(u8 *, u8);
extern void walker_step_in_place(void *);
extern s32 func_0038CB00(void *);
extern void wheeled_boss_set_state(u8 *, s32);
extern void walker_step_facing_point(void *, void *);
extern void wheeled_boss_spin_wheels(u8 *, vu0_v4 *);
extern f32 dist2_xy(void *, void *);
extern void wheeled_boss_choose_attack(u8 *);
extern void wheeled_boss_sweep_arms(void *);
extern void wheeled_boss_flame_jets(void *, s16, f32);
extern void wheeled_boss_drive(struct Moby *, f32);
extern s32 moby_is_triggered(void *);
extern void moby_set_triggered(void *, s32);
extern s32 moby_state_entered(void *);
extern void wheeled_boss_raise_arms(u8 *);
extern s32 ball_damage_pushed_at_joint(void *, s32, f32, s32, f32, f32, s32, s32, s32);
extern s32 func_L01_0044E1B8(void *, f32);
extern void wheeled_boss_fire(u8 *);
extern void func_003C3A10(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
void func_U_L07_003B1010(u8 *self) {
    vu0_q stack[6];
    vu0_q *dst, *src;
    u8 *p;
    u8 *position;
    s32 i;
    if (self[0x20] == 0) wheeled_boss_init(self);
    wheeled_boss_update_common(self);
    p = *(u8 **)(self + 0x68);
    switch (self[0x95]) {
    case 0:
        if (*(f32 *)(p + 0x30) < (f32)*(s16 *)(p + 0x34) * 0.8f) {
            if (func_00382468(2)) {
                sound_stream_queue_add(18, (s32)self, 0, 120);
                p[0x66B] |= 1;
            } else {
                sound_stream_queue_add(19, (s32)self, 0, 120);
                p[0x66B] |= 2;
            }
            wheeled_boss_set_phase(self, 1);
            p[0x668] = 255;
        }
        break;
    case 1:
        if (*(f32 *)(p + 0x30) < (f32)*(s16 *)(p + 0x34) * 0.5f) {
            sound_stream_queue_add(21, (s32)self, 0, 120);
            wheeled_boss_set_phase(self, 2);
            p[0x668] = 255;
        }
        break;
    case 2:
        if (*(f32 *)(p + 0x30) < (f32)*(s16 *)(p + 0x34) * 0.25f) {
            if (p[0x66B] & 1) {
                sound_stream_queue_add(19, (s32)self, 0, 120);
                p[0x66B] |= 2;
            } else {
                sound_stream_queue_add(18, (s32)self, 0, 120);
                p[0x66B] |= 1;
            }
            wheeled_boss_set_phase(self, 3);
            p[0x668] = 255;
        }
        break;
    }
    switch (self[0x20]) {
    case 1: break;
    case 2:
        walker_step_in_place(self);
        if (func_0038CB00(p + 0x19E)) wheeled_boss_set_state(self, 3);
        break;
    case 3:
        wheeled_boss_set_state(self, 4);
        break;
    case 4:
        position = self + 0x10;
        dst = stack;
        src = (vu0_q *)(p + 0x330);
        i = 5;
        do {
            *dst++ = *src++;
        } while (--i >= 0);
        walker_step_facing_point(self, *(u8 **)(p + 0x190) + 0x10);
        wheeled_boss_spin_wheels(self, (vu0_v4 *)stack);
        if (dist2_xy(position, *(u8 **)(p + 0x190) + 0x10) < 484.0f) {
            p[0x1AE] = 1;
            wheeled_boss_set_state(self, 5);
        }
        break;
    case 5:
        wheeled_boss_choose_attack(self);
        break;
    case 6:
        if (func_0038CB00(p + 0x664)) {
            if (func_0038CB00(p + 0x660) ||
                dist2_xy(self + 0x10, p + 0x80) < 196.0f) {
                wheeled_boss_set_state(self, 7);
                break;
            }
        }
        wheeled_boss_drive((struct Moby *)self, 13.0f);
        break;
    case 7:
        wheeled_boss_sweep_arms(self);
        wheeled_boss_flame_jets(self, *(s16 *)(self + 0x96), 1.0f);
        ++*(u16 *)(self + 0x96);
        wheeled_boss_drive((struct Moby *)self, 8.0f);
        if (moby_is_triggered(self)) {
            if (!*(s16 *)(p + 0x66E)) {
                if (func_00382468(20)) sound_stream_queue_add(22, (s32)self, 0, 120);
                else sound_stream_queue_add(26, (s32)self, 0, 120);
                *(s16 *)(p + 0x66E) = func_00382468(200) + 400;
            }
            wheeled_boss_set_state(self, 8);
        } else {
            if (*(s16 *)(p + 0x660) == -1 || !func_0038CB00(p + 0x660)) break;
            if (self[0x95] == 3) moby_set_triggered(self, 1);
            wheeled_boss_set_state(self, 8);
        }
        break;
    case 8:
        wheeled_boss_sweep_arms(self);
        wheeled_boss_flame_jets(self, -1, (f32)*(s16 *)(p + 0x660) / 50.0f);
        if (func_0038CB00(p + 0x660)) {
            if (moby_is_triggered(self)) wheeled_boss_set_state(self, 12);
            else wheeled_boss_set_state(self, 5);
        }
        break;
    case 9:
        if (func_0038CB00(p + 0x664)) {
            if (func_0038CB00(p + 0x660) ||
                dist2_xy(self + 0x10, p + 0x80) > 144.0f) {
                wheeled_boss_set_state(self, 10);
                break;
            }
        }
        wheeled_boss_drive((struct Moby *)self, 13.0f);
        break;
    case 10:
        if (moby_state_entered(self)) {
            if (!*(s16 *)(p + 0x66C)) {
                if ((*(unsigned long *)(p + 0x668) & 0xC000000) == 0xC000000)
                    p[0x66B] &= 0xF3;
                if ((*(unsigned long *)(p + 0x668) & 0xC000000) == 0x4000000 ||
                    func_00382468(2)) {
                    sound_stream_queue_add(24, (s32)self, 0, 120);
                    p[0x66B] |= 8;
                } else {
                    sound_stream_queue_add(23, (s32)self, 0, 120);
                    p[0x66B] |= 4;
                }
                *(s16 *)(p + 0x66C) = func_00382468(300) + 600;
            }
            if (p[0x667] == 2) p[0x667] = 1;
            else if (p[0x667] == 1) p[0x667] = 2;
        }
        walker_step_in_place(self);
        wheeled_boss_raise_arms(self);
        ball_damage_pushed_at_joint(self, 13, 1.5f, 1, (f32)p[0x45], 1.5f, 0, 1, 0);
        if (self[0x60] & 2) {
            wheeled_boss_fire(self);
            --p[0x666];
            wheeled_boss_set_state(self, 11);
        }
        break;
    case 11: {
        f32 size, range;
        walker_step_in_place(self);
        wheeled_boss_raise_arms(self);
        size = 1.5f;
        range = 1.5f;
        ball_damage_pushed_at_joint(self, 13, size, 1, (f32)p[0x45], range, 0, 1, 0);
        if (self[0x60] & 2) {
            if (!p[0x666]) {
                ++p[0x668];
                wheeled_boss_set_state(self, 5);
            } else if (moby_is_triggered(self)) {
                ++p[0x668];
                wheeled_boss_set_state(self, 12);
            } else {
                if (self[0x43] != 4) func_003C3A10(self, 4, 0, 0);
                moby_set_state(self, 10, -1);
            }
        }
        break;
    }
    case 12:
        wheeled_boss_drive((struct Moby *)self, 17.0f);
        wheeled_boss_raise_arms(self);
        if (self[0x60] & 2) wheeled_boss_set_state(self, 5);
        break;
    }
}
/* localdecomp:end func_U_L07_003B1010 */
