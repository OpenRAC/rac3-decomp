#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/navigation/ranger_legs_update.h"
#include "structs/spline.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/vector.h"
#include "structs/shared_moby_records.h"
#include "structs/mp_hero.h"
#include "structs/shared_weapons_records.h"
#include "structs/annihilation_nation_records.h"
#include "structs/globals_network.h"
#include "structs/gameplay_types.h"
#include "structs/mp_match.h"
#include "structs/enemy.h"

/* The Siege Ranger (Galactic Ranger), legs class 0x109F with its torso 0x109E: moby update,
   network create / think / update callbacks and its walking and fighting. A moby's pVar is at
   +0x68. */

/* The front end's vector helpers */
extern f32 vec_length(void *v);                 /* length of a vector */
extern f32 vec_distance_xy(void *a, void *b);        /* distance between two points */
extern f32 fast_atan2(f32 x, f32 y);            /* the angle of (x, y) */
extern f32 angle_between(f32 a, f32 b);            /* the difference of two angles */


/* localdecomp:start func_L40_0040A4D0 */
__asm__(".extern D_L40_00247244, 4");
extern s32 ranger_neutral_team_color;
extern struct MpMatchSettings *net_game_settings;
extern u8 *moby_array;
extern u8 *team_code_table[];
extern s32 net_time[];

extern void moby_remove(void *);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern struct Moby *moby_spawn(s32, s32);
extern void moby_point_position(u8*m, s32 a1, void*pos);
extern s32 ball_damage(void *, s32, void *, s32, f32);
extern void moby_follow_parent(u8 *, u8 *);
extern void moby_sounds_stop_mp(void *, s32);
extern void autoaim_table_add(void *, s32);
extern s32 net_msg_header(s32 type, s32 uid, s32 time, s32 kind, u8*msg);
extern u8*net_msg_alloc(void);
extern s32 net_next_object_id(s32);
extern s32 net_class_register(s32, void *, void *, void *);
extern s32 moby_owned_by_console(s32);
extern void ranger_net_update(struct Moby *m);
extern void ranger_net_think(u8*m);
extern u8*ranger_net_create(s32 a0, s32 a1, u8*msg);

/*
 * Moby update of the Ranger legs (class 0x109F). pVar +0x348 is the boot state: 0 new, 1 create
 * message due, 2 running. It registers the class with net_class_register, spawns the torso
 * (0x109E) when it is missing, sends the create message (type 0, with the team in pVar +0x2B8) on
 * the owning console and handles the respawn: in state 0x25 (dead) it counts up and, after the
 * respawn delay, restores the health from the base HP and sends a new create message. State 0x26
 * is the shut-down state used when the game is not online.
 * @param m the legs moby.
 */
void ranger_legs_update(struct Moby *moby) {
    struct RangerLegsVars *pvar = moby->pvar;
    s32 team_color;
    u8 *torso;
    if (pvar->unk_2B8 == -1 && moby->state == 0) {
        if (net_game_settings->options.droids == 0) {
            moby_remove(moby);
            return;
        }
        autoaim_table_add(moby, -1);
        net_class_register(0x109F, ranger_net_update, ranger_net_think, ranger_net_create);
        moby->state = 0x26;
        pvar->unk_348 = 2;
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(moby, 1);
        if ((u8 *)(void *)pvar->torso != 0) {
            ((struct Moby *)pvar->torso)->mode_flags |= 0x41;
            ((struct Moby *)pvar->torso)->mode_flags &= 0xEFFF;
            ((struct Moby *)pvar->torso)->collision = 0;
            moby_sounds_stop_mp(pvar->torso, 1);
        }
        return;
    }
    if (pvar->unk_348 == 0) {
        if (net_game_settings->options.droids == 0) {
            moby_remove(moby);
            return;
        }
        autoaim_table_add(moby, -1);
        net_class_register(0x109F, ranger_net_update, ranger_net_think, ranger_net_create);
        pvar->unk_348 = 1;
        moby->update_dist = 0xFF;
        team_color = pvar->team_color;
        if ((u32)team_color >= 2) {
            team_color = ranger_neutral_team_color;
        } else {
            team_color = ((RangerLegsUpdateView *)team_code_table[0])->unk_88[pvar->unk_2B8];
        }
        torso = pvar->torso;
        if (torso == 0 || torso[0x20] == 0xFE || torso[0x20] == 0xFD) {
            struct Moby *new_torso = moby_spawn(0x109E, 0);
            pvar->torso = new_torso;
            if (new_torso != 0) {
                moby_follow_parent(new_torso, (u8 *)moby);
            }
        }
        moby->position.z = raycast_down_height_front(&moby->position, 0, 0, 0.5f);
        ((struct Moby *)pvar->torso)->rotation.z = moby->rotation.z;
        moby_point_position(moby, 0, (u8 *)(void *)pvar->torso + 0x10);
        moby->armor_tint = ((moby->armor_tint | 0x80) & 0x8F) | (team_color << 4);
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(moby, 1);
        if ((u8 *)(void *)pvar->torso != 0) {
            ((struct Moby *)pvar->torso)->mode_flags |= 0x41;
            ((struct Moby *)pvar->torso)->mode_flags &= 0xEFFF;
            ((struct Moby *)pvar->torso)->collision = 0;
            moby_sounds_stop_mp(pvar->torso, 1);
        }
    } else if (moby_owned_by_console(((u8 *)moby - moby_array) >> 8) != 0) {
        if (pvar->unk_348 == 1) {
            u8 *msg;
            u8 *cursor;

            msg = (u8 *)net_msg_alloc();
            if (msg == 0) {
                return;
            }
            cursor = msg + net_msg_header(0, net_next_object_id(2), net_time[0] + 0x1F4, 0x109F, msg);
            *(s32 *)cursor = ((u8 *)moby - moby_array) >> 8;
            cursor += 4;
            *(s32 *)cursor = pvar->unk_2B8;
            cursor += 4;
            *(s32 *)msg = cursor - msg;
            pvar->unk_348 = 2;
            net_class_register(0x109F, ranger_net_update, ranger_net_think, ranger_net_create);
        }
    } else if (pvar->unk_348 == 1) {
        pvar->unk_348 = 2;
        net_class_register(0x109F, ranger_net_update, ranger_net_think, ranger_net_create);
    }

    if (moby->state == 0x25) {
        pvar->unk_2CC = 0;
        if ((pvar->unk_3D8 * 5 + 2) / 6 < ++pvar->counter) {
            s32 moby_index;
            s32 blocked = ball_damage(&moby->position, 1, 0, 0, 2.0f);
            pvar->unk_3D8 += 0x1F4;
            if (blocked == 0) {
                moby->state = 0;
                pvar->unk_360 = 0;
                moby_index = ((u8 *)moby - moby_array) >> 8;
                pvar->damage.health = pvar->unk_3D0;
                pvar->damage.max_health = pvar->unk_3D0;
                if (moby_owned_by_console(moby_index) != 0) {
                    u8 *msg;
                    u8 *cursor;

                    msg = (u8 *)net_msg_alloc();
                    if (msg == 0) {
                        return;
                    }
                    cursor = msg + net_msg_header(0, net_next_object_id(2), net_time[0] + 0x1388, 0x109F, msg);
                    *(s32 *)cursor = ((u8 *)moby - moby_array) >> 8;
                    cursor += 4;
                    *(s32 *)cursor = pvar->unk_2B8;
                    cursor += 4;
                    *(s32 *)msg = cursor - msg;
                }
            }
        }
    }
    if (moby->state == 0x27) {
        u8 *msg;
        u8 *cursor;

        pvar->unk_2CC = 0;
        pvar->counter += 1;
        moby->state = 0;
        pvar->unk_360 = 0;
        pvar->damage.health = pvar->unk_3D0;
        pvar->damage.max_health = pvar->unk_3D0;
        msg = (u8 *)net_msg_alloc();
        if (msg == 0) {
            return;
        }
        cursor = msg + net_msg_header(0, net_next_object_id(2), net_time[0] + 0x1388, 0x109F, msg);
        *(s32 *)cursor = ((u8 *)moby - moby_array) >> 8;
        cursor += 4;
        *(s32 *)cursor = pvar->unk_2B8;
        cursor += 4;
        *(s32 *)msg = cursor - msg;
    }
}
/* localdecomp:end func_L40_0040A4D0 */

/* localdecomp:start func_L40_0040AA08 */
__asm__(".extern D_L40_0024112C_b, 4");
extern s32 frame_counter_b;
extern s32 net_msg_from_console(u8 *msg);
extern u8 *moby_guber_attach(s32 cls, s32 uid, s32 sender, s32 a3, s32 index);
extern void class_sound_play_mp(s32 a0, s32 a1, struct Moby *m, s32 cls);
extern f32 raycast_down_height_front(void *pos, s32 a1, s32 a2, f32 f);
extern s32 target_registry_add(s32 a0, s32 team);
extern void moby_point_position(u8 *m, s32 a1, void *pos);
extern void moby_update_bounds(u8 *m);
extern void unit_spawn_hit_linked_player(u8 *m, s32 cls);
extern void unit_hit_linked_moby(u8 *m, s32 cls);

/* The Ranger class's network create callback: take (or spawn) the moby the message names, fill
   its pVar's pointer table, health and team, and add it to the target registry. */
/*
 * Create callback of the Ranger class: takes or spawns the moby the message names
 * (moby_guber_attach), sets its pointer table, health, team (+0x2B8 from the message, +0x2F0 the
 * registry code, 6 for team 2 and up) and adds it to the target registry.
 * @param a0 the new guber's UID.
 * @param a1 not used.
 * @param msg the create message (+0x18 the moby index, +0x1C the team).
 * @return the Ranger legs moby, or 0.
 */
