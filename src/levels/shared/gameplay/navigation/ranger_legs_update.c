#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/navigation/ranger_legs_update.h"
#include "vu0.h"

/* The Siege Ranger (Galactic Ranger), legs class 0x109F with its torso 0x109E: moby update,
   network create / think / update callbacks and its walking and fighting. A moby's pVar is at
   +0x68. */

/* The front end's vector helpers */
extern f32 vec_length(void *v);                 /* length of a vector */
extern f32 vec_distance_xy(void *a, void *b);        /* distance between two points */
extern f32 fast_atan2(f32 x, f32 y);            /* the angle of (x, y) */
extern f32 angle_between(f32 a, f32 b);            /* the difference of two angles */

typedef struct {
    u8 pad0[0x18D];
    s8 f18D;
} NetGameSettings;
typedef struct {
    u8 pad0[0x88];
    s32 f88[1];
} S_0040A4D0t;

typedef struct {
    u8 pad[0x88];
    s32 f88[1];
} TeamCodeTable;

/* localdecomp:start func_L40_0040A4D0 */
__asm__(".extern D_L40_00247244, 4");
extern s32 ranger_neutral_team_color;
extern NetGameSettings *net_game_settings;
extern u8 *moby_array;
extern u8 *team_code_table[];
extern s32 net_time[];

extern void moby_remove(void *);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern u8 *moby_spawn(s32, s32);
extern void moby_point_position(u8*m, s32 a1, void*pos);
extern s32 ball_damage(void *, s32, void *, s32, f32);
extern void moby_follow_parent(u8 *, u8 *);
extern void moby_sounds_stop_mp(void *, s32);
extern void func_L39_0061C1E0(void *, s32);
extern s32 net_msg_header(s32 type, s32 uid, s32 time, s32 kind, u8*msg);
extern u8*net_msg_alloc(void);
extern s32 net_next_object_id(s32);
extern s32 net_class_register(s32, void *, void *, void *);
extern s32 moby_owned_by_console(s32);
extern void ranger_net_update(u8 *m);
extern void ranger_net_think(u8*m);
extern u8*ranger_net_create(s32 a0, s32 a1, u8*msg);

/* ranger_legs_update: Moby update of the Ranger legs (class 0x109F).
 * pVar +0x348 is the boot state: 0 new, 1 create message due, 2 running. It registers the class with net_class_register, spawns the torso (0x109E) when it is missing,
 * sends the create message (type 0, with the team in pVar +0x2B8) on the owning console and handles the respawn: in state 0x25 (dead) it counts up (+0x34C)
 * and, after the respawn delay (+0x3D8), restores the health from the base HP (+0x3D0) and sends a new create message. State 0x26 is the shut-down state used when the game is not online.
 * @param m the legs moby.
 */
void ranger_legs_update(u8 *moby) {
    u8 *pvar = *(u8 **)(moby + 0x68);
    s32 team_color;
    u8 *torso;
    if (*(s32 *)(pvar + 0x2B8) == -1 && moby[0x20] == 0) {
        if (net_game_settings->f18D == 0) {
            moby_remove(moby);
            return;
        }
        func_L39_0061C1E0(moby, -1);
        net_class_register(0x109F, ranger_net_update, ranger_net_think, ranger_net_create);
        moby[0x20] = 0x26;
        *(s32 *)(pvar + 0x348) = 2;
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(moby, 1);
        if (*(u8 **)(pvar + 0x270) != 0) {
            *(u16 *)(*(u8 **)(pvar + 0x270) + 0x34) |= 0x41;
            *(u16 *)(*(u8 **)(pvar + 0x270) + 0x34) &= 0xEFFF;
            *(s32 *)(*(u8 **)(pvar + 0x270) + 0x98) = 0;
            moby_sounds_stop_mp(*(u8 **)(pvar + 0x270), 1);
        }
        return;
    }
    if (*(s32 *)(pvar + 0x348) == 0) {
        if (net_game_settings->f18D == 0) {
            moby_remove(moby);
            return;
        }
        func_L39_0061C1E0(moby, -1);
        net_class_register(0x109F, ranger_net_update, ranger_net_think, ranger_net_create);
        *(s32 *)(pvar + 0x348) = 1;
        moby[0x30] = 0xFF;
        team_color = *(s32 *)(pvar + 0x2F0);
        if ((u32)team_color >= 2) {
            team_color = ranger_neutral_team_color;
        } else {
            team_color = ((S_0040A4D0t *)team_code_table[0])->f88[*(s32 *)(pvar + 0x2B8)];
        }
        torso = *(u8 **)(pvar + 0x270);
        if (torso == 0 || torso[0x20] == 0xFE || torso[0x20] == 0xFD) {
            u8 *new_torso = moby_spawn(0x109E, 0);
            *(u8 **)(pvar + 0x270) = new_torso;
            if (new_torso != 0) {
                moby_follow_parent(new_torso, moby);
            }
        }
        *(f32 *)(moby + 0x18) = raycast_down_height_front(moby + 0x10, 0, 0, 0.5f);
        *(f32 *)(*(u8 **)(pvar + 0x270) + 0xF8) = *(f32 *)(moby + 0xF8);
        moby_point_position(moby, 0, *(u8 **)(pvar + 0x270) + 0x10);
        moby[0x7E] = ((moby[0x7E] | 0x80) & 0x8F) | (team_color << 4);
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(moby, 1);
        if (*(u8 **)(pvar + 0x270) != 0) {
            *(u16 *)(*(u8 **)(pvar + 0x270) + 0x34) |= 0x41;
            *(u16 *)(*(u8 **)(pvar + 0x270) + 0x34) &= 0xEFFF;
            *(s32 *)(*(u8 **)(pvar + 0x270) + 0x98) = 0;
            moby_sounds_stop_mp(*(u8 **)(pvar + 0x270), 1);
        }
    } else if (moby_owned_by_console((moby - moby_array) >> 8) != 0) {
        if (*(s32 *)(pvar + 0x348) == 1) {
            u8 *msg;
            u8 *cursor;

            msg = (u8 *)net_msg_alloc();
            if (msg == 0) {
                return;
            }
            cursor = msg + net_msg_header(0, net_next_object_id(2), net_time[0] + 0x1F4, 0x109F, msg);
            *(s32 *)cursor = (moby - moby_array) >> 8;
            cursor += 4;
            *(s32 *)cursor = *(s32 *)(pvar + 0x2B8);
            cursor += 4;
            *(s32 *)msg = cursor - msg;
            *(s32 *)(pvar + 0x348) = 2;
            net_class_register(0x109F, ranger_net_update, ranger_net_think, ranger_net_create);
        }
    } else if (*(s32 *)(pvar + 0x348) == 1) {
        *(s32 *)(pvar + 0x348) = 2;
        net_class_register(0x109F, ranger_net_update, ranger_net_think, ranger_net_create);
    }

    if (moby[0x20] == 0x25) {
        *(s32 *)(pvar + 0x2CC) = 0;
        if ((*(s32 *)(pvar + 0x3D8) * 5 + 2) / 6 < ++*(s32 *)(pvar + 0x34C)) {
            s32 moby_index;
            s32 blocked = ball_damage(moby + 0x10, 1, 0, 0, 2.0f);
            *(s32 *)(pvar + 0x3D8) += 0x1F4;
            if (blocked == 0) {
                moby[0x20] = 0;
                *(s32 *)(pvar + 0x360) = 0;
                moby_index = (moby - moby_array) >> 8;
                *(f32 *)(pvar + 0x30) = *(f32 *)(pvar + 0x3D0);
                *(s16 *)(pvar + 0x34) = *(f32 *)(pvar + 0x3D0);
                if (moby_owned_by_console(moby_index) != 0) {
                    u8 *msg;
                    u8 *cursor;

                    msg = (u8 *)net_msg_alloc();
                    if (msg == 0) {
                        return;
                    }
                    cursor = msg + net_msg_header(0, net_next_object_id(2), net_time[0] + 0x1388, 0x109F, msg);
                    *(s32 *)cursor = (moby - moby_array) >> 8;
                    cursor += 4;
                    *(s32 *)cursor = *(s32 *)(pvar + 0x2B8);
                    cursor += 4;
                    *(s32 *)msg = cursor - msg;
                }
            }
        }
    }
    if (moby[0x20] == 0x27) {
        u8 *msg;
        u8 *cursor;

        *(s32 *)(pvar + 0x2CC) = 0;
        *(s32 *)(pvar + 0x34C) += 1;
        moby[0x20] = 0;
        *(s32 *)(pvar + 0x360) = 0;
        *(f32 *)(pvar + 0x30) = *(f32 *)(pvar + 0x3D0);
        *(s16 *)(pvar + 0x34) = *(f32 *)(pvar + 0x3D0);
        msg = (u8 *)net_msg_alloc();
        if (msg == 0) {
            return;
        }
        cursor = msg + net_msg_header(0, net_next_object_id(2), net_time[0] + 0x1388, 0x109F, msg);
        *(s32 *)cursor = (moby - moby_array) >> 8;
        cursor += 4;
        *(s32 *)cursor = *(s32 *)(pvar + 0x2B8);
        cursor += 4;
        *(s32 *)msg = cursor - msg;
    }
}
/* localdecomp:end func_L40_0040A4D0 */

/* localdecomp:start func_L40_0040AA08 */
/* The frame counter where code reads it through $gp (func_L40_0040D678's near miss says why) */
__asm__(".extern D_L40_0024112C_b, 4");
extern s32 frame_counter_b;
extern s32 net_msg_from_console(u8 *msg);
extern u8 *moby_guber_attach(s32 cls, s32 uid, s32 sender, s32 a3, s32 index);
extern void class_sound_play_mp(s32 a0, s32 a1, u8 *m, s32 cls);
extern f32 raycast_down_height_front(void *pos, s32 a1, s32 a2, f32 f);
extern s32 target_registry_add(s32 a0, s32 team);
extern void moby_point_position(u8 *m, s32 a1, void *pos);
extern void moby_update_bounds(u8 *m);
extern void unit_spawn_hit_linked_player(u8 *m, s32 cls);
extern void unit_hit_linked_moby(u8 *m, s32 cls);

/* The Ranger class's network create callback: take (or spawn) the moby the message names, fill
   its pVar's pointer table, health and team, and add it to the target registry. */
/* ranger_net_create: Create callback of the Ranger class: takes or spawns the moby the message names (moby_guber_attach), sets its pointer table (+0x00, +0x0C, +0x10, +0x1C),
 * health, team (+0x2B8 from the message, +0x2F0 the registry code, 6 for team 2 and up) and adds it to the target registry.
 * @param a0 the new guber's UID.
 * @param a1 not used.
 * @param msg the create message (+0x18 the moby index, +0x1C the team).
 * @return the Ranger legs moby, or 0.
 */
