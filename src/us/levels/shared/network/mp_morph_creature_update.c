#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/network_types.h"

/* localdecomp:start func_L39_0051CB88 */
#include "vu0.h"


typedef struct MorphCreatureAttacker MorphCreatureAttacker;


typedef struct {
    u32 unk_00;
} I_0051CEF8;

typedef struct {
    u8 pad0[0x2D8];
    I_0051CEF8 *unk_2D8;
    u8 pad2DC[0x34];
    f32 unk_310;
} MorphCreatureVehicleGuber;


extern struct MpHero *mp_player_objects_us[8] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024CF20, 32");
extern u8 mp_game_cameras_us[];
extern struct Moby *coll_hit_moby_mp_us __attribute__((section(".data")));
extern f32 morph_creature_move_speed_us;
__asm__(".extern D_L39_0024A970, 4");
extern f32 morph_creature_accel_us;
__asm__(".extern D_L39_0024A974, 4");
extern f32 D_L39_0024A978_0051CB88;
__asm__(".extern D_L39_0024A978_0051CB88, 4");
extern f32 D_L39_0024A97C_0051CB88;
__asm__(".extern D_L39_0024A97C_0051CB88, 4");
extern f32 D_L39_0024A980_0051CB88;
__asm__(".extern D_L39_0024A980_0051CB88, 4");
extern f32 D_L39_0024A984_0051CB88;
__asm__(".extern D_L39_0024A984_0051CB88, 4");
extern f32 D_L39_0024A988_0051CB88;
__asm__(".extern D_L39_0024A988_0051CB88, 4");

