#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/shared_gameplay_records.h"
#include "structs/enemy.h"

#include "vu0.h"
extern f32 vec_distance_xy_us(void *a, void *b);
extern f32 fast_atan2_us(f32 x, f32 y);
extern s32 ranger_neutral_team_color_us;
extern u8 *team_code_table_us[];
extern void moby_remove_us(void *);
extern void moby_point_position_us(u8*m, s32 a1, void*pos);
extern void ranger_net_update_us(struct Moby *m);
extern void moby_point_position_us(u8 *m, s32 a1, void *pos);
extern s32 *D_L40_0028FF00[];
extern s32 rand_int_mp_us(s32 lo, s32 hi);
extern void ranger_anim_blend_both(u8 *a0, s32 a1, s32 a2, s32 a3);
#include "vu0.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/gameplay_types.h"
extern u8 *local_hero_moby_us;
extern void ranger_die_effects(u8 *m);
extern void moby_guber_destroy_us();
extern void net_msg_send_destroy_us(s32 uid);
extern void moby_set_state(u8 *m, s32 state, s32 a2);
extern u8 *func_L01_0032FE90_0040B638(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u8 *guber_find_player(u32);
extern s32 moby_guber_kind(u8 *m);
extern void vec_set_length_us(void *d, void *s, f32 k);

/* localdecomp:start func_L40_0040B638 */
__asm__(".extern D_L40_002473C4, 4");
__asm__(".extern D_L40_002473C8, 4");
__asm__(".extern D_L40_002473DC, 4");
__asm__(".extern D_L40_002473E0, 4");
__asm__(".extern D_L40_002473E4, 4");
__asm__(".extern D_L40_002473F4, 4");
__asm__(".extern D_L40_002473F8, 4");
__asm__(".extern D_L40_002473FC, 4");
__asm__(".extern D_L40_00247400, 4");
__asm__(".extern D_L40_00247404, 4");
__asm__(".extern D_L40_00247408, 4");
__asm__(".extern D_L40_0024740C, 4");
__asm__(".extern D_L40_00247410, 4");
__asm__(".extern D_L40_002485EC, 4");
extern s32 ranger_muzzle_point_us;
extern f32 ranger_fire_anim_frame_us;
extern f32 ranger_home_chase_range_us;
extern s32 ranger_fire_state_ticks_us;
extern s32 ranger_shot_ember_color_us;
extern s32 ranger_shot_ember_color_team0_us;
extern s32 ranger_shot_ember_color_team1_us;
extern s32 ranger_shot_impact_color_us;
extern s32 ranger_shot_impact_color_team0_us;
extern s32 ranger_shot_impact_color_team1_us;
extern f32 ranger_shot_scale_us;
extern f32 ranger_shot_speed_us;

extern u8 ranger_aim_offset_axis_us[] __attribute__((section(".sdata")));

extern u32 net_client_index_us[];
extern s32 ranger_update_prelude(u8 *m, s32 a1);
extern s32 moby_state_entered(u8 *m);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(u8 *, s32, s32);
extern f32 dist2_xy(void *, void *);
extern s32 walker_step_facing_point(u8 *, void *);
extern f32 angle_spring(void *, f32, void *, f32, f32, f32, s32);
extern s32 anim_frame_reached_us(u8 *, f32);
extern struct DamageRecord *moby_damage_record_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void bolt_spawn_mp(u8 *, void *, void *, s32, s32, f32, f32, f32);
extern void ranger_state_age_tick(void *);
extern void net_msg_send_destroy_us(s32);
extern void ranger_hop_velocity_us(u8 *m);
extern s32 ranger_player_in_way(u8 *m);
extern void ranger_walk_towards(u8 *m, void *target, f32 yaw);
extern void ranger_walk_animation_speed_us(u8 *m);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
} RangerNetUpdateUnk00;


/* Guber update of the Ranger legs: after ranger_update_prelude it runs the state machine on the
   moby state. States 1 to 3 walk the path and fight the target (aim, fire a projectile at the
   animation frame, melee range), state 4 dies, 5 is the return after leaving the map, 0x25 and
   0x26 are dead. @param m the legs moby. */
