#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"


/* localdecomp:start func_L40_003EFDE0 */
#include "vu0.h"


extern f32 squad_bot_scale;
extern f32 squad_bot_fire_anim_frame;
extern s32 squad_bot_muzzle_joint;
extern s32 squad_bot_shot_first_color;
extern s32 squad_bot_shot_first_color_team0;
extern s32 squad_bot_shot_first_color_team1;
extern s32 squad_bot_shot_second_color;
extern s32 squad_bot_shot_second_color_team0;
extern s32 squad_bot_shot_second_color_team1;
extern f32 D_L40_00246E3C;
extern f32 D_L40_00246E40;
extern f32 squad_bot_follow_min_distance;
extern f32 squad_bot_death_fall_speed;
extern struct Moby *local_hero_moby;
__asm__(".extern D_L40_00246E18, 4");
__asm__(".extern D_L40_00246E0C, 4");
__asm__(".extern D_L40_00246D8C, 4");
__asm__(".extern D_L40_00246E24, 4");
__asm__(".extern D_L40_00246E28, 4");
__asm__(".extern D_L40_00246E2C, 4");
__asm__(".extern D_L40_00246E30, 4");
__asm__(".extern D_L40_00246E34, 4");
__asm__(".extern D_L40_00246E38, 4");
__asm__(".extern D_L40_00246E3C, 4");
__asm__(".extern D_L40_00246E40, 4");
__asm__(".extern D_L40_00246D9C, 4");
__asm__(".extern D_L40_00246E20, 4");
__asm__(".extern D_L40_0024846C, 4");
extern vu0_v4 ranger_aim_offset_axis __attribute__((section(".sdata")));
extern struct MapPathTable *map_path_table[];
extern vu0_v4 coll_line_hit_point;
extern s32 net_time __attribute__((section(".data")));