extern void mp_morph_creature_remove_us(void *, s32, s32);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern MorphCreatureAttacker *moby_owner_guber(void *);
extern void blob_shadow_add(void *, f32);
extern s32 timer_tick_us(void *);
extern void hero_morph_end_send_mp(void *, s32, s32, s32);
extern void matrix_from_angles_us(void *, void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 rand_int_mp_us(s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 hero_pad_button_for_mp_us(s32, s32);
extern f32 rand_range_mp_us(f32, f32);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern MorphCreatureVehicleGuber *moby_get_guber(void *);
extern void mp_hero_clear_move_speeds(void *);
extern s32 rand_below_mp_us(s32);
extern void hero_stick_move_mp(void *, s32, f32);
extern void hero_turn_towards_mp_us(void *, s32, f32, f32, f32);
extern void hero_approach_speed_mp(void *, f32, f32);
extern void hero_set_velocity_mp(void *, f32);
extern s32 moby_move_collide_mp_us(void *, void *, void *, f32, f32, f32, f32);
extern f32 raycast_down_height_us(void *, s32, void *, f32);
extern void vec_scale_us(void *, void *, f32);
extern s32 moby_state_entered(void *);
extern void hero_l39_ground_probe_mp(void *);
extern void hero_camera_publish_mp(void *);

/* Update of the moby that stands in for a morphed multiplayer player (probably the Morph-O-Ray
   creature). Ends the morph on damage, timeout or a fast class 0x107C/0x107E moby; otherwise runs
   its idle, button-action, airborne and falling states, moving it with the player's stick, and
   copies its position and rotation to the player. */
void mp_morph_creature_update_us(struct Moby *a0) {
    MpMorphCreatureUpdateMorphCreatureVars *pv = *(MpMorphCreatureUpdateMorphCreatureVars **)&a0->pvar;
    struct MpHero *pl = mp_player_objects_us[pv->mp_player_object_index];
    MorphCreatureAttacker *o;
    struct MobyHit *h;
    MorphCreatureVehicleGuber *r;
    struct Moby *t;
    s32 bits;
    s32 m;
    u8 is_local;
    s32 res;
    f32 rnd;
    MorphCreatureMove q;
    vu0_v4 d;

    if (pv->unk_84 > 0 || pl == 0 || pl->unk_2458 == 0) {
        mp_morph_creature_remove_us(a0, pv->unk_84 == 2, pv->unk_84 == 3);
        return;
    }
    if (pl->is_local != 0) {
        h = damage_queue_get(a0, 0xB030001, 0);
        if (h != 0) {
            if (h->attacker != 0) {
                o = moby_owner_guber(h->attacker);
            } else {
                o = 0;
            }
            if (o == 0 || o->vt->unk_1C(o, pl->team) == 0
                || (h->attacker != 0 && h->attacker->oclass == 0x18AB)) {
                *(u32 *)&pl->killer_uid = o != 0 ? o->unk_00 : 0xFFFFFFFF;
                pl->unk_24D0 = -1;
                hero_morph_end_send_mp(pl, 0, 0, 0);
                return;
            }
        }
    }
    a0->hit = 0xFF;
    blob_shadow_add(a0, 0.5f);
    timer_tick_us(&pv->timer);
    if (pv->timer == 0 && pl != 0 && pl->is_local != 0) {
        hero_morph_end_send_mp(pl, 1, 0, 0);
        return;
    }
    is_local = pl->is_local;
    if (is_local != 0) {
        vu0_v4 *pos = &a0->position;
        pl->position = *pos;
        pl->rotation = a0->rotation;
        pl->can_look = 2;
        matrix_from_angles_us((&pl->matrix_x), &pl->rotation);
        if (a0->in_view != 0 && vec_distance_squared(mp_game_cameras_us, pos) < 144.0f) {
            moby_ground_probe(a0);
            a0->shadow_range = 11;
        }
    } else {
        if (a0->in_view != 0 && vec_distance_squared(mp_game_cameras_us, &a0->position) < 144.0f) {
            moby_ground_probe(a0);
            a0->shadow_range = 11;
        }
    }

    switch (a0->state) {
    case 0:
        moby_set_state(a0, 1, -1);
        break;
    case 1:
        a0->anim_speed = 1.0f;
        if (((MorphCreaturePad *)pl->pad)->hands_off_stick == 0) {
            moby_set_state(a0, 4, -1);
            pv->timer2 = rand_int_mp_us(400, 600);
            if (a0->cur_seq != 2) {
                moby_anim_blend_us(a0, 2, 0, 4);
            }
            a0->anim_speed = D_L39_0024A978_0051CB88;
        } else {
            m = hero_pad_button_for_mp_us(0x40, 0);
            bits = ((MorphCreaturePad *)pl->pad)->pressed;
            if (bits & m) {
                moby_set_state(a0, 6, -1);
                pv->timer2 = rand_int_mp_us(180, 360);
                if (a0->cur_seq != 5) {
                    moby_anim_blend_us(a0, 5, 0, 4);
                }
            } else if (bits & 0x80) {
                moby_set_state(a0, 5, -1);
                pv->timer2 = rand_int_mp_us(180, 360);
                if (a0->cur_seq != 3) {
                    moby_anim_blend_us(a0, 3, 0, 10);
                }
            } else if (bits & 0x20) {
                moby_set_state(a0, 7, -1);
                pv->timer2 = rand_int_mp_us(180, 360);
                if (a0->cur_seq != 4) {
                    moby_anim_blend_us(a0, 4, 0, 10);
                }
            } else if (a0->anim_flags & 2) {
                rnd = rand_range_mp_us(0.0f, 100.0f);
                if (0.0f <= rnd && rnd < 50.0f) {
                    if (a0->cur_seq != 0) {
                        moby_anim_blend_us(a0, 0, 0, 10);
                    }
                }
                if (50.0f <= rnd && rnd < 100.0f) {
                    if (a0->cur_seq != 1) {
                        moby_anim_blend_us(a0, 1, 0, 10);
                    }
                }
            }
        }
        q.a = a0->position;
        q.a.z += 0.5f;
        if (coll_sphere_push(&q.a, 4, a0, D_L39_0024A984_0051CB88) == 0) {
            break;
        }
        t = coll_hit_moby_mp_us;
        if (t == 0) {
            break;
        }
        if (t->oclass != 0x107C && t->oclass != 0x107E) {
            break;
        }
        r = moby_get_guber(t);
        if (fabs_asm(r->unk_310) > 0.05000000447034836f) {
            *(u32 *)&pl->killer_uid = r->unk_2D8 != 0 ? r->unk_2D8->unk_00 : 0xFFFFFFFF;
            pl->unk_24D0 = -1;
            hero_morph_end_send_mp(pl, 0, 1, 0);
        }
        break;
    case 5:
        mp_hero_clear_move_speeds(pl);
        if ((a0->anim_flags & 2) && a0->cur_seq != 3) {
            moby_anim_blend_us(a0, 3, 0, 10);
        }
        if (timer_tick_us(&pv->timer2) != 0) {
            moby_set_state(a0, 1, -1);
            pv->timer2 = rand_int_mp_us(120, 600);
            if (a0->cur_seq != rand_below_mp_us(2)) {
                moby_anim_blend_us(a0, rand_below_mp_us(2), 0, 10);
            }
        }
        break;
    case 6:
        if (a0->anim_flags & 2) {
            moby_set_state(a0, 1, -1);
            pv->timer2 = rand_int_mp_us(120, 600);
            if (a0->cur_seq != rand_below_mp_us(2)) {
                moby_anim_blend_us(a0, rand_below_mp_us(2), 0, 10);
            }
        }
        do {
            goto tail4;
        } while (0);
    case 7:
        mp_hero_clear_move_speeds(pl);
        if (a0->anim_flags & 2) {
            moby_set_state(a0, 1, -1);
            pv->timer2 = rand_int_mp_us(120, 600);
            if (a0->cur_seq != rand_below_mp_us(2)) {
                moby_anim_blend_us(a0, rand_below_mp_us(2), 0, 10);
            }
        }
        break;
    case 4:
        if (((MorphCreaturePad *)pl->pad)->hands_off_stick != 0) {
            moby_set_state(a0, 1, -1);
            pv->timer2 = rand_int_mp_us(400, 600);
        }
        a0->anim_speed = D_L39_0024A978_0051CB88;
        m = hero_pad_button_for_mp_us(0x40, 0);
        bits = ((MorphCreaturePad *)pl->pad)->pressed;
        if (bits & m) {
            moby_set_state(a0, 6, -1);
            pv->timer2 = rand_int_mp_us(180, 360);
            if (a0->cur_seq != 5) {
                moby_anim_blend_us(a0, 5, 0, 10);
            }
        } else if (bits & 0x80) {
            moby_set_state(a0, 5, -1);
            pv->timer2 = rand_int_mp_us(180, 360);
            if (a0->cur_seq != 3) {
                moby_anim_blend_us(a0, 3, 0, 10);
            }
        } else if (bits & 0x20) {
            moby_set_state(a0, 7, -1);
            pv->timer2 = rand_int_mp_us(180, 360);
            if (a0->cur_seq != 4) {
                moby_anim_blend_us(a0, 4, 0, 10);
            }
        }
    tail4:
        hero_stick_move_mp(pl, 0, morph_creature_move_speed_us * NTSC_FRAME_TIME);
        hero_turn_towards_mp_us(pl, 0, 0.1f, 0.25f, DEG_TO_RAD(700.0f) * NTSC_FRAME_TIME);
        a0->rotation.z = pl->rotation.z;
        hero_approach_speed_mp(pl, morph_creature_accel_us * 0.0102777779f, morph_creature_accel_us * 0.008333334f);
        hero_set_velocity_mp(pl, 99999.0f);
        vec_add_ba(&q.a, &a0->position, &pl->velocity);
        q.b = a0->position;
        pv->unk_7C = -0.03333333507f;
        q.a.z += pv->unk_7C;
        res = moby_move_collide_mp_us(a0, &q, pl, D_L39_0024A984_0051CB88, D_L39_0024A988_0051CB88, D_L39_0024A980_0051CB88, -1.0f);
        if (res >= 3) {
            hero_morph_end_send_mp(pl, 0, 1, res == 4);
            return;
        }
        if (pv->unk_7C < 0.0f && (res == 0 || res == 1)) {
            if (D_L39_0024A97C_0051CB88 < a0->position.z - raycast_down_height_us(&a0->position, 0, a0, 0.5f)) {
                pv->unk_7C = 0.0f;
                moby_set_state(a0, 3, -1);
            }
        }
        if (pl->is_local == 0) {
            vec_sub_ba(&d, &pl->received_position, &a0->position);
            vec_scale_us(&d, &d, 0.1f);
            vec_add_ab(&a0->position, &a0->position, &d);
        }
        break;
    case 3:
        if (moby_state_entered(a0) != 0) {
            pv->unk_7C = 0.0f;
        }
        pv->unk_7C -= 0.0027222223579883575f;
        hero_stick_move_mp(pl, 0, morph_creature_move_speed_us * 0.5f * NTSC_FRAME_TIME);
        hero_turn_towards_mp_us(pl, 0, 0.1f, 0.25f, DEG_TO_RAD(700.0f) * NTSC_FRAME_TIME);
        a0->rotation.z = pl->rotation.z;
        hero_approach_speed_mp(pl, morph_creature_accel_us * 0.0102777779f, morph_creature_accel_us * 0.008333334f);
        hero_set_velocity_mp(pl, 99999.0f);
        vec_add_ba(&q.a, &a0->position, &pl->velocity);
        if (0.0f < pl->ground_speed && a0->position.z - raycast_down_height_us(&a0->position, 0, 0, 0.5f) < 0.4f) {
            if (a0->cur_seq != 2) {
                moby_anim_blend_us(a0, 2, 0, 4);
            }
        } else {
            if (a0->cur_seq != 0) {
                moby_anim_blend_us(a0, 0, 0, 4);
            }
        }
        q.a.z += pv->unk_7C;
        res = moby_move_collide_mp_us(a0, &q, pl, D_L39_0024A984_0051CB88, D_L39_0024A988_0051CB88, D_L39_0024A980_0051CB88, -1.0f);
        if (res >= 3) {
            hero_morph_end_send_mp(pl, 0, 1, res == 4);
            return;
        }
        if (res == 2) {
            pv->unk_7C = 0.0f;
            moby_set_state(a0, 0, -1);
        }
        break;
    }

    if (a0->state == 1 || a0->state == 7 || a0->state == 5) {
        if (D_L39_0024A97C_0051CB88 < a0->position.z - raycast_down_height_us(&a0->position, 0, a0, 0.5f)) {
            pv->unk_7C = 0.0f;
            moby_set_state(a0, 3, -1);
        }
    }
    if (pl != 0) {
        pl->position = a0->position;
        pl->rotation = a0->rotation;
        hero_l39_ground_probe_mp(pl);
        hero_camera_publish_mp(pl);
        ((MpMorphCreatureUpdateView *)pl->own_camera)->moby = a0;
        ((MpMorphCreatureUpdateView *)pl->own_camera)->unk_254 = 0;
        ((MpMorphCreatureUpdateView *)pl->own_camera)->unk_27B = 1;
    }
}
/* localdecomp:end func_L39_0051CB88 */
