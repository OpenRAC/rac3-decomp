#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

typedef struct Eff_00423528 {
    f32 f0;
    u8 pad4[0x1A];
    u16 f1E;
} Eff_00423528;
typedef struct PickupHeldModel {
    f32 p0[3];
    f32 pad0C;
    f32 p10[3];
    u8 pad1C[0x15];
    u8 f31;
    u8 pad32[2];
    u16 f34;
    u8 pad36[0x62];
    s32 f98;
    u8 pad9C[0x5C];
    f32 fF8;
} PickupHeldModel;
typedef struct Aux_00423528 {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x30];
    u16 f44;
} Aux_00423528;
typedef struct Self_00423528 {
    u8 pad0[0x24];
    Aux_00423528 *f24;
    u8 pad28[0xC];
    u16 f34;
    u8 pad36[0x62];
    s32 f98;
} Self_00423528;
typedef struct PickupUpdateVars {
    u8 pad0[0x30];
    f32 f30;
    u8 pad34[0x3C];
    s32 respawn_delay;
    s32 taken_frame;
    PickupHeldModel *held_model;
    u8 pad7C[8];
    s32 f84;
    s32 collector_uid;
} PickupUpdateVars;

/* localdecomp:start func_L40_00423528 */
#include "vu0.h"

__asm__(".extern D_L40_00241640, 16");
__asm__(".extern D_L40_002412DC, 16");
__asm__(".extern D_L40_00241120, 16");
extern s8 *mp_match_settings_l40;
extern s32 mp_map_id;
extern s32 *mp_local_player_count;
extern s32 net_time[];