extern void squad_bot_die_effects(struct Moby *);
extern void net_msg_send_destroy(void *);
extern void moby_guber_destroy(void *);
extern void moby_set_state(void *, s32, s32);
extern void squad_leader_prune_dead(struct Moby *);
extern s32 squad_bot_pre_update(struct Moby *, s32);
extern void squad_bot_emit_exhaust(u8 *, struct SquadVars *);
extern void squad_bot_set_team_colour(u8 *m, s32 a1);
extern s32 moby_state_entered(void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_spring(void *, f32, void *, f32, f32, f32, s32);
extern s32 anim_frame_reached(void *, f32);
extern void moby_point_position(void *, s32, void *);
extern u8 *moby_damage_record(s32);
extern void vec_set_length(void *, void *, f32);
extern void bolt_spawn_mp(struct Moby *, vu0_v4 *, vu0_v4 *, s32, s32, f32, f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern void squad_bot_steer_to(u8 *, u8 *, f32);
extern void ranger_bot_height_spring(struct Moby *);
extern s32 walker_step_in_place(void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void walker_step(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 moby_guber_kind(void *);
extern struct MsgRecord *net_msg_alloc(void);
extern s32 net_msg_header(s32, void *, s32, void *, void *);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void squad_bot_hop_velocity(u8 *);
extern void ranger_bot_check_players_near(struct Moby *, void *);
extern void moby_sounds_stop_mp(void *, s32);
extern void squad_bot_idle_animation(u8 *a0);
extern void moby_anim_blend_if_changed(u8 *, s32, s32, s32);
extern void moby_anim_blend(u8 *, s32, s32, s32);
extern void moby_state_age_tick(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0xB8];
    /* 0xB8 */ void *unk_B8;
} SquadBotUpdateExplosion;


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
void squad_bot_update(struct Moby *self) {
    struct SquadVars *pvars;
    SquadBotUpdateDamageRecord *damage_record;
    void *uid;
    SquadBotUpdateView *guber;
    u8 state;
    s32 k;
    s32 saved_flags;
    f32 yaw;
    f32 bot_z;
    f32 fall_step;
    vu0_v4 old_pos;
    vu0_v4 *bot_pos;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 d;

    if (self == 0) {
        return;
    }
    pvars = self->pvar;
    guber = *(SquadBotUpdateView **)&((struct Moby *)self)->guber;
    uid = guber->x;
    guber->team = pvars->team;
    *(f32 *)&((struct Moby *)self)->scale = (*(MobyClassScaleView **)&((struct Moby *)self)->pclass)->scale * squad_bot_scale;

    if (pvars->damage.life_state == 2) {
        squad_bot_die_effects(self);
        net_msg_send_destroy(uid);
        moby_guber_destroy(self);
        moby_set_state(self, 0x25, -1);
        self->collision = 0;
        self->mode_flags = (self->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(self, 1);
        return;
    }
    if (pvars->unk_264 == 0x539) {
        squad_leader_prune_dead(self);
        if (pvars->count == 1) {
            squad_bot_die_effects(self);
            moby_guber_destroy(self);
            moby_set_state(self, 0x25, -1);
            self->collision = 0;
            self->mode_flags = (self->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop_mp(self, 1);
            return;
        }
    }
    if (squad_bot_pre_update(self, (s32)uid) != 0) {
        return;
    }
    if (self->state == 0xFD || self->state == 0xFE || self->state == 0x25) {
        return;
    }
    squad_bot_emit_exhaust((u8 *)self, pvars);
    {
        f32 px = self->position.x;
        if (!(px < 0.0f || self->position.y < 0.0f)) {
            self->position.x = px;
        } else {
            state = 0;
        }
    }
    squad_bot_set_team_colour((u8 *)self, pvars->team);
    state = self->state;
    old_pos = self->position;
    k = 0x50;
    self->draw_dist = k;
    *(&self->update_dist) = k;

    switch (state) {
    case 12:
        if (moby_state_entered(self) != 0) {
            moby_anim_blend_if_changed((u8 *)self, 6, 0, 8);
        }
        if (pvars->unk_234 == 1) {
            angle_spring(&self->rotation.z, fast_atan2(pvars->unk_220.x - self->position.x, pvars->unk_220.y - self->position.y), pvars->direction, 0.010053097f, 0.00083775813f, 0.50265485f, 0);
            if (anim_frame_reached(self, squad_bot_fire_anim_frame) != 0) {
                if (pvars->unk_264 != 0x539) {
                    s32 team;
                    s32 k0;
                    s32 k1;
                    moby_point_position(self, squad_bot_muzzle_joint, &a);
                    c = *(vu0_v4 *)&pvars->unk_220;
                    if (pvars->moby != 0) {
                        damage_record = moby_damage_record((s32)pvars->moby);
                        if (damage_record != 0) {
                            vec_set_length(&d, &ranger_aim_offset_axis, damage_record->unk_10);
                            vec_add_ab(&c, &c, &d);
                        }
                    }
                    vec_sub_ab(&b, &c, &a);
                    vec_set_length(&b, &b, 1.2f);
                    team = pvars->team;
                    k0 = squad_bot_shot_first_color;
                    k1 = squad_bot_shot_second_color;
                    if (team == 0) {
                        k0 = squad_bot_shot_first_color_team0;
                        k1 = squad_bot_shot_second_color_team0;
                    } else if (team == 1) {
                        k0 = squad_bot_shot_first_color_team1;
                        k1 = squad_bot_shot_second_color_team1;
                    }
                    bolt_spawn_mp(self, &a, &b, k0, k1, 2.0f, D_L40_00246E3C, D_L40_00246E40);
                }
                moby_set_state(self, 0xD, -1);
            }
            if (pvars->unk_33D == 1 && pvars->map_path_index != -1) {
                struct MapPathTable *path = map_path_table[pvars->map_path_index];
                if (!(0.2f < vec_distance_xy(&self->position, &path->pts[pvars->unk_280]))) {
                    if (*(&self->cur_seq) != 6) {
                        moby_anim_blend((u8 *)self, 6, 0, 8);
                    }
                }
            }
        } else {
            moby_anim_blend_if_changed((u8 *)self, 0, 0, 8);
        }
        if (self->state_time >= 0x33) {
            moby_set_state(self, 0xD, -1);
        }
        if (pvars->unk_354 == 1) {
            s32 saved_flags = pvars->saved_flags;
            pvars->saved_flags = saved_flags | 0x10;
            squad_bot_steer_to((u8 *)self, pvars->unk_2E0, pvars->rate);
            pvars->saved_flags = saved_flags;
            ranger_bot_height_spring(self);
        }
        walker_step_in_place(self);
        break;
    case 13:
        if (moby_state_entered(self) != 0) {
            if (pvars->unk_234 == 1) {
                moby_anim_blend((u8 *)self, 7, 0, 0x11);
            } else {
                moby_anim_blend((u8 *)self, 0, 0, 8);
            }
        } else if (*(&self->anim_flags) & 2) {
            if (*(&self->prev_seq) == 7) {
                moby_anim_blend((u8 *)self, 5, 0, 0x11);
            } else if (*(&self->prev_seq) == 5) {
                moby_set_state(self, 0xC, -1);
            }
        }
        if (self->state_time >= 0x3F) {
            moby_set_state(self, 0xC, -1);
        }
        if (pvars->unk_33D == 1 && pvars->map_path_index != -1) {
            struct MapPathTable *path = map_path_table[pvars->map_path_index];
            if (!(0.2f < vec_distance_xy(&self->position, &path->pts[pvars->unk_280]))) {
                if (*(&self->cur_seq) != 6) {
                    moby_anim_blend((u8 *)self, 6, 0, 8);
                }
            }
        }
        if (pvars->unk_354 == 1) {
            s32 saved_flags = pvars->saved_flags;
            pvars->saved_flags = saved_flags | 0x10;
            squad_bot_steer_to((u8 *)self, pvars->unk_2E0, pvars->rate);
            pvars->saved_flags = saved_flags;
            ranger_bot_height_spring(self);
        }
        break;
    case 23:
        if (moby_state_entered(self) != 0) {
            moby_anim_blend((u8 *)self, 0, 0, 0x11);
        }
        pvars->saved_flags |= 5;
        if (pvars->unk_264 == 0x539) {
            if (pvars->unk_354 != 0) {
                vu0_v4 *bot_pos = &self->position;
                u8 *destination = pvars->unk_2E0;
                if (vec_distance_xy(bot_pos, destination) > squad_bot_follow_min_distance) {
                    s32 saved_flags = pvars->saved_flags;
                    pvars->saved_flags = saved_flags | 0x10;
                    squad_bot_steer_to((u8 *)self, destination, pvars->rate);
                    pvars->saved_flags = saved_flags;
                    if (vec_distance_xy(bot_pos, destination) > pvars->unk_A4 * 2.0f) {
                        angle_spring(&self->rotation.z, pvars->rate, pvars->direction, 0.0025132743f, 0.0025132743f, 0.12566371f, 0);
                    }
                }
            }
        } else {
            a = self->position;
            bot_pos = &self->position;
            if (pvars->unk_354 != 0) {
                u8 *destination = pvars->unk_2E0;
                s32 saved_flags = pvars->saved_flags;
                pvars->saved_flags = saved_flags | 0x10;
                squad_bot_steer_to((u8 *)self, destination, pvars->rate);
                pvars->saved_flags = saved_flags;
                if (vec_distance_xy(bot_pos, destination) > pvars->unk_A4 * 2.0f) {
                    angle_spring(&self->rotation.z, pvars->rate, pvars->direction, 0.0025132743f, 0.0025132743f, 0.12566371f, 0);
                }
            }
        }
        ranger_bot_height_spring(self);
        break;
    case 25: {
        vu0_v4 *bot_pos_ptr;
        a = self->position;
        bot_pos_ptr = &self->position;
        if (moby_state_entered(self) != 0) {
            moby_anim_blend((u8 *)self, 0, 0, 0x11);
            pvars->unk_2CC = 0;
        }
        if (pvars->unk_264 == 0x539) {
            if (pvars->unk_354 != 0) {
                u8 *destination = pvars->unk_2E0;
                if (vec_distance_xy(bot_pos_ptr, destination) > squad_bot_follow_min_distance) {
                    squad_bot_steer_to((u8 *)self, destination, pvars->rate);
                    goto moved;
                }
            }
        } else if (pvars->unk_354 != 0) {
            squad_bot_steer_to((u8 *)self, pvars->unk_2E0, pvars->rate);
            goto moved;
        }
        qzero(&pvars->unk_110);
moved:
        ranger_bot_height_spring(self);
    }
    case 1:
        if (moby_state_entered(self) != 0 || (*(&self->prev_seq) >= 2 && *(&self->cur_seq) >= 2)) {
            moby_anim_blend_if_changed((u8 *)self, 0, 0, 0x11);
        }
        break;
    case 3:
        if (self->next != 0 || self == local_hero_moby) {
            walker_set_params(self, 0.002f, 0.080000006f, 0.50265485f, 0.50265485f);
            vec_sub_ba(&c, &pvars->goal, &self->position);
            b = c;
            a = c;
            yaw = fast_atan2(pvars->goal.x - self->position.x, pvars->goal.y - self->position.y);
            saved_flags = pvars->saved_flags;
            pvars->saved_flags = saved_flags | 0x14;
            walker_step(self, &pvars->goal, yaw);
            if (self->position.z < pvars->unk_100 + 0.5f) {
                self->position.z = pvars->unk_100 + 0.5f;
            }
            angle_spring(&self->rotation.z, yaw, pvars->direction, 0.010053097f, 0.010053097f, 0.20943952f, 0);
            if (self->position.z < pvars->goal.z) {
                self->position.z += 0.20000002f;
            }
            pvars->saved_flags = saved_flags;
        }
        break;
    case 22:
        if (moby_state_entered(self) != 0 && *(&self->cur_seq) != 8) {
            moby_anim_blend((u8 *)self, 8, 0, 8);
        }
        if (pvars->unk_354 != 0) {
            vu0_v4 *bot_pos = &self->position;
            u8 *destination = pvars->unk_2E0;
            if (vec_distance_xy(bot_pos, destination) > squad_bot_follow_min_distance) {
                s32 saved_flags = pvars->saved_flags;
                pvars->saved_flags = saved_flags | 0x10;
                squad_bot_steer_to((u8 *)self, destination, pvars->rate);
                pvars->saved_flags = saved_flags;
                if (vec_distance_xy(bot_pos, destination) > pvars->unk_A4 * 2.0f) {
                    angle_spring(&self->rotation.z, pvars->rate, pvars->direction, 0.0025132743f, 0.0025132743f, 0.12566371f, 0);
                }
            }
        }
        if (*(&self->anim_flags) & 2) {
            if (pvars->new_target == -1 || pvars->new_target == 0) {
                if (pvars->unk_29C != 0) {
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
            f32 floor_z;
            if (*(&self->cur_seq) != 9) {
                moby_anim_blend((u8 *)self, 9, 0, 8);
            }
            b = self->position;
            a = self->position;
            b.z += 1.0f;
            a.z -= 4.0f;
            if (coll_line(&b, &a, 0, self, 0) != 0) {
                floor_z = coll_line_hit_point.z;
            } else if (pvars->team == -1) {
                floor_z = self->position.z;
            } else {
                floor_z = a.z;
            }
            pvars->floor_z = floor_z;
            if (moby_guber_kind(self) != 0) {
                struct MsgRecord *msg = net_msg_alloc();
                if (msg == 0) {
                    return;
                }
                msg->msg = net_msg_header(2, uid, net_time, uid, msg);
            }
        }
        bot_z = self->position.z;
        if (pvars->floor_z < bot_z) {
            fall_step = squad_bot_death_fall_speed * 0.020000001f;
            if (fall_step < bot_z - pvars->floor_z) {
                self->position.z = bot_z - fall_step;
            }
        }
        if (*(&self->anim_flags) & 2) {
            SquadBotUpdateExplosion *explosion;
            squad_bot_die_effects(self);
            moby_guber_destroy(self);
            explosion = (u8 *)explosion_spawn(&self->position, 0, 5, 5, 5, 10, 10, 3, 1.0f, 0.0f, 0.0f, 2.0f,
                                       0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                                       0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            if (explosion != 0) {
                explosion->unk_B8 = self;
            }
            moby_set_state(self, 0x25, -1);
            self->collision = 0;
            self->mode_flags = (self->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop_mp(self, 1);
            return;
        }
        break;
    case 24:
        squad_bot_hop_velocity((u8 *)self);
        break;
    }

    if (pvars->unk_33D == 1 && pvars->map_path_index == -1) {
        ranger_bot_check_players_near(self, uid);
    }
    moby_state_age_tick(self);
    if (self->position.x < 10.0f || self->position.y < 10.0f || self->position.z < 10.0f) {
        if (self->state != 0x1C) {
            net_msg_send_destroy(uid);
        }
    }
    if (pvars->unk_264 == 0x539) {
        self->collision = 0;
        self->mode_flags = (self->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(self, 1);
        return;
    }
    squad_bot_idle_animation((u8 *)self);
}
/* localdecomp:end func_L40_003EFDE0 */
