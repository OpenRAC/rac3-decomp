#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/pickups/pickup_update.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"
#include "structs/mp_match.h"

typedef struct Eff_00423528 {
    f32 unk_00;
    u8 pad4[0x1A];
    u16 unk_1E;
} Eff_00423528;

/* localdecomp:start func_L40_00423528 */
#include "vu0.h"

__asm__(".extern D_L40_00241640, 16");
__asm__(".extern D_L40_002412DC, 16");
__asm__(".extern D_L40_00241120, 16");
extern struct MpMatchSettings *mp_match_settings_l40;
extern s32 mp_map_id;
extern s32 *mp_local_player_count;
extern s32 net_time[];

extern s32 moby_state_entered(struct Moby *);
extern s32 moby_enabled_in_game_mode(struct Moby *);
extern s32 match_enabled_player_count(void);
extern s32 moby_class_in_group_1aba(struct Moby *);
extern s32 mp_source_enabled(s32);
extern s32 mp_stat_slot_to_source(s32);
extern void moby_remove(struct Moby *);
extern s32 moby_make_guber(struct Moby *, s32, s32);
extern s32 pickup_item_slot_info(struct Moby *);
extern s32 item_index_to_pickup_class(s32);
extern void moby_set_class_mp(struct Moby *, s32);
extern void pickup_drop_to_ground(struct Moby *);
extern void autoaim_table_add(struct Moby *, s32);
extern void moby_set_state(struct Moby *, s32, s32);
extern s32 moby_is_class_1af2(struct Moby *);
extern void moby_spawn_attached_child(struct Moby *);
extern void moby_sounds_stop_mp(void *, s32);
extern s32 guber_type7_owned_here(struct Moby *);
extern struct MobyHit *damage_queue_get(struct Moby *, s32, s32);
extern void pickup_collect_effects(struct Moby *, s32, void *);
extern u8 *moby_owner_player(s32);
extern s32 moby_event_pending_kind0_copy(struct Moby *);
extern void moby_send_use_event(struct Moby *, u8 *);
extern s32 moby_has_attachment(struct Moby *);
extern s32 moby_is_class_1b0b(struct Moby *);
extern s32 moby_is_class_1f1e(struct Moby *);
extern f32 angle_add(f32, f32);
extern void quaternion_from_axis_angle(void *, void *, f32);
extern void quat_rotate_vec(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void structure_draw_sparkles(struct Moby *);
extern struct MpHero *hero_local_get(s32);
extern f32 vec_distance_squared(void *, void *);
extern s32 player_can_collect_pickup(struct MpHero *, struct Moby *);
extern struct MpHero *guber_find_player(s32);
extern s32 pickup_give_to_player(struct Moby *, struct MpHero *);
extern void moby_remove_attached(struct Moby *);


static __inline__ void setf_00423528(Eff_00423528 *e) {
    e->unk_1E |= 1;
}


/*
 * Moby update of an item pickup. State 0 boots it (removed when it does not belong in this mode or
 * map, otherwise made a guber, its item chosen and put on the ground by pickup_drop_to_ground); 1
 * waits to be shot or touched; 2 reappears after 0x4C frames; 3 and 4 are the idle spinning states
 * (the held item model turns about its pole); 5 is being picked up; 6 waits for the respawn.
 * @param self the pickup moby.
 */
void pickup_update(struct Moby *moby) {
    struct PickupVars *pvar;
    struct MobyHit *hit;
    u8 *attacker;
    s32 i;
    s32 a;
    s32 b;
    s32 is_structure_pickup;
    s32 send_use;

    pvar = moby->pvar;
    if ((moby->mode_flags & 0x80) && mp_map_id == 4) {
        return;
    }
    setf_00423528(&pvar->damage.health);
    switch (moby->state) {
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
                if (((mp_match_settings_l40->options.weapon_mask >> item_slot) & 1) == 0) {
                    moby_set_class_mp(moby, new_class);
                }
            }
            pickup_drop_to_ground(moby);
            autoaim_table_add(moby, -1);
            moby->pending_flags &= 0xE7;
            pvar->damage.health = 0;
            moby->mode_flags &= 0xEFFF;
        }
        if (pvar->unk_84 != 0) {
            moby_set_state(moby, 1, -1);
            pvar->damage.health = 1.0f;
            moby->mode_flags |= 0x1000;
            if (moby_is_class_1af2(moby) != 0) {
                moby_spawn_attached_child(moby);
            }
        } else {
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            moby->collision = 0;
            moby_sounds_stop_mp(moby, 1);
            moby_set_state(moby, 6, -1);
        }
        break;
    case 1:
        if (guber_type7_owned_here(moby) == 0) {
            hit = damage_queue_get(moby, 0x0B030001, 0);
            if (hit != 0) {
                if (hit->flags == 0x2000000) {
                    hit = 0;
                }
            }
            moby->hit = 0xFF;
            send_use = 0;
            attacker = 0;
            if (hit != 0 && hit->damage > 0.0f) {
                pickup_collect_effects(moby, 0, hit);
                moby_set_state(moby, 2, -1);
                if ((s32)hit->attacker != 0) {
                    attacker = moby_owner_player((s32)hit->attacker);
                    if (attacker != 0) {
                        send_use = attacker[0x1A14] != 0;
                    }
                }
            }
            if (send_use != 0 && moby_event_pending_kind0_copy(moby) == 0) {
                moby_send_use_event(moby, attacker);
            }
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop_mp(moby, 1);
        }
        moby->state_time += 1;
        if (moby->state_time >= 0x4C) {
            moby_set_state(moby, 1, -1);
            moby->mode_flags &= 0xFFBE;
            moby->mode_flags |= (*(PickupUpdateView **)&((struct Moby *)moby)->pclass)->unk_44 & 0x1000;
            moby->collision = (*(PickupUpdateView **)&((struct Moby *)moby)->pclass)->collision;
        }
        break;
    case 3:
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(moby, 1);
        moby_set_state(moby, 4, -1);
        moby->hit = 0xFF;
        break;
    case 4:
        if (moby_has_attachment(moby) != 0 || moby_is_class_1b0b(moby) != 0 || moby_is_class_1f1e(moby) != 0) {
            if (&pvar->held_model->bsphere != 0) {
                vu0_v4 spin;
                vu0_v4 up_axis;
                vu0_v4 offset;
                up_axis = moby->matrix[2];
                pvar->held_model->rotation.z = angle_add(pvar->held_model->rotation.z, 0.094247788f);
                quaternion_from_axis_angle(&spin, &up_axis, 0.094247788f);
                offset.x = pvar->held_model->position.x - pvar->held_model->bsphere.x * 0.0009765625f;
                offset.y = pvar->held_model->position.y - pvar->held_model->bsphere.y * 0.0009765625f;
                offset.z = pvar->held_model->position.z - pvar->held_model->bsphere.z * 0.0009765625f;
                quat_rotate_vec(&offset, &offset, &spin);
                vec_add_ab(&pvar->held_model->position.x, &moby->position, &offset);
                vec_set_length(&up_axis, &up_axis, 0.75f);
                vec_add_ba(&pvar->held_model->position.x, &pvar->held_model->position.x, &up_axis);
            }
        }
        if (&pvar->held_model->bsphere == 0 || pvar->held_model->in_view != 0) {
            structure_draw_sparkles(moby);
        }
        for (a = 0; a < *mp_local_player_count; a++) {
            struct MpHero *player = hero_local_get(a);
            if (player != 0 && vec_distance_squared(&player->position, &moby->position) < 4.0f && player_can_collect_pickup(player, moby) != 0) {
                if (&pvar->held_model->bsphere != 0) {
                    pvar->held_model->mode_flags |= 0x41;
                    pvar->held_model->mode_flags &= 0xEFFF;
                    pvar->held_model->collision = 0;
                    moby_sounds_stop_mp(&pvar->held_model->bsphere, 1);
                }
                pvar->collector_uid = player->collector_uid;
                moby_set_state(moby, 5, -1);
                return;
            }
        }
        break;
    case 5:
        moby->state_time += 1;
        if (moby->state_time >= 0x4C) {
            struct MpHero *player = guber_find_player(pvar->collector_uid);
            if (player != 0 && player->is_local != 0 && pickup_give_to_player(moby, player) != 0) {
                moby->collision = 0;
                moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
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


extern struct CollResult coll_result;
extern s32 coll_line(void *, void *, s32, s32, s32);
extern s32 pickup_class_to_item_index(s32);

/* Puts an item pickup on the ground: when it is not a health pickup, casts a line down and snaps
   it to the hit point; then stores its item index (pickup_class_to_item_index) in pVar +0x7C.
   @param moby the pickup moby */
void pickup_drop_to_ground(struct Moby *moby) {
    struct PickupVars *pvar = moby->pvar;
    vu0_v4 from;
    vu0_v4 to;

    if (moby_is_class_1af2(moby) == 0) {
        vec_set_length(&from, &moby->matrix[2], 0.5f);
        vec_add_ba(&from, &from, &moby->position);
        vec_set_length(&to, &moby->matrix[2], -20.0f);
        vec_add_ab(&to, &to, &moby->position);
        if (coll_line(&from, &to, 0x22, 0, 0) != 0 && coll_result.moby == 0) {
            moby->position = coll_result.pos;
        }
    }
    pvar->weapon_id_7C = pickup_class_to_item_index(moby->oclass);
}
/* localdecomp:end func_L40_00423BD8 */
