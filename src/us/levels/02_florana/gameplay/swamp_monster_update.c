#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/florana_records.h"
#include "structs/gameplay_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L02_0034F400 */

extern s32 swamp_monster_upkeep(u8 *);
extern void moby_remove_us(void *);
extern s32 moby_substate_entered(void *);
extern s32 rand_int_us(s32, s32);
extern s32 timer_tick_short_us(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 rand_below_us(s32);
extern s32 enemy_knockback_update(void *, void *);
extern void moby_play_sound_us(s32, s32, void *);
extern s32 anim_frame_reached_us(void *, f32);
extern f32 raycast_down_height_us(void *, s32, void *, f32);
extern void fx_ring_spawn_level(void *, f32, f32, s32);
extern f32 rand_angle_us(void);
extern f32 rand_range_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void particle_spawn_falling_us(void *, void *, s32, s32);
extern void moby_killed_default(s32);
extern void death_list_add(void *, s32, s32);
extern f32 fast_atan2_us(f32, f32);
extern s32 walker_turn_towards(void *, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern void walker_step_facing_point(void *, void *);
extern f32 moby_anim_frame_number(void *);
extern s32 ball_damage_pushed_at_joint(u8 *, s32, f32, s32, f32, f32, s32, s32, s32);
extern void moby_point_position_us(void *, s32, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void swamp_monster_spit(void *, void *, void *, f32, s32);
extern s32 moby_state_entered(void *);
extern void swamp_monster_post_update(u8 *);

/* Update of the Swamp Monster: waits hidden in the swamp until woken, surfaces with rings and
   splashes, walks toward its target, attacks with a melee swing or spit, and dies when hit hard
   enough. */
void swamp_monster_update_us(struct Moby *self) {
    SwampMonsterUpdateSwampMonsterVars *p = (SwampMonsterUpdateSwampMonsterVars *)self->pvar;
    s32 fl;
    s32 i;
    s32 j;
    s32 r;
    s32 r2;
    s32 fl2;
    f32 h;
    f32 rf;
    f32 a1;
    vu0_v4 v[3];

    if (swamp_monster_upkeep((u8 *)self)) {
        moby_remove_us(self);
        return;
    }
    switch (self->behavior) {
    case 0:
        if (moby_substate_entered(self)) {
            if (p->react_delay == 0) {
                p->react_delay = rand_int_us(0, 0x28);
            }
        }
        if (p->target_info.valid == 1) {
            if (timer_tick_short_us(&p->react_delay)) {
                self->mode_flags &= 0xFFBE;
                self->mode_flags |= ((struct SwampMonsterRecord *)self->pclass)->unk_44 & 0x1000;
                self->collision = ((struct SwampMonsterRecord *)self->pclass)->unk_10;
                moby_set_state(self, 3, 2);
                if (self->cur_seq != 0xB) {
                    moby_anim_blend_us(self, 0xB, 0, rand_int_us(6, 0xE));
                }
                if (rand_below_us(2)) {
                    if (p->unk_2DC == 0) {
                        if (self->cur_seq != 0xC) {
                            moby_anim_blend_us(self, 0xC, 0, rand_int_us(6, 0xE));
                        }
                    }
                }
                break;
            }
        }
        if (p->alerted != 0) {
            if (timer_tick_short_us(&p->react_delay)) {
                moby_set_state(self, 2, 1);
                p->alerted = 0;
                if (p->give_up_timer < 0x12C) {
                    p->give_up_timer = rand_int_us(0x1E0, 0x258);
                }
            }
        }
        break;
    case 1:
        if (p->target_info.valid == 1) {
            if (self->cur_seq != 7) {
                moby_anim_blend_us(self, 7, 0, 0x14);
            }
            moby_set_state(self, 8, 2);
        } else if (p->give_up_timer == 0) {
            moby_set_state(self, 1, 0);
        }
        break;
    case 2:
        if (p->target_info.valid != 1) {
            if (self->state != 3 && self->state != 8 && self->state != 9) {
                if (self->cur_seq != 0xF) {
                    moby_anim_blend_us(self, 0xF, 0, 0x19);
                }
                moby_set_state(self, 2, 1);
                p->give_up_timer = rand_int_us(0x244, 0x258);
            }
        }
        break;
    case 3:
        fl = enemy_knockback_update(self, &p->reaction.pulse.timer);
        if (moby_substate_entered(self)) {
            if (self->cur_seq == 0x10) {
                moby_play_sound_us(4, 0, self);
            }
        }
        if (self->prev_seq == 2 || self->prev_seq == 0x10) {
            if (anim_frame_reached_us(self, 25.0f)) {
                h = raycast_down_height_us(&self->position.x, 0, self, 2.0f) + 0.2f;
                *(vu0_q *)&v[0] = *(vu0_q *)&self->position;
                v[0].z = h - 0.2f;
                fx_ring_spawn_level(v, 9.0f, 1.025f, 3);
                fx_ring_spawn_level(v, 9.0f, 1.025f, 3);
                for (i = 0x13; i >= 0; i--) {
                    f32 ang = rand_angle_us();
                    f32 mag = rand_range_us(0.0f, 0.05000000447f);
                    v[1].x = fast_cos_us(ang) * mag;
                    v[1].y = fast_sin_us(ang) * mag;
                    v[1].z = rand_range_us(0.05000000447f, 0.1333333403f);
                    v[2].x = v[0].x + v[1].x * 8.0f;
                    v[2].y = v[0].y + v[1].x * 8.0f;
                    v[2].z = h - rand_range_us(0.0f, 0.2f);
                    r = rand_below_us(2);
                    particle_spawn_falling_us(v, &v[1], r, rand_int_us(0x5A, 0x78));
                }
            }
        }
        fl2 = fl & 1;
        if (((u8)fl2 && self->prev_seq != 0x10) ||
            (self->prev_seq == 0x10 && anim_frame_reached_us(self, 38.0f))) {
            moby_killed_default((s32)self);
            death_list_add(self, 0, 0);
            return;
        }
        if (fl & 2) {
            if (0.0f < p->damage_record.health) {
                if (self->cur_seq != 4) {
                    moby_anim_blend_us(self, 4, 0, 10);
                }
                if (p->target_info.valid == 1) {
                    moby_set_state(self, 4, 2);
                } else {
                    moby_set_state(self, 2, 1);
                    p->give_up_timer = rand_int_us(0x244, 0x258);
                }
            }
        }
        break;
    }
    switch (self->state) {
    case 1:
        break;
    case 2:
        if (self->prev_seq == 0xF) {
            if (self->anim_flags & 2) {
                if (self->cur_seq != 1) {
                    moby_anim_blend_us(self, 1, 0, 0x19);
                }
            }
        } else if (self->prev_seq == 1) {
            if (self->anim_flags & 2) {
                if (self->cur_seq != 0xF) {
                    moby_anim_blend_us(self, 0xF, 0, 0x19);
                }
            }
        }
        break;
    case 3:
        if (self->prev_seq == 0xB) {
            if (anim_frame_reached_us(self, 2.0f)) {
                h = raycast_down_height_us(&self->position.x, 0, self, 2.0f) + 0.2f;
                *(vu0_q *)&v[0] = *(vu0_q *)&self->position;
                v[0].z = h - 0.2f;
                fx_ring_spawn_level(v, 9.0f, 1.025f, 3);
                fx_ring_spawn_level(v, 9.0f, 1.025f, 3);
                for (j = 0x13; j >= 0; j--) {
                    f32 ang = rand_angle_us();
                    f32 mag = rand_range_us(0.0f, 0.05000000447f);
                    v[1].x = fast_cos_us(ang) * mag;
                    v[1].y = fast_sin_us(ang) * mag;
                    v[1].z = rand_range_us(0.05000000447f, 0.1333333403f);
                    v[2].x = v[0].x + v[1].x * 8.0f;
                    v[2].y = v[0].y + v[1].x * 8.0f;
                    v[2].z = h - rand_range_us(0.0f, 0.2f);
                    r = rand_below_us(2);
                    particle_spawn_falling_us(v, &v[1], r, rand_int_us(0x5A, 0x78));
                }
            }
        }
        walker_turn_towards(self, fast_atan2_us(p->target_info.position.x - self->position.x, p->target_info.position.y - self->position.y));
        if (self->anim_flags & 2) {
            if (vec_distance_xy_us(&self->position.x, &p->target_info.position.x) < 9.0f) {
                if (self->cur_seq != 6) {
                    moby_anim_blend_us(self, 6, 0, 10);
                }
                moby_set_state(self, 6, -1);
            } else {
                if (self->cur_seq != 7) {
                    moby_anim_blend_us(self, 7, 0, rand_int_us(0xA, 0xF));
                }
                moby_set_state(self, 8, -1);
            }
        }
        break;
    case 4:
        walker_turn_towards(self, fast_atan2_us(p->target_info.position.x - self->position.x, p->target_info.position.y - self->position.y));
        if (vec_distance_xy_us(&self->position.x, &p->target_info.position.x) < 9.0f) {
            if (self->cur_seq != 6) {
                moby_anim_blend_us(self, 6, 0, 10);
            }
            moby_set_state(self, 6, -1);
        } else {
            if (self->cur_seq != 7) {
                moby_anim_blend_us(self, 7, 0, rand_int_us(8, 0x14));
            }
            moby_set_state(self, 8, -1);
        }
        break;
    case 5:
        walker_step_facing_point(self, &p->target_info.position.x);
        if (vec_distance_xy_us(&self->position.x, &p->target_info.position.x) < 7.0f) {
            if (self->cur_seq != 6) {
                moby_anim_blend_us(self, 6, 0, 10);
            }
            moby_set_state(self, 6, -1);
        }
        break;
    case 6:
        walker_turn_towards(self, fast_atan2_us(p->target_info.position.x - self->position.x, p->target_info.position.y - self->position.y));
        if (self->anim_flags & 2) {
            moby_set_state(self, 7, -1);
            if (self->cur_seq != 9) {
                moby_anim_blend_us(self, 9, 0, 4);
            }
        }
        break;
    case 7:
        if (self->anim_flags & 2) {
            moby_set_state(self, 0xA, -1);
            if (self->cur_seq != 0xF) {
                moby_anim_blend_us(self, 0xF, 6, 0x1E);
            }
        }
        if (moby_anim_frame_number(self) < 3.0f || 18.0f < moby_anim_frame_number(self)) {
            walker_turn_towards(self, fast_atan2_us(p->target_info.position.x - self->position.x, p->target_info.position.y - self->position.y));
        }
        if (moby_anim_frame_number(self) < 10.0f) {
            ball_damage_pushed_at_joint((u8 *)self, 1, 1.75f, 0x10008, (f32)p->damage_record.damage2, 2.5f, 0, 1, 0);
            ball_damage_pushed_at_joint((u8 *)self, 2, 1.5f, 0x10008, (f32)p->damage_record.damage2, 2.5f, 0, 1, 0);
        }
        break;
    case 8:
        walker_turn_towards(self, fast_atan2_us(p->target_info.position.x - self->position.x, p->target_info.position.y - self->position.y));
        if (self->anim_flags & 2) {
            moby_set_state(self, 9, -1);
            if (self->cur_seq != 0xA) {
                moby_anim_blend_us(self, 0xA, 0, 10);
            }
        }
        break;
    case 9:
        walker_turn_towards(self, fast_atan2_us(p->target_info.position.x - self->position.x, p->target_info.position.y - self->position.y));
        if (anim_frame_reached_us(self, 32.0f)) {
            if (self->prev_seq == 0xA) {
                moby_set_state(self, 0xA, -1);
                if (self->cur_seq != 0xF) {
                    moby_anim_blend_us(self, 0xF, 4, rand_int_us(0x19, 0x1E));
                }
                if (rand_below_us(6) == 0) {
                    if (self->cur_seq != 0) {
                        moby_anim_blend_us(self, 0, 0xA, 0x1E);
                    }
                }
            }
        }
        if (anim_frame_reached_us(self, 8.0f)) {
            moby_point_position_us(self, 0, v);
            vec_sub_ab(&v[1], &p->target_info.position.x, v);
            vec_set_length_us(&v[1], &v[1], 0.5f);
            swamp_monster_spit(self, &v[1], v, (f32)p->damage_record.damage, 0);
        }
        break;
    case 10:
        if (moby_state_entered(self)) {
            self->anim_speed = rand_range_us(0.85f, 1.15f);
        }
        walker_turn_towards(self, fast_atan2_us(p->target_info.position.x - self->position.x, p->target_info.position.y - self->position.y));
        if (self->anim_flags & 2) {
            moby_set_state(self, 4, -1);
            if (self->cur_seq != 0xD) {
                moby_anim_blend_us(self, 0xD, 0, 0x19);
            }
        }
        break;
    }
    swamp_monster_post_update((u8 *)self);
}
/* localdecomp:end func_L02_0034F400 */