void ranger_net_update_us(struct Moby *m) {
    s32 *ctx;
    struct RangerVars *v;
    s32 uid;
    s32 st;
    s32 c;
    s32 sh;
    s16 s;
    u8 b;
    vu0_v4 B;
    vu0_v4 A;
    vu0_v4 D;
    vu0_v4 C;

    if (m == 0) {
        return;
    }
    ctx = m->guber;
    v = m->pvar;
    uid = ctx[0];
    if ((u32)(m->state - 0x25) < 2) {
        moby_guber_destroy_us();
        if (v->torso != 0 && ((struct Moby *)v->torso)->oclass == 0x109E) {
            moby_remove_us(v->torso);
        }
        v->torso = 0;
        return;
    }
    if (ranger_update_prelude(m, uid) != 0) {
        return;
    }
    st = m->state;
    if ((u8)st == 0xFD || (u8)st == 0xFE) {
        return;
    }
    if ((u8)st == 0x25) {
        return;
    }
    if ((u8)st == 0x26) {
        return;
    }
    if (v->unk_2B8 != -1) {
        s32 tv = ((RangerLegsUpdateTeamCodeTable *)team_code_table_us[0])->unk_88[v->unk_2B8];
        v->team_code = tv;
        ctx[6] = tv;
    }
    c = v->team_code;
    if ((u32)c >= 2) {
        c = ranger_neutral_team_color_us;
    }
    m->armor_tint = (((m->armor_tint) | 0x80) & 0x8F) | (c << 4);
    if ((u8 *)(void *)v->torso != 0) {
        ((struct Moby *)v->torso)->armor_tint |= 0x80;
        ((struct Moby *)v->torso)->armor_tint &= 0x8F;
        ((struct Moby *)v->torso)->armor_tint |= c << 4;
    }
    if (m->next == 0 && m != local_hero_moby_us) {
        return;
    }
    if (moby_guber_kind(m) != 0) {
        m->update_dist = 0xFF;
        ((struct Moby *)v->torso)->draw_dist = 0xFF;
        m->draw_dist = 0xFF;
    } else {
        m->update_dist = 0x46;
        ((struct Moby *)v->torso)->draw_dist = 0x3C;
        m->draw_dist = 0x3C;
    }
    if ((u8 *)(void *)v->torso != 0) {
        ((struct Moby *)v->torso)->collision = 0;
    }
    switch (m->state) {
    case 2:
        if (moby_state_entered(m) != 0) {
            moby_anim_blend_us(v->torso, 4, 0, 10);
        }
        if (v->in_sight == 1) {
            if (v->map_path_index == -1) {
                u8 *p = &v->target_pos;
                if (dist2_xy(&v->position2, p) < ranger_home_chase_range_us && ranger_player_in_way(m) == 0) {
                    walker_step_facing_point(m, p);
                    ranger_walk_animation_speed_us(m);
                    m->anim_speed = 1.0f;
                }
            }
            {
                struct RangerNetTorso *t = (u8 *)v->torso + 0xF8;
                angle_spring(t, fast_atan2_us(v->target_pos.x - m->position.x, v->target_pos.y - m->position.y),
                                  v->direction, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(2.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME, 0);
            }
            if (anim_frame_reached_us(v->torso, ranger_fire_anim_frame_us) != 0) {
                moby_point_position_us(v->torso, ranger_muzzle_point_us, &A);
                B = v->target_pos;
                if (v->moby != 0) {
                    struct DamageRecord *r = moby_damage_record_us((void *)v->moby);
                    if (r != 0) {
                        vec_set_length_us(&C, ranger_aim_offset_axis_us, r->aim_height);
                        vec_add_ab(&B, &B, &C);
                    }
                }
                vec_sub_ab(&D, &B, &A);
                vec_set_length_us(&D, &D, 0.6666667f);
                {
                    s32 a7 = ranger_shot_ember_color_us;
                    s32 a8 = ranger_shot_impact_color_us;
                    if (v->team_code == 0) {
                        a7 = ranger_shot_ember_color_team0_us;
                        a8 = ranger_shot_impact_color_team0_us;
                    } else if (v->team_code == 1) {
                        a7 = ranger_shot_ember_color_team1_us;
                        a8 = ranger_shot_impact_color_team1_us;
                    }
                    bolt_spawn_mp(m, &A, &D, a7, a8, v->damage_3D4, ranger_shot_scale_us, ranger_shot_speed_us);
                }
            }
            if (v->map_path_index != -1) {
                u8 *path = (u8 *)D_L40_0028FF00[v->map_path_index];
                if (vec_distance_xy_us(&m->position, path + (v->unk_290 * 16 + 0x10)) > 0.2f && ranger_player_in_way(m) == 0) {
                    if (m->cur_seq != 10) {
                        moby_anim_blend_us(m, 10, 0, 10);
                    }
                    walker_step_facing_point(m, path + (v->unk_290 * 16 + 0x10));
                } else if (m->cur_seq != 4) {
                    moby_anim_blend_us(m, 4, 0, 10);
                }
            }
        } else {
            ranger_anim_blend_both(m, 0, 0, 10);
            qzero(&v->unk_110);
        }
        if (m->state_time >= 0x3D || (m->anim_flags & 2) != 0) {
            moby_set_state(m, 3, -1);
        }
        break;
    case 3:
        {
            struct Moby *t = v->torso;
            if ((t->anim_flags & 2) != 0) {
                if (t->cur_seq == 4) {
                    if (v->in_sight == 1) {
                        moby_anim_blend_us(t, 5, 0, 10);
                    } else {
                        moby_anim_blend_us(t, 0, 0, 10);
                    }
                } else if (t->cur_seq == 5) {
                    moby_set_state(m, 2, -1);
                }
            }
        }
        {
            struct RangerNetTorso *t = (u8 *)v->torso + 0xF8;
            angle_spring(t, fast_atan2_us(v->target_pos.x - m->position.x, v->target_pos.y - m->position.y),
                              v->direction, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(2.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME, 0);
        }
        if (ranger_fire_state_ticks_us < m->state_time) {
            moby_set_state(m, 2, -1);
        }
        if (v->map_path_index != -1) {
            u8 *path = (u8 *)D_L40_0028FF00[v->map_path_index];
            if (vec_distance_xy_us(&m->position, path + (v->unk_290 * 16 + 0x10)) > 0.2f && ranger_player_in_way(m) == 0) {
                if (m->cur_seq != 10) {
                    moby_anim_blend_us(m, 10, 0, 10);
                }
                walker_step_facing_point(m, path + (v->unk_290 * 16 + 0x10));
            } else {
                struct RangerNetTorso *t = v->torso;
                if (m->cur_seq != t->unk_43) {
                    moby_anim_blend_us(m, t->unk_43, 0, 10);
                }
            }
        } else {
            if (m->cur_seq != 9) {
                moby_anim_blend_us(m, 9, 0, 10);
            }
            if (v->unk_2EC == 1) {
                s32 fl = v->walker_flags;
                v->walker_flags = fl | 0x10;
                ranger_walk_towards(m, &v->target, v->yaw_2E4);
                ranger_walk_animation_speed_us(m);
                m->anim_speed = 1.0f;
                v->walker_flags = fl;
            }
        }
        break;
    case 1:
        if (moby_state_entered(m) != 0) {
            ranger_anim_blend_both(m, 0, 0, 0x14);
            moby_point_position_us(m, 0, (u8 *)v->torso + 0x10);
            ((struct Moby *)v->torso)->rotation.x = m->rotation.x;
            ((struct Moby *)v->torso)->rotation.y = m->rotation.y;
        }
        if (v->map_path_index != -1 && v->unk_340 != -1) {
            u8 *path = (u8 *)D_L40_0028FF00[v->map_path_index];
            if (vec_distance_xy_us(&m->position, path + (v->unk_340 * 16 + 0x10)) > 0.8f && ranger_player_in_way(m) == 0) {
                if (m->cur_seq != 9) {
                    moby_anim_blend_us(m, 9, 0, 10);
                }
                walker_step_facing_point(m, path + (v->unk_340 * 16 + 0x10));
                ((struct Moby *)v->torso)->rotation.z = m->rotation.z;
                break;
            }
            if ((m->anim_flags & 2) == 0) {
                if (m->cur_seq != 9) {
                    break;
                }
            }
        } else if ((m->anim_flags & 2) == 0) {
            break;
        }
        ranger_anim_blend_both(m, rand_int_mp_us(0, 1), 0, 10);
        break;
    case 4:
        if (v->damage.health <= 0.0f && moby_guber_kind(m) != 0) {
            struct RangerNetRecord *r;
            struct MpHero *e;
            u32 w;
            ranger_die_effects(m);
            moby_guber_destroy_us(m);
            r = (struct RangerNetRecord *)func_L01_0032FE90_0040B638(&m->position, 0, 5, 5, 5, 10, 10, 3, 1.0f, 0.0f, 0.0f, 2.0f,
                                  0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                                  0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            if (r != 0) {
                r->moby = m;
            }
            w = v->player_uid;
            if ((w >> 28) == net_client_index_us[0]) {
                e = (struct MpHero *)guber_find_player(w);
                if (e != 0) {
                    e->pickup_instant = 0;
                }
            }
            return;
        }
        break;
    case 5:
        ranger_hop_velocity_us(m);
        break;
    }
    ranger_state_age_tick(m);
    if (m->position.x < 10.0f || m->position.y < 10.0f || m->position.z < 2.0f) {
        net_msg_send_destroy_us(uid);
    }
    if ((u8 *)(void *)v->torso != 0) {
        struct RangerNetTorso *t = v->torso;
        t->unk_98 = ((RangerNetUpdateUnk00 *)(*(u8 **)&t->unk_00[36]))->unk_10;
    }
}
/* localdecomp:end func_L40_0040B638 */
