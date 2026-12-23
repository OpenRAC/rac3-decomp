#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;
typedef struct Moby Moby;
typedef struct {
    u8 pad0[0x29C];
    s32 field_29C;
    u8 pad2A0[0x5C];
    s32 count;
    s32 field_300;
    s32 field_304;
    u8 pad308[8];
    Moby *items[1];
} Vars;
typedef struct {
    u8 pad0[0x354];
    s32 field_354;
    u8 pad358[8];
    Vec4 pos;
} VarsB;
struct Moby {
    u8 pad0[0x10];
    Vec4 pos;
    u8 field_20;
    u8 pad21[0x47];
    void *pVar;
};
typedef int u128_3F1460 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec4_003F1538;

/* localdecomp:start func_L40_003EFDE0 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    Vec4 pts[1];
} SquadBotPath;
typedef struct {
    void *x;
    u8 pad4[0x14];
    s32 f18;
} S90_003EFDE0;
typedef struct {
    u8 pad0[0x24];
    f32 scale;
} MobyClassScaleView;
typedef struct {
    u8 pad0[0x24];
    MobyClassScaleView *cls;
    u8 pad28[4];
    f32 scale;
    u8 pad30[0x60];
    S90_003EFDE0 *p90;
} SquadBotMobyView;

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
extern Moby *local_hero_moby;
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
extern Vec4 ranger_aim_offset_axis __attribute__((section(".sdata")));
extern SquadBotPath *map_path_table[];
extern Vec4 coll_line_hit_point;
extern s32 net_time __attribute__((section(".data")));

extern void squad_bot_die_effects(Moby *);
extern void net_msg_send_destroy(void *);
extern void moby_guber_destroy(void *);
extern void moby_set_state(void *, s32, s32);
extern void squad_leader_prune_dead(Moby *);
extern s32 squad_bot_pre_update(Moby *, s32);
extern void squad_bot_emit_exhaust(u8 *, u8 *);
extern void squad_bot_set_team_colour(u8 *m, s32 a1);
extern s32 moby_state_entered(void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_spring(void *, f32, void *, f32, f32, f32, s32);
extern s32 anim_frame_reached(void *, f32);
extern void moby_point_position(void *, s32, void *);
extern u8 *moby_damage_record(s32);
extern void vec_set_length(void *, void *, f32);
extern void bolt_spawn_mp(Moby *, Vec4 *, Vec4 *, s32, s32, f32, f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern void squad_bot_steer_to(u8 *, u8 *, f32);
extern void ranger_bot_height_spring(Moby *);
extern s32 walker_step_in_place(void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void walker_step(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 moby_guber_kind(void *);
extern void *net_msg_alloc(void);
extern s32 net_msg_header(s32, void *, s32, void *, void *);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void squad_bot_hop_velocity(u8 *);
extern void ranger_bot_check_players_near(Moby *, void *);
extern void moby_sounds_stop_mp(void *, s32);
extern void squad_bot_idle_animation(u8 *a0);
extern void moby_anim_blend_if_changed(u8 *, s32, s32, s32);
extern void moby_anim_blend(u8 *, s32, s32, s32);
extern void moby_state_age_tick(void *);

/* squad_bot_update: Update callback of the squad bot class 0x109D (registered with net_class_register next to `ranger_bot_net_think` and the create callback).
 * Each frame it syncs the team (+0x2C0) to the guber, handles death (pVar +0x3E = 2), runs squad_bot_pre_update and then a state machine on the moby state:
 * 1 idle, 3 walk to the aim point (+0x390), 12 and 13 attack (fire a projectile at the target once the animation reaches its frame), 22 turn towards the target,
 * 23 and 25 follow the destination or leader (+0x2E0), 24 hop (squad_bot_hop_velocity), 28 dying (settle to the ground, send the destroy message, explode).
 * At the end it runs the squad's housekeeping and, when the bot is out of the map (a coordinate under 10), sends the destroy message.
 * @param self the bot moby.
 */