u8 *ranger_net_create(s32 uid, s32 unused, u8 *msg) {
    s32 index = ((struct MsgRecord3 *)msg)->unk_18;
    struct Moby *moby;
    struct RangerNetVars *pvar;
    s32 team;
    s32 *msg_header = (s32 *)(msg + 8);

    moby = moby_guber_attach(0x109F, msg_header[1], ((struct MsgRecord3 *)msg)->unk_04, net_msg_from_console(msg), index);
    if (moby != 0) {
        if (frame_counter_b >= 61) {
            class_sound_play_mp(1, 0, moby, 0x109F);
        }
        moby->update_dist = 0x7F;
        moby->mode_flags |= 0x20;
        moby->draw_dist = 0x7F;
        moby->position.z = raycast_down_height_front(&moby->position, 0, 0, 0.5f);
        pvar = moby->pvar;
        pvar->unk_1C = &pvar->unk_3F[49];
        pvar->unk_0C = &pvar->unk_3F[481];
        pvar->unk_00 = &pvar->unk_30;
        pvar->unk_10 = &pvar->unk_3F[289];
        pvar->old_point = -1;
        moby->state = 0;
        pvar->state = 0;
        pvar->unk_34C = 0;
        pvar->unk_30 = pvar->unk_3D0;
        pvar->unk_34 = pvar->unk_3D0;
        pvar->unk_2CC = 0;
        team = ((struct MsgRecord3 *)msg)->team;
        pvar->team_2B8 = team;
        pvar->unk_3E = 1;
        pvar->next_point = 0;
        pvar->unk_290 = 0;
        if (team != -1) {
            pvar->team_2F0 = team;
            if (team >= 2) {
                pvar->team_2F0 = 6;
            }
        }
        if (pvar->team_2F0 != -1) {
            target_registry_add(uid, pvar->team_2F0);
        }
        if ((u8 *)(void *)pvar->unk_270 != 0) {
            moby_point_position(moby, 0, (u8 *)(void *)pvar->unk_270 + 0x10);
        }
        moby_update_bounds(moby);
        if ((u8 *)(void *)pvar->unk_270 != 0) {
            moby_update_bounds(pvar->unk_270);
        }
        unit_spawn_hit_linked_player(moby, 0x109F);
        unit_hit_linked_moby(moby, 0x109F);
    }
    return moby;
}
/* localdecomp:end func_L40_0040AA08 */

/* localdecomp:start func_L40_0040ABB8 */
__asm__(".extern D_L40_002412DC_b, 4");
extern s32 mp_map_id_b;
extern s32 mp_map_id[] __attribute__((section(".sdata")));
extern s32 *map_path_table[]; /* the map's paths: a count, then 16-byte points from +0x10 */
extern s32 target_find(u8 *m, s32 team, s32 a2, f32 range, f32 b, f32 c, void *a3);
extern u8 *net_msg_alloc(void);
extern s32 net_msg_header(s32 type, s32 uid, s32 time, s32 kind, u8 *msg);
extern s32 target_resolve(s32 uid, vu0_v4 *pos, s32 a2, s32 a3);
extern s32 rand_below_mp(s32 n);
extern s32 rand_int_mp(s32 lo, s32 hi);

/* The Ranger class's network think callback: find a target (state 1) or keep it (state 2), and
   step along the path, telling the other consoles. */
/*
 * Think callback of the Ranger class. State 1 looks for a target (target_find) and, when none is
 * near, walks along its path by sending path messages (argument 3); state 2 keeps the target (a
 * message with argument 0 when it changes) and steps to the path point nearest to the target
 * (argument 2). Messages go out 500 frames ahead (random delay of 0 to 300 more for argument 2).
 * @param m the legs moby.
 */
void ranger_net_think(u8 *moby) {
    struct RangerNetVars *pvar;
    s32 uid;
    vu0_v4 pos;

    if (moby == 0) {
        return;
    }
    pvar = ((struct Moby *)moby)->pvar;
    uid = *(s32 *)((struct Moby *)moby)->guber;
    if (pvar->state == 0) {
        pvar->state = 1;
    }
    switch (pvar->state) {
    case 1:
    {
        s32 target;
        s32 point_count;
        s32 next_point;
        s32 old_point;
        s32 *path;
        u8 *msg;
        u8 *cursor;
        f32 range;

        if (pvar->team_2F0 == -1) {
            return;
        }
        range = -1.0f;
        if (mp_map_id_b == 0x2D || mp_map_id_b == 0x37) {
            range = 10.0f;
        }
        target = target_find(moby, pvar->team_2F0, 0, pvar->current_target, -1.0f, range, pvar->height_limit);
        if (target != -1) {
            u8 *target_msg;
            u8 *target_cursor;

            target_msg = net_msg_alloc();
            if (target_msg == 0) {
                return;
            }
            target_cursor = target_msg + net_msg_header(1, uid, net_time[0] + 500, 0, target_msg);
            *(s32 *)target_cursor = target;
            target_cursor += 4;
            *(s32 *)target_msg = target_cursor - target_msg;
            pvar->target = target;
            pvar->state = 2;
            return;
        }
        if (pvar->map_path_index == -1) {
            return;
        }
        path = map_path_table[pvar->map_path_index];
        if (pvar->old_point != -1 && !(vec_distance_xy(&((struct Moby *)moby)->position, &((SplinePath *) path)->points[pvar->old_point]) < 1.0f)) {
            return;
        }
        if (rand_below_mp(0x63)) {
            return;
        }
        if (pvar->unk_3DC == 0) {
            pvar->unk_3DC = 1;
        }
        point_count = path[0];
        next_point = pvar->old_point + pvar->unk_3DC;
        if (point_count - 1 < next_point) {
            pvar->unk_3DC = -1;
            next_point = point_count - 2;
        }
        if (next_point < 0) {
            next_point = 0;
            pvar->unk_3DC = 1;
        }
        old_point = pvar->old_point;
        if (next_point == old_point) {
            return;
        }
        pvar->old_point = next_point;
        pvar->next_point = next_point;
        msg = net_msg_alloc();
        if (msg == 0) {
            return;
        }
        cursor = msg + net_msg_header(1, uid, net_time[0] + 500, 3, msg);
        *(s32 *)cursor = next_point;
        cursor += 4;
        *(s32 *)cursor = old_point;
        cursor += 4;
        *(s32 *)msg = cursor - msg;
        return;
    }
    case 2:
    {
        s32 target;
        s32 next_point;
        s32 old_point;
        s32 point;
        s32 *path;
        u8 *msg;
        u8 *cursor;
        f32 range;
        f32 best_distance;
        f32 distance;
        s32 delay;

        path = 0;
        if (pvar->map_path_index != -1) {
            path = map_path_table[pvar->map_path_index];
        }
        range = -1.0f;
        if (mp_map_id[0] == 0x2D || mp_map_id[0] == 0x37) {
            range = 10.0f;
        }
        target = target_find(moby, pvar->team_2F0, 0, pvar->current_target + 7.0f, -1.0f, range, pvar->height_limit);
        if (pvar->target != target) {
            msg = net_msg_alloc();
            if (msg == 0) {
                return;
            }
            cursor = msg + net_msg_header(1, uid, net_time[0] + 500, 0, msg);
            *(s32 *)cursor = target;
            cursor += 4;
            *(s32 *)msg = cursor - msg;
            pvar->state = 2;
            pvar->target = target;
        }
        if (target == -1) {
            pvar->state = 1;
            return;
        }
        point = pvar->next_point;
        if (pvar->map_path_index != -1 && path != 0 && vec_distance_xy(&((struct Moby *)moby)->position, &((SplinePath *) path)->points[point]) < 0.5f && !rand_below_mp(0x63)) {
            best_distance = 99999.0f;
            if (!target_resolve(pvar->target, &pos, -1, 1)) {
                return;
            }
            for (next_point = 0; next_point < path[0]; next_point++) {
                distance = vec_distance_xy(&pos, &((SplinePath *) path)->points[next_point]);
                if (distance < best_distance) {
                    best_distance = distance;
                    point = next_point;
                }
            }
        }
        if (pvar->map_path_index == -1) {
            return;
        }
        old_point = pvar->next_point;
        if (point == old_point) {
            return;
        }
        if (point < old_point) {
            point = old_point - 1;
        } else {
            point = old_point + 1;
        }
        pvar->next_point = point;
        pvar->old_point = point;
        msg = net_msg_alloc();
        if (msg == 0) {
            return;
        }
        delay = rand_int_mp(0, 300) + 500;
        cursor = msg + net_msg_header(1, uid, net_time[0] + delay, 2, msg);
        *(s32 *)cursor = point;
        cursor += 4;
        *(s32 *)msg = cursor - msg;
        return;
    }
    }
}
/* localdecomp:end func_L40_0040ABB8 */

LINKER_REMNANT("asm/levels", func_L40_0040B050);

/* localdecomp:start func_L40_0040B058 */
__asm__(".extern D_L40_00247250, 4");
extern f32 ranger_hop_duration;
extern void vec_scale(void *d, void *s, f32 k);
extern void ranger_anim_blend_both(struct Moby *a0, s32 a1, s32 a2, s32 a3);
extern s32 ranger_walk_step_stop_short(struct Moby *m, void *target, s32 mode, f32 yaw);

/*
 * Sets the Ranger's velocity (pVar +0x110) to the flat vector to its destination divided by the
 * frames left (from +0x2C4), plays the walk animation and steps towards it.
 * @param m the legs moby.
 */
