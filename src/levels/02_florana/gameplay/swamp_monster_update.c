#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/florana_records.h"
#include "structs/gameplay_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L02_00350478 */

extern s32 swamp_monster_upkeep(u8 *);
extern void moby_remove(void *);
extern s32 moby_substate_entered(void *);
extern s32 rand_int(s32, s32);
extern s32 timer_tick_short(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 rand_below(s32);
extern s32 enemy_knockback_update(void *, void *);
extern void moby_play_sound(s32, s32, void *);
extern s32 anim_frame_reached(void *, f32);
extern f32 raycast_down_height_front(void *, s32, void *, f32);
extern void fx_ring_spawn_level(void *, f32, f32, s32);
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void particle_spawn_falling(void *, void *, s32, s32);
extern void moby_killed_default(s32);
extern void death_list_add(void *, s32, s32);
extern f32 fast_atan2(f32, f32);
extern s32 walker_turn_towards(void *, f32);
extern f32 vec_distance_xy(void *, void *);
extern void walker_step_facing_point(void *, void *);
extern f32 moby_anim_frame_number(void *);
extern s32 ball_damage_pushed_at_joint(u8 *, s32, f32, s32, f32, f32, s32, s32, s32);
extern void moby_point_position(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void swamp_monster_spit(void *, void *, void *, f32, s32);
extern s32 moby_state_entered(void *);
extern void swamp_monster_post_update(u8 *);

/* Update of the Swamp Monster: waits hidden in the swamp until woken, surfaces with rings and
   splashes, walks toward its target, attacks with a melee swing or spit, and dies when hit hard
   enough. */
void swamp_monster_update(struct Moby *self) {
    SwampMonsterUpdateSwampMonsterVars *pvars = (SwampMonsterUpdateSwampMonsterVars *)self->pvar;
    s32 hit_flags;
    s32 i;
    s32 j;
    s32 blend;
    s32 r2;
    s32 killed;
    f32 ground_z;
    f32 rf;
    f32 a1;
    vu0_v4 points[3];

    if (swamp_monster_upkeep((u8 *)self)) {
        moby_remove(self);
        return;
    }
    switch (self->behavior) {
    case 0:
        if (moby_substate_entered(self)) {
            if (pvars->react_delay == 0) {
                pvars->react_delay = (rand_int(0, 0x28) * 5 + 2) / 6;
            }
        }
        if (pvars->target_info.valid == 1) {
            if (timer_tick_short(&pvars->react_delay)) {
                self->mode_flags &= 0xFFBE;
                self->mode_flags |= ((struct SwampMonsterRecord *)self->pclass)->unk_44 & 0x1000;
                self->collision = ((struct SwampMonsterRecord *)self->pclass)->unk_10;
                moby_set_state(self, 3, 2);
                if (self->cur_seq != 0xB) {
                    moby_anim_blend(self, 0xB, 0, (rand_int(6, 0xE) * 5 + 2) / 6);
                }
                if (rand_below(2)) {
                    if (pvars->unk_2DC == 0) {
                        if (self->cur_seq != 0xC) {
                            moby_anim_blend(self, 0xC, 0, (rand_int(6, 0xE) * 5 + 2) / 6);
                        }
                    }
                }
                break;
            }
        }
        if (pvars->alerted != 0) {
            if (timer_tick_short(&pvars->react_delay)) {
                moby_set_state(self, 2, 1);
                pvars->alerted = 0;
                if (pvars->give_up_timer < 0xFA) {
                    pvars->give_up_timer = (rand_int(0x1E0, 0x258) * 5 + 2) / 6;
                }
            }
        }
        break;
    case 1:
        if (pvars->target_info.valid == 1) {
            if (self->cur_seq != 7) {
                moby_anim_blend(self, 7, 0, 0x11);
            }
            moby_set_state(self, 8, 2);
        } else if (pvars->give_up_timer == 0) {
            moby_set_state(self, 1, 0);
        }
        break;
    case 2:
        if (pvars->target_info.valid != 1) {
            if (self->state != 3 && self->state != 8 && self->state != 9) {
                if (self->cur_seq != 0xF) {
                    moby_anim_blend(self, 0xF, 0, 0x15);
                }
                moby_set_state(self, 2, 1);
                pvars->give_up_timer = (rand_int(0x244, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    case 3:
        hit_flags = enemy_knockback_update(self, &pvars->reaction.pulse.timer);
        if (moby_substate_entered(self)) {
            if (self->cur_seq == 0x10) {
                moby_play_sound(4, 0, self);
            }
        }
        if (self->prev_seq == 2 || self->prev_seq == 0x10) {
            if (anim_frame_reached(self, 25.0f)) {
                ground_z = raycast_down_height_front(&self->position.x, 0, self, 2.0f) + 0.2f;
                *(vu0_q *)&points[0] = *(vu0_q *)&self->position;
                points[0].z = ground_z - 0.2f;
                fx_ring_spawn_level(points, 9.0f, 1.025f, 3);
                fx_ring_spawn_level(points, 9.0f, 1.025f, 3);
                for (i = 0x13; i >= 0; i--) {
                    f32 ang = rand_angle();
                    f32 mag = rand_range(0.0f, 0.060000002f);
                    points[1].x = fast_cos(ang) * mag;
                    points[1].y = fast_sin(ang) * mag;
                    points[1].z = rand_range(0.060000002f, 0.16000001f);
                    points[2].x = points[0].x + points[1].x * 8.0f;
                    points[2].y = points[0].y + points[1].x * 8.0f;
                    points[2].z = ground_z - rand_range(0.0f, 0.2f);
                    blend = rand_below(2);
                    particle_spawn_falling(points, &points[1], blend, rand_int(0x5A, 0x78));
                }
            }
        }
        killed = hit_flags & 1;
        if (((u8)killed && self->prev_seq != 0x10) ||
            (self->prev_seq == 0x10 && anim_frame_reached(self, 38.0f))) {
            moby_killed_default((s32)self);
            death_list_add(self, 0, 0);
            return;
        }
        if (hit_flags & 2) {
            if (0.0f < pvars->damage_record.health) {
                if (self->cur_seq != 4) {
                    moby_anim_blend(self, 4, 0, 8);
                }
                if (pvars->target_info.valid == 1) {
                    moby_set_state(self, 4, 2);
                } else {
                    moby_set_state(self, 2, 1);
                    pvars->give_up_timer = (rand_int(0x244, 0x258) * 5 + 2) / 6;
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
                    moby_anim_blend(self, 1, 0, 0x15);
                }
            }
        } else if (self->prev_seq == 1) {
            if (self->anim_flags & 2) {
                if (self->cur_seq != 0xF) {
                    moby_anim_blend(self, 0xF, 0, 0x15);
                }
            }
        }
        break;
    case 3:
        if (self->prev_seq == 0xB) {
            if (anim_frame_reached(self, 2.0f)) {
                ground_z = raycast_down_height_front(&self->position.x, 0, self, 2.0f) + 0.2f;
                *(vu0_q *)&points[0] = *(vu0_q *)&self->position;
                points[0].z = ground_z - 0.2f;
                fx_ring_spawn_level(points, 9.0f, 1.025f, 3);
                fx_ring_spawn_level(points, 9.0f, 1.025f, 3);
                for (j = 0x13; j >= 0; j--) {
                    f32 ang = rand_angle();
                    f32 mag = rand_range(0.0f, 0.060000002f);
                    points[1].x = fast_cos(ang) * mag;
                    points[1].y = fast_sin(ang) * mag;
                    points[1].z = rand_range(0.060000002f, 0.16000001f);
                    points[2].x = points[0].x + points[1].x * 8.0f;
                    points[2].y = points[0].y + points[1].x * 8.0f;
                    points[2].z = ground_z - rand_range(0.0f, 0.2f);
                    blend = rand_below(2);
                    particle_spawn_falling(points, &points[1], blend, rand_int(0x5A, 0x78));
                }
            }
        }
        walker_turn_towards(self, fast_atan2(pvars->target_info.position.x - self->position.x, pvars->target_info.position.y - self->position.y));
        if (self->anim_flags & 2) {
            if (vec_distance_xy(&self->position.x, &pvars->target_info.position.x) < 9.0f) {
                if (self->cur_seq != 6) {
                    moby_anim_blend(self, 6, 0, 8);
                }
                moby_set_state(self, 6, -1);
            } else {
                if (self->cur_seq != 7) {
                    moby_anim_blend(self, 7, 0, (rand_int(0xA, 0xF) * 5 + 2) / 6);
                }
                moby_set_state(self, 8, -1);
            }
        }
        break;
    case 4:
        walker_turn_towards(self, fast_atan2(pvars->target_info.position.x - self->position.x, pvars->target_info.position.y - self->position.y));
        if (vec_distance_xy(&self->position.x, &pvars->target_info.position.x) < 9.0f) {
            if (self->cur_seq != 6) {
                moby_anim_blend(self, 6, 0, 8);
            }
            moby_set_state(self, 6, -1);
        } else {
            if (self->cur_seq != 7) {
                moby_anim_blend(self, 7, 0, (rand_int(8, 0x14) * 5 + 2) / 6);
            }
            moby_set_state(self, 8, -1);
        }
        break;
    case 5:
        walker_step_facing_point(self, &pvars->target_info.position.x);
        if (vec_distance_xy(&self->position.x, &pvars->target_info.position.x) < 7.0f) {
            if (self->cur_seq != 6) {
                moby_anim_blend(self, 6, 0, 8);
            }
            moby_set_state(self, 6, -1);
        }
        break;
    case 6:
        walker_turn_towards(self, fast_atan2(pvars->target_info.position.x - self->position.x, pvars->target_info.position.y - self->position.y));
        if (self->anim_flags & 2) {
            moby_set_state(self, 7, -1);
            if (self->cur_seq != 9) {
                moby_anim_blend(self, 9, 0, 3);
            }
        }
        break;
    case 7:
        if (self->anim_flags & 2) {
            moby_set_state(self, 0xA, -1);
            if (self->cur_seq != 0xF) {
                moby_anim_blend(self, 0xF, 6, 0x19);
            }
        }
        if (moby_anim_frame_number(self) < 3.0f || 18.0f < moby_anim_frame_number(self)) {
            walker_turn_towards(self, fast_atan2(pvars->target_info.position.x - self->position.x, pvars->target_info.position.y - self->position.y));
        }
        if (moby_anim_frame_number(self) < 10.0f) {
            ball_damage_pushed_at_joint((u8 *)self, 1, 1.75f, 0x10008, (f32)pvars->damage_record.damage2, 2.5f, 0, 1, 0);
            ball_damage_pushed_at_joint((u8 *)self, 2, 1.5f, 0x10008, (f32)pvars->damage_record.damage2, 2.5f, 0, 1, 0);
        }
        break;
    case 8:
        walker_turn_towards(self, fast_atan2(pvars->target_info.position.x - self->position.x, pvars->target_info.position.y - self->position.y));
        if (self->anim_flags & 2) {
            moby_set_state(self, 9, -1);
            if (self->cur_seq != 0xA) {
                moby_anim_blend(self, 0xA, 0, 8);
            }
        }
        break;
    case 9:
        walker_turn_towards(self, fast_atan2(pvars->target_info.position.x - self->position.x, pvars->target_info.position.y - self->position.y));
        if (anim_frame_reached(self, 32.0f)) {
            if (self->prev_seq == 0xA) {
                moby_set_state(self, 0xA, -1);
                if (self->cur_seq != 0xF) {
                    moby_anim_blend(self, 0xF, 4, (rand_int(0x19, 0x1E) * 5 + 2) / 6);
                }
                if (rand_below(6) == 0) {
                    if (self->cur_seq != 0) {
                        moby_anim_blend(self, 0, 0xA, 0x19);
                    }
                }
            }
        }
        if (anim_frame_reached(self, 8.0f)) {
            moby_point_position(self, 0, points);
            vec_sub_ab(&points[1], &pvars->target_info.position.x, points);
            vec_set_length(&points[1], &points[1], 0.6f);
            swamp_monster_spit(self, &points[1], points, (f32)pvars->damage_record.damage, 0);
        }
        break;
    case 10:
        if (moby_state_entered(self)) {
            self->anim_speed = rand_range(0.85f, 1.15f);
        }
        walker_turn_towards(self, fast_atan2(pvars->target_info.position.x - self->position.x, pvars->target_info.position.y - self->position.y));
        if (self->anim_flags & 2) {
            moby_set_state(self, 4, -1);
            if (self->cur_seq != 0xD) {
                moby_anim_blend(self, 0xD, 0, 0x15);
            }
        }
        break;
    }
    swamp_monster_post_update((u8 *)self);
}
/* localdecomp:end func_L02_00350478 */