u8 *ranger_net_create(s32 uid, s32 unused, u8 *msg) {
    s32 index = *(s32 *)(msg + 0x18);
    u8 *moby;
    u8 *pvar;
    s32 team;
    s32 *msg_header = (s32 *)(msg + 8);

    moby = moby_guber_attach(0x109F, msg_header[1], *(s32 *)(msg + 4), net_msg_from_console(msg), index);
    if (moby != 0) {
        if (frame_counter_b >= 61) {
            class_sound_play_mp(1, 0, moby, 0x109F);
        }
        *(u8 *)(moby + 0x30) = 0x7F;
        *(u16 *)(moby + 0x34) |= 0x20;
        *(u16 *)(moby + 0x32) = 0x7F;
        *(f32 *)(moby + 0x18) = raycast_down_height_front(moby + 0x10, 0, 0, 0.5f);
        pvar = *(u8 **)(moby + 0x68);
        *(u8 **)(pvar + 0x1C) = pvar + 0x70;
        *(u8 **)(pvar + 0xC) = pvar + 0x220;
        *(u8 **)(pvar + 0x0) = pvar + 0x30;
        *(u8 **)(pvar + 0x10) = pvar + 0x160;
        *(s32 *)(pvar + 0x370) = -1;
        *(u8 *)(moby + 0x20) = 0;
        *(s32 *)(pvar + 0x360) = 0;
        *(s32 *)(pvar + 0x34C) = 0;
        *(f32 *)(pvar + 0x30) = *(f32 *)(pvar + 0x3D0);
        *(s16 *)(pvar + 0x34) = *(f32 *)(pvar + 0x3D0);
        *(s32 *)(pvar + 0x2CC) = 0;
        team = *(s32 *)(msg + 0x1C);
        *(s32 *)(pvar + 0x2B8) = team;
        *(u8 *)(pvar + 0x3E) = 1;
        *(s32 *)(pvar + 0x36C) = 0;
        *(s32 *)(pvar + 0x290) = 0;
        if (team != -1) {
            *(s32 *)(pvar + 0x2F0) = team;
            if (team >= 2) {
                *(s32 *)(pvar + 0x2F0) = 6;
            }
        }
        if (*(s32 *)(pvar + 0x2F0) != -1) {
            target_registry_add(uid, *(s32 *)(pvar + 0x2F0));
        }
        if (*(u8 **)(pvar + 0x270) != 0) {
            moby_point_position(moby, 0, *(u8 **)(pvar + 0x270) + 0x10);
        }
        moby_update_bounds(moby);
        if (*(u8 **)(pvar + 0x270) != 0) {
            moby_update_bounds(*(u8 **)(pvar + 0x270));
        }
        unit_spawn_hit_linked_player(moby, 0x109F);
        unit_hit_linked_moby(moby, 0x109F);
    }
    return moby;
}
/* localdecomp:end func_L40_0040AA08 */

/* localdecomp:start func_L40_0040ABB8 */
/* The game mode where state 1 reads it, through $gp (the other read, through lui, is the
   plain name; func_L40_0040D678's near miss says why there are two). */
__asm__(".extern D_L40_002412DC_b, 4");
extern s32 mp_map_id_b;
extern s32 mp_map_id[] __attribute__((section(".sdata")));
extern s32 *map_path_table[]; /* the map's paths: a count, then 16-byte points from +0x10 */
extern s32 net_time[];
extern s32 func_L40_0053E1A8(u8 *m, s32 team, s32 a2, f32 range, f32 b, f32 c, void *a3);
extern u8 *net_msg_alloc(void);
extern s32 net_msg_header(s32 type, s32 uid, s32 time, s32 kind, u8 *msg);
extern s32 func_L40_0053E760(s32 uid, vu0_v4 *pos, s32 a2, s32 a3);
extern s32 rand_below_mp(s32 n);
extern s32 rand_int_mp(s32 lo, s32 hi);

/* The Ranger class's network think callback: find a target (state 1) or keep it (state 2), and
   step along the path, telling the other consoles. */
/* ranger_net_think: Think callback of the Ranger class. State 1 looks for a target (target_find) and, when none is near, walks along its path by sending path messages (argument 3);
 * state 2 keeps the target (a message with argument 0 when it changes) and steps to the path point nearest to the target (argument 2).
 * Messages go out 500 frames ahead (random delay of 0 to 300 more for argument 2).
 * @param m the legs moby.
 */