void ranger_hop_velocity(struct Moby *moby) {
    struct RangerVars *pvar = moby->pvar;
    vu0_v4 offset;
    s32 frames_left;
    f32 speed;

    vec_sub_ba(&offset, &pvar->position, &moby->position);
    frames_left = (s32)((pvar->hop_frame + (s32)ranger_hop_duration - net_time[0]) * 0.06f);
    if (frames_left < 0) {
        frames_left = 0;
    }
    vec_scale(&pvar->unk_110, &offset, 1.0f / (frames_left + 1));
    speed = vec_length(&pvar->unk_110);
    if (speed > 0.0f) {
        ranger_anim_blend_both(moby, 10, 0, 0x11);
        ((struct Moby *)pvar->torso)->rotation.z = moby->rotation.z;
    }
    if (speed == 0.0f) {
        pvar->timer -= 1;
    } else {
        ranger_walk_step_stop_short((u8 *)moby, &pvar->position, 0, fast_atan2(pvar->position.x - moby->position.x, pvar->position.y - moby->position.y));
        pvar->timer -= 1;
    }
}
/* localdecomp:end func_L40_0040B058 */

/* localdecomp:start func_L40_0040B1D0 */
#include "vu0.h"

extern s32 *map_path_table[];
__asm__(".extern D_L40_0024724C, 4");
__asm__(".extern D_L40_00247250, 4");
__asm__(".extern D_L40_00247254, 4");
__asm__(".extern D_L40_00247258, 4");
extern f32 ranger_hop_late_limit;
extern f32 ranger_walk_speed;
extern f32 ranger_walk_acceleration;

extern s32 frame_counter[] __attribute__((section(".sdata")));
extern struct MpNetworkState mp_network_state;
extern u8 *local_hero_moby; /* the local hero's moby; no early .extern: ps2as expands lw into lui/lw on one register */
extern u8 *coll_hit_moby[];
extern void ranger_die_effects(struct Moby *m);
extern void moby_guber_destroy();
extern void net_msg_send_destroy(s32 uid);
extern void walker_set_params(u8 *m, f32 a, f32 b, f32 c, f32 d);
extern void moby_set_state(struct Moby *m, s32 state, s32 a2);
extern struct Moby *explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern struct MpHero *guber_find_player(u32);
extern s32 moby_guber_kind(struct Moby *m);
extern void moby_guber_take_ownership(u8 *m, s32 a1);
extern void moby_guber_give_away(u8 *m, s32 a1, s32 a2);
extern u8 *net_msg_recv_free(u8 *msg, void *list);
extern f32 vec_distance_squared(void *a, void *b);
extern void vec_set_length(void *d, void *s, f32 k);
extern s32 coll_line(void *a, void *b, s32 a2, u8 *m, s32 a4);




/* whether a message type belongs to an ownership hand-over (4 asks the owner, 5 names the new one) */
static __inline__ u8 handover_0040B1D0(s32 type) {
    return type == 4 || type == 5;
}

/*
 * Handles the network messages of a Ranger and its sight check. Type 1 updates by argument: 0
 * target (+0x368, -1 none), 1 a hop (position +0x300, direction +0x390, velocity +0x380, frame
 * +0x2C4), 2 path point, 3 walk to a path point. Type 2 destroys the Ranger with an explosion.
 * Types 4 and 5 are the ownership claim and hand-over (handover_0040B1D0). In states 2 and 3 it
 * then checks that the target is in view (line test), sets +0x234 and clears the targeted player's
 * +0x1A11.
 * @param uid the Ranger's guber UID.
 * @param m the legs moby.
 */