void squad_bot_update(Moby *self) {
    u8 *pvars;
    u8 *damage_record;
    void *uid;
    S90_003EFDE0 *guber;
    u8 state;
    s32 k;
    s32 saved_flags;
    f32 yaw;
    f32 bot_z;
    f32 fall_step;
    Vec4 old_pos;
    Vec4 *bot_pos;
    Vec4 a;
    Vec4 b;
    Vec4 c;
    Vec4 d;

    if (self == 0) {
        return;
    }
    pvars = self->pVar;
    guber = ((SquadBotMobyView *)self)->p90;
    uid = guber->x;
    guber->f18 = *(s32 *)(pvars + 0x2C0);
    ((SquadBotMobyView *)self)->scale = ((SquadBotMobyView *)self)->cls->scale * squad_bot_scale;

    if (pvars[0x3E] == 2) {
        squad_bot_die_effects(self);
        net_msg_send_destroy(uid);
        moby_guber_destroy(self);
        moby_set_state(self, 0x25, -1);
        *(s32 *)((u8 *)self + 0x98) = 0;
        *(u16 *)((u8 *)self + 0x34) = (*(u16 *)((u8 *)self + 0x34) | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(self, 1);
        return;
    }
    if (*(s32 *)(pvars + 0x264) == 0x539) {
        squad_leader_prune_dead(self);
        if (*(s32 *)(pvars + 0x2FC) == 1) {
            squad_bot_die_effects(self);
            moby_guber_destroy(self);
            moby_set_state(self, 0x25, -1);
            *(s32 *)((u8 *)self + 0x98) = 0;
            *(u16 *)((u8 *)self + 0x34) = (*(u16 *)((u8 *)self + 0x34) | 0x41) & 0xEFFF;
            moby_sounds_stop_mp(self, 1);
            return;
        }
    }
    if (squad_bot_pre_update(self, (s32)uid) != 0) {
        return;
    }
    if (self->field_20 == 0xFD || self->field_20 == 0xFE || self->field_20 == 0x25) {
        return;
    }
    squad_bot_emit_exhaust((u8 *)self, pvars);
    {
        f32 px = self->pos.x;
        if (!(px < 0.0f || self->pos.y < 0.0f)) {
            self->pos.x = px;
        } else {
            state = 0;
        }
    }
    squad_bot_set_team_colour((u8 *)self, *(s32 *)(pvars + 0x2C0));
    state = self->field_20;
    old_pos = self->pos;
    k = 0x50;
    *(u16 *)((u8 *)self + 0x32) = k;
    *((u8 *)self + 0x30) = k;

    switch (state) {
    case 12:
        if (moby_state_entered(self) != 0) {
            moby_anim_blend_if_changed((u8 *)self, 6, 0, 8);
        }
        if (*(s16 *)(pvars + 0x234) == 1) {
            angle_spring((u8 *)self + 0xF8, fast_atan2(*(f32 *)(pvars + 0x220) - self->pos.x, *(f32 *)(pvars + 0x224) - self->pos.y), pvars + 0x274, 0.010053097f, 0.00083775813f, 0.50265485f, 0);
            if (anim_frame_reached(self, squad_bot_fire_anim_frame) != 0) {
                if (*(s32 *)(pvars + 0x264) != 0x539) {
                    s32 team;
                    s32 k0;
                    s32 k1;
                    moby_point_position(self, squad_bot_muzzle_joint, &a);
                    c = *(Vec4 *)(pvars + 0x220);
                    if (*(s32 *)(pvars + 0x230) != 0) {
                        damage_record = moby_damage_record(*(s32 *)(pvars + 0x230));
                        if (damage_record != 0) {
                            vec_set_length(&d, &ranger_aim_offset_axis, *(f32 *)(damage_record + 0x10));
                            vec_add_ab(&c, &c, &d);
                        }
                    }
                    vec_sub_ab(&b, &c, &a);
                    vec_set_length(&b, &b, 1.2f);
                    team = *(s32 *)(pvars + 0x2C0);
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
            if (pvars[0x33D] == 1 && *(s32 *)(pvars + 0x2B8) != -1) {
                SquadBotPath *path = map_path_table[*(s32 *)(pvars + 0x2B8)];
                if (!(0.2f < vec_distance_xy(&self->pos, &path->pts[*(s32 *)(pvars + 0x280)]))) {
                    if (*((u8 *)self + 0x43) != 6) {
                        moby_anim_blend((u8 *)self, 6, 0, 8);
                    }
                }
            }
        } else {
            moby_anim_blend_if_changed((u8 *)self, 0, 0, 8);
        }
        if (*(u16 *)((u8 *)self + 0x96) >= 0x33) {
            moby_set_state(self, 0xD, -1);
        }
        if (*(s32 *)(pvars + 0x354) == 1) {
            s32 saved_flags = *(s32 *)(pvars + 0xA8);
            *(s32 *)(pvars + 0xA8) = saved_flags | 0x10;
            squad_bot_steer_to((u8 *)self, pvars + 0x2E0, *(f32 *)(pvars + 0x350));
            *(s32 *)(pvars + 0xA8) = saved_flags;
            ranger_bot_height_spring(self);
        }
        walker_step_in_place(self);
        break;
    case 13:
        if (moby_state_entered(self) != 0) {
            if (*(s16 *)(pvars + 0x234) == 1) {
                moby_anim_blend((u8 *)self, 7, 0, 0x11);
            } else {
                moby_anim_blend((u8 *)self, 0, 0, 8);
            }
        } else if (*((u8 *)self + 0x60) & 2) {
            if (*((u8 *)self + 0x42) == 7) {
                moby_anim_blend((u8 *)self, 5, 0, 0x11);
            } else if (*((u8 *)self + 0x42) == 5) {
                moby_set_state(self, 0xC, -1);
            }
        }
        if (*(u16 *)((u8 *)self + 0x96) >= 0x3F) {
            moby_set_state(self, 0xC, -1);
        }
        if (pvars[0x33D] == 1 && *(s32 *)(pvars + 0x2B8) != -1) {
            SquadBotPath *path = map_path_table[*(s32 *)(pvars + 0x2B8)];
            if (!(0.2f < vec_distance_xy(&self->pos, &path->pts[*(s32 *)(pvars + 0x280)]))) {
                if (*((u8 *)self + 0x43) != 6) {
                    moby_anim_blend((u8 *)self, 6, 0, 8);
                }
            }
        }
        if (*(s32 *)(pvars + 0x354) == 1) {
            s32 saved_flags = *(s32 *)(pvars + 0xA8);
            *(s32 *)(pvars + 0xA8) = saved_flags | 0x10;
            squad_bot_steer_to((u8 *)self, pvars + 0x2E0, *(f32 *)(pvars + 0x350));
            *(s32 *)(pvars + 0xA8) = saved_flags;
            ranger_bot_height_spring(self);
        }
        break;
    case 23:
        if (moby_state_entered(self) != 0) {
            moby_anim_blend((u8 *)self, 0, 0, 0x11);
        }
        *(s32 *)(pvars + 0xA8) |= 5;
        if (*(s32 *)(pvars + 0x264) == 0x539) {
            if (*(s32 *)(pvars + 0x354) != 0) {
                Vec4 *bot_pos = &self->pos;
                u8 *destination = pvars + 0x2E0;
                if (vec_distance_xy(bot_pos, destination) > squad_bot_follow_min_distance) {
                    s32 saved_flags = *(s32 *)(pvars + 0xA8);
                    *(s32 *)(pvars + 0xA8) = saved_flags | 0x10;
                    squad_bot_steer_to((u8 *)self, destination, *(f32 *)(pvars + 0x350));
                    *(s32 *)(pvars + 0xA8) = saved_flags;
                    if (vec_distance_xy(bot_pos, destination) > *(f32 *)(pvars + 0xA4) * 2.0f) {
                        angle_spring((u8 *)self + 0xF8, *(f32 *)(pvars + 0x350), pvars + 0x274, 0.0025132743f, 0.0025132743f, 0.12566371f, 0);
                    }
                }
            }
        } else {
            a = self->pos;
            bot_pos = &self->pos;
            if (*(s32 *)(pvars + 0x354) != 0) {
                u8 *destination = pvars + 0x2E0;
                s32 saved_flags = *(s32 *)(pvars + 0xA8);
                *(s32 *)(pvars + 0xA8) = saved_flags | 0x10;
                squad_bot_steer_to((u8 *)self, destination, *(f32 *)(pvars + 0x350));
                *(s32 *)(pvars + 0xA8) = saved_flags;
                if (vec_distance_xy(bot_pos, destination) > *(f32 *)(pvars + 0xA4) * 2.0f) {
                    angle_spring((u8 *)self + 0xF8, *(f32 *)(pvars + 0x350), pvars + 0x274, 0.0025132743f, 0.0025132743f, 0.12566371f, 0);
                }
            }
        }
        ranger_bot_height_spring(self);
        break;
    case 25: {
        Vec4 *bot_pos_ptr;
        a = self->pos;
        bot_pos_ptr = &self->pos;
        if (moby_state_entered(self) != 0) {
            moby_anim_blend((u8 *)self, 0, 0, 0x11);
            *(s32 *)(pvars + 0x2CC) = 0;
        }
        if (*(s32 *)(pvars + 0x264) == 0x539) {
            if (*(s32 *)(pvars + 0x354) != 0) {
                u8 *destination = pvars + 0x2E0;
                if (vec_distance_xy(bot_pos_ptr, destination) > squad_bot_follow_min_distance) {
                    squad_bot_steer_to((u8 *)self, destination, *(f32 *)(pvars + 0x350));
                    goto moved;
                }
            }
        } else if (*(s32 *)(pvars + 0x354) != 0) {
            squad_bot_steer_to((u8 *)self, pvars + 0x2E0, *(f32 *)(pvars + 0x350));
            goto moved;
        }
        qzero(pvars + 0x110);
moved:
        ranger_bot_height_spring(self);
    }
    case 1:
        if (moby_state_entered(self) != 0 || (*((u8 *)self + 0x42) >= 2 && *((u8 *)self + 0x43) >= 2)) {
            moby_anim_blend_if_changed((u8 *)self, 0, 0, 0x11);
        }
        break;
    case 3:
        if (*(s32 *)((u8 *)self + 0x28) != 0 || self == local_hero_moby) {
            walker_set_params(self, 0.002f, 0.080000006f, 0.50265485f, 0.50265485f);
            vec_sub_ba(&c, pvars + 0x390, &self->pos);
            b = c;
            a = c;
            yaw = fast_atan2(*(f32 *)(pvars + 0x390) - self->pos.x, *(f32 *)(pvars + 0x394) - self->pos.y);
            saved_flags = *(s32 *)(pvars + 0xA8);
            *(s32 *)(pvars + 0xA8) = saved_flags | 0x14;
            walker_step(self, pvars + 0x390, yaw);
            if (self->pos.z < *(f32 *)(pvars + 0x100) + 0.5f) {
                self->pos.z = *(f32 *)(pvars + 0x100) + 0.5f;
            }
            angle_spring((u8 *)self + 0xF8, yaw, pvars + 0x274, 0.010053097f, 0.010053097f, 0.20943952f, 0);
            if (self->pos.z < *(f32 *)(pvars + 0x398)) {
                self->pos.z += 0.20000002f;
            }
            *(s32 *)(pvars + 0xA8) = saved_flags;
        }
        break;
    case 22:
        if (moby_state_entered(self) != 0 && *((u8 *)self + 0x43) != 8) {
            moby_anim_blend((u8 *)self, 8, 0, 8);
        }
        if (*(s32 *)(pvars + 0x354) != 0) {
            Vec4 *bot_pos = &self->pos;
            u8 *destination = pvars + 0x2E0;
            if (vec_distance_xy(bot_pos, destination) > squad_bot_follow_min_distance) {
                s32 saved_flags = *(s32 *)(pvars + 0xA8);
                *(s32 *)(pvars + 0xA8) = saved_flags | 0x10;
                squad_bot_steer_to((u8 *)self, destination, *(f32 *)(pvars + 0x350));
                *(s32 *)(pvars + 0xA8) = saved_flags;
                if (vec_distance_xy(bot_pos, destination) > *(f32 *)(pvars + 0xA4) * 2.0f) {
                    angle_spring((u8 *)self + 0xF8, *(f32 *)(pvars + 0x350), pvars + 0x274, 0.0025132743f, 0.0025132743f, 0.12566371f, 0);
                }
            }
        }
        if (*((u8 *)self + 0x60) & 2) {
            if (*(s32 *)(pvars + 0x308) == -1 || *(s32 *)(pvars + 0x308) == 0) {
                if (*(s32 *)(pvars + 0x29C) != 0) {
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
            if (*((u8 *)self + 0x43) != 9) {
                moby_anim_blend((u8 *)self, 9, 0, 8);
            }
            b = self->pos;
            a = self->pos;
            b.z += 1.0f;
            a.z -= 4.0f;
            if (coll_line(&b, &a, 0, self, 0) != 0) {
                floor_z = coll_line_hit_point.z;
            } else if (*(s32 *)(pvars + 0x2C0) == -1) {
                floor_z = self->pos.z;
            } else {
                floor_z = a.z;
            }
            *(f32 *)(pvars + 0x260) = floor_z;
            if (moby_guber_kind(self) != 0) {
                s32 *msg = net_msg_alloc();
                if (msg == 0) {
                    return;
                }
                *msg = net_msg_header(2, uid, net_time, uid, msg);
            }
        }
        bot_z = self->pos.z;
        if (*(f32 *)(pvars + 0x260) < bot_z) {
            fall_step = squad_bot_death_fall_speed * 0.020000001f;
            if (fall_step < bot_z - *(f32 *)(pvars + 0x260)) {
                self->pos.z = bot_z - fall_step;
            }
        }
        if (*((u8 *)self + 0x60) & 2) {
            u8 *explosion;
            squad_bot_die_effects(self);
            moby_guber_destroy(self);
            explosion = (u8 *)explosion_spawn(&self->pos, 0, 5, 5, 5, 10, 10, 3, 1.0f, 0.0f, 0.0f, 2.0f,
                                       0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                                       0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            if (explosion != 0) {
                *(Moby **)(explosion + 0xB8) = self;
            }
            moby_set_state(self, 0x25, -1);
            *(s32 *)((u8 *)self + 0x98) = 0;
            *(u16 *)((u8 *)self + 0x34) = (*(u16 *)((u8 *)self + 0x34) | 0x41) & 0xEFFF;
            moby_sounds_stop_mp(self, 1);
            return;
        }
        break;
    case 24:
        squad_bot_hop_velocity((u8 *)self);
        break;
    }

    if (pvars[0x33D] == 1 && *(s32 *)(pvars + 0x2B8) == -1) {
        ranger_bot_check_players_near(self, uid);
    }
    moby_state_age_tick(self);
    if (self->pos.x < 10.0f || self->pos.y < 10.0f || self->pos.z < 10.0f) {
        if (self->field_20 != 0x1C) {
            net_msg_send_destroy(uid);
        }
    }
    if (*(s32 *)(pvars + 0x264) == 0x539) {
        *(s32 *)((u8 *)self + 0x98) = 0;
        *(u16 *)((u8 *)self + 0x34) = (*(u16 *)((u8 *)self + 0x34) | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(self, 1);
        return;
    }
    squad_bot_idle_animation((u8 *)self);
}
/* localdecomp:end func_L40_003EFDE0 */
