#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/shared_gameplay_records.h"
#include "structs/gameplay_types.h"
#include "structs/mp_match.h"

typedef struct Eff_00423528 {
    f32 unk_00;
    u8 pad4[0x1A];
    u16 unk_1E;
} Eff_00423528;

/* localdecomp:start func_L40_00422C58 */
#include "vu0.h"

__asm__(".extern D_L40_002417C0, 16");
__asm__(".extern D_L40_0024145C, 16");
__asm__(".extern D_L40_002412A0, 16");
extern struct MpMatchSettings *D_L40_002417C0;
extern s32 mp_map_id_us;
extern s32 *D_L40_002412A0;
extern s32 net_time_us[];

extern s32 moby_state_entered(struct Moby *);
extern s32 moby_enabled_in_game_mode(struct Moby *);
extern s32 match_enabled_player_count(void);
extern s32 moby_class_in_group_1aba(struct Moby *);
extern s32 mp_source_enabled(s32);
extern s32 mp_stat_slot_to_source(s32);
extern void moby_remove_us(struct Moby *);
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
extern void pickup_collect_effects_us(struct Moby *, s32, void *);
extern u8 *moby_owner_player(s32);
extern s32 func_L40_00421F78_00422C58(struct Moby *);
extern void moby_send_use_event_us(struct Moby *, u8 *);
extern s32 moby_has_attachment(struct Moby *);
extern s32 moby_is_class_1b0b(struct Moby *);
extern s32 moby_is_class_1f1e(struct Moby *);
extern f32 angle_add_us(f32, f32);
extern void quaternion_from_axis_angle_us(void *, void *, f32);
extern void quat_rotate_vec_us(void *, void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void structure_draw_sparkles_us(struct Moby *);
extern struct MpHero *hero_local_get_us(s32);
extern f32 vec_distance_squared(void *, void *);
extern s32 player_can_collect_pickup(struct MpHero *, struct Moby *);
extern struct MpHero *guber_find_player(s32);
extern s32 pickup_give_to_player_us(struct Moby *, struct MpHero *);
extern void moby_remove_attached(struct Moby *);


static __inline__ void setf_00423528(Eff_00423528 *e) {
    e->unk_1E |= 1;
}


/* Moby update of an item pickup. State 0 boots it (removed when it does not belong in this mode
   or map, otherwise made a guber, its item chosen and put on the ground by
   pickup_drop_to_ground); 1 waits to be shot or touched; 2 reappears after 0x5b frames; 3 and 4
   are the idle spinning states (the held item model turns about its pole); 5 is being picked up;
   6 waits for the respawn. @param self the pickup moby. */
void pickup_update_us(struct Moby *self) {
    struct PickupVars *o;
    struct MobyHit *p;
    u8 *q;
    s32 i;
    s32 a;
    s32 b;
    s32 c;
    s32 flag;

    o = self->pvar;
    if ((self->mode_flags & 0x80) && mp_map_id_us == 4) {
        return;
    }
    setf_00423528(&o->damage.health);
    switch (self->state) {
    case 0:
        if (moby_state_entered(self) != 0) {
            if (moby_enabled_in_game_mode(self) != 0) {
                a = match_enabled_player_count();
                c = moby_class_in_group_1aba(self);
                if (c == 0 || (a != 0 && (a != 1 || mp_source_enabled(1) == 0))) {
                    goto L1C;
                }
            }
            moby_remove_us(self);
            return;
        L1C:
            moby_make_guber(self, -1, 1);
            o->respawn_delay = o->respawn_delay * 1000;
            if (c != 0) {
                s32 s20 = 0x1F1E;
                s32 s21;
                s21 = pickup_item_slot_info(self);
                if (match_enabled_player_count() == 1) {
                    for (i = 0; i < 8; i++) {
                        a = mp_stat_slot_to_source(i);
                        if (mp_source_enabled(a) != 0) {
                            s20 = item_index_to_pickup_class(a);
                            break;
                        }
                    }
                }
                if (((D_L40_002417C0->options.weapon_mask >> s21) & 1) == 0) {
                    moby_set_class_mp(self, s20);
                }
            }
            pickup_drop_to_ground(self);
            autoaim_table_add(self, -1);
            self->pending_flags &= 0xE7;
            o->damage.health = 0;
            self->mode_flags &= 0xEFFF;
        }
        if (o->unk_84 != 0) {
            moby_set_state(self, 1, -1);
            o->damage.health = 1.0f;
            self->mode_flags |= 0x1000;
            if (moby_is_class_1af2(self) != 0) {
                moby_spawn_attached_child(self);
            }
        } else {
            self->mode_flags = (self->mode_flags | 0x41) & 0xEFFF;
            self->collision = 0;
            moby_sounds_stop_mp(self, 1);
            moby_set_state(self, 6, -1);
        }
        break;
    case 1:
        if (guber_type7_owned_here(self) == 0) {
            p = damage_queue_get(self, 0x0B030001, 0);
            if (p != 0) {
                if (p->flags == 0x2000000) {
                    p = 0;
                }
            }
            self->hit = 0xFF;
            flag = 0;
            q = 0;
            if (p != 0 && p->damage > 0.0f) {
                pickup_collect_effects_us(self, 0, p);
                moby_set_state(self, 2, -1);
                if ((s32)p->attacker != 0) {
                    q = moby_owner_player((s32)p->attacker);
                    if (q != 0) {
                        flag = q[0x1A14] != 0;
                    }
                }
            }
            if (flag != 0 && func_L40_00421F78_00422C58(self) == 0) {
                moby_send_use_event_us(self, q);
            }
        }
        break;
    case 2:
        if (moby_state_entered(self) != 0) {
            self->collision = 0;
            self->mode_flags = (self->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop_mp(self, 1);
        }
        self->state_time += 1;
        if (self->state_time >= 0x5B) {
            moby_set_state(self, 1, -1);
            self->mode_flags &= 0xFFBE;
            self->mode_flags |= (*(PickupUpdateView **)&((struct Moby *)self)->pclass)->unk_44 & 0x1000;
            self->collision = (*(PickupUpdateView **)&((struct Moby *)self)->pclass)->collision;
        }
        break;
    case 3:
        self->collision = 0;
        self->mode_flags = (self->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(self, 1);
        moby_set_state(self, 4, -1);
        self->hit = 0xFF;
        break;
    case 4:
        if (moby_has_attachment(self) != 0 || moby_is_class_1b0b(self) != 0 || moby_is_class_1f1e(self) != 0) {
            if (&o->held_model->bsphere != 0) {
                vu0_v4 w;
                vu0_v4 tmp;
                vu0_v4 v;
                tmp = self->matrix[2];
                o->held_model->rotation.z = angle_add_us(o->held_model->rotation.z, DEG_TO_RAD(4.5f));
                quaternion_from_axis_angle_us(&w, &tmp, DEG_TO_RAD(4.5f));
                v.x = o->held_model->position.x - o->held_model->bsphere.x * 0.0009765625f;
                v.y = o->held_model->position.y - o->held_model->bsphere.y * 0.0009765625f;
                v.z = o->held_model->position.z - o->held_model->bsphere.z * 0.0009765625f;
                quat_rotate_vec_us(&v, &v, &w);
                vec_add_ab(&o->held_model->position.x, &self->position, &v);
                vec_set_length_us(&tmp, &tmp, 0.75f);
                vec_add_ba(&o->held_model->position.x, &o->held_model->position.x, &tmp);
            }
        }
        if (&o->held_model->bsphere == 0 || o->held_model->in_view != 0) {
            structure_draw_sparkles_us(self);
        }
        for (a = 0; a < *D_L40_002412A0; a++) {
            struct MpHero *r = hero_local_get_us(a);
            if (r != 0 && vec_distance_squared(&r->position, &self->position) < 4.0f && player_can_collect_pickup(r, self) != 0) {
                if (&o->held_model->bsphere != 0) {
                    o->held_model->mode_flags |= 0x41;
                    o->held_model->mode_flags &= 0xEFFF;
                    o->held_model->collision = 0;
                    moby_sounds_stop_mp(&o->held_model->bsphere, 1);
                }
                o->collector_uid = r->collector_uid;
                moby_set_state(self, 5, -1);
                return;
            }
        }
        break;
    case 5:
        self->state_time += 1;
        if (self->state_time >= 0x5B) {
            struct MpHero *r = guber_find_player(o->collector_uid);
            if (r != 0 && r->is_local != 0 && pickup_give_to_player_us(self, r) != 0) {
                self->collision = 0;
                self->mode_flags = (self->mode_flags | 0x41) & 0xEFFF;
                moby_sounds_stop_mp(self, 1);
                moby_remove_attached(self);
                o->taken_frame = net_time_us[0];
                moby_set_state(self, 6, -1);
            } else {
                moby_set_state(self, 4, -1);
            }
        }
        break;
    case 6:
    default:
        break;
    }
}
/* localdecomp:end func_L40_00422C58 */