void ranger_net_messages(s32 uid, struct Moby *moby) {
    struct RangerVars *pvar = moby->pvar;
    struct RangerNetMessagesGuber *guber = (struct RangerNetMessagesGuber *)moby->guber;
    struct RangerNetMessagesMsg *msg;
    s32 *header;
    s32 type;
    vu0_v4 position;
    vu0_v4 target_pos;
    vu0_v4 vel;
    vu0_v4 offset;

    if (pvar->damage.life_state == 2) {
        ranger_die_effects(moby);
        net_msg_send_destroy(uid);
        moby_guber_destroy(moby);
        return;
    }
    msg = guber->msg;
    while (msg != 0) {
        header = (s32 *)&msg->type;
        if (mp_network_state.time < header[2]) {
            msg = msg->msg;
            continue;
        }
        type = msg->type;
        switch (type) {
        case 1:
            switch (header[3]) {
            case 3:
                pvar->unk_340 = msg->uid;
                pvar->unk_290 = msg->uid;
                ranger_anim_blend_both(moby, 9, 0, 0x11);
                walker_set_params((u8 *)moby, ranger_walk_acceleration * 0.000400000019f, ranger_walk_speed * 0.0200000014f, 0.0100530973f, 0.50265485f);
                if (moby->next == 0 && (u8 *)moby != local_hero_moby && msg->unk_1C != -1 && pvar->map_path_index != -1) {
                    f32 z = moby->position.z;
                    f32 dz = 1.0f;

                    moby->position = ((vu0_v4 *)map_path_table[pvar->map_path_index])[msg->unk_1C + 1];
                    if (mp_map_id[0] == 0x2C || mp_map_id[0] == 0x36 || mp_map_id[0] == 0x28 || mp_map_id[0] == 0x32) {
                        dz = 8.0f;
                    }
                    moby->position.z = z + dz;
                    moby->position.z = raycast_down_height_front(&moby->position, 0, 0, 0.5f);
                }
                break;
            case 0:
                walker_set_params((u8 *)moby, 0.00360000017f, 0.120000005f, 0.0139626348f, 0.69813174f);
                pvar->uid = msg->uid;
                moby_set_state(moby, 2, -1);
                if (pvar->uid == -1) {
                    walker_set_params((u8 *)moby, ranger_walk_acceleration * 0.000400000019f, ranger_walk_speed * 0.0200000014f, 0.0139626348f, 0.69813174f);
                    moby_set_state(moby, 1, -1);
                }
                break;
            case 1: {
                s32 hop_frame;

                *(Vec4f *)&position = *(Vec4f *)&msg->unk_0C[12];
                vec_sub_ab(&offset, &pvar->position, &position);
                vel = offset;
                target_pos = offset;
                pvar->position = position;
                *(Vec4f *)&pvar->rotation = *(Vec4f *)&msg->unk_20[8];
                *(Vec4f *)&pvar->unk_380 = *(Vec4f *)&msg->unk_20[24];
                hop_frame = msg->hop_frame;
                pvar->hop_frame = hop_frame;
                if (!(ranger_hop_late_limit < (f32)(mp_network_state.time - hop_frame))) {
                    moby->state = 5;
                }
                break;
            }
            case 2:
                pvar->unk_290 = msg->uid;
                pvar->unk_340 = msg->uid;
                break;
            }
            msg = (struct RangerNetMessagesMsg *)net_msg_recv_free((u8 *)msg, &guber->msg);
            continue;
        case 2: {
            struct Moby *explosion;
            struct MpHero *player;

            ranger_die_effects(moby);
            moby_guber_destroy(moby);
            explosion = explosion_spawn(&moby->position, 0, 5, 5, 5, 10, 10, 3, 1.0f, 0.0f, 0.0f, 2.0f,
                                   0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            if (explosion != 0) {
                explosion->parent = (u8 *)moby;
            }
            if ((u32)pvar->player_uid >> 28 == mp_network_state.client) {
                player = (struct MpHero *)guber_find_player(pvar->player_uid);
                if (player != 0) {
                    player->pickup_instant = 0;
                }
            }
            return;
        }
        case 4:
            if (moby_guber_kind(moby) && pvar->unk_2D0 == 0) {
                u8 *out;
                u8 *cursor;

                pvar->unk_2D0 = handover_0040B1D0(type);
                pvar->unk_378 = msg->uid;
                out = net_msg_alloc();
                if (out == 0) {
                    return;
                }
                cursor = out + net_msg_header(5, uid, mp_network_state.time + 500, header[3], out);
                *(s32 *)cursor = pvar->unk_378;
                cursor += 4;
                *(s32 *)out = cursor - out;
            }
            msg = (struct RangerNetMessagesMsg *)net_msg_recv_free((u8 *)msg, &guber->msg);
            continue;
        case 5:
            pvar->unk_2D0 = handover_0040B1D0(type);
            if (header[3] != mp_network_state.client) {
                moby_guber_give_away((u8 *)moby, header[3], header[2]);
            } else {
                moby_guber_take_ownership((u8 *)moby, header[2]);
            }
            msg = (struct RangerNetMessagesMsg *)net_msg_recv_free((u8 *)msg, &guber->msg);
            continue;
        }
        msg = (struct RangerNetMessagesMsg *)net_msg_recv_free((u8 *)msg, &guber->msg);
    }
    if (moby->state == 5 && (f32)(net_time[0] - pvar->hop_frame) > ranger_hop_duration) {
        moby_set_state(moby, 6, -1);
        moby->position = pvar->position;
        moby->rotation = pvar->rotation;
        pvar->unk_110 = pvar->unk_380;
        pvar->unk_12C = frame_counter[0] - 1;
    }
    if ((u32)(moby->state - 2) < 2) {
        struct MpHero *player;
        s32 in_sight;

        if (pvar->uid == 0) {
            return;
        }
        if ((u32)pvar->player_uid >> 28 == mp_network_state.client) {
            struct MpHero *ratchet = guber_find_player(pvar->player_uid);

            if (ratchet != 0) {
                ratchet->pickup_instant = 0;
            }
        }
        if (pvar->uid == -1) {
            moby_set_state(moby, 1, -1);
        }
        pvar->in_sight = 0;
        pvar->moby = target_resolve(pvar->uid, &pvar->target_pos, -1, 1);
        if (pvar->moby == 0) {
            return;
        }
        in_sight = 1;
        position = moby->position;
        position.z += 1.0f;
        target_pos = pvar->target_pos;
        target_pos.z += 0.699999988f;
        player = (struct MpHero *)guber_find_player(pvar->uid);
        if (player != 0 && player->magnet_mode != 0) {
            vel = player->body_moby->matrix[2];
            vec_set_length(&vel, &vel, 0.699999988f);
            target_pos.z -= 0.699999988f;
            vec_add_ab(&target_pos, &target_pos, &vel);
        }
        if (vec_distance_squared(&position, &target_pos) < pvar->unk_2C0 * 4.0f * pvar->unk_2C0) {
            ((struct Moby *)pvar->torso)->collision = 0;
            if (coll_line(&position, &target_pos, 0x10, (u8 *)moby, 0) != 0) {
                if (coll_hit_moby[0] == 0 || coll_hit_moby[0] != (u8 *)pvar->moby) {
                    in_sight = 0;
                }
            }
            ((struct Moby *)pvar->torso)->collision = ((struct MobyClass *)*(u8 **)&((struct Moby *)pvar->torso)->pclass)->collision;
        } else {
            in_sight = 0;
        }
        if (in_sight == 1) {
            pvar->in_sight = in_sight;
        }
    }
}
/* localdecomp:end func_L40_0040B1D0 */

/* localdecomp:start func_L40_0040B9C0 */
__asm__(".extern D_L40_00247268, 4");
__asm__(".extern D_L40_0024726C, 4");
__asm__(".extern D_L40_00247270, 4");
extern f32 ranger_block_radius; /* 2.2: a player this close stops the Ranger */
extern f32 ranger_block_front_radius; /* 5.0: and one this close, */
extern f32 ranger_block_angle_degrees; /* 40.0: within this many degrees of its facing */
extern u8 *mp_player_table[8] __attribute__((section(".sdata")));


/* 1 (and pVar+0x37C set) when a player stands in the Ranger's way. Checked on the frame that
   is this moby's turn (moby index mod 8); otherwise the last result stands. */
/*
 * Tells whether a player stands in the Ranger's way: within 2.2, or within 5.0 and 40 degrees of
 * its facing. Only tested on the moby's own turn (index modulo 8).
 * @param m the legs moby.
 * @return 1 and pVar +0x37C = 1 when a player is in the way, else 0.
 */
s32 ranger_player_in_way(struct Moby *moby) {
    struct RangerVars *pvar = moby->pvar;
    s32 i;
    f32 distance;
    struct Moby *player_moby;

    if ((frame_counter[0] & 7) != (((s32)moby >> 8) & 7)) {
        return pvar->unk_37C;
    }
    for (i = 0; i < 8; i++) {
        if (mp_player_table[i] == 0) {
            continue;
        }
        distance = vec_distance_xy(*(u8 **)&((struct MpHero *)mp_player_table[i])->body_moby + 0x10, &moby->position);
        if (distance > ranger_block_front_radius) {
            continue;
        }
        if (distance <= ranger_block_radius) {
            pvar->unk_37C = 1;
            return 1;
        }
        player_moby = *(u8 **)&((struct MpHero *)mp_player_table[i])->body_moby;
        if (angle_between(fast_atan2(player_moby->position.x - moby->position.x, player_moby->position.y - moby->position.y), moby->rotation.z) <= ranger_block_angle_degrees * DEG_TO_RAD(1.0f)) {
            pvar->unk_37C = 1;
            return 1;
        }
    }
    pvar->unk_37C = 0;
    return 0;
}
/* localdecomp:end func_L40_0040B9C0 */

/* localdecomp:start func_L40_0040BAF0 */
extern s32 ranger_walk_step(struct Moby *m, void *target, f32 yaw);
extern void angle_approach(void *a0, f32 f12, f32 f13, f32 f14, f32 f15, void *a1, s32 a2);

/*
 * Walks the Ranger towards a target point: turns towards the yaw, takes one walk step
 * (ranger_walk_step) with the stop-short flag set and turns the body spring.
 * @param m the legs moby.
 * @param target the point to walk to.
 * @param yaw the heading to it.
 */
void ranger_walk_towards(struct Moby *moby, void *target, f32 yaw) {
    struct RangerVars *pvar = moby->pvar;
    u8 *pos = &moby->position;
    struct RangerWalkTowardsWalkParams *walk_params = &pvar->unk_70;
    vu0_v4 old_position = *(vu0_v4 *)pos;
    s32 flags;
    f32 distance;

    if (angle_between(pvar->angle_a, yaw) > DEG_TO_RAD(5.0f)) {
        pvar->yaw_258 = yaw;
        pvar->counter += 1;
    }
    flags = pvar->walker_flags;
    pvar->walker_flags = flags | 0x10;
    ranger_walk_step((u8 *)moby, target, yaw);
    pvar->unk_374 = 0;
    distance = vec_distance_xy(pos, target);
    if (distance > pvar->unk_A4 + pvar->unk_A4) {
        angle_approach(&moby->rotation.z, yaw, walk_params->goal, walk_params->slew, walk_params->accel, pvar->top, 0);
    }
    pvar->walker_flags = flags;
}
/* localdecomp:end func_L40_0040BAF0 */

/* localdecomp:start func_L40_0040BC00 */
extern f32 game_spring(void *a0, void *a1, f32 t, f32 a, f32 b, f32 c);

/*
 * Sets the walk animation blend of the Ranger from its speed (pVar +0x110 length over 0.12,
 * clamped to 0.7 to 1.1) and, when the blend reaches 0, takes a step to the position at pVar
 * +0x310.
 * @param m the legs moby.
 */
void ranger_walk_animation_speed(struct Moby *moby) {
    struct RangerVars *pvar = moby->pvar;
    f32 blend;

    blend = vec_length(&pvar->unk_110) / 0.120000005f;
    if (blend > 1.1f) {
        blend = 1.1f;
    } else if (blend < 0.0f) {
        blend = 0.0f;
    }
    if (blend < 0.7f) {
        blend = 0.7f;
    }
    game_spring(&moby->anim_speed, pvar->rate, blend, 0.1f, 0.1f, 0.0f);
    if (moby->anim_speed == 0.0f) {
        vec_distance_xy(&moby->position, &pvar->target);
    }
}
/* localdecomp:end func_L40_0040BC00 */

/* localdecomp:start func_L40_0040BCF0 */
__asm__(".extern D_L40_00247244, 4");
__asm__(".extern D_L40_00247248, 4");
__asm__(".extern D_L40_0024725C, 4");
__asm__(".extern D_L40_00247260, 4");
__asm__(".extern D_L40_00247264, 4");
__asm__(".extern D_L40_00247274, 4");
__asm__(".extern D_L40_00247278, 4");
__asm__(".extern D_L40_0024727C, 4");
__asm__(".extern D_L40_00247280, 4");
__asm__(".extern D_L40_00247284, 4");
__asm__(".extern D_L40_00247288, 4");
__asm__(".extern D_L40_0024728C, 4");
__asm__(".extern D_L40_00247290, 4");
__asm__(".extern D_L40_0024846C, 4");
extern s32 ranger_muzzle_point;
extern f32 ranger_fire_anim_frame;
extern f32 ranger_home_chase_range;
extern s32 ranger_fire_state_ticks;
extern s32 ranger_shot_ember_color;
extern s32 ranger_shot_ember_color_team0;
extern s32 ranger_shot_ember_color_team1;
extern s32 ranger_shot_impact_color;
extern s32 ranger_shot_impact_color_team0;
extern s32 ranger_shot_impact_color_team1;
extern f32 ranger_shot_scale;
extern f32 ranger_shot_speed;
extern u8 *local_hero_moby;

extern u8 ranger_aim_offset_axis[] __attribute__((section(".sdata")));

extern u32 net_client_index[];
extern s32 ranger_update_prelude(struct Moby *m, s32 a1);
extern s32 moby_state_entered(u8 *m);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(struct Moby *, s32, s32);
extern f32 dist2_xy(void *, void *);
extern s32 walker_step_facing_point(u8 *, void *);
extern f32 angle_spring(void *, f32, void *, f32, f32, f32, s32);
extern s32 anim_frame_reached(u8 *, f32);
extern struct DamageRecord *moby_damage_record(void *);
extern void vec_set_length(void *, void *, f32);
extern void bolt_spawn_mp(u8 *, void *, void *, s32, s32, f32, f32, f32);
extern void ranger_state_age_tick(struct Moby *);
extern void net_msg_send_destroy(s32);
extern void ranger_hop_velocity(struct Moby *m);
extern s32 ranger_player_in_way(struct Moby *m);
extern void ranger_walk_towards(struct Moby *m, void *target, f32 yaw);
extern void ranger_walk_animation_speed(struct Moby *m);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
} RangerLegsUpdateUnk00;


/*
 * Guber update of the Ranger legs: after ranger_update_prelude it runs the state machine on the
 * moby state. States 1 to 3 walk the path and fight the target (aim, fire a projectile at the
 * animation frame, melee range), state 4 dies, 5 is the return after leaving the map, 0x25 and
 * 0x26 are dead.
 * @param m the legs moby.
 */