extern s32 moby_state_entered(u8 *);
extern s32 moby_enabled_in_game_mode(u8 *);
extern s32 match_enabled_player_count(void);
extern s32 moby_class_in_group_1aba(u8 *);
extern s32 mp_source_enabled(s32);
extern s32 mp_stat_slot_to_source(s32);
extern void moby_remove(u8 *);
extern s32 moby_make_guber(u8 *, s32, s32);
extern s32 pickup_item_slot_info(u8 *);
extern s32 item_index_to_pickup_class(s32);
extern void moby_set_class_mp(u8 *, s32);
extern void pickup_drop_to_ground(u8 *);
extern void func_L39_0061C1E0(u8 *, s32);
extern void moby_set_state(u8 *, s32, s32);
extern s32 moby_is_class_1af2(u8 *);
extern void moby_spawn_attached_child(u8 *);
extern void moby_sounds_stop_mp(void *, s32);
extern s32 guber_type7_owned_here(u8 *);
extern u8 *damage_queue_get(u8 *, s32, s32);
extern void pickup_collect_effects(u8 *, s32, void *);
extern u8 *moby_owner_player(s32);
extern s32 func_L47_0041F2F0(u8 *);
extern void moby_send_use_event(u8 *, u8 *);
extern s32 moby_has_attachment(u8 *);
extern s32 moby_is_class_1b0b(u8 *);
extern s32 moby_is_class_1f1e(u8 *);
extern f32 angle_add(f32, f32);
extern void quaternion_from_axis_angle(void *, void *, f32);
extern void quat_rotate_vec(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void structure_draw_sparkles(u8 *);
extern u8 *hero_local_get(s32);
extern f32 vec_distance_squared(void *, void *);
extern s32 player_can_collect_pickup(u8 *, u8 *);
extern u8 *guber_find_player(s32);
extern s32 pickup_give_to_player(u8 *, u8 *);
extern void moby_remove_attached(u8 *);


static __inline__ void setf_00423528(Eff_00423528 *e) {
    e->f1E |= 1;
}


/* pickup_update: Moby update of an item pickup. State 0 boots it (removed when it does not belong in this mode or map, otherwise made a guber, its item chosen and put on the ground by pickup_drop_to_ground);
 * 1 waits to be shot or touched; 2 reappears after 0x4C frames; 3 and 4 are the idle spinning states (the held item model turns about its pole); 5 is being picked up; 6 waits for the respawn.
 * @param self the pickup moby.
 */
void pickup_update(u8 *moby) {
    PickupUpdateVars *pvar;
    u8 *hit;
    u8 *attacker;
    s32 i;
    s32 a;
    s32 b;
    s32 is_structure_pickup;
    s32 send_use;

    pvar = *(PickupUpdateVars **)(moby + 0x68);
    if ((*(u16 *)(moby + 0x34) & 0x80) && mp_map_id == 4) {
        return;
    }
    setf_00423528((Eff_00423528 *)&pvar->f30);
    switch (moby[0x20]) {
    case 0:
        if (moby_state_entered(moby) != 0) {
            if (moby_enabled_in_game_mode(moby) != 0) {
                a = match_enabled_player_count();
                is_structure_pickup = moby_class_in_group_1aba(moby);
                if (is_structure_pickup == 0 || (a != 0 && (a != 1 || mp_source_enabled(1) == 0))) {
                    goto L1C;
                }
            }
            moby_remove(moby);
            return;
        L1C:
            moby_make_guber(moby, -1, 1);
            pvar->respawn_delay = pvar->respawn_delay * 1000;
            if (is_structure_pickup != 0) {
                s32 new_class = 0x1F1E;
                s32 item_slot;
                item_slot = pickup_item_slot_info(moby);
                if (match_enabled_player_count() == 1) {
                    for (i = 0; i < 8; i++) {
                        a = mp_stat_slot_to_source(i);
                        if (mp_source_enabled(a) != 0) {
                            new_class = item_index_to_pickup_class(a);
                            break;
                        }
                    }
                }
                if (((mp_match_settings_l40[0x199] >> item_slot) & 1) == 0) {
                    moby_set_class_mp(moby, new_class);
                }
            }
            pickup_drop_to_ground(moby);
            func_L39_0061C1E0(moby, -1);
            moby[0xBE] &= 0xE7;
            pvar->f30 = 0;
            *(u16 *)(moby + 0x34) &= 0xEFFF;
        }
        if (pvar->f84 != 0) {
            moby_set_state(moby, 1, -1);
            pvar->f30 = 1.0f;
            *(u16 *)(moby + 0x34) |= 0x1000;
            if (moby_is_class_1af2(moby) != 0) {
                moby_spawn_attached_child(moby);
            }
        } else {
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
            *(s32 *)(moby + 0x98) = 0;
            moby_sounds_stop_mp(moby, 1);
            moby_set_state(moby, 6, -1);
        }
        break;
    case 1:
        if (guber_type7_owned_here(moby) == 0) {
            hit = damage_queue_get(moby, 0x0B030001, 0);
            if (hit != 0) {
                if (*(u32 *)(hit + 0x24) == 0x2000000) {
                    hit = 0;
                }
            }
            moby[0xA8] = 0xFF;
            send_use = 0;
            attacker = 0;
            if (hit != 0 && *(f32 *)(hit + 0x2C) > 0.0f) {
                pickup_collect_effects(moby, 0, hit);
                moby_set_state(moby, 2, -1);
                if (*(s32 *)(hit + 0x20) != 0) {
                    attacker = moby_owner_player(*(s32 *)(hit + 0x20));
                    if (attacker != 0) {
                        send_use = attacker[0x1A14] != 0;
                    }
                }
            }
            if (send_use != 0 && func_L47_0041F2F0(moby) == 0) {
                moby_send_use_event(moby, attacker);
            }
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
            moby_sounds_stop_mp(moby, 1);
        }
        *(u16 *)(moby + 0x96) += 1;
        if (*(u16 *)(moby + 0x96) >= 0x4C) {
            moby_set_state(moby, 1, -1);
            *(u16 *)(moby + 0x34) &= 0xFFBE;
            ((Self_00423528 *)moby)->f34 |= ((Self_00423528 *)moby)->f24->f44 & 0x1000;
            ((Self_00423528 *)moby)->f98 = ((Self_00423528 *)moby)->f24->f10;
        }
        break;
    case 3:
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(moby, 1);
        moby_set_state(moby, 4, -1);
        moby[0xA8] = 0xFF;
        break;
    case 4:
        if (moby_has_attachment(moby) != 0 || moby_is_class_1b0b(moby) != 0 || moby_is_class_1f1e(moby) != 0) {
            if (pvar->held_model != 0) {
                vu0_v4 spin;
                vu0_v4 up_axis;
                vu0_v4 offset;
                up_axis = *(vu0_v4 *)(moby + 0xE0);
                pvar->held_model->fF8 = angle_add(pvar->held_model->fF8, 0.094247788f);
                quaternion_from_axis_angle(&spin, &up_axis, 0.094247788f);
                offset.x = pvar->held_model->p10[0] - pvar->held_model->p0[0] * 0.0009765625f;
                offset.y = pvar->held_model->p10[1] - pvar->held_model->p0[1] * 0.0009765625f;
                offset.z = pvar->held_model->p10[2] - pvar->held_model->p0[2] * 0.0009765625f;
                quat_rotate_vec(&offset, &offset, &spin);
                vec_add_ab(pvar->held_model->p10, moby + 0x10, &offset);
                vec_set_length(&up_axis, &up_axis, 0.75f);
                vec_add_ba(pvar->held_model->p10, pvar->held_model->p10, &up_axis);
            }
        }
        if (pvar->held_model == 0 || pvar->held_model->f31 != 0) {
            structure_draw_sparkles(moby);
        }
        for (a = 0; a < *mp_local_player_count; a++) {
            u8 *player = hero_local_get(a);
            if (player != 0 && vec_distance_squared(player + 0xA0, moby + 0x10) < 4.0f && player_can_collect_pickup(player, moby) != 0) {
                if (pvar->held_model != 0) {
                    pvar->held_model->f34 |= 0x41;
                    pvar->held_model->f34 &= 0xEFFF;
                    pvar->held_model->f98 = 0;
                    moby_sounds_stop_mp(pvar->held_model, 1);
                }
                pvar->collector_uid = *(s32 *)player;
                moby_set_state(moby, 5, -1);
                return;
            }
        }
        break;
    case 5:
        *(u16 *)(moby + 0x96) += 1;
        if (*(u16 *)(moby + 0x96) >= 0x4C) {
            u8 *player = guber_find_player(pvar->collector_uid);
            if (player != 0 && player[0x1A14] != 0 && pickup_give_to_player(moby, player) != 0) {
                *(s32 *)(moby + 0x98) = 0;
                *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
                moby_sounds_stop_mp(moby, 1);
                moby_remove_attached(moby);
                pvar->taken_frame = net_time[0];
                moby_set_state(moby, 6, -1);
            } else {
                moby_set_state(moby, 4, -1);
            }
        }
        break;
    case 6:
    default:
        break;
    }
}
/* localdecomp:end func_L40_00423528 */

/* localdecomp:start func_L40_00423BD8 */
#include "vu0.h"

typedef struct PickupGroundHit {
    u8 pad0[0x18];
    s32 w18;
    u8 pad1C[0x20 - 0x1C];
    vu0_q q20;
} PickupGroundHit;

extern PickupGroundHit coll_result;
extern s32 moby_is_class_1af2(u8 *);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, s32, s32);
extern s32 pickup_class_to_item_index(s32);

/* Puts an item pickup on the ground: when it is not a health pickup, casts a line down and snaps
   it to the hit point; then stores its item index (pickup_class_to_item_index) in pVar +0x7C.
   @param moby the pickup moby */
void pickup_drop_to_ground(u8 *moby) {
    u8 *pvar = *(u8 **)(moby + 0x68);
    vu0_v4 from;
    vu0_v4 to;

    if (moby_is_class_1af2(moby) == 0) {
        vec_set_length(&from, moby + 0xE0, 0.5f);
        vec_add_ba(&from, &from, moby + 0x10);
        vec_set_length(&to, moby + 0xE0, -20.0f);
        vec_add_ab(&to, &to, moby + 0x10);
        if (coll_line(&from, &to, 0x22, 0, 0) != 0 && coll_result.w18 == 0) {
            *(vu0_q *)(moby + 0x10) = coll_result.q20;
        }
    }
    *(s32 *)(pvar + 0x7C) = pickup_class_to_item_index(*(s16 *)(moby + 0xAA));
}
/* localdecomp:end func_L40_00423BD8 */
