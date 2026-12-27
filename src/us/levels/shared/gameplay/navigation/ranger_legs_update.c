#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"

#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L40_00409E30 */
__asm__(".extern D_L40_002473C4, 4");
extern s32 ranger_neutral_team_color_us;
extern struct MpMatchSettings *D_L40_002417C0;
extern u8 *moby_array_base_us;
extern u8 *team_code_table_us[];
extern s32 net_time_us[];

extern void moby_remove_us(void *);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern struct Moby *moby_spawn_us(s32, s32);
extern void moby_point_position_us(u8*m, s32 a1, void*pos);
extern s32 ball_damage_us(void *, s32, void *, s32, f32);
extern void moby_follow_parent(u8 *, struct Moby *);
extern void moby_sounds_stop_mp(void *, s32);
extern void autoaim_table_add(void *, s32);
extern s32 net_msg_header_us(s32 type, s32 uid, s32 time, s32 kind, u8*msg);
extern u8*net_msg_alloc(void);
extern s32 net_next_object_id_us(s32);
extern s32 net_class_register(s32, void *, void *, void *);
extern s32 moby_owned_by_console_us(s32);
extern void ranger_net_update_us(u8 *m);
extern void ranger_net_think_us(u8*m);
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
void ranger_legs_update_us(struct Moby *m) {
    struct RangerLegsVars *v = m->pvar;
    s32 c;
    u8 *t;
    if (v->unk_2B8 == -1 && m->state == 0) {
        if (D_L40_002417C0->options.droids == 0) {
            moby_remove_us(m);
            return;
        }
        autoaim_table_add(m, -1);
        net_class_register(0x109F, ranger_net_update_us, ranger_net_think_us, ranger_net_create);
        m->state = 0x26;
        v->unk_348 = 2;
        m->collision = 0;
        m->mode_flags = (m->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(m, 1);
        if (v->torso != 0) {
            ((struct Moby *)v->torso)->mode_flags |= 0x41;
            ((struct Moby *)v->torso)->mode_flags &= 0xEFFF;
            ((struct Moby *)v->torso)->collision = 0;
            moby_sounds_stop_mp(v->torso, 1);
        }
        return;
    }
    if (v->unk_348 == 0) {
        if (D_L40_002417C0->options.droids == 0) {
            moby_remove_us(m);
            return;
        }
        autoaim_table_add(m, -1);
        net_class_register(0x109F, ranger_net_update_us, ranger_net_think_us, ranger_net_create);
        v->unk_348 = 1;
        m->update_dist = 0xFF;
        c = v->team_color;
        if ((u32)c >= 2) {
            c = ranger_neutral_team_color_us;
        } else {
            c = ((RangerLegsUpdateView *)team_code_table_us[0])->unk_88[v->unk_2B8];
        }
        t = v->torso;
        if (t == 0 || t[0x20] == 0xFE || t[0x20] == 0xFD) {
            struct Moby *n = moby_spawn_us(0x109E, 0);
            v->torso = n;
            if (n != 0) {
                moby_follow_parent(n, m);
            }
        }
        m->position.z = raycast_down_height_us(&m->position, 0, 0, 0.5f);
        ((struct Moby *)v->torso)->rotation.z = m->rotation.z;
        moby_point_position_us(m, 0, (u8 *)v->torso + 0x10);
        m->armor_tint = ((m->armor_tint | 0x80) & 0x8F) | (c << 4);
        m->collision = 0;
        m->mode_flags = (m->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(m, 1);
        if (v->torso != 0) {
            ((struct Moby *)v->torso)->mode_flags |= 0x41;
            ((struct Moby *)v->torso)->mode_flags &= 0xEFFF;
            ((struct Moby *)v->torso)->collision = 0;
            moby_sounds_stop_mp(v->torso, 1);
        }
    } else if (moby_owned_by_console_us(((u8 *)m - moby_array_base_us) >> 8) != 0) {
        if (v->unk_348 == 1) {
            struct MsgRecord *msg;
            u8 *q;

            msg = (struct MsgRecord *)net_msg_alloc();
            if (msg == 0) {
                return;
            }
            q = (u8 *)msg + net_msg_header_us(0, net_next_object_id_us(2), net_time_us[0] + 0x1F4, 0x109F, msg);
            *(s32 *)q = ((u8 *)m - moby_array_base_us) >> 8;
            q += 4;
            *(s32 *)q = v->unk_2B8;
            q += 4;
            msg->msg = q - (u8 *)msg;
            v->unk_348 = 2;
            net_class_register(0x109F, ranger_net_update_us, ranger_net_think_us, ranger_net_create);
        }
    } else if (v->unk_348 == 1) {
        v->unk_348 = 2;
        net_class_register(0x109F, ranger_net_update_us, ranger_net_think_us, ranger_net_create);
    }

    if (m->state == 0x25) {
        v->unk_2CC = 0;
        if (v->unk_3D8 < ++v->counter) {
            s32 idx;
            s32 r = ball_damage_us(&m->position, 1, 0, 0, 2.0f);
            v->unk_3D8 += 0x258;
            if (r == 0) {
                m->state = 0;
                v->unk_360 = 0;
                idx = ((u8 *)m - moby_array_base_us) >> 8;
                v->damage.health = v->unk_3D0;
                v->damage.max_health = v->unk_3D0;
                if (moby_owned_by_console_us(idx) != 0) {
                    struct MsgRecord *msg;
                    u8 *q;

                    msg = (struct MsgRecord *)net_msg_alloc();
                    if (msg == 0) {
                        return;
                    }
                    q = (u8 *)msg + net_msg_header_us(0, net_next_object_id_us(2), net_time_us[0] + 0x1388, 0x109F, msg);
                    *(s32 *)q = ((u8 *)m - moby_array_base_us) >> 8;
                    q += 4;
                    *(s32 *)q = v->unk_2B8;
                    q += 4;
                    msg->msg = q - (u8 *)msg;
                }
            }
        }
    }
    if (m->state == 0x27) {
        struct MsgRecord *msg;
        u8 *q;

        v->unk_2CC = 0;
        v->counter += 1;
        m->state = 0;
        v->unk_360 = 0;
        v->damage.health = v->unk_3D0;
        v->damage.max_health = v->unk_3D0;
        msg = (struct MsgRecord *)net_msg_alloc();
        if (msg == 0) {
            return;
        }
        q = (u8 *)msg + net_msg_header_us(0, net_next_object_id_us(2), net_time_us[0] + 0x1388, 0x109F, msg);
        *(s32 *)q = ((u8 *)m - moby_array_base_us) >> 8;
        q += 4;
        *(s32 *)q = v->unk_2B8;
        q += 4;
        msg->msg = q - (u8 *)msg;
    }
}
/* localdecomp:end func_L40_00409E30 */