void ranger_net_update(struct Moby *moby) {
    s32 *guber_words;
    struct RangerVars *pvar;
    s32 uid;
    s32 state;
    s32 team_color;
    s32 sh;
    s16 s;
    u8 b;
    vu0_v4 aim_pos;
    vu0_v4 muzzle_pos;
    vu0_v4 shot_velocity;
    vu0_v4 aim_offset;

    if (moby == 0) {
        return;
    }
    guber_words = moby->guber;
    pvar = moby->pvar;
    uid = guber_words[0];
    if ((u32)(moby->state - 0x25) < 2) {
        moby_guber_destroy();
        if ((u8 *)(void *)pvar->torso != 0 && ((struct Moby *)pvar->torso)->oclass == 0x109E) {
            moby_remove(pvar->torso);
        }
        pvar->torso = 0;
        return;
    }
    if (ranger_update_prelude((u8 *)moby, uid) != 0) {
        return;
    }
    state = moby->state;
    if ((u8)state == 0xFD || (u8)state == 0xFE) {
        return;
    }
    if ((u8)state == 0x25) {
        return;
    }
    if ((u8)state == 0x26) {
        return;
    }
    if (pvar->unk_2B8 != -1) {
        s32 team_code = ((RangerLegsUpdateTeamCodeTable *)team_code_table[0])->unk_88[pvar->unk_2B8];
        pvar->team_code = team_code;
        guber_words[6] = team_code;
    }
    team_color = pvar->team_code;
    if ((u32)team_color >= 2) {
        team_color = ranger_neutral_team_color;
    }
    moby->armor_tint = (((moby->armor_tint) | 0x80) & 0x8F) | (team_color << 4);
    if ((u8 *)(void *)pvar->torso != 0) {
        ((struct Moby *)pvar->torso)->armor_tint |= 0x80;
        ((struct Moby *)pvar->torso)->armor_tint &= 0x8F;
        ((struct Moby *)pvar->torso)->armor_tint |= team_color << 4;
    }
    if (moby->next == 0 && (u8 *)moby != local_hero_moby) {
        return;
    }
    if (moby_guber_kind(moby) != 0) {
        moby->update_dist = 0xFF;
        ((struct Moby *)pvar->torso)->draw_dist = 0xFF;
        moby->draw_dist = 0xFF;
    } else {
        moby->update_dist = 0x46;
        ((struct Moby *)pvar->torso)->draw_dist = 0x3C;
        moby->draw_dist = 0x3C;
    }
    if ((u8 *)(void *)pvar->torso != 0) {
        ((struct Moby *)pvar->torso)->collision = 0;
    }
    switch (moby->state) {
    case 2:
        if (moby_state_entered((u8 *)moby) != 0) {
            moby_anim_blend(pvar->torso, 4, 0, 8);
        }
        if (pvar->in_sight == 1) {
            if (pvar->map_path_index == -1) {
                u8 *aim_point = &pvar->target_pos;
                if (dist2_xy(&pvar->position2, aim_point) < ranger_home_chase_range && ranger_player_in_way(moby) == 0) {
                    walker_step_facing_point((u8 *)moby, aim_point);
                    ranger_walk_animation_speed(moby);
                    moby->anim_speed = 1.0f;
                }
            }
            {
                /* Here the pointer is at the torso's yaw (+0xF8), not at its start. */
                struct RangerNetTorso *torso = (u8 *)(void *)pvar->torso + 0xF8;
                angle_spring(torso, fast_atan2(pvar->target_pos.x - moby->position.x, pvar->target_pos.y - moby->position.y),
                                  pvar->direction, 0.0100530973f, 0.00083775812f, 0.50265485f, 0);
            }
            if (anim_frame_reached(pvar->torso, ranger_fire_anim_frame) != 0) {
                moby_point_position(pvar->torso, ranger_muzzle_point, &muzzle_pos);
                aim_pos = pvar->target_pos;
                if (pvar->moby != 0) {
                    struct DamageRecord *r = moby_damage_record((void *)pvar->moby);
                    if (r != 0) {
                        vec_set_length(&aim_offset, ranger_aim_offset_axis, r->aim_height);
                        vec_add_ab(&aim_pos, &aim_pos, &aim_offset);
                    }
                }
                vec_sub_ab(&shot_velocity, &aim_pos, &muzzle_pos);
                vec_set_length(&shot_velocity, &shot_velocity, 0.8000001f);
                {
                    s32 shot_color_a = ranger_shot_ember_color;
                    s32 shot_color_b = ranger_shot_impact_color;
                    if (pvar->team_code == 0) {
                        shot_color_a = ranger_shot_ember_color_team0;
                        shot_color_b = ranger_shot_impact_color_team0;
                    } else if (pvar->team_code == 1) {
                        shot_color_a = ranger_shot_ember_color_team1;
                        shot_color_b = ranger_shot_impact_color_team1;
                    }
                    bolt_spawn_mp((u8 *)moby, &muzzle_pos, &shot_velocity, shot_color_a, shot_color_b, pvar->damage_3D4, ranger_shot_scale, ranger_shot_speed);
                }
            }
            if (pvar->map_path_index != -1) {
                u8 *path = (u8 *)map_path_table[pvar->map_path_index];
                if (vec_distance_xy(&moby->position, path + (pvar->unk_290 * 16 + 0x10)) > 0.2f && ranger_player_in_way(moby) == 0) {
                    if (moby->cur_seq != 10) {
                        moby_anim_blend(moby, 10, 0, 8);
                    }
                    walker_step_facing_point((u8 *)moby, path + (pvar->unk_290 * 16 + 0x10));
                } else if (moby->cur_seq != 4) {
                    moby_anim_blend(moby, 4, 0, 8);
                }
            }
        } else {
            ranger_anim_blend_both(moby, 0, 0, 8);
            qzero(&pvar->unk_110);
        }
        if (moby->state_time >= 0x33 || (moby->anim_flags & 2) != 0) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        {
            struct Moby *torso = pvar->torso;
            if ((torso->anim_flags & 2) != 0) {
                if (torso->cur_seq == 4) {
                    if (pvar->in_sight == 1) {
                        moby_anim_blend(torso, 5, 0, 8);
                    } else {
                        moby_anim_blend(torso, 0, 0, 8);
                    }
                } else if (torso->cur_seq == 5) {
                    moby_set_state(moby, 2, -1);
                }
            }
        }
        {
            struct RangerNetTorso *torso = (u8 *)(void *)pvar->torso + 0xF8;
            angle_spring(torso, fast_atan2(pvar->target_pos.x - moby->position.x, pvar->target_pos.y - moby->position.y),
                              pvar->direction, 0.0100530973f, 0.00083775812f, 0.50265485f, 0);
        }
        if ((ranger_fire_state_ticks * 5 + 2) / 6 < moby->state_time) {
            moby_set_state(moby, 2, -1);
        }
        if (pvar->map_path_index != -1) {
            u8 *path = (u8 *)map_path_table[pvar->map_path_index];
            if (vec_distance_xy(&moby->position, path + (pvar->unk_290 * 16 + 0x10)) > 0.2f && ranger_player_in_way(moby) == 0) {
                if (moby->cur_seq != 10) {
                    moby_anim_blend(moby, 10, 0, 8);
                }
                walker_step_facing_point((u8 *)moby, path + (pvar->unk_290 * 16 + 0x10));
            } else {
                struct RangerNetTorso *torso = pvar->torso;
                if (moby->cur_seq != torso->unk_43) {
                    moby_anim_blend(moby, torso->unk_43, 0, 8);
                }
            }
        } else {
            if (moby->cur_seq != 9) {
                moby_anim_blend(moby, 9, 0, 8);
            }
            if (pvar->unk_2EC == 1) {
                s32 walker_flags = pvar->walker_flags;
                pvar->walker_flags = walker_flags | 0x10;
                ranger_walk_towards((u8 *)moby, &pvar->target, pvar->yaw_2E4);
                ranger_walk_animation_speed(moby);
                moby->anim_speed = 1.0f;
                pvar->walker_flags = walker_flags;
            }
        }
        break;
    case 1:
        if (moby_state_entered((u8 *)moby) != 0) {
            ranger_anim_blend_both(moby, 0, 0, 0x11);
            moby_point_position(moby, 0, (u8 *)(void *)pvar->torso + 0x10);
            ((struct Moby *)pvar->torso)->rotation.x = moby->rotation.x;
            ((struct Moby *)pvar->torso)->rotation.y = moby->rotation.y;
        }
        if (pvar->map_path_index != -1 && pvar->unk_340 != -1) {
            u8 *path = (u8 *)map_path_table[pvar->map_path_index];
            if (vec_distance_xy(&moby->position, path + (pvar->unk_340 * 16 + 0x10)) > 0.8f && ranger_player_in_way(moby) == 0) {
                if (moby->cur_seq != 9) {
                    moby_anim_blend(moby, 9, 0, 8);
                }
                walker_step_facing_point((u8 *)moby, path + (pvar->unk_340 * 16 + 0x10));
                ((struct Moby *)pvar->torso)->rotation.z = moby->rotation.z;
                break;
            }
            if ((moby->anim_flags & 2) == 0) {
                if (moby->cur_seq != 9) {
                    break;
                }
            }
        } else if ((moby->anim_flags & 2) == 0) {
            break;
        }
        ranger_anim_blend_both(moby, rand_int_mp(0, 1), 0, 8);
        break;
    case 4:
        if (pvar->damage.health <= 0.0f && moby_guber_kind(moby) != 0) {
            struct Moby *r;
            struct MpHero *player;
            u32 player_uid;
            ranger_die_effects(moby);
            moby_guber_destroy(moby);
            r = explosion_spawn(&moby->position, 0, 5, 5, 5, 10, 10, 3, 1.0f, 0.0f, 0.0f, 2.0f,
                                  0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                                  0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            if (r != 0) {
                r->parent = moby;
            }
            player_uid = pvar->player_uid;
            if ((player_uid >> 28) == net_client_index[0]) {
                player = (struct MpHero *)guber_find_player(player_uid);
                if (player != 0) {
                    player->pickup_instant = 0;
                }
            }
            return;
        }
        break;
    case 5:
        ranger_hop_velocity((u8 *)moby);
        break;
    }
    ranger_state_age_tick(moby);
    if (moby->position.x < 10.0f || moby->position.y < 10.0f || moby->position.z < 2.0f) {
        net_msg_send_destroy(uid);
    }
    if ((u8 *)(void *)pvar->torso != 0) {
        struct RangerNetTorso *torso = pvar->torso;
        torso->unk_98 = ((RangerLegsUpdateUnk00 *)(*(u8 **)&torso->unk_00[36]))->unk_10;
    }
}
/* localdecomp:end func_L40_0040BCF0 */

/* localdecomp:start func_L40_0040C6F0 */
extern u8 mp_game_cameras[];
extern s32 ranger_state0_init(struct Moby *m);
extern void get_moby_color(u8 *m, s32 *a, s32 *b, s32 *c);
extern void moby_ground_probe(u8 *m);
extern void moby_set_colour(u8 *m, s32 a, s32 b, s32 c);
extern void mat3_from_euler_vu0(void *matrix, void *rot);
extern s32 ranger_take_damage(struct Moby *m, struct RangerTakeTargetVars *mb, s32 uid, s32 a3, s32 torso_hits);
extern void ranger_net_messages(s32 a0, struct Moby *m);

/* The guber's update: the state-0 init on the first frame, then the torso follows the legs. */
/*
 * Start of the Ranger's guber update: the state-0 init on the first frame (ranger_state0_init,
 * copies the home position to +0x350), then the torso follows the legs (ground probe, position,
 * heading, bounds), then ranger_take_damage and ranger_net_messages.
 * @param m the legs moby.
 * @param a1 the guber UID.
 * @return always 0.
 */
s32 ranger_update_prelude(struct Moby *moby, s32 uid) {
    struct RangerVars *pvar = moby->pvar;
    s32 red;
    s32 green;
    s32 blue;

    if (moby->state == 0) {
        ranger_state0_init((u8 *)moby);
        pvar->position22 = moby->position;
    }
    get_moby_color((u8 *)moby, &red, &green, &blue);
    if (pvar != 0 && (u8 *)(void *)pvar->torso != 0) {
        if (moby->in_view != 0 && vec_distance_squared(mp_game_cameras, &moby->position) < 256.0f) {
            moby_ground_probe((u8 *)moby);
            moby->shadow_range = 0xF;
        }
        if (((struct Moby *)pvar->torso)->in_view != 0 && vec_distance_squared(mp_game_cameras, (u8 *)(void *)pvar->torso + 0x10) < 256.0f) {
            moby_ground_probe(pvar->torso);
            ((struct Moby *)pvar->torso)->shadow_range = 0xF;
        }
        moby_set_colour(pvar->torso, red, green, blue);
        moby_point_position(moby, 0, (u8 *)(void *)pvar->torso + 0x10);
        ((struct Moby *)pvar->torso)->rotation.x = moby->rotation.x;
        ((struct Moby *)pvar->torso)->rotation.y = moby->rotation.y;
        mat3_from_euler_vu0((u8 *)(void *)pvar->torso + 0xC0, (u8 *)(void *)pvar->torso + 0xF0);
    }
    ranger_take_damage(moby, &pvar->pulse, uid, 0, 0);
    ranger_net_messages(uid, (u8 *)moby);
    return 0;
}
/* localdecomp:end func_L40_0040C6F0 */

/* localdecomp:start func_L40_0040C878 */
extern s32 sphere_in_view_mp(vu0_v4 *sphere, s32 a1, f32 dist);
extern f32 rand_range_mp(f32 lo, f32 hi);
extern f32 rand_angle_mp(void);
extern f32 fast_cos(f32 a);
extern f32 fast_sin(f32 a);
extern void particle_spawn_drift_mp(vu0_v4 *pos, vu0_v4 *vel, u32 colour, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, f32 f);

/* 60 sparks around `pos` (when it is in view). */
/*
 * Emits 60 sparks (colour 0x8020C040) around a position, half drifting up and half down, when it
 * is in view (sphere test, radius 48). The Ranger's arrival effect.
 * @param pos the position.
 */
void ranger_arrival_sparks(vu0_v4 *pos) {
    vu0_v4 sphere;
    vu0_v4 offset;
    vu0_v4 vel;
    s32 i;
    s32 up;
    f32 radius;
    f32 angle;

    sphere = *pos;
    sphere.w = 1.5f;
    if (sphere_in_view_mp(&sphere, 0, 48.0f) == -1) {
        return;
    }
    for (i = 0; i < 60; i++) {
        up = rand_below_mp(2);
        radius = rand_range_mp(0.0f, 0.4f);
        angle = rand_angle_mp();
        offset.x = fast_cos(angle) * radius;
        offset.y = fast_sin(angle) * radius;
        offset.z = 0.0f;
        offset.z += rand_range_mp(0.3f, -0.3f);
        vec_add_ba(&offset, &offset, pos);
        vel = (vu0_v4){ 0.0f, 0.0f, rand_range_mp(0.5f, 1.5f) * 0.0200000014f, 0.0f };
        vel.z += (0.4f - radius) * 0.0600000024f / 0.4f;
        if (up) {
            offset.z += 2.0f;
            vec_scale(&vel, &vel, -1.0f);
        }
        particle_spawn_drift_mp(&offset, &vel, 0x8020C040, 0x32, rand_below_mp(0xFF) & 0xFF, 0, 0x40, 0, 1.0f);
    }
}
/* localdecomp:end func_L40_0040C878 */

/* localdecomp:start func_L40_0040CA88 */
__asm__(".extern D_L40_00241120, 16");
extern s32 *mp_local_player_count;
extern s32 moby_get_colour_packed(u8 *m);
extern void walker_set_params(u8 *a0, f32 a, f32 b, f32 c, f32 d);
extern struct Moby *moby_spawn(s32 cls, s32 a1);
extern void moby_follow_parent(u8 *torso, u8 *m);
extern void moby_set_state(struct Moby *m, s32 a1, s32 a2);

/* The Ranger legs' state-0 init: home position, movement and turn settings, the torso (spawned
   again if it is gone), and the sparks of its arrival. */
/*
 * State-0 init of the Ranger legs: stores the home position, sets the target variables (health 20
 * when 0, hit settings), the walker's speed and turn limits, spawns or reattaches the torso (class
 * 0x109E, follows the legs), shows both mobys and plays the arrival sparks.
 * @param m the legs moby.
 * @return always 0.
 */
s32 ranger_state0_init(struct Moby *moby) {
    struct RangerVars *pvar = moby->pvar;
    struct Moby *torso;

    pvar->position2 = moby->position;
    pvar->position2.x = moby->position.x;
    pvar->position2.y = moby->position.y;
    pvar->position2.z = moby->position.z;
    pvar->unk_2A4 = 0;
    pvar->unk_2A8 = moby_get_colour_packed((u8 *)moby);
    pvar->unk_170 = 4;
    pvar->unk_19C = 0.15f;
    pvar->unk_1A8 = 1;
    pvar->unk_1D7 = 1;
    pvar->pulse.to[0] = 0x80;
    pvar->pulse.fade_in_frames = 4;
    pvar->pulse.fade_out_frames = 0xF;
    pvar->unk_190 = 0.5f;
    pvar->unk_194 = 0.5f;
    pvar->unk_1DC = -1;
    pvar->pulse.to[1] = 0;
    pvar->pulse.to[2] = 0;
    if (pvar->damage.max_health == 0) {
        pvar->damage.max_health = 20;
        pvar->damage.health = 20.0f;
    }
    pvar->damage.aim_height = 2.0f;
    pvar->rotation_z = moby->rotation.z;
    pvar->unk_70 = 0.7f;
    pvar->unk_74 = 0.5f;
    pvar->unk_78 = 1.0f;
    pvar->unk_7C = 1.0f;
    pvar->unk_80 = 1.9f;
    pvar->unk_A0 = 0.34906584f;
    pvar->unk_9C = 0.00392f;
    pvar->unk_AC = -1;
    pvar->unk_A4 = 0.05f;
    walker_set_params((u8 *)moby, 0.0024f, 0.120000005f, 0.0100530973f, 0.50265485f);
    moby->update_dist = 0xFF;
    moby->draw_dist = 0xFF;
    torso = pvar->torso;
    if (torso == 0 || torso->oclass != 0x109E || torso->state == 0xFE || torso->state == 0xFF) {
        pvar->torso = moby_spawn(0x109E, 0x80);
        moby_follow_parent(pvar->torso, (u8 *)moby);
    }
    moby_point_position(moby, 0, (u8 *)(void *)pvar->torso + 0x10);
    if (*mp_local_player_count >= 2) {
        moby->lod_dist = 1;
        ((struct Moby *)pvar->torso)->lod_dist = 1;
    }
    ((struct Moby *)pvar->torso)->update_dist = 0xFF;
    ((struct Moby *)pvar->torso)->draw_dist = 0xFF;
    pvar->unk_298 = 0;
    pvar->unk_294 = 0x10001;
    pvar->unk_340 = -1;
    moby_set_state(moby, 1, 0);
    ranger_anim_blend_both(moby, 0, 0, 0);
    pvar->angle_a = -10.0f;
    moby->mode_flags &= 0xFFBE;
    moby->mode_flags |= moby->pclass->mode_flags & 0x1000;
    moby->collision = moby->pclass->collision;
    if ((u8 *)(void *)pvar->torso != 0) {
        ((struct Moby *)pvar->torso)->mode_flags &= 0xFFBE;
        ((struct Moby *)pvar->torso)->mode_flags |= ((struct RangerState0Record *)((struct Moby *)pvar->torso)->pclass)->unk_44 & 0x1000;
        ((struct Moby *)pvar->torso)->collision = ((struct RangerState0Record *)((struct Moby *)pvar->torso)->pclass)->collision;
    }
    ranger_arrival_sparks((vu0_v4 *)&moby->position);
    return 0;
}
/* localdecomp:end func_L40_0040CA88 */

/* localdecomp:start func_L40_0040CD80 */
extern void crate_debris_spawn(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern u8 ranger_debris_pieces[] __attribute__((section(".sdata")));
/*
 * Ends a Ranger's body: plays the class sound 3, spawns debris on the legs and torso, removes the
 * torso (pVar +0x270 = 0), puts the legs in state 0x25 and hides them.
 * @param m the legs moby.
 */
void ranger_die_effects(struct Moby *moby) {
    struct RangerVars *pvar = moby->pvar;

    class_sound_play_mp(3, 0, moby, 0x109E);
    crate_debris_spawn(moby, 0xF, ranger_debris_pieces, 3.0f, 7.0f, 4.0f, 7.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
    crate_debris_spawn(pvar->torso, 0xF, ranger_debris_pieces, 3.0f, 7.0f, 4.0f, 7.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
    moby_remove(pvar->torso);
    pvar->torso = 0;
    moby_set_state(moby, 0x25, -1);
    moby->collision = 0;
    moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
    moby_sounds_stop_mp(moby, 1);
}
/* localdecomp:end func_L40_0040CD80 */

/* localdecomp:start func_L40_0040CEF8 */

/*
 * Blends the legs and the torso to animation a1 unless they already play it.
 * @param a0 the legs moby.
 * @param a1 the animation.
 * @param a2 passed to moby_anim_blend.
 * @param a3 passed to moby_anim_blend (the blend time).
 */
void ranger_anim_blend_both(struct Moby *moby, s32 anim, s32 keyframe, s32 blend_ticks) {
    struct RangerVars *pvar = moby->pvar;
    if (moby->cur_seq != anim) {
        moby_anim_blend(moby, anim, keyframe, blend_ticks);
    }
    moby = pvar->torso;
    if (moby->cur_seq != anim) {
        moby_anim_blend(moby, anim, keyframe, blend_ticks);
    }
}
/* localdecomp:end func_L40_0040CEF8 */

/* localdecomp:start func_L40_0040CF68 */
/*
 * Adds one frame to the 16-bit counter, the frames spent in the current state (saturating).
 * @param arg0 the moby.
 */
void ranger_state_age_tick(struct Moby *moby) {
    u16 age;

    age = moby->state_time;
    if (age <= 0xFFFEU) {
        moby->state_time = (u16) (age + 1);
    }
}
/* localdecomp:end func_L40_0040CF68 */

/* localdecomp:start func_L40_0040CF88 */
__asm__(".extern D_L40_0024845C, 4");
extern u8 *moby_array; /* the moby array */
extern void moby_colour_pulse_update(struct Moby *m);
extern struct MobyHit *damage_queue_get(void *m, s32 kind, s32 a2);
extern u8 *moby_get_guber(struct Moby *m);
extern void timer_tick_short(void *p);
extern void moby_hit_flash_start_front(struct Moby *m, void *mb);
extern f32 moby_hit_damage(struct Moby *m, u8 *hit);
extern void moby_bangles_break_by_health(struct Moby *m, u8 *x, u8 *tv);

typedef struct {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ void *unk_14;
} RangerLegsUpdateGuber;

typedef struct {
    /* 0x00 */ u8 pad_00[0x2C];
    /* 0x2C */ s32 unk_2C;
} ArenaBossTakeDamageRecordUnk68;


/* The Ranger's damage: take the hit on the legs or the torso unless it is friendly fire,
   apply it to the health, die at 0 health or after 200 frames of it. */
/*
 * The Ranger's damage step: takes the queued hit on the legs or on the torso unless it is friendly
 * fire, flashes, subtracts the health, dies at 0 health or after 200 frames of it
 * (ranger_die_effects, destroy message), and switches to the hurt state on a heavy hit.
 * @param m the legs moby.
 * @param mb its target variables (pVar +0x160).
 * @param uid the guber UID.
 * @param a3 not used.
 * @param torso_hits 1 to read the torso's hits instead.
 */
s32 ranger_take_damage(struct Moby *moby, struct RangerTakeTargetVars *target_vars, s32 uid, s32 unused, s32 torso_hits) {
    struct RangerVars *pvar = moby->pvar;
    struct ClassL01_00452fb0Health *health;
    u8 *hit_block;
    struct MobyHit *hit;
    struct Moby *attacker;
    RangerLegsUpdateGuber *guber;
    f32 damage;
    f32 hit_damage;
    s32 window_frames;

    pvar->attacker = 0;
    health = pvar->health;
    hit_block = pvar->hit_block;
    moby_colour_pulse_update(moby);
    if (pvar->damage.health <= 0.0f) {
        pvar->counter2 += 1;
    }
    if (pvar->counter2 > 200) {
        net_msg_send_destroy(uid);
    }
    if (torso_hits) {
        hit = damage_queue_get(moby, 1, 0);
    } else {
        hit = damage_queue_get(moby, 0x10000, 0);
    }
    if (hit == 0) {
        if (torso_hits) {
            hit = damage_queue_get(pvar->torso, 1, 0);
        } else {
            hit = damage_queue_get(pvar->torso, 0x10000, 0);
        }
        if (hit == 0) {
            goto done;
        }
        ((struct Moby *)pvar->torso)->hit = 0xFF;
    }
    if (hit->attacker != 0 && ((struct ArenaBossTakeDamageRecord *)hit->attacker)->oclass == 0x1849 && ((struct ArenaBossTakeDamageRecord *)hit->attacker)->pvar != 0) {
        if (((ArenaBossTakeDamageRecordUnk68 *)((struct ArenaBossTakeDamageRecord *)hit->attacker)->pvar)->unk_2C == pvar->team_code) {
            hit = 0;
        }
    }
    if (hit != 0 && hit->attacker != 0) {
        attacker = hit->attacker;
        while ((u8 *)attacker->parent != 0) {
            attacker = (u8 *)attacker->parent;
        }
        guber = moby_get_guber(attacker);
        if (guber != 0 && (((RangerGuberVtable *)guber->unk_14))->same_team(guber, pvar->team_code)) {
            hit = 0;
            moby->hit = 0xFF;
        }
        if (hit != 0) {
            pvar->attacker = attacker;
        }
    }
done:
    timer_tick_short(&pvar->damage.hit_delay);
    if (hit != 0) {
        if (pvar->damage.hit_delay != 0) {
            hit = 0;
            moby->hit = 0xFF;
        }
        if (hit != 0) {
            pvar->pulse.to[0] = 0xC8;
            moby_hit_flash_start_front(moby, &pvar->pulse);
            hit_damage = hit->damage;
            if (target_vars->unk_A8 != 0.0f && hit->attacker != 0 && moby->oclass == ((struct ArenaBossTakeDamageRecord *)hit->attacker)->oclass) {
                hit->damage = hit_damage * target_vars->unk_A8;
            }
            pvar->damage.hit_delay = 8;
            if (hit->attacker != 0 && ((struct ArenaBossTakeDamageRecord *)hit->attacker)->oclass == 0x108F) {
                pvar->damage.hit_delay = 0x32;
            }
        }
    }
    damage = moby_hit_damage(moby, (u8 *)hit);
    moby->hit = 0xFF;
    *(f32 *)health -= damage;
    if (pvar->damage.health <= 0.0f && moby_guber_kind(moby) != 0) {
        moby_set_state(moby, target_vars->state, target_vars->substate);
    }
    if (hit_block != 0) {
        moby_bangles_break_by_health(moby, hit_block, (u8 *)health);
    }
    if (damage == 0.0f) {
        return 0;
    }
    target_vars->unk_70 = -1;
    if (hit != 0 && hit->attacker != 0) {
        target_vars->unk_70 = (((u8 *)hit->attacker) - moby_array) >> 8;
    }
    window_frames = health->unk_04 * target_vars->unk_58 <= 0.0f ? 90 : 300;
    if (target_vars->unk_77 == 0) {
        if ((window_frames * 5 + 2) / 6 < abs_asm(frame_counter[0] - target_vars->unk_44)) {
            return 0;
        }
    } else {
        return 0;
    }
    return 0;
}
/* localdecomp:end func_L40_0040CF88 */

/* localdecomp:start func_L40_0040D310 */
extern s32 frame_counter_0040D310;
extern struct WalkerRecord *moby_get_walker(u8 *m);
extern void check_moby_ground_mover(u8 *m, u8 *w);
extern void walker_probe_ground(u8 *m, u8 *w, f32 f);
extern void walker_check_ground(u8 *m, u8 *w, void *target);
extern void walker_lean_into_turn(u8 *m, u8 *w, f32 yaw);
extern void walker_timer_stop(void);
extern void ranger_walker_steer(struct Moby *m, struct WalkerRecord *w, void *target, f32 yaw, vu0_v4 *a, vu0_v4 *b);
extern void ranger_walker_move_and_collide(struct Moby *m, struct WalkerRecord *w, vu0_v4 *a, void *b);

/* A walk step towards `target` that stops short of it (within the walker's +0x34). */
/*
 * One walk step towards a point that stops short of it: returns 0 when closer than the walker's
 * radius; otherwise like ranger_walk_step (walker state once per frame, optional steering, move
 * and collide).
 * @param m the moby.
 * @param target the point.
 * @param mode 1 to steer with ranger_walker_steer first.
 * @param yaw the heading.
 * @return the walker's result word, or 8 when it has no walker.
 */
s32 ranger_walk_step_stop_short(struct Moby *moby, void *target, s32 mode, f32 yaw) {
    struct WalkerRecord *walker;
    s32 flags;
    s32 last_frame;
    vu0_v4 old;
    vu0_v4 scratch_a;
    vu0_v4 scratch_b;

    walker = moby_get_walker((u8 *)moby);
    if (vec_distance_xy(&moby->position, target) < walker->stop_distance) {
        return 0;
    }
    if (walker == 0) {
        return 8;
    }
    if (frame_counter_0040D310 == walker->last_frame) {
        return walker->status;
    }
    flags = walker->flags;
    walker->flags = flags | 4;
    *(s32 *)&walker->velocity.z = 0;
    walker->last_status = walker->status;
    walker->status = 0;
    if (!((flags | 4) & 0x100)) {
        check_moby_ground_mover((u8 *)moby, (u8 *)walker);
    }
    old = moby->position;
    last_frame = walker->last_frame;
    if (frame_counter_0040D310 - last_frame >= 2 || last_frame == 0) {
        walker_probe_ground((u8 *)moby, (u8 *)walker, 0.0f);
        walker->turn_speed = 0.0f;
        walker->unk_EA = 0xFF;
        walker->state &= ~2;
        walker->blocked_frames = 0;
    }
    walker->last_frame = frame_counter_0040D310;
    if (mode == 1) {
        ranger_walker_steer(moby, walker, target, yaw, &scratch_a, &scratch_b);
    }
    ranger_walker_move_and_collide(moby, walker, &old, &scratch_b);
    walker_check_ground((u8 *)moby, (u8 *)walker, target);
    walker_lean_into_turn((u8 *)moby, (u8 *)walker, yaw);
    walker_timer_stop();
    walker->flags = flags;
    return walker->status;
}
/* localdecomp:end func_L40_0040D310 */

/* localdecomp:start func_L40_0040D4C0 */
extern s32 walker_collide_sphere(struct Moby *m, struct WalkerRecord *w);
extern s32 walker_collide_boundary(struct Moby *m, struct WalkerRecord *w);
extern f32 vec_length_xy(void *v);
extern void set_vector_length_xy(void *d, void *s, f32 len);
extern void timer_tick(void *p);

/*
 * Moves the moby by the walker's velocity, pushes it out of what it touches in up to 8 passes,
 * keeps the velocity it really moved by (clamped to the speed budget), lifts it over the ground
 * limit and counts blocked frames. Same routine as walker_move_and_collide.
 * @param m the moby.
 * @param w its walker variables.
 * @param prev the position at the start of the frame.
 * @param a3 not used.
 */
void ranger_walker_move_and_collide(struct Moby *moby, struct WalkerRecord *walker, vu0_v4 *prev, void *unused) {
    vu0_v4 start;
    s32 moved;
    s32 i;
    s32 touched;
    f32 speed;
    f32 height;

    if ((*(long *)&walker->flags & 0x404) == 4) {
        *(s32 *)&walker->velocity.z = 0;
    }
    vec_add_ab(&moby->position, &moby->position, &walker->velocity);
    moved = 0;
    i = 0;
    start = moby->position;
    walker->contact_moby = 0;
    qzero(&walker->contact);
    for (; i < 8; i++) {
        touched = walker_collide_sphere(moby, walker);
        touched |= walker_collide_boundary(moby, walker);
        moved |= touched;
        if (touched == 0) {
            break;
        }
    }
    if (moved) {
        vec_sub_ab(&walker->velocity, &moby->position, prev);
        speed = vec_length_xy(&walker->velocity);
        if (speed > walker->speed) {
            set_vector_length_xy(&walker->velocity, &walker->velocity, walker->speed);
        } else {
            walker->speed = speed;
        }
        height = moby->position.z;
        if (height <= walker->ground_z) {
            if (height < prev->z) {
                moby->position.z = prev->z;
            }
            if (walker->velocity.z < 0.0f) {
                walker->velocity.z = 0.0f;
            }
        }
        if (walker->speed < walker->max_speed * 0.5f) {
            walker->blocked_frames += 1;
        } else {
            timer_tick(&walker->blocked_frames);
        }
    } else {
        timer_tick(&walker->blocked_frames);
    }
    vec_sub_ab(&walker->push, &moby->position, &start);
}
/* localdecomp:end func_L40_0040D4C0 */

/* localdecomp:start func_L40_0040D678 */
#include "vu0.h"
extern s32 frame_counter_0040D678;
extern void walker_apply_velocity(u8 *m, u8 *w);

/* One walk step towards `target`: the moby's walker (once a frame), then the walk itself. */
/*
 * One walk step of a Ranger towards a target: updates the walker once per frame (flags +0x94 and
 * +0x98, reset after a gap of 2 frames), steers (ranger_walker_steer) and moves it.
 * @param m the moby.
 * @param target the point to walk to.
 * @param yaw the heading.
 * @return the walker's result word, or 8 when it has no walker.
 */
s32 ranger_walk_step(struct Moby *moby, void *target, f32 yaw) {
    struct WalkerRecord *walker;
    s32 last_frame;
    vu0_v4 old;
    vu0_v4 scratch_a;
    vu0_v4 scratch_b;

    walker = (struct WalkerRecord *)moby_get_walker((u8 *)moby);
    if (walker == 0) {
        return 8;
    }
    if (frame_counter_0040D678 == walker->last_frame) {
        return walker->status;
    }
    walker->last_status = walker->status;
    walker->status = 0;
    if (!(walker->flags & 0x100)) {
        check_moby_ground_mover((u8 *)moby, (u8 *)walker);
    }
    old = moby->position;
    last_frame = walker->last_frame;
    if (frame_counter_0040D678 - last_frame >= 2 || last_frame == 0) {
        walker_probe_ground((u8 *)moby, (u8 *)walker, 0.0f);
        walker->turn_speed = 0.0f;
        walker->unk_EA = 0xFF;
        walker->state &= ~2;
        qzero(&walker->velocity);
        walker->blocked_frames = 0;
    }
    walker->last_frame = frame_counter_0040D678;
    ranger_walker_steer(moby, walker, target, yaw, &scratch_a, &scratch_b);
    walker_apply_velocity((u8 *)moby, (u8 *)walker);
    walker_check_ground((u8 *)moby, (u8 *)walker, target);
    walker_lean_into_turn((u8 *)moby, (u8 *)walker, yaw);
    walker_timer_stop();
    return walker->status;
}
/* localdecomp:end func_L40_0040D678 */

/* localdecomp:start func_L40_0040D7D0 */
extern f32 vec3_dot(void *a, void *b);
extern void approach_eased_speed(void *p, f32 target, f32 a, f32 b, f32 c);

/* Steer the walker towards `yaw` and the path (pVar+0x310), and keep it on the ground. */
/*
 * Steers the walker towards yaw and the path position (pVar +0x310): turns the body, pulls the
 * velocity (pVar +0x110) towards the next point with damping, sets the speed budget and handles
 * gravity and the ground (+0xA8 vertical speed).
 * @param m the moby.
 * @param w its walker variables.
 * @param target the target point.
 * @param yaw the heading.
 * @param a scratch vector.
 * @param b scratch vector.
 */
void ranger_walker_steer(struct Moby *moby, struct WalkerRecord *walker, void *target, f32 yaw, vu0_v4 *scratch_a, vu0_v4 *scratch_b) {
    struct RangerVars *pvar = moby->pvar;
    vu0_v4 zero;
    vu0_v4 pull;
    f32 yaw_error;
    f32 distance;
    f32 ground_gap;

    if (!(walker->flags & 0x10)) {
        angle_approach(&moby->rotation.z, yaw, walker->turn_accel, walker->turn_brake, walker->max_turn_speed, &walker->turn_speed, 0);
    }
    yaw_error = angle_between(moby->rotation.z, yaw);
    if (!(walker->flags & 0x10) && yaw_error > walker->turn_limit) {
        qzero(&zero);
        if (yaw_error - walker->turn_limit > walker->turn_speed * 25.0f) {
            walker->state |= 2;
        }
    }
    distance = vec_distance_xy(&moby->position, &pvar->unk_330);
    vec_sub_ba(&pull, &pvar->target, &moby->position);
    *(s32 *)&pull.z = 0;
    vec_scale(&pull, &pull, 0.0480000004f);
    vec_sub_ab(&pull, &pull, &pvar->unk_110);
    if (distance > 1.29999995f) {
        vec_scale(&pull, &pull, 0.187199995f);
    } else {
        vec_scale(&pull, &pull, 0.360000014f);
    }
    pull.z *= 0.879999995f;
    vec_add_ab(&pvar->unk_110, &pvar->unk_110, &pull);
    if (walker->flags & 0x400) {
        walker->speed = vec_length(&walker->velocity);
    } else {
        walker->speed = vec_length_xy(&walker->velocity);
    }
    if (walker->flags & 4) {
        return;
    }
    if (walker->ground_z < moby->position.z) {
        if (walker->air_frames < 2) {
            if (moby->position.z - walker->ground_z < 0.150000006f) {
                if (fast_atan2(walker->ground_normal.z, vec_length_xy(&walker->ground_normal)) > 0.0872664601f) {
                    if (-vec3_dot(&walker->velocity, &walker->ground_normal) < walker->velocity.z) {
                        walker->velocity.z = -vec3_dot(&walker->velocity, &walker->ground_normal);
                    }
                }
            }
        }
        walker->velocity.z -= walker->gravity;
        if (walker->ground_frames == 0) {
            walker->status |= 0x20;
        }
    } else {
        ground_gap = walker->ground_z - moby->position.z;
        if (ground_gap < walker->velocity.z) {
            walker->velocity.z = ground_gap;
        } else if (walker->velocity.z < 0.0f) {
            walker->velocity.z = 0.0f;
        }
        approach_eased_speed(&walker->velocity.z, walker->ground_z - moby->position.z, 0.0160000008f, 0.0160000008f, 1.0f);
    }
}
/* localdecomp:end func_L40_0040D7D0 */
