#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/globals_gameplay.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/gameplay_types.h"
#include "structs/enemy.h"


/* localdecomp:start func_L40_003EF938 */
#include "vu0.h"


extern f32 squad_bot_scale_us;
extern f32 squad_bot_fire_anim_frame_us;
extern s32 D_L40_00246F0C_003EF938;
extern s32 squad_bot_shot_first_color_us;
extern s32 squad_bot_shot_first_color_team0_us;
extern s32 squad_bot_shot_first_color_team1_us;
extern s32 squad_bot_shot_second_color_us;
extern s32 squad_bot_shot_second_color_team0_us;
extern s32 squad_bot_shot_second_color_team1_us;
extern f32 D_L40_00246FBC;
extern f32 D_L40_00246FC0;
extern f32 squad_bot_follow_min_distance_us;
extern f32 squad_bot_death_fall_speed_us;
extern struct Moby *local_hero_moby_us;
__asm__(".extern D_L40_00246F98, 4");
__asm__(".extern D_L40_00246F8C, 4");
__asm__(".extern D_L40_00246F0C_003EF938, 4");
__asm__(".extern D_L40_00246FA4, 4");
__asm__(".extern D_L40_00246FA8, 4");
__asm__(".extern D_L40_00246FAC, 4");
__asm__(".extern D_L40_00246FB0, 4");
__asm__(".extern D_L40_00246FB4, 4");
__asm__(".extern D_L40_00246FB8, 4");
__asm__(".extern D_L40_00246FBC, 4");
__asm__(".extern D_L40_00246FC0, 4");
__asm__(".extern D_L40_00246F1C, 4");
__asm__(".extern D_L40_00246FA0, 4");
__asm__(".extern D_L40_002485EC, 4");
extern vu0_v4 ranger_aim_offset_axis_us __attribute__((section(".sdata")));
extern struct MapPathTable *D_L40_0028FF00[];
extern vu0_v4 coll_line_hit_point_us;
extern s32 net_time_us __attribute__((section(".data")));