void ranger_net_think(u8 *moby) {
    u8 *pvar;
    s32 uid;
    vu0_v4 pos;

    if (moby == 0) {
        return;
    }
    pvar = *(u8 **)(moby + 0x68);
    uid = **(s32 **)(moby + 0x90);
    if (*(s32 *)(pvar + 0x360) == 0) {
        *(s32 *)(pvar + 0x360) = 1;
    }
    switch (*(s32 *)(pvar + 0x360)) {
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

        if (*(s32 *)(pvar + 0x2F0) == -1) {
            return;
        }
        range = -1.0f;
        if (mp_map_id_b == 0x2D || mp_map_id_b == 0x37) {
            range = 10.0f;
        }
        target = func_L40_0053E1A8(moby, *(s32 *)(pvar + 0x2F0), 0, *(f32 *)(pvar + 0x2C0), -1.0f, range, *(void **)(pvar + 0x2A0));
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
            *(s32 *)(pvar + 0x2B4) = target;
            *(s32 *)(pvar + 0x360) = 2;
            return;
        }
        if (*(s32 *)(pvar + 0x2C8) == -1) {
            return;
        }
        path = map_path_table[*(s32 *)(pvar + 0x2C8)];
        if (*(s32 *)(pvar + 0x370) != -1 && !(vec_distance_xy(moby + 0x10, (u8 *)path + 0x10 + *(s32 *)(pvar + 0x370) * 16) < 1.0f)) {
            return;
        }
        if (rand_below_mp(0x63)) {
            return;
        }
        if (*(s32 *)(pvar + 0x3DC) == 0) {
            *(s32 *)(pvar + 0x3DC) = 1;
        }
        point_count = path[0];
        next_point = *(s32 *)(pvar + 0x370) + *(s32 *)(pvar + 0x3DC);
        if (point_count - 1 < next_point) {
            *(s32 *)(pvar + 0x3DC) = -1;
            next_point = point_count - 2;
        }
        if (next_point < 0) {
            next_point = 0;
            *(s32 *)(pvar + 0x3DC) = 1;
        }
        old_point = *(s32 *)(pvar + 0x370);
        if (next_point == old_point) {
            return;
        }
        *(s32 *)(pvar + 0x370) = next_point;
        *(s32 *)(pvar + 0x36C) = next_point;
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
        if (*(s32 *)(pvar + 0x2C8) != -1) {
            path = map_path_table[*(s32 *)(pvar + 0x2C8)];
        }
        range = -1.0f;
        if (mp_map_id[0] == 0x2D || mp_map_id[0] == 0x37) {
            range = 10.0f;
        }
        target = func_L40_0053E1A8(moby, *(s32 *)(pvar + 0x2F0), 0, *(f32 *)(pvar + 0x2C0) + 7.0f, -1.0f, range, *(void **)(pvar + 0x2A0));
        if (*(s32 *)(pvar + 0x2B4) != target) {
            msg = net_msg_alloc();
            if (msg == 0) {
                return;
            }
            cursor = msg + net_msg_header(1, uid, net_time[0] + 500, 0, msg);
            *(s32 *)cursor = target;
            cursor += 4;
            *(s32 *)msg = cursor - msg;
            *(s32 *)(pvar + 0x360) = 2;
            *(s32 *)(pvar + 0x2B4) = target;
        }
        if (target == -1) {
            *(s32 *)(pvar + 0x360) = 1;
            return;
        }
        point = *(s32 *)(pvar + 0x36C);
        if (*(s32 *)(pvar + 0x2C8) != -1 && path != 0 && vec_distance_xy(moby + 0x10, (u8 *)path + 0x10 + point * 16) < 0.5f && !rand_below_mp(0x63)) {
            best_distance = 99999.0f;
            if (!func_L40_0053E760(*(s32 *)(pvar + 0x2B4), &pos, -1, 1)) {
                return;
            }
            for (next_point = 0; next_point < path[0]; next_point++) {
                distance = vec_distance_xy(&pos, (u8 *)path + 0x10 + next_point * 16);
                if (distance < best_distance) {
                    best_distance = distance;
                    point = next_point;
                }
            }
        }
        if (*(s32 *)(pvar + 0x2C8) == -1) {
            return;
        }
        old_point = *(s32 *)(pvar + 0x36C);
        if (point == old_point) {
            return;
        }
        if (point < old_point) {
            point = old_point - 1;
        } else {
            point = old_point + 1;
        }
        *(s32 *)(pvar + 0x36C) = point;
        *(s32 *)(pvar + 0x370) = point;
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
extern s32 net_time[];
extern void vec_scale(void *d, void *s, f32 k);
extern void ranger_anim_blend_both(u8 *a0, s32 a1, s32 a2, s32 a3);
extern s32 ranger_walk_step_stop_short(u8 *m, void *target, s32 mode, f32 yaw);

/* ranger_hop_velocity: Sets the Ranger's velocity (pVar +0x110) to the flat vector to its destination (+0x300) divided by the frames left (from +0x2C4), plays the walk animation and steps towards it.
 * @param m the legs moby.
 */
void ranger_hop_velocity(u8 *moby) {
    u8 *pvar = *(u8 **)(moby + 0x68);
    vu0_v4 offset;
    s32 frames_left;
    f32 speed;

    vec_sub_ba(&offset, pvar + 0x300, moby + 0x10);
    frames_left = (s32)((*(s32 *)(pvar + 0x2C4) + (s32)ranger_hop_duration - net_time[0]) * 0.06f);
    if (frames_left < 0) {
        frames_left = 0;
    }
    vec_scale(pvar + 0x110, &offset, 1.0f / (frames_left + 1));
    speed = vec_length(pvar + 0x110);
    if (speed > 0.0f) {
        ranger_anim_blend_both(moby, 10, 0, 0x11);
        *(f32 *)(*(u8 **)(pvar + 0x270) + 0xF8) = *(f32 *)(moby + 0xF8);
    }
    if (speed == 0.0f) {
        *(s32 *)(pvar + 0x25C) -= 1;
    } else {
        ranger_walk_step_stop_short(moby, pvar + 0x300, 0, fast_atan2(*(f32 *)(pvar + 0x300) - *(f32 *)(moby + 0x10), *(f32 *)(pvar + 0x304) - *(f32 *)(moby + 0x14)));
        *(s32 *)(pvar + 0x25C) -= 1;
    }
}
/* localdecomp:end func_L40_0040B058 */

/* localdecomp:start func_L40_0040B1D0 */
#include "vu0.h"

extern s32 *map_path_table[];
extern s32 mp_map_id[] __attribute__((section(".sdata")));
extern s32 net_time[];
extern u8 *net_msg_alloc(void);
extern s32 net_msg_header(s32 type, s32 uid, s32 time, s32 kind, u8 *msg);
extern s32 func_L40_0053E760(s32 uid, vu0_v4 *pos, s32 a2, s32 a3);
__asm__(".extern D_L40_0024724C, 4");
__asm__(".extern D_L40_00247250, 4");
__asm__(".extern D_L40_00247254, 4");
__asm__(".extern D_L40_00247258, 4");
extern f32 ranger_hop_late_limit;
extern f32 ranger_hop_duration;
extern f32 ranger_walk_speed;
extern f32 ranger_walk_acceleration;
typedef struct {
    f32 x, y, z, w;
} UnalignedVec4; /* 4-aligned: copied with ldl/ldr */

extern s32 frame_counter[] __attribute__((section(".sdata")));
typedef struct { u8 pad[0x2C4]; s32 hop_frame; } RangerHopVars; /* the guber's pVar (a struct store: the f32 global load may pass it) */
typedef struct { u8 pad0[8]; s32 client; u8 padC[0x128 - 0xC]; s32 time; } MpNetworkState; /* the net state: this console's client, the network time */
extern MpNetworkState mp_network_state;
extern u8 *local_hero_moby; /* the local hero's moby; no early .extern: ps2as expands lw into lui/lw on one register */
extern u8 *coll_hit_moby[];
extern void ranger_die_effects(u8 *m);
extern void ranger_anim_blend_both(u8 *a0, s32 a1, s32 a2, s32 a3);
extern void moby_guber_destroy();
extern void net_msg_send_destroy(s32 uid);
extern void walker_set_params(u8 *m, f32 a, f32 b, f32 c, f32 d);
extern void moby_set_state(u8 *m, s32 state, s32 a2);
extern f32 raycast_down_height_front(void *pos, s32 a1, s32 a2, f32 f);
extern u8 *explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u8 *guber_find_player(u32);
extern s32 moby_guber_kind(u8 *m);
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

/* The guber's messages from the network: path, target and state (1), killed (2), and the
   ownership hand-over (4, 5); then the return of a Ranger that left the map (state 5), and in
   states 2 and 3 whether its target is in sight. */
/* ranger_net_messages: Handles the network messages of a Ranger and its sight check.
 * Type 1 updates by argument: 0 target (+0x368, -1 none), 1 a hop (position +0x300, direction +0x390, velocity +0x380, frame +0x2C4), 2 path point (+0x290, +0x340), 3 walk to a path point.
 * Type 2 destroys the Ranger with an explosion. Types 4 and 5 are the ownership claim and hand-over (handover_0040B1D0). In states 2 and 3 it then checks that the target is in view (line test),
 * sets +0x234 and clears the targeted player's +0x1A11.
 * @param uid the Ranger's guber UID.
 * @param m the legs moby.
 */
void func_L40_0040B1D0(s32 uid, u8 *moby) {
    u8 *pvar = *(u8 **)(moby + 0x68);
    u8 *guber = *(u8 **)(moby + 0x90);
    u8 *msg;
    s32 *header;
    s32 type;
    vu0_v4 position;
    vu0_v4 target_pos;
    vu0_v4 vel;
    vu0_v4 offset;

    if (*(u8 *)(pvar + 0x3E) == 2) {
        ranger_die_effects(moby);
        net_msg_send_destroy(uid);
        moby_guber_destroy(moby);
        return;
    }
    msg = *(u8 **)(guber + 0x38);
    while (msg != 0) {
        header = (s32 *)(msg + 8);
        if (mp_network_state.time < header[2]) {
            msg = *(u8 **)(msg + 0x84);
            continue;
        }
        type = *(s32 *)(msg + 8);
        switch (type) {
        case 1:
            switch (header[3]) {
            case 3:
                *(s32 *)(pvar + 0x340) = *(s32 *)(msg + 0x18);
                *(s32 *)(pvar + 0x290) = *(s32 *)(msg + 0x18);
                ranger_anim_blend_both(moby, 9, 0, 0x11);
                walker_set_params(moby, ranger_walk_acceleration * 0.000400000019f, ranger_walk_speed * 0.0200000014f, 0.0100530973f, 0.50265485f);
                if (*(s32 *)(moby + 0x28) == 0 && moby != local_hero_moby && *(s32 *)(msg + 0x1C) != -1 && *(s32 *)(pvar + 0x2C8) != -1) {
                    f32 z = *(f32 *)(moby + 0x18);
                    f32 dz = 1.0f;

                    *(vu0_v4 *)(moby + 0x10) = *(vu0_v4 *)((u8 *)map_path_table[*(s32 *)(pvar + 0x2C8)] + 0x10 + *(s32 *)(msg + 0x1C) * 16);
                    if (mp_map_id[0] == 0x2C || mp_map_id[0] == 0x36 || mp_map_id[0] == 0x28 || mp_map_id[0] == 0x32) {
                        dz = 8.0f;
                    }
                    *(f32 *)(moby + 0x18) = z + dz;
                    *(f32 *)(moby + 0x18) = raycast_down_height_front(moby + 0x10, 0, 0, 0.5f);
                }
                break;
            case 0:
                walker_set_params(moby, 0.00360000017f, 0.120000005f, 0.0139626348f, 0.69813174f);
                *(s32 *)(pvar + 0x368) = *(s32 *)(msg + 0x18);
                moby_set_state(moby, 2, -1);
                if (*(s32 *)(pvar + 0x368) == -1) {
                    walker_set_params(moby, ranger_walk_acceleration * 0.000400000019f, ranger_walk_speed * 0.0200000014f, 0.0139626348f, 0.69813174f);
                    moby_set_state(moby, 1, -1);
                }
                break;
            case 1: {
                s32 hop_frame;

                *(UnalignedVec4 *)&position = *(UnalignedVec4 *)(msg + 0x18);
                vec_sub_ab(&offset, pvar + 0x300, &position);
                vel = offset;
                target_pos = offset;
                *(vu0_v4 *)(pvar + 0x300) = position;
                *(UnalignedVec4 *)(pvar + 0x390) = *(UnalignedVec4 *)(msg + 0x28);
                *(UnalignedVec4 *)(pvar + 0x380) = *(UnalignedVec4 *)(msg + 0x38);
                hop_frame = *(s32 *)(msg + 0x48);
                ((RangerHopVars *)pvar)->hop_frame = hop_frame;
                if (!(ranger_hop_late_limit < (f32)(mp_network_state.time - hop_frame))) {
                    *(u8 *)(moby + 0x20) = 5;
                }
                break;
            }
            case 2:
                *(s32 *)(pvar + 0x290) = *(s32 *)(msg + 0x18);
                *(s32 *)(pvar + 0x340) = *(s32 *)(msg + 0x18);
                break;
            }
            msg = net_msg_recv_free(msg, guber + 0x38);
            continue;
        case 2: {
            u8 *explosion;
            u8 *player;

            ranger_die_effects(moby);
            moby_guber_destroy(moby);
            explosion = explosion_spawn(moby + 0x10, 0, 5, 5, 5, 10, 10, 3, 1.0f, 0.0f, 0.0f, 2.0f,
                                   0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            if (explosion != 0) {
                *(u8 **)(explosion + 0xB8) = moby;
            }
            if ((u32)*(s32 *)(pvar + 0x2AC) >> 28 == mp_network_state.client) {
                player = guber_find_player(*(s32 *)(pvar + 0x2AC));
                if (player != 0) {
                    *(u8 *)(player + 0x1A11) = 0;
                }
            }
            return;
        }
        case 4:
            if (moby_guber_kind(moby) && *(u8 *)(pvar + 0x2D0) == 0) {
                u8 *out;
                u8 *cursor;

                *(u8 *)(pvar + 0x2D0) = handover_0040B1D0(type);
                *(s32 *)(pvar + 0x378) = *(s32 *)(msg + 0x18);
                out = net_msg_alloc();
                if (out == 0) {
                    return;
                }
                cursor = out + net_msg_header(5, uid, mp_network_state.time + 500, header[3], out);
                *(s32 *)cursor = *(s32 *)(pvar + 0x378);
                cursor += 4;
                *(s32 *)out = cursor - out;
            }
            msg = net_msg_recv_free(msg, guber + 0x38);
            continue;
        case 5:
            *(u8 *)(pvar + 0x2D0) = handover_0040B1D0(type);
            if (header[3] != mp_network_state.client) {
                moby_guber_give_away(moby, header[3], header[2]);
            } else {
                moby_guber_take_ownership(moby, header[2]);
            }
            msg = net_msg_recv_free(msg, guber + 0x38);
            continue;
        }
        msg = net_msg_recv_free(msg, guber + 0x38);
    }
    if (*(u8 *)(moby + 0x20) == 5 && (f32)(net_time[0] - *(s32 *)(pvar + 0x2C4)) > ranger_hop_duration) {
        moby_set_state(moby, 6, -1);
        *(vu0_v4 *)(moby + 0x10) = *(vu0_v4 *)(pvar + 0x300);
        *(vu0_v4 *)(moby + 0xF0) = *(vu0_v4 *)(pvar + 0x390);
        *(vu0_v4 *)(pvar + 0x110) = *(vu0_v4 *)(pvar + 0x380);
        *(s32 *)(pvar + 0x12C) = frame_counter[0] - 1;
    }
    if ((u32)(*(u8 *)(moby + 0x20) - 2) < 2) {
        u8 *player;
        s32 in_sight;

        if (*(s32 *)(pvar + 0x368) == 0) {
            return;
        }
        if ((u32)*(s32 *)(pvar + 0x2AC) >> 28 == mp_network_state.client) {
            u8 *ratchet = guber_find_player(*(s32 *)(pvar + 0x2AC));

            if (ratchet != 0) {
                *(u8 *)(ratchet + 0x1A11) = 0;
            }
        }
        if (*(s32 *)(pvar + 0x368) == -1) {
            moby_set_state(moby, 1, -1);
        }
        *(s16 *)(pvar + 0x234) = 0;
        *(s32 *)(pvar + 0x230) = func_L40_0053E760(*(s32 *)(pvar + 0x368), (vu0_v4 *)(pvar + 0x220), -1, 1);
        if (*(s32 *)(pvar + 0x230) == 0) {
            return;
        }
        in_sight = 1;
        position = *(vu0_v4 *)(moby + 0x10);
        position.z += 1.0f;
        target_pos = *(vu0_v4 *)(pvar + 0x220);
        target_pos.z += 0.699999988f;
        player = guber_find_player(*(s32 *)(pvar + 0x368));
        if (player != 0 && *(s16 *)(player + 0x2D8) != 0) {
            vel = *(vu0_v4 *)(*(u8 **)(player + 0x2524) + 0xE0);
            vec_set_length(&vel, &vel, 0.699999988f);
            target_pos.z -= 0.699999988f;
            vec_add_ab(&target_pos, &target_pos, &vel);
        }
        if (vec_distance_squared(&position, &target_pos) < *(f32 *)(pvar + 0x2C0) * 4.0f * *(f32 *)(pvar + 0x2C0)) {
            *(s32 *)(*(u8 **)(pvar + 0x270) + 0x98) = 0;
            if (coll_line(&position, &target_pos, 0x10, moby, 0) != 0) {
                if (coll_hit_moby[0] == 0 || coll_hit_moby[0] != *(u8 **)(pvar + 0x230)) {
                    in_sight = 0;
                }
            }
            *(s32 *)(*(u8 **)(pvar + 0x270) + 0x98) = *(s32 *)(*(u8 **)(*(u8 **)(pvar + 0x270) + 0x24) + 0x10);
        } else {
            in_sight = 0;
        }
        if (in_sight == 1) {
            *(s16 *)(pvar + 0x234) = in_sight;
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
extern s32 frame_counter[] __attribute__((section(".sdata")));
extern u8 *mp_player_table[8] __attribute__((section(".sdata")));

/* 1 (and pVar+0x37C set) when a player stands in the Ranger's way. Checked on the frame that
   is this moby's turn (moby index mod 8); otherwise the last result stands. */
/* ranger_player_in_way: Tells whether a player stands in the Ranger's way: within 2.2, or within 5.0 and 40 degrees of its facing. Only tested on the moby's own turn (index modulo 8).
 * @param m the legs moby.
 * @return 1 and pVar +0x37C = 1 when a player is in the way, else 0.
 */
s32 ranger_player_in_way(u8 *moby) {
    u8 *pvar = *(u8 **)(moby + 0x68);
    s32 i;
    f32 distance;
    u8 *player_moby;

    if ((frame_counter[0] & 7) != (((s32)moby >> 8) & 7)) {
        return *(s32 *)(pvar + 0x37C);
    }
    for (i = 0; i < 8; i++) {
        if (mp_player_table[i] == 0) {
            continue;
        }
        distance = vec_distance_xy(*(u8 **)(mp_player_table[i] + 0x2524) + 0x10, moby + 0x10);
        if (distance > ranger_block_front_radius) {
            continue;
        }
        if (distance <= ranger_block_radius) {
            *(s32 *)(pvar + 0x37C) = 1;
            return 1;
        }
        player_moby = *(u8 **)(mp_player_table[i] + 0x2524);
        if (angle_between(fast_atan2(*(f32 *)(player_moby + 0x10) - *(f32 *)(moby + 0x10), *(f32 *)(player_moby + 0x14) - *(f32 *)(moby + 0x14)), *(f32 *)(moby + 0xF8)) <= ranger_block_angle_degrees * 0.017453292f) {
            *(s32 *)(pvar + 0x37C) = 1;
            return 1;
        }
    }
    *(s32 *)(pvar + 0x37C) = 0;
    return 0;
}
/* localdecomp:end func_L40_0040B9C0 */

/* localdecomp:start func_L40_0040BAF0 */
extern s32 func_L40_0040D678(u8 *m, void *target, f32 yaw);
extern void angle_approach(void *a0, f32 f12, f32 f13, f32 f14, f32 f15, void *a1, s32 a2);

/* ranger_walk_towards: Walks the Ranger towards a target point: turns towards the yaw, takes one walk step (ranger_walk_step) with the stop-short flag set and turns the body spring.
 * @param m the legs moby.
 * @param target the point to walk to.
 * @param yaw the heading to it.
 */
void ranger_walk_towards(u8 *moby, void *target, f32 yaw) {
    u8 *pvar = *(u8 **)(moby + 0x68);
    u8 *pos = moby + 0x10;
    u8 *walk_params = pvar + 0x70;
    vu0_v4 old_position = *(vu0_v4 *)pos;
    s32 flags;
    f32 distance;

    if (angle_between(*(f32 *)(pvar + 0x278), yaw) > 0.0872664601f) {
        *(f32 *)(pvar + 0x258) = yaw;
        *(s32 *)(pvar + 0x28C) += 1;
    }
    flags = *(s32 *)(pvar + 0xA8);
    *(s32 *)(pvar + 0xA8) = flags | 0x10;
    func_L40_0040D678(moby, target, yaw);
    *(s32 *)(pvar + 0x374) = 0;
    distance = vec_distance_xy(pos, target);
    if (distance > *(f32 *)(pvar + 0xA4) + *(f32 *)(pvar + 0xA4)) {
        angle_approach(moby + 0xF8, yaw, *(f32 *)(walk_params + 0x14), *(f32 *)(walk_params + 0x18), *(f32 *)(walk_params + 0x1C), pvar + 0x124, 0);
    }
    *(s32 *)(pvar + 0xA8) = flags;
}
/* localdecomp:end func_L40_0040BAF0 */

/* localdecomp:start func_L40_0040BC00 */
extern f32 game_spring(void *a0, void *a1, f32 t, f32 a, f32 b, f32 c);

/* ranger_walk_animation_speed: Sets the walk animation blend of the Ranger from its speed (pVar +0x110 length over 0.12, clamped to 0.7 to 1.1) and, when the blend reaches 0, takes a step to the position at pVar +0x310.
 * @param m the legs moby.
 */
void ranger_walk_animation_speed(u8 *moby) {
    u8 *pvar = *(u8 **)(moby + 0x68);
    f32 blend;

    blend = vec_length(pvar + 0x110) / 0.120000005f;
    if (blend > 1.1f) {
        blend = 1.1f;
    } else if (blend < 0.0f) {
        blend = 0.0f;
    }
    if (blend < 0.7f) {
        blend = 0.7f;
    }
    game_spring(moby + 0x48, pvar + 0x254, blend, 0.1f, 0.1f, 0.0f);
    if (*(f32 *)(moby + 0x48) == 0.0f) {
        vec_distance_xy(moby + 0x10, pvar + 0x310);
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
extern s32 ranger_neutral_team_color;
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
extern void moby_guber_destroy();
extern s32 moby_guber_kind(u8 *m);
extern void moby_remove(void *);
extern s32 ranger_update_prelude(u8 *m, s32 a1);
extern s32 moby_state_entered(u8 *m);
extern void moby_anim_blend(u8 *, s32, s32, s32);
extern void moby_set_state(u8 *, s32, s32);
extern f32 dist2_xy(void *, void *);
extern s32 walker_step_facing_point(u8 *, void *);
extern f32 angle_spring(void *, f32, void *, f32, f32, f32, s32);
extern s32 anim_frame_reached(u8 *, f32);
extern u8 *moby_damage_record(void *);
extern void vec_set_length(void *, void *, f32);
extern void bolt_spawn_mp(u8 *, void *, void *, s32, s32, f32, f32, f32);
extern void ranger_state_age_tick(void *);
extern void ranger_die_effects(u8 *m);
extern u8 *explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u8 *guber_find_player(u32);
extern void net_msg_send_destroy(s32);
extern void ranger_hop_velocity(u8 *m);
extern s32 ranger_player_in_way(u8 *m);
extern void ranger_walk_towards(u8 *m, void *target, f32 yaw);
extern void ranger_walk_animation_speed(u8 *m);

/* ranger_net_update: Guber update of the Ranger legs: after ranger_update_prelude it runs the state machine on the moby state. States 1 to 3 walk the path and fight the target
 * (aim, fire a projectile at the animation frame, melee range), state 4 dies, 5 is the return after leaving the map, 0x25 and 0x26 are dead.
 * @param m the legs moby.
 */
void ranger_net_update(u8 *moby) {
    s32 *guber_words;
    u8 *pvar;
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
    guber_words = *(s32 **)(moby + 0x90);
    pvar = *(u8 **)(moby + 0x68);
    uid = guber_words[0];
    if ((u32)(*(u8 *)(moby + 0x20) - 0x25) < 2) {
        moby_guber_destroy();
        if (*(u8 **)(pvar + 0x270) != 0 && *(s16 *)(*(u8 **)(pvar + 0x270) + 0xAA) == 0x109E) {
            moby_remove(*(u8 **)(pvar + 0x270));
        }
        *(s32 *)(pvar + 0x270) = 0;
        return;
    }
    if (ranger_update_prelude(moby, uid) != 0) {
        return;
    }
    state = *(u8 *)(moby + 0x20);
    if ((u8)state == 0xFD || (u8)state == 0xFE) {
        return;
    }
    if ((u8)state == 0x25) {
        return;
    }
    if ((u8)state == 0x26) {
        return;
    }
    if (*(s32 *)(pvar + 0x2B8) != -1) {
        s32 team_code = ((TeamCodeTable *)team_code_table[0])->f88[*(s32 *)(pvar + 0x2B8)];
        *(s32 *)(pvar + 0x2F0) = team_code;
        guber_words[6] = team_code;
    }
    team_color = *(s32 *)(pvar + 0x2F0);
    if ((u32)team_color >= 2) {
        team_color = ranger_neutral_team_color;
    }
    *(u8 *)(moby + 0x7E) = (((*(u8 *)(moby + 0x7E)) | 0x80) & 0x8F) | (team_color << 4);
    if (*(u8 **)(pvar + 0x270) != 0) {
        *(u8 *)(*(u8 **)(pvar + 0x270) + 0x7E) |= 0x80;
        *(u8 *)(*(u8 **)(pvar + 0x270) + 0x7E) &= 0x8F;
        *(u8 *)(*(u8 **)(pvar + 0x270) + 0x7E) |= team_color << 4;
    }
    if (*(s32 *)(moby + 0x28) == 0 && moby != local_hero_moby) {
        return;
    }
    if (moby_guber_kind(moby) != 0) {
        *(u8 *)(moby + 0x30) = 0xFF;
        *(s16 *)(*(u8 **)(pvar + 0x270) + 0x32) = 0xFF;
        *(s16 *)(moby + 0x32) = 0xFF;
    } else {
        *(u8 *)(moby + 0x30) = 0x46;
        *(s16 *)(*(u8 **)(pvar + 0x270) + 0x32) = 0x3C;
        *(s16 *)(moby + 0x32) = 0x3C;
    }
    if (*(u8 **)(pvar + 0x270) != 0) {
        *(s32 *)(*(u8 **)(pvar + 0x270) + 0x98) = 0;
    }
    switch (*(u8 *)(moby + 0x20)) {
    case 2:
        if (moby_state_entered(moby) != 0) {
            moby_anim_blend(*(u8 **)(pvar + 0x270), 4, 0, 8);
        }
        if (*(s16 *)(pvar + 0x234) == 1) {
            if (*(s32 *)(pvar + 0x2C8) == -1) {
                u8 *aim_point = pvar + 0x220;
                if (dist2_xy(pvar + 0x240, aim_point) < ranger_home_chase_range && ranger_player_in_way(moby) == 0) {
                    walker_step_facing_point(moby, aim_point);
                    ranger_walk_animation_speed(moby);
                    *(f32 *)(moby + 0x48) = 1.0f;
                }
            }
            {
                /* Here the pointer is at the torso's yaw (+0xF8), not at its start. */
                u8 *torso = *(u8 **)(pvar + 0x270) + 0xF8;
                angle_spring(torso, fast_atan2(*(f32 *)(pvar + 0x220) - *(f32 *)(moby + 0x10), *(f32 *)(pvar + 0x224) - *(f32 *)(moby + 0x14)),
                                  pvar + 0x284, 0.0100530973f, 0.00083775812f, 0.50265485f, 0);
            }
            if (anim_frame_reached(*(u8 **)(pvar + 0x270), ranger_fire_anim_frame) != 0) {
                moby_point_position(*(u8 **)(pvar + 0x270), ranger_muzzle_point, &muzzle_pos);
                aim_pos = *(vu0_v4 *)(pvar + 0x220);
                if (*(s32 *)(pvar + 0x230) != 0) {
                    u8 *r = moby_damage_record(*(void **)(pvar + 0x230));
                    if (r != 0) {
                        vec_set_length(&aim_offset, ranger_aim_offset_axis, *(f32 *)(r + 0x10));
                        vec_add_ab(&aim_pos, &aim_pos, &aim_offset);
                    }
                }
                vec_sub_ab(&shot_velocity, &aim_pos, &muzzle_pos);
                vec_set_length(&shot_velocity, &shot_velocity, 0.8000001f);
                {
                    s32 shot_color_a = ranger_shot_ember_color;
                    s32 shot_color_b = ranger_shot_impact_color;
                    if (*(s32 *)(pvar + 0x2F0) == 0) {
                        shot_color_a = ranger_shot_ember_color_team0;
                        shot_color_b = ranger_shot_impact_color_team0;
                    } else if (*(s32 *)(pvar + 0x2F0) == 1) {
                        shot_color_a = ranger_shot_ember_color_team1;
                        shot_color_b = ranger_shot_impact_color_team1;
                    }
                    bolt_spawn_mp(moby, &muzzle_pos, &shot_velocity, shot_color_a, shot_color_b, *(f32 *)(pvar + 0x3D4), ranger_shot_scale, ranger_shot_speed);
                }
            }
            if (*(s32 *)(pvar + 0x2C8) != -1) {
                u8 *path = (u8 *)map_path_table[*(s32 *)(pvar + 0x2C8)];
                if (vec_distance_xy(moby + 0x10, path + (*(s32 *)(pvar + 0x290) * 16 + 0x10)) > 0.2f && ranger_player_in_way(moby) == 0) {
                    if (*(u8 *)(moby + 0x43) != 10) {
                        moby_anim_blend(moby, 10, 0, 8);
                    }
                    walker_step_facing_point(moby, path + (*(s32 *)(pvar + 0x290) * 16 + 0x10));
                } else if (*(u8 *)(moby + 0x43) != 4) {
                    moby_anim_blend(moby, 4, 0, 8);
                }
            }
        } else {
            ranger_anim_blend_both(moby, 0, 0, 8);
            qzero(pvar + 0x110);
        }
        if (*(u16 *)(moby + 0x96) >= 0x33 || (*(u8 *)(moby + 0x60) & 2) != 0) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        {
            u8 *torso = *(u8 **)(pvar + 0x270);
            if ((*(u8 *)(torso + 0x60) & 2) != 0) {
                if (*(u8 *)(torso + 0x43) == 4) {
                    if (*(s16 *)(pvar + 0x234) == 1) {
                        moby_anim_blend(torso, 5, 0, 8);
                    } else {
                        moby_anim_blend(torso, 0, 0, 8);
                    }
                } else if (*(u8 *)(torso + 0x43) == 5) {
                    moby_set_state(moby, 2, -1);
                }
            }
        }
        {
            u8 *torso = *(u8 **)(pvar + 0x270) + 0xF8;
            angle_spring(torso, fast_atan2(*(f32 *)(pvar + 0x220) - *(f32 *)(moby + 0x10), *(f32 *)(pvar + 0x224) - *(f32 *)(moby + 0x14)),
                              pvar + 0x284, 0.0100530973f, 0.00083775812f, 0.50265485f, 0);
        }
        if ((ranger_fire_state_ticks * 5 + 2) / 6 < *(u16 *)(moby + 0x96)) {
            moby_set_state(moby, 2, -1);
        }
        if (*(s32 *)(pvar + 0x2C8) != -1) {
            u8 *path = (u8 *)map_path_table[*(s32 *)(pvar + 0x2C8)];
            if (vec_distance_xy(moby + 0x10, path + (*(s32 *)(pvar + 0x290) * 16 + 0x10)) > 0.2f && ranger_player_in_way(moby) == 0) {
                if (*(u8 *)(moby + 0x43) != 10) {
                    moby_anim_blend(moby, 10, 0, 8);
                }
                walker_step_facing_point(moby, path + (*(s32 *)(pvar + 0x290) * 16 + 0x10));
            } else {
                u8 *torso = *(u8 **)(pvar + 0x270);
                if (*(u8 *)(moby + 0x43) != *(u8 *)(torso + 0x43)) {
                    moby_anim_blend(moby, *(u8 *)(torso + 0x43), 0, 8);
                }
            }
        } else {
            if (*(u8 *)(moby + 0x43) != 9) {
                moby_anim_blend(moby, 9, 0, 8);
            }
            if (*(s32 *)(pvar + 0x2EC) == 1) {
                s32 walker_flags = *(s32 *)(pvar + 0xA8);
                *(s32 *)(pvar + 0xA8) = walker_flags | 0x10;
                ranger_walk_towards(moby, pvar + 0x310, *(f32 *)(pvar + 0x2E4));
                ranger_walk_animation_speed(moby);
                *(f32 *)(moby + 0x48) = 1.0f;
                *(s32 *)(pvar + 0xA8) = walker_flags;
            }
        }
        break;
    case 1:
        if (moby_state_entered(moby) != 0) {
            ranger_anim_blend_both(moby, 0, 0, 0x11);
            moby_point_position(moby, 0, *(u8 **)(pvar + 0x270) + 0x10);
            *(f32 *)(*(u8 **)(pvar + 0x270) + 0xF0) = *(f32 *)(moby + 0xF0);
            *(f32 *)(*(u8 **)(pvar + 0x270) + 0xF4) = *(f32 *)(moby + 0xF4);
        }
        if (*(s32 *)(pvar + 0x2C8) != -1 && *(s32 *)(pvar + 0x340) != -1) {
            u8 *path = (u8 *)map_path_table[*(s32 *)(pvar + 0x2C8)];
            if (vec_distance_xy(moby + 0x10, path + (*(s32 *)(pvar + 0x340) * 16 + 0x10)) > 0.8f && ranger_player_in_way(moby) == 0) {
                if (*(u8 *)(moby + 0x43) != 9) {
                    moby_anim_blend(moby, 9, 0, 8);
                }
                walker_step_facing_point(moby, path + (*(s32 *)(pvar + 0x340) * 16 + 0x10));
                *(f32 *)(*(u8 **)(pvar + 0x270) + 0xF8) = *(f32 *)(moby + 0xF8);
                break;
            }
            if ((*(u8 *)(moby + 0x60) & 2) == 0) {
                if (*(u8 *)(moby + 0x43) != 9) {
                    break;
                }
            }
        } else if ((*(u8 *)(moby + 0x60) & 2) == 0) {
            break;
        }
        ranger_anim_blend_both(moby, rand_int_mp(0, 1), 0, 8);
        break;
    case 4:
        if (*(f32 *)(pvar + 0x30) <= 0.0f && moby_guber_kind(moby) != 0) {
            u8 *r;
            u8 *player;
            u32 player_uid;
            ranger_die_effects(moby);
            moby_guber_destroy(moby);
            r = explosion_spawn(moby + 0x10, 0, 5, 5, 5, 10, 10, 3, 1.0f, 0.0f, 0.0f, 2.0f,
                                  0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                                  0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            if (r != 0) {
                *(u8 **)(r + 0xB8) = moby;
            }
            player_uid = *(u32 *)(pvar + 0x2AC);
            if ((player_uid >> 28) == net_client_index[0]) {
                player = guber_find_player(player_uid);
                if (player != 0) {
                    *(u8 *)(player + 0x1A11) = 0;
                }
            }
            return;
        }
        break;
    case 5:
        ranger_hop_velocity(moby);
        break;
    }
    ranger_state_age_tick(moby);
    if (*(f32 *)(moby + 0x10) < 10.0f || *(f32 *)(moby + 0x14) < 10.0f || *(f32 *)(moby + 0x18) < 2.0f) {
        net_msg_send_destroy(uid);
    }
    if (*(u8 **)(pvar + 0x270) != 0) {
        u8 *torso = *(u8 **)(pvar + 0x270);
        *(s32 *)(torso + 0x98) = *(s32 *)(*(u8 **)(torso + 0x24) + 0x10);
    }
}
/* localdecomp:end func_L40_0040BCF0 */

/* localdecomp:start func_L40_0040C6F0 */
extern u8 mp_game_cameras[];
extern s32 ranger_state0_init(u8 *m);
extern void get_moby_color(u8 *m, s32 *a, s32 *b, s32 *c);
extern f32 vec_distance_squared(void *a, void *b);
extern void moby_ground_probe(u8 *m);
extern void moby_set_colour(u8 *m, s32 a, s32 b, s32 c);
extern void moby_point_position(u8 *m, s32 a1, void *pos);
extern void mat3_from_euler_vu0(void *matrix, void *rot);
extern s32 ranger_take_damage(u8 *m, u8 *mb, s32 uid, s32 a3, s32 torso_hits);
extern void func_L40_0040B1D0(s32 a0, u8 *m);

/* The guber's update: the state-0 init on the first frame, then the torso follows the legs. */
/* ranger_update_prelude: Start of the Ranger's guber update: the state-0 init on the first frame (ranger_state0_init, copies the home position to +0x350), then the torso follows the legs
 * (ground probe, position, heading, bounds), then ranger_take_damage and ranger_net_messages.
 * @param m the legs moby.
 * @param a1 the guber UID.
 * @return always 0.
 */
s32 ranger_update_prelude(u8 *moby, s32 uid) {
    u8 *pvar = *(u8 **)(moby + 0x68);
    s32 red;
    s32 green;
    s32 blue;

    if (*(u8 *)(moby + 0x20) == 0) {
        ranger_state0_init(moby);
        *(vu0_v4 *)(pvar + 0x350) = *(vu0_v4 *)(moby + 0x10);
    }
    get_moby_color(moby, &red, &green, &blue);
    if (pvar != 0 && *(u8 **)(pvar + 0x270) != 0) {
        if (*(u8 *)(moby + 0x31) != 0 && vec_distance_squared(mp_game_cameras, moby + 0x10) < 256.0f) {
            moby_ground_probe(moby);
            *(u8 *)(moby + 0x6F) = 0xF;
        }
        if (*(u8 *)(*(u8 **)(pvar + 0x270) + 0x31) != 0 && vec_distance_squared(mp_game_cameras, *(u8 **)(pvar + 0x270) + 0x10) < 256.0f) {
            moby_ground_probe(*(u8 **)(pvar + 0x270));
            *(u8 *)(*(u8 **)(pvar + 0x270) + 0x6F) = 0xF;
        }
        moby_set_colour(*(u8 **)(pvar + 0x270), red, green, blue);
        moby_point_position(moby, 0, *(u8 **)(pvar + 0x270) + 0x10);
        *(f32 *)(*(u8 **)(pvar + 0x270) + 0xF0) = *(f32 *)(moby + 0xF0);
        *(f32 *)(*(u8 **)(pvar + 0x270) + 0xF4) = *(f32 *)(moby + 0xF4);
        mat3_from_euler_vu0(*(u8 **)(pvar + 0x270) + 0xC0, *(u8 **)(pvar + 0x270) + 0xF0);
    }
    ranger_take_damage(moby, pvar + 0x160, uid, 0, 0);
    func_L40_0040B1D0(uid, moby);
    return 0;
}
/* localdecomp:end func_L40_0040C6F0 */

/* localdecomp:start func_L40_0040C878 */
extern s32 sphere_in_view_mp(vu0_v4 *sphere, s32 a1, f32 dist);
extern s32 rand_below_mp(s32 n);
extern f32 rand_range_mp(f32 lo, f32 hi);
extern f32 rand_angle_mp(void);
extern f32 fast_cos(f32 a);
extern f32 fast_sin(f32 a);
extern void vec_scale(void *d, void *s, f32 k);
extern void particle_spawn_drift_mp(vu0_v4 *pos, vu0_v4 *vel, u32 colour, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, f32 f);

/* 60 sparks around `pos` (when it is in view). */
/* ranger_arrival_sparks: Emits 60 sparks (colour 0x8020C040) around a position, half drifting up and half down, when it is in view (sphere test, radius 48). The Ranger's arrival effect.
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
extern u8 *moby_spawn(s32 cls, s32 a1);
extern void moby_follow_parent(u8 *torso, u8 *m);
extern void moby_set_state(u8 *m, s32 a1, s32 a2);

/* The Ranger legs' state-0 init: home position, movement and turn settings, the torso (spawned
   again if it is gone), and the sparks of its arrival. */
/* ranger_state0_init: State-0 init of the Ranger legs: stores the home position (+0x240), sets the target variables (health 20 when 0, hit settings), the walker's speed and turn limits,
 * spawns or reattaches the torso (class 0x109E, follows the legs), shows both mobys and plays the arrival sparks.
 * @param m the legs moby.
 * @return always 0.
 */
s32 ranger_state0_init(u8 *moby) {
    u8 *pvar = *(u8 **)(moby + 0x68);
    u8 *torso;

    *(vu0_v4 *)(pvar + 0x240) = *(vu0_v4 *)(moby + 0x10);
    *(f32 *)(pvar + 0x240) = *(f32 *)(moby + 0x10);
    *(f32 *)(pvar + 0x244) = *(f32 *)(moby + 0x14);
    *(f32 *)(pvar + 0x248) = *(f32 *)(moby + 0x18);
    *(s32 *)(pvar + 0x2A4) = 0;
    *(s32 *)(pvar + 0x2A8) = moby_get_colour_packed(moby);
    *(u8 *)(pvar + 0x170) = 4;
    *(f32 *)(pvar + 0x19C) = 0.15f;
    *(u8 *)(pvar + 0x1A8) = 1;
    *(u8 *)(pvar + 0x1D7) = 1;
    *(u8 *)(pvar + 0x167) = 0x80;
    *(s16 *)(pvar + 0x16C) = 4;
    *(s16 *)(pvar + 0x16E) = 0xF;
    *(f32 *)(pvar + 0x190) = 0.5f;
    *(f32 *)(pvar + 0x194) = 0.5f;
    *(s32 *)(pvar + 0x1DC) = -1;
    *(u8 *)(pvar + 0x168) = 0;
    *(u8 *)(pvar + 0x169) = 0;
    if (*(s16 *)(pvar + 0x34) == 0) {
        *(s16 *)(pvar + 0x34) = 20;
        *(f32 *)(pvar + 0x30) = 20.0f;
    }
    *(f32 *)(pvar + 0x40) = 2.0f;
    *(f32 *)(pvar + 0x288) = *(f32 *)(moby + 0xF8);
    *(f32 *)(pvar + 0x70) = 0.7f;
    *(f32 *)(pvar + 0x74) = 0.5f;
    *(f32 *)(pvar + 0x78) = 1.0f;
    *(f32 *)(pvar + 0x7C) = 1.0f;
    *(f32 *)(pvar + 0x80) = 1.9f;
    *(f32 *)(pvar + 0xA0) = 0.34906584f;
    *(f32 *)(pvar + 0x9C) = 0.00392f;
    *(s32 *)(pvar + 0xAC) = -1;
    *(f32 *)(pvar + 0xA4) = 0.05f;
    walker_set_params(moby, 0.0024f, 0.120000005f, 0.0100530973f, 0.50265485f);
    *(u8 *)(moby + 0x30) = 0xFF;
    *(s16 *)(moby + 0x32) = 0xFF;
    torso = *(u8 **)(pvar + 0x270);
    if (torso == 0 || *(s16 *)(torso + 0xAA) != 0x109E || *(u8 *)(torso + 0x20) == 0xFE || *(u8 *)(torso + 0x20) == 0xFF) {
        *(u8 **)(pvar + 0x270) = moby_spawn(0x109E, 0x80);
        moby_follow_parent(*(u8 **)(pvar + 0x270), moby);
    }
    moby_point_position(moby, 0, *(u8 **)(pvar + 0x270) + 0x10);
    if (*mp_local_player_count >= 2) {
        *(u8 *)(moby + 0x62) = 1;
        *(u8 *)(*(u8 **)(pvar + 0x270) + 0x62) = 1;
    }
    *(u8 *)(*(u8 **)(pvar + 0x270) + 0x30) = 0xFF;
    *(s16 *)(*(u8 **)(pvar + 0x270) + 0x32) = 0xFF;
    *(s32 *)(pvar + 0x298) = 0;
    *(s32 *)(pvar + 0x294) = 0x10001;
    *(s32 *)(pvar + 0x340) = -1;
    moby_set_state(moby, 1, 0);
    ranger_anim_blend_both(moby, 0, 0, 0);
    *(f32 *)(pvar + 0x278) = -10.0f;
    *(u16 *)(moby + 0x34) &= 0xFFBE;
    *(u16 *)(moby + 0x34) |= *(u16 *)(*(u8 **)(moby + 0x24) + 0x44) & 0x1000;
    *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
    if (*(u8 **)(pvar + 0x270) != 0) {
        *(u16 *)(*(u8 **)(pvar + 0x270) + 0x34) &= 0xFFBE;
        *(u16 *)(*(u8 **)(pvar + 0x270) + 0x34) |= *(u16 *)(*(u8 **)(*(u8 **)(pvar + 0x270) + 0x24) + 0x44) & 0x1000;
        *(s32 *)(*(u8 **)(pvar + 0x270) + 0x98) = *(s32 *)(*(u8 **)(*(u8 **)(pvar + 0x270) + 0x24) + 0x10);
    }
    ranger_arrival_sparks((vu0_v4 *)(moby + 0x10));
    return 0;
}
/* localdecomp:end func_L40_0040CA88 */

/* localdecomp:start func_L40_0040CD80 */
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern u8 ranger_debris_pieces[] __attribute__((section(".sdata")));
extern void moby_remove(void *);
extern void moby_sounds_stop_mp(void *, s32);
/* ranger_die_effects: Ends a Ranger's body: plays the class sound 3, spawns debris on the legs and torso, removes the torso (pVar +0x270 = 0), puts the legs in state 0x25 and hides them.
 * @param m the legs moby.
 */
void ranger_die_effects(u8 *moby) {
    u8 *pvar = *(u8 **)(moby + 0x68);

    class_sound_play_mp(3, 0, moby, 0x109E);
    func_L01_00451FE0(moby, 0xF, ranger_debris_pieces, 3.0f, 7.0f, 4.0f, 7.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
    func_L01_00451FE0(*(u8 **)(pvar + 0x270), 0xF, ranger_debris_pieces, 3.0f, 7.0f, 4.0f, 7.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
    moby_remove(*(u8 **)(pvar + 0x270));
    *(s32 *)(pvar + 0x270) = 0;
    moby_set_state(moby, 0x25, -1);
    *(s32 *)(moby + 0x98) = 0;
    *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
    moby_sounds_stop_mp(moby, 1);
}
/* localdecomp:end func_L40_0040CD80 */

/* localdecomp:start func_L40_0040CEF8 */
extern void moby_anim_blend(u8 *, s32, s32, s32);

/* ranger_anim_blend_both: Blends the legs and the torso to animation a1 unless they already play it.
 * @param a0 the legs moby.
 * @param a1 the animation.
 * @param a2 passed to moby_anim_blend.
 * @param a3 passed to moby_anim_blend (the blend time).
 */
void ranger_anim_blend_both(u8 *moby, s32 anim, s32 keyframe, s32 blend_ticks) {
    u8 *pvar = *(u8 **)(moby + 104);
    if (moby[67] != anim) {
        moby_anim_blend(moby, anim, keyframe, blend_ticks);
    }
    moby = *(u8 **)(pvar + 624);
    if (moby[67] != anim) {
        moby_anim_blend(moby, anim, keyframe, blend_ticks);
    }
}
/* localdecomp:end func_L40_0040CEF8 */

/* localdecomp:start func_L40_0040CF68 */
/* ranger_state_age_tick: Adds one frame to the 16-bit counter at +0x96, the frames spent in the current state (saturating).
 * @param arg0 the moby.
 */
void ranger_state_age_tick(void *moby) {
    u16 age;

    age = *(u16 *)((u8 *)moby + 0x96);
    if (age <= 0xFFFEU) {
        *(u16 *)((u8 *)moby + 0x96) = (u16) (age + 1);
    }
}
/* localdecomp:end func_L40_0040CF68 */

/* localdecomp:start func_L40_0040CF88 */
__asm__(".extern D_L40_0024845C, 4");
extern u8 *moby_array; /* the moby array */
extern void moby_colour_pulse_update(u8 *m);
extern void net_msg_send_destroy(s32 uid);
extern u8 *damage_queue_get(u8 *m, s32 kind, s32 a2);
extern u8 *moby_get_guber(u8 *m);
extern void timer_tick_short(void *p);
extern void moby_hit_flash_start_front(u8 *m, void *mb);
extern f32 moby_hit_damage(u8 *m, u8 *hit);
extern s32 moby_guber_kind(u8 *m);
extern void moby_bangles_break_by_health(u8 *m, u8 *x, u8 *tv);

typedef struct {
    u8 pad[0x1C];
    s32 (*same_team)(u8 *g, s32 team);
} RangerGuberVtable;

/* The Ranger's damage: take the hit on the legs or the torso unless it is friendly fire,
   apply it to the health, die at 0 health or after 200 frames of it. */
/* ranger_take_damage: The Ranger's damage step: takes the queued hit on the legs or on the torso unless it is friendly fire, flashes, subtracts the health, dies at 0 health or after 200 frames of it
 * (ranger_die_effects, destroy message), and switches to the hurt state on a heavy hit.
 * @param m the legs moby.
 * @param mb its target variables (pVar +0x160).
 * @param uid the guber UID.
 * @param a3 not used.
 * @param torso_hits 1 to read the torso's hits instead.
 */
s32 ranger_take_damage(u8 *moby, u8 *target_vars, s32 uid, s32 unused, s32 torso_hits) {
    u8 *pvar = *(u8 **)(moby + 0x68);
    u8 *health;
    u8 *hit_block;
    u8 *hit;
    u8 *attacker;
    u8 *guber;
    f32 damage;
    f32 hit_damage;
    s32 window_frames;

    *(u8 **)(pvar + 0x2A0) = 0;
    health = *(u8 **)(pvar + 0x0);
    hit_block = *(u8 **)(pvar + 0x20);
    moby_colour_pulse_update(moby);
    if (*(f32 *)(pvar + 0x30) <= 0.0f) {
        *(s32 *)(pvar + 0x2CC) += 1;
    }
    if (*(s32 *)(pvar + 0x2CC) > 200) {
        net_msg_send_destroy(uid);
    }
    if (torso_hits) {
        hit = damage_queue_get(moby, 1, 0);
    } else {
        hit = damage_queue_get(moby, 0x10000, 0);
    }
    if (hit == 0) {
        if (torso_hits) {
            hit = damage_queue_get(*(u8 **)(pvar + 0x270), 1, 0);
        } else {
            hit = damage_queue_get(*(u8 **)(pvar + 0x270), 0x10000, 0);
        }
        if (hit == 0) {
            goto done;
        }
        *(u8 *)(*(u8 **)(pvar + 0x270) + 0xA8) = 0xFF;
    }
    if (*(u8 **)(hit + 0x20) != 0 && *(s16 *)(*(u8 **)(hit + 0x20) + 0xAA) == 0x1849 && *(u8 **)(*(u8 **)(hit + 0x20) + 0x68) != 0) {
        if (*(s32 *)(*(u8 **)(*(u8 **)(hit + 0x20) + 0x68) + 0x2C) == *(s32 *)(pvar + 0x2F0)) {
            hit = 0;
        }
    }
    if (hit != 0 && *(u8 **)(hit + 0x20) != 0) {
        attacker = *(u8 **)(hit + 0x20);
        while (*(u8 **)(attacker + 0xB8) != 0) {
            attacker = *(u8 **)(attacker + 0xB8);
        }
        guber = moby_get_guber(attacker);
        if (guber != 0 && (*(RangerGuberVtable **)(guber + 0x14))->same_team(guber, *(s32 *)(pvar + 0x2F0))) {
            hit = 0;
            *(u8 *)(moby + 0xA8) = 0xFF;
        }
        if (hit != 0) {
            *(u8 **)(pvar + 0x2A0) = attacker;
        }
    }
done:
    timer_tick_short(pvar + 0x36);
    if (hit != 0) {
        if (*(s16 *)(pvar + 0x36) != 0) {
            hit = 0;
            *(u8 *)(moby + 0xA8) = 0xFF;
        }
        if (hit != 0) {
            *(u8 *)(pvar + 0x167) = 0xC8;
            moby_hit_flash_start_front(moby, pvar + 0x160);
            hit_damage = *(f32 *)(hit + 0x2C);
            if (*(f32 *)(target_vars + 0xA8) != 0.0f && *(u8 **)(hit + 0x20) != 0 && *(s16 *)(moby + 0xAA) == *(s16 *)(*(u8 **)(hit + 0x20) + 0xAA)) {
                *(f32 *)(hit + 0x2C) = hit_damage * *(f32 *)(target_vars + 0xA8);
            }
            *(s16 *)(pvar + 0x36) = 8;
            if (*(u8 **)(hit + 0x20) != 0 && *(s16 *)(*(u8 **)(hit + 0x20) + 0xAA) == 0x108F) {
                *(s16 *)(pvar + 0x36) = 0x32;
            }
        }
    }
    damage = moby_hit_damage(moby, hit);
    *(u8 *)(moby + 0xA8) = 0xFF;
    *(f32 *)health -= damage;
    if (*(f32 *)(pvar + 0x30) <= 0.0f && moby_guber_kind(moby) != 0) {
        moby_set_state(moby, *(u8 *)(target_vars + 0x10), *(u8 *)(target_vars + 0x48));
    }
    if (hit_block != 0) {
        moby_bangles_break_by_health(moby, hit_block, health);
    }
    if (damage == 0.0f) {
        return 0;
    }
    *(s16 *)(target_vars + 0x70) = -1;
    if (hit != 0 && *(u8 **)(hit + 0x20) != 0) {
        *(s16 *)(target_vars + 0x70) = (*(u8 **)(hit + 0x20) - moby_array) >> 8;
    }
    window_frames = *(s16 *)(health + 4) * *(f32 *)(target_vars + 0x58) <= 0.0f ? 90 : 300;
    if (*(u8 *)(target_vars + 0x77) == 0) {
        if ((window_frames * 5 + 2) / 6 < abs_asm(frame_counter[0] - *(s32 *)(target_vars + 0x44))) {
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
extern u8 *moby_get_walker(u8 *m);
extern void func_L01_0045B908(u8 *m, u8 *w);
extern void walker_probe_ground(u8 *m, u8 *w, f32 f);
extern void walker_check_ground(u8 *m, u8 *w, void *target);
extern void walker_lean_into_turn(u8 *m, u8 *w, f32 yaw);
extern void walker_timer_stop(void);
extern void ranger_walker_steer(u8 *m, u8 *w, void *target, f32 yaw, vu0_v4 *a, vu0_v4 *b);
extern void ranger_walker_move_and_collide(u8 *m, u8 *w, vu0_v4 *a, void *b);

/* A walk step towards `target` that stops short of it (within the walker's +0x34). */
/* ranger_walk_step_stop_short: One walk step towards a point that stops short of it: returns 0 when closer than the walker's radius (+0x34); otherwise like ranger_walk_step (walker state once per frame, optional steering, move and collide).
 * @param m the moby.
 * @param target the point.
 * @param mode 1 to steer with ranger_walker_steer first.
 * @param yaw the heading.
 * @return the walker's result word (+0x94), or 8 when it has no walker.
 */
s32 ranger_walk_step_stop_short(u8 *moby, void *target, s32 mode, f32 yaw) {
    u8 *walker;
    s32 flags;
    s32 last_frame;
    vu0_v4 old;
    vu0_v4 scratch_a;
    vu0_v4 scratch_b;

    walker = moby_get_walker(moby);
    if (vec_distance_xy(moby + 0x10, target) < *(f32 *)(walker + 0x34)) {
        return 0;
    }
    if (walker == 0) {
        return 8;
    }
    if (frame_counter_0040D310 == *(s32 *)(walker + 0xBC)) {
        return *(s32 *)(walker + 0x94);
    }
    flags = *(s32 *)(walker + 0x38);
    *(s32 *)(walker + 0x38) = flags | 4;
    *(s32 *)(walker + 0xA8) = 0;
    *(s32 *)(walker + 0x98) = *(s32 *)(walker + 0x94);
    *(s32 *)(walker + 0x94) = 0;
    if (!((flags | 4) & 0x100)) {
        func_L01_0045B908(moby, walker);
    }
    old = *(vu0_v4 *)(moby + 0x10);
    last_frame = *(s32 *)(walker + 0xBC);
    if (frame_counter_0040D310 - last_frame >= 2 || last_frame == 0) {
        walker_probe_ground(moby, walker, 0.0f);
        *(f32 *)(walker + 0xB4) = 0.0f;
        *(u8 *)(walker + 0xEA) = 0xFF;
        *(s32 *)(walker + 0x9C) &= ~2;
        *(s32 *)(walker + 0x80) = 0;
    }
    *(s32 *)(walker + 0xBC) = frame_counter_0040D310;
    if (mode == 1) {
        ranger_walker_steer(moby, walker, target, yaw, &scratch_a, &scratch_b);
    }
    ranger_walker_move_and_collide(moby, walker, &old, &scratch_b);
    walker_check_ground(moby, walker, target);
    walker_lean_into_turn(moby, walker, yaw);
    walker_timer_stop();
    *(s32 *)(walker + 0x38) = flags;
    return *(s32 *)(walker + 0x94);
}
/* localdecomp:end func_L40_0040D310 */

/* localdecomp:start func_L40_0040D4C0 */
extern s32 walker_collide_sphere(u8 *m, u8 *w);
extern s32 walker_collide_boundary(u8 *m, u8 *w);
extern f32 vec_length_xy(void *v);
extern void set_vector_length_xy(void *d, void *s, f32 len);
extern void timer_tick(void *p);

/* Move the moby by its walker's velocity (+0xA0), push it out of what it touches (up to 8 tries)
   and keep the velocity it really moved by, clamped to the walker's speed. */
/* ranger_walker_move_and_collide: Moves the moby by the walker's velocity (+0xA0), pushes it out of what it touches in up to 8 passes, keeps the velocity it really moved by (clamped to the speed budget at +0xB0),
 * lifts it over the ground limit and counts blocked frames (+0x80). Same routine as walker_move_and_collide.
 * @param m the moby.
 * @param w its walker variables.
 * @param prev the position at the start of the frame.
 * @param a3 not used.
 */
void ranger_walker_move_and_collide(u8 *moby, u8 *walker, vu0_v4 *prev, void *unused) {
    vu0_v4 start;
    s32 moved;
    s32 i;
    s32 touched;
    f32 speed;
    f32 height;

    if ((*(long *)(walker + 0x38) & 0x404) == 4) {
        *(s32 *)(walker + 0xA8) = 0;
    }
    vec_add_ab(moby + 0x10, moby + 0x10, walker + 0xA0);
    moved = 0;
    i = 0;
    start = *(vu0_v4 *)(moby + 0x10);
    *(s32 *)(walker + 0x84) = 0;
    qzero(walker + 0x60);
    for (; i < 8; i++) {
        touched = walker_collide_sphere(moby, walker);
        touched |= walker_collide_boundary(moby, walker);
        moved |= touched;
        if (touched == 0) {
            break;
        }
    }
    if (moved) {
        vec_sub_ab(walker + 0xA0, moby + 0x10, prev);
        speed = vec_length_xy(walker + 0xA0);
        if (speed > *(f32 *)(walker + 0xB0)) {
            set_vector_length_xy(walker + 0xA0, walker + 0xA0, *(f32 *)(walker + 0xB0));
        } else {
            *(f32 *)(walker + 0xB0) = speed;
        }
        height = *(f32 *)(moby + 0x18);
        if (height <= *(f32 *)(walker + 0x90)) {
            if (height < prev->z) {
                *(f32 *)(moby + 0x18) = prev->z;
            }
            if (*(f32 *)(walker + 0xA8) < 0.0f) {
                *(f32 *)(walker + 0xA8) = 0.0f;
            }
        }
        if (*(f32 *)(walker + 0xB0) < *(f32 *)(walker + 0x28) * 0.5f) {
            *(s32 *)(walker + 0x80) += 1;
        } else {
            timer_tick(walker + 0x80);
        }
    } else {
        timer_tick(walker + 0x80);
    }
    vec_sub_ab(walker + 0x70, moby + 0x10, &start);
}
/* localdecomp:end func_L40_0040D4C0 */

/* localdecomp:start func_L40_0040D678 */
#include "vu0.h"
extern s32 frame_counter_0040D678;
extern u8 *moby_get_walker(u8 *m);
extern void func_L01_0045B908(u8 *m, u8 *w);
extern void walker_probe_ground(u8 *m, u8 *w, f32 f);
extern void walker_apply_velocity(u8 *m, u8 *w);
extern void walker_check_ground(u8 *m, u8 *w, void *target);
extern void walker_lean_into_turn(u8 *m, u8 *w, f32 yaw);
extern void walker_timer_stop(void);
extern void ranger_walker_steer(u8 *m, u8 *w, void *target, f32 yaw, vu0_v4 *a, vu0_v4 *b);

/* One walk step towards `target`: the moby's walker (once a frame), then the walk itself. */
/* ranger_walk_step: One walk step of a Ranger towards a target: updates the walker once per frame (flags +0x94 and +0x98, reset after a gap of 2 frames), steers (ranger_walker_steer) and moves it.
 * @param m the moby.
 * @param target the point to walk to.
 * @param yaw the heading.
 * @return the walker's result word (+0x94), or 8 when it has no walker.
 */
s32 func_L40_0040D678(u8 *moby, void *target, f32 yaw) {
    u8 *walker;
    s32 last_frame;
    vu0_v4 old;
    vu0_v4 scratch_a;
    vu0_v4 scratch_b;

    walker = moby_get_walker(moby);
    if (walker == 0) {
        return 8;
    }
    if (frame_counter_0040D678 == *(s32 *)(walker + 0xBC)) {
        return *(s32 *)(walker + 0x94);
    }
    *(s32 *)(walker + 0x98) = *(s32 *)(walker + 0x94);
    *(s32 *)(walker + 0x94) = 0;
    if (!(*(s32 *)(walker + 0x38) & 0x100)) {
        func_L01_0045B908(moby, walker);
    }
    old = *(vu0_v4 *)(moby + 0x10);
    last_frame = *(s32 *)(walker + 0xBC);
    if (frame_counter_0040D678 - last_frame >= 2 || last_frame == 0) {
        walker_probe_ground(moby, walker, 0.0f);
        *(f32 *)(walker + 0xB4) = 0.0f;
        *(u8 *)(walker + 0xEA) = 0xFF;
        *(s32 *)(walker + 0x9C) &= ~2;
        qzero(walker + 0xA0);
        *(s32 *)(walker + 0x80) = 0;
    }
    *(s32 *)(walker + 0xBC) = frame_counter_0040D678;
    ranger_walker_steer(moby, walker, target, yaw, &scratch_a, &scratch_b);
    walker_apply_velocity(moby, walker);
    walker_check_ground(moby, walker, target);
    walker_lean_into_turn(moby, walker, yaw);
    walker_timer_stop();
    return *(s32 *)(walker + 0x94);
}
/* localdecomp:end func_L40_0040D678 */

/* localdecomp:start func_L40_0040D7D0 */
extern f32 vec3_dot(void *a, void *b);
extern void approach_eased_speed(void *p, f32 target, f32 a, f32 b, f32 c);

/* Steer the walker towards `yaw` and the path (pVar+0x310), and keep it on the ground. */
/* ranger_walker_steer: Steers the walker towards yaw and the path position (pVar +0x310): turns the body, pulls the velocity (pVar +0x110) towards the next point with damping,
 * sets the speed budget (+0xB0) and handles gravity and the ground (+0xA8 vertical speed).
 * @param m the moby.
 * @param w its walker variables.
 * @param target the target point.
 * @param yaw the heading.
 * @param a scratch vector.
 * @param b scratch vector.
 */
void ranger_walker_steer(u8 *moby, u8 *walker, void *target, f32 yaw, vu0_v4 *scratch_a, vu0_v4 *scratch_b) {
    u8 *pvar = *(u8 **)(moby + 0x68);
    vu0_v4 zero;
    vu0_v4 pull;
    f32 yaw_error;
    f32 distance;
    f32 ground_gap;

    if (!(*(s32 *)(walker + 0x38) & 0x10)) {
        angle_approach(moby + 0xF8, yaw, *(f32 *)(walker + 0x14), *(f32 *)(walker + 0x18), *(f32 *)(walker + 0x1C), walker + 0xB4, 0);
    }
    yaw_error = angle_between(*(f32 *)(moby + 0xF8), yaw);
    if (!(*(s32 *)(walker + 0x38) & 0x10) && yaw_error > *(f32 *)(walker + 0x30)) {
        qzero(&zero);
        if (yaw_error - *(f32 *)(walker + 0x30) > *(f32 *)(walker + 0xB4) * 25.0f) {
            *(s32 *)(walker + 0x9C) |= 2;
        }
    }
    distance = vec_distance_xy(moby + 0x10, pvar + 0x330);
    vec_sub_ba(&pull, pvar + 0x310, moby + 0x10);
    *(s32 *)&pull.z = 0;
    vec_scale(&pull, &pull, 0.0480000004f);
    vec_sub_ab(&pull, &pull, pvar + 0x110);
    if (distance > 1.29999995f) {
        vec_scale(&pull, &pull, 0.187199995f);
    } else {
        vec_scale(&pull, &pull, 0.360000014f);
    }
    pull.z *= 0.879999995f;
    vec_add_ab(pvar + 0x110, pvar + 0x110, &pull);
    if (*(s32 *)(walker + 0x38) & 0x400) {
        *(f32 *)(walker + 0xB0) = vec_length(walker + 0xA0);
    } else {
        *(f32 *)(walker + 0xB0) = vec_length_xy(walker + 0xA0);
    }
    if (*(s32 *)(walker + 0x38) & 4) {
        return;
    }
    if (*(f32 *)(walker + 0x90) < *(f32 *)(moby + 0x18)) {
        if (*(s16 *)(walker + 0xC2) < 2) {
            if (*(f32 *)(moby + 0x18) - *(f32 *)(walker + 0x90) < 0.150000006f) {
                if (fast_atan2(*(f32 *)(walker + 0x58), vec_length_xy(walker + 0x50)) > 0.0872664601f) {
                    if (-vec3_dot(walker + 0xA0, walker + 0x50) < *(f32 *)(walker + 0xA8)) {
                        *(f32 *)(walker + 0xA8) = -vec3_dot(walker + 0xA0, walker + 0x50);
                    }
                }
            }
        }
        *(f32 *)(walker + 0xA8) -= *(f32 *)(walker + 0x2C);
        if (*(s16 *)(walker + 0xC0) == 0) {
            *(s32 *)(walker + 0x94) |= 0x20;
        }
    } else {
        ground_gap = *(f32 *)(walker + 0x90) - *(f32 *)(moby + 0x18);
        if (ground_gap < *(f32 *)(walker + 0xA8)) {
            *(f32 *)(walker + 0xA8) = ground_gap;
        } else if (*(f32 *)(walker + 0xA8) < 0.0f) {
            *(f32 *)(walker + 0xA8) = 0.0f;
        }
        approach_eased_speed(walker + 0xA8, *(f32 *)(walker + 0x90) - *(f32 *)(moby + 0x18), 0.0160000008f, 0.0160000008f, 1.0f);
    }
}
/* localdecomp:end func_L40_0040D7D0 */