extern void squad_bot_die_effects(struct Moby *);
extern void net_msg_send_destroy_us(void *);
extern void moby_guber_destroy_us(void *);
extern void moby_set_state(void *, s32, s32);
extern void squad_leader_prune_dead(struct Moby *);
extern s32 squad_bot_pre_update(struct Moby *, s32);
extern void squad_bot_emit_exhaust_us(u8 *, struct SquadVars *);
extern void squad_bot_set_team_colour(u8 *m, s32 a1);
extern s32 moby_state_entered(void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_spring(void *, f32, void *, f32, f32, f32, s32);
extern s32 anim_frame_reached_us(void *, f32);
extern void moby_point_position_us(void *, s32, void *);
extern struct DamageRecord *moby_damage_record_us(s32);
extern void vec_set_length_us(void *, void *, f32);
extern void bolt_spawn_mp(struct Moby *, vu0_v4 *, vu0_v4 *, s32, s32, f32, f32, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern void squad_bot_steer_to_us(u8 *, u8 *, f32);
extern void ranger_bot_height_spring_us(struct Moby *);
extern s32 walker_step_in_place(void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void walker_step(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 moby_guber_kind(void *);
extern struct MsgRecord *net_msg_alloc(void);
extern s32 net_msg_header_us(s32, void *, s32, void *, void *);
extern s32 func_L01_0032FE90_003EF938(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void squad_bot_hop_velocity_us(u8 *);
extern void ranger_bot_check_players_near_us(struct Moby *, void *);
extern void moby_sounds_stop_mp(void *, s32);
extern void squad_bot_idle_animation_us(u8 *a0);
extern void moby_anim_blend_if_changed(u8 *, s32, s32, s32);
extern void moby_anim_blend_us(u8 *, s32, s32, s32);
extern void moby_state_age_tick(void *);


typedef struct {
    /* 0x00 */ u8 pad_00[0xB8];
    /* 0xB8 */ struct Moby *parent;
} SquadBotUpdateData;


/*
 * Update callback of the squad bot class 0x109D (registered with net_class_register next to
 * `ranger_bot_net_think` and the create callback). Each frame it syncs the team to the guber,
 * handles death (pVar +0x3E = 2), runs squad_bot_pre_update and then a state machine on the moby
 * state: 1 idle, 3 walk to the aim point, 12 and 13 attack (fire a projectile at the target once
 * the animation reaches its frame), 22 turn towards the target, 23 and 25 follow the destination
 * or leader, 24 hop (squad_bot_hop_velocity), 28 dying (settle to the ground, send the destroy
 * message, explode). At the end it runs the squad's housekeeping and, when the bot is out of the
 * map (a coordinate under 10), sends the destroy message.
 * @param self the bot moby.
 */
void squad_bot_update_us(struct Moby *self) {
    struct SquadVars *v;
    struct DamageRecord *m;
    void *x;
    SquadBotUpdateView *p90;
    u8 st;
    s32 k;
    s32 old;
    f32 ang;
    f32 z;
    f32 step;
    vu0_v4 save;
    vu0_v4 *pos;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 d;

    if (self == 0) {
        return;
    }
    v = self->pvar;
    p90 = *(SquadBotUpdateView **)&((struct Moby *)self)->guber;
    x = p90->x;
    p90->team = v->team;
    *(f32 *)&((struct Moby *)self)->scale = (*(MobyClassScaleView **)&((struct Moby *)self)->pclass)->scale * squad_bot_scale_us;

    if (v->damage.life_state == 2) {
        squad_bot_die_effects(self);
        net_msg_send_destroy_us(x);
        moby_guber_destroy_us(self);
        moby_set_state(self, 0x25, -1);
        self->collision = 0;
        self->mode_flags = (self->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(self, 1);
        return;
    }
    if (v->unk_264 == 0x539) {
        squad_leader_prune_dead(self);
        if (v->count == 1) {
            squad_bot_die_effects(self);
            moby_guber_destroy_us(self);
            moby_set_state(self, 0x25, -1);
            self->collision = 0;
            self->mode_flags = (self->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop_mp(self, 1);
            return;
        }
    }
    if (squad_bot_pre_update(self, (s32)x) != 0) {
        return;
    }
    if (self->state == 0xFD || self->state == 0xFE || self->state == 0x25) {
        return;
    }
    squad_bot_emit_exhaust_us((u8 *)self, v);
    {
        f32 px = self->position.x;
        if ((px < 0.0f || self->position.y < 0.0f) == 0) {
            self->position.x = px;
        } else {
            st = 0;
        }
    }
    squad_bot_set_team_colour((u8 *)self, v->team);
    st = self->state;
    save = self->position;
    k = 0x50;
    self->draw_dist = k;
    *(&self->update_dist) = k;

    switch (st) {
    case 12:
        if (moby_state_entered(self) != 0) {
            moby_anim_blend_if_changed((u8 *)self, 6, 0, 10);
        }
        if (v->target_valid == 1) {
            angle_spring(&self->rotation.z, fast_atan2_us(v->unk_220.x - self->position.x, v->unk_220.y - self->position.y), v->direction, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(2.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME, 0);
            if (anim_frame_reached_us(self, squad_bot_fire_anim_frame_us) != 0) {
                if (v->unk_264 != 0x539) {
                    s32 s;
                    s32 k0;
                    s32 k1;
                    moby_point_position_us(self, D_L40_00246F0C_003EF938, &a);
                    c = *(vu0_v4 *)&v->unk_220;
                    if ((void *)v->moby != 0) {
                        m = moby_damage_record_us((s32)(void *)v->moby);
                        if (m != 0) {
                            vec_set_length_us(&d, &ranger_aim_offset_axis_us, m->aim_height);
                            vec_add_ab(&c, &c, &d);
                        }
                    }
                    vec_sub_ab(&b, &c, &a);
                    vec_set_length_us(&b, &b, 1.0f);
                    s = v->team;
                    k0 = squad_bot_shot_first_color_us;
                    k1 = squad_bot_shot_second_color_us;
                    if (s == 0) {
                        k0 = squad_bot_shot_first_color_team0_us;
                        k1 = squad_bot_shot_second_color_team0_us;
                    } else if (s == 1) {
                        k0 = squad_bot_shot_first_color_team1_us;
                        k1 = squad_bot_shot_second_color_team1_us;
                    }
                    bolt_spawn_mp(self, &a, &b, k0, k1, 2.0f, D_L40_00246FBC, D_L40_00246FC0);
                }
                moby_set_state(self, 0xD, -1);
            }
            if (v->unk_33D == 1 && v->map_path_index != -1) {
                struct MapPathTable *path = D_L40_0028FF00[v->map_path_index];
                if (0.2f < vec_distance_xy_us(&self->position, &((vu0_v4 *)&path->pts[0].x)[v->unk_280])) {
                } else {
                    if (*(&self->cur_seq) != 6) {
                        moby_anim_blend_us((u8 *)self, 6, 0, 10);
                    }
                }
            }
        } else {
            moby_anim_blend_if_changed((u8 *)self, 0, 0, 10);
        }
        if (self->state_time >= 0x3D) {
            moby_set_state(self, 0xD, -1);
        }
        if (v->unk_354 == 1) {
            s32 old = v->saved_flags;
            v->saved_flags = old | 0x10;
            squad_bot_steer_to_us((u8 *)self, v->destination, v->rate);
            v->saved_flags = old;
            ranger_bot_height_spring_us(self);
        }
        walker_step_in_place(self);
        break;
    case 13:
        if (moby_state_entered(self) != 0) {
            if (v->target_valid == 1) {
                moby_anim_blend_us((u8 *)self, 7, 0, 0x14);
            } else {
                moby_anim_blend_us((u8 *)self, 0, 0, 10);
            }
        } else if (*(&self->anim_flags) & 2) {
            if (*(&self->prev_seq) == 7) {
                moby_anim_blend_us((u8 *)self, 5, 0, 0x14);
            } else if (*(&self->prev_seq) == 5) {
                moby_set_state(self, 0xC, -1);
            }
        }
        if (self->state_time >= 0x4C) {
            moby_set_state(self, 0xC, -1);
        }
        if (v->unk_33D == 1 && v->map_path_index != -1) {
            struct MapPathTable *path = D_L40_0028FF00[v->map_path_index];
            if (0.2f < vec_distance_xy_us(&self->position, &((vu0_v4 *)&path->pts[0].x)[v->unk_280])) {
            } else {
                if (*(&self->cur_seq) != 6) {
                    moby_anim_blend_us((u8 *)self, 6, 0, 10);
                }
            }
        }
        if (v->unk_354 == 1) {
            s32 old = v->saved_flags;
            v->saved_flags = old | 0x10;
            squad_bot_steer_to_us((u8 *)self, v->destination, v->rate);
            v->saved_flags = old;
            ranger_bot_height_spring_us(self);
        }
        break;
    case 23:
        if (moby_state_entered(self) != 0) {
            moby_anim_blend_us((u8 *)self, 0, 0, 0x14);
        }
        v->saved_flags |= 5;
        if (v->unk_264 == 0x539) {
            if (v->unk_354 != 0) {
                vu0_v4 *pos = &self->position;
                u8 *dst = v->destination;
                if (vec_distance_xy_us(pos, dst) > squad_bot_follow_min_distance_us) {
                    s32 old = v->saved_flags;
                    v->saved_flags = old | 0x10;
                    squad_bot_steer_to_us((u8 *)self, dst, v->rate);
                    v->saved_flags = old;
                    if (vec_distance_xy_us(pos, dst) > v->unk_A4 * 2.0f) {
                        angle_spring(&self->rotation.z, v->rate, v->direction, DEG_TO_RAD(6.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(6.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME, 0);
                    }
                }
            }
        } else {
            a = self->position;
            pos = &self->position;
            if (v->unk_354 != 0) {
                u8 *dst = v->destination;
                s32 old = v->saved_flags;
                v->saved_flags = old | 0x10;
                squad_bot_steer_to_us((u8 *)self, dst, v->rate);
                v->saved_flags = old;
                if (vec_distance_xy_us(pos, dst) > v->unk_A4 * 2.0f) {
                    angle_spring(&self->rotation.z, v->rate, v->direction, DEG_TO_RAD(6.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(6.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME, 0);
                }
            }
        }
        ranger_bot_height_spring_us(self);
        break;
    case 25: {
        vu0_v4 *pp;
        a = self->position;
        pp = &self->position;
        if (moby_state_entered(self) != 0) {
            moby_anim_blend_us((u8 *)self, 0, 0, 0x14);
            v->unk_2CC = 0;
        }
        if (v->unk_264 == 0x539) {
            if (v->unk_354 != 0) {
                u8 *dst = v->destination;
                if (vec_distance_xy_us(pp, dst) > squad_bot_follow_min_distance_us) {
                    squad_bot_steer_to_us((u8 *)self, dst, v->rate);
                    goto moved;
                }
            }
        } else if (v->unk_354 != 0) {
            squad_bot_steer_to_us((u8 *)self, v->destination, v->rate);
            goto moved;
        }
        qzero(&v->unk_110);
moved:
        ranger_bot_height_spring_us(self);
    }
    case 1:
        if (moby_state_entered(self) != 0 || (*(&self->prev_seq) >= 2 && *(&self->cur_seq) >= 2)) {
            moby_anim_blend_if_changed((u8 *)self, 0, 0, 0x14);
        }
        break;
    case 3:
        if (self->next != 0 || self == local_hero_moby_us) {
            walker_set_params(self, 0.0013888889f, 0.06666667f, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME);
            vec_sub_ba(&c, &v->goal, &self->position);
            b = c;
            a = c;
            ang = fast_atan2_us(v->goal.x - self->position.x, v->goal.y - self->position.y);
            old = v->saved_flags;
            v->saved_flags = old | 0x14;
            walker_step(self, &v->goal, ang);
            if (self->position.z < v->unk_100 + 0.5f) {
                self->position.z = v->unk_100 + 0.5f;
            }
            angle_spring(&self->rotation.z, ang, v->direction, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(600.0f) * NTSC_FRAME_TIME, 0);
            if (self->position.z < v->goal.z) {
                self->position.z += 0.16666667f;
            }
            v->saved_flags = old;
        }
        break;
    case 22:
        if (moby_state_entered(self) != 0 && *(&self->cur_seq) != 8) {
            moby_anim_blend_us((u8 *)self, 8, 0, 10);
        }
        if (v->unk_354 != 0) {
            vu0_v4 *pos = &self->position;
            u8 *dst = v->destination;
            if (vec_distance_xy_us(pos, dst) > squad_bot_follow_min_distance_us) {
                s32 old = v->saved_flags;
                v->saved_flags = old | 0x10;
                squad_bot_steer_to_us((u8 *)self, dst, v->rate);
                v->saved_flags = old;
                if (vec_distance_xy_us(pos, dst) > v->unk_A4 * 2.0f) {
                    angle_spring(&self->rotation.z, v->rate, v->direction, DEG_TO_RAD(6.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(6.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME, 0);
                }
            }
        }
        if (*(&self->anim_flags) & 2) {
            if (v->new_target == -1 || v->new_target == 0) {
                if (v->unk_29C != 0) {
                    moby_set_state(self, 0x17, -1);
                } else {
                    moby_set_state(self, 1, -1);
                }
            } else {
                moby_set_state(self, 0xC, -1);
            }
        }
        break;
    case 28:
        if (moby_state_entered(self) != 0) {
            f32 h;
            if (*(&self->cur_seq) != 9) {
                moby_anim_blend_us((u8 *)self, 9, 0, 10);
            }
            b = self->position;
            a = self->position;
            b.z += 1.0f;
            a.z -= 4.0f;
            if (coll_line_us(&b, &a, 0, self, 0) != 0) {
                h = coll_line_hit_point_us.z;
            } else if (v->team == -1) {
                h = self->position.z;
            } else {
                h = a.z;
            }
            v->floor_z = h;
            if (moby_guber_kind(self) != 0) {
                struct MsgRecord *n = net_msg_alloc();
                if (n == 0) {
                    return;
                }
                n->msg = net_msg_header_us(2, x, net_time_us, x, n);
            }
        }
        z = self->position.z;
        if (v->floor_z < z) {
            step = squad_bot_death_fall_speed_us * NTSC_FRAME_TIME;
            if (step < z - v->floor_z) {
                self->position.z = z - step;
            }
        }
        if (*(&self->anim_flags) & 2) {
            SquadBotUpdateData *e;
            squad_bot_die_effects(self);
            moby_guber_destroy_us(self);
            e = (u8 *)func_L01_0032FE90_003EF938(&self->position, 0, 5, 5, 5, 10, 10, 3, 1.0f, 0.0f, 0.0f, 2.0f,
                                       0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                                       0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            if (e != 0) {
                e->parent = self;
            }
            moby_set_state(self, 0x25, -1);
            self->collision = 0;
            self->mode_flags = (self->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop_mp(self, 1);
            return;
        }
        break;
    case 24:
        squad_bot_hop_velocity_us((u8 *)self);
        break;
    }

    if (v->unk_33D == 1 && v->map_path_index == -1) {
        ranger_bot_check_players_near_us(self, x);
    }
    moby_state_age_tick(self);
    if (self->position.x < 10.0f || self->position.y < 10.0f || self->position.z < 10.0f) {
        if (self->state != 0x1C) {
            net_msg_send_destroy_us(x);
        }
    }
    if (v->unk_264 == 0x539) {
        self->collision = 0;
        self->mode_flags = (self->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(self, 1);
        return;
    }
    squad_bot_idle_animation_us((u8 *)self);
}
/* localdecomp:end func_L40_003EF938 */
