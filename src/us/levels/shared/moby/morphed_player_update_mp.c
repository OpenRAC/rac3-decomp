#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/moby_types.h"
extern MoveCollideGuber *moby_get_guber(void *);
extern void vec_scale_us(void *, void *, f32);
extern s32 coll_sphere_push(void *, f32, s32, void *);

/* localdecomp:start func_L39_00554BF0 */
#include "vu0.h"


__asm__(".extern D_L39_0024B3A4, 4");
__asm__(".extern D_L39_0024B3A8, 4");
__asm__(".extern D_L39_0024B3AC, 4");
__asm__(".extern D_L39_0024B384, 4");
__asm__(".extern D_L39_0024B388, 4");
__asm__(".extern D_L39_0024B39C, 4");
__asm__(".extern D_L39_0024B3A0, 4");
__asm__(".extern D_L39_0024B37C, 4");
__asm__(".extern D_L39_0024B380, 4");
__asm__(".extern D_L39_0024B394_00554BF0, 4");
__asm__(".extern D_L39_0024B398, 4");
__asm__(".extern D_L39_0024B378, 4");
__asm__(".extern D_L39_0024B38C_00554BF0, 4");
__asm__(".extern D_L39_0024B390_00554BF0, 4");
__asm__(".extern D_L39_0024CF20, 32");
extern struct MpHero *mp_player_objects_us[1];
extern u8 mp_game_cameras_us[];
extern struct Moby *coll_hit_moby_mp_us[];
extern f32 morphed_player_height_us;
extern f32 morphed_player_radius_us;
extern f32 morphed_player_step_height_us;
extern f32 morphed_player_fall_height_us;
extern f32 morphed_player_jump_max_height_us;
extern f32 morphed_player_walk_anim_speed_us;
extern f32 morphed_player_jump_anim_speed_us;
extern f32 morphed_player_jump_speed_us;
extern f32 morphed_player_jump_gravity_us;
extern f32 D_L39_0024B394_00554BF0;
extern f32 morphed_player_accel_us;
extern s32 morphed_player_jump_frames_us;
extern s32 D_L39_0024B38C_00554BF0;
extern s32 D_L39_0024B390_00554BF0;

extern void morphed_player_end_mp_us(void *, s32, s32);
extern s32 moby_move_collide_mp_us(struct Moby *, vu0_v4 *, struct MpHero *, f32, f32, f32, f32);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern MorphedPlayerAttackerGuber *moby_owner_guber(void *);
extern void blob_shadow_add(void *, f32);
extern s32 timer_tick_us(void *);
extern void hero_morph_end_send_mp(void *, s32, s32, s32);
extern void matrix_from_angles_us(void *, void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern f32 raycast_down_height_us(void *, s32, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 rand_int_mp_us(s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 hero_pad_button_for_mp_us(s32, s32);
extern f32 rand_range_mp_us(f32, f32);
extern void mp_hero_clear_move_speeds(void *);
extern void hero_stick_move_mp(void *, s32, f32);
extern void hero_turn_towards_mp_us(void *, s32, f32, f32, f32);
extern void hero_approach_speed_mp(void *, f32, f32);
extern void hero_set_velocity_mp(void *, f32);
extern s32 moby_state_entered(void *);
extern f32 angle_between_us(f32, f32);
extern void StepAngleTowardTarget(void *, s32, f32, f32);
extern void hero_l39_ground_probe_mp(void *);
extern void hero_camera_publish_mp(void *);

/* Update of the animal a player is turned into, probably by the Morph-o-Ray: the hero's pad
   drives walking, jumping and falling, the camera and hero follow the moby, and it ends the
   change when its time is up or the player dies or is hit. */
void morphed_player_update_mp_us(struct Moby *o) {
    MorphedPlayerUpdateMorphedPlayerVars *a = o->pvar;
    struct MpHero *w = mp_player_objects_us[a->mp_player_object_index];
    vu0_v4 v0;
    vu0_v4 v1;
    f32 d;
    s32 r;
    u8 t2;

    if (a->unk_84 > 0 || w == 0 || w->unk_2458 == 0) {
        morphed_player_end_mp_us(o, a->unk_84 == 2, a->unk_84 == 3);
        return;
    }
    if (w->is_local != 0) {
        struct MobyHit *s18 = damage_queue_get(o, 0x0B030001, 0);
        if (s18 != 0) {
            MorphedPlayerAttackerGuber *s17 = (s18->attacker != 0) ? moby_owner_guber(s18->attacker) : 0;
            if (s17 == 0 || s17->vt14->f1C(s17, w->team) == 0 || (s18->attacker != 0 && s18->attacker->oclass == 0x18AB)) {
                *(u32 *)&w->killer_uid = (s17 != 0) ? s17->unk_00 : 0xFFFFFFFF;
                w->unk_24D0 = -1;
                hero_morph_end_send_mp(w, 0, 1, 0);
                return;
            }
        }
    }
    o->hit = 0xFF;
    blob_shadow_add(o, 0.5f);
    timer_tick_us(&a->timer);
    if (a->timer == 0) {
        if (w != 0 && w->is_local != 0) {
            hero_morph_end_send_mp(w, 1, 1, 0);
            return;
        }
    }
    t2 = w->is_local;
    if (t2 != 0) {
        vu0_v4 *p = &o->position;
        w->position = *p;
        w->rotation = o->rotation;
        w->can_look = 2;
        matrix_from_angles_us((&w->matrix_x), &w->rotation);
        if (o->in_view != 0) {
            d = vec_distance_squared(mp_game_cameras_us, p);
            if (d < 144.0f) {
                moby_ground_probe(o);
                o->shadow_range = 0xB;
            }
        }
    } else {
        if (o->in_view != 0) {
            d = vec_distance_squared(mp_game_cameras_us, &o->position);
            if (d < 144.0f) {
                moby_ground_probe(o);
                o->shadow_range = 0xB;
            }
        }
    }
    switch (o->state) {
    case 0:
        d = o->position.z - raycast_down_height_us(&o->position, 0, o, 0.5f);
        if (morphed_player_fall_height_us < d) {
            a->unk_7C = 0.0f;
            moby_set_state(o, 4, -1);
            if (d > 0.5f) {
                if (o->cur_seq != 6) {
                    moby_anim_blend_us(o, 6, 0, 10);
                }
            }
        } else {
            moby_set_state(o, 1, -1);
        }
        break;
    case 1:
        o->anim_speed = 1.0f;
        if (((MorphedPlayerPad *)w->pad)->hands_off_stick == 0) {
            moby_set_state(o, 2, -1);
            a->unk_90 = rand_int_mp_us(400, 600);
            if (o->cur_seq != 3) {
                moby_anim_blend_us(o, 3, 0, 4);
            }
            o->anim_speed = morphed_player_walk_anim_speed_us;
        } else {
            r = hero_pad_button_for_mp_us(0x40, 0);
            if (((MorphedPlayerPad *)w->pad)->pressed & r) {
                moby_set_state(o, 3, -1);
                a->unk_A4 = o->position.z + morphed_player_jump_max_height_us;
                a->unk_7C = morphed_player_jump_speed_us * NTSC_FRAME_TIME;
                a->timer2 = D_L39_0024B38C_00554BF0;
                if (o->cur_seq != 6) {
                    moby_anim_blend_us(o, 6, 0, 10);
                }
                o->anim_speed = morphed_player_jump_anim_speed_us;
            } else if (((MorphedPlayerPad *)w->pad)->pressed & 0xA0) {
                moby_set_state(o, 5, -1);
                a->unk_90 = rand_int_mp_us(180, 360);
                if (o->cur_seq != 5) {
                    moby_anim_blend_us(o, 5, 0, 6);
                }
            } else if (o->anim_flags & 2) {
                f32 f20 = 0.0f;
                f32 f21 = rand_range_mp_us(f20, 150.0f);
                if (f20 <= f21 && f21 < 50.0f) {
                    if (o->cur_seq != 0) {
                        moby_anim_blend_us(o, 0, 0, 10);
                    }
                }
                if (50.0f <= f21 && f21 < 100.0f) {
                    if (o->cur_seq != 1) {
                        moby_anim_blend_us(o, 1, 0, 10);
                    }
                }
                if (150.0f <= f21 && f21 < 150.0f) {
                    if (o->cur_seq != 2) {
                        moby_anim_blend_us(o, 2, 0, 10);
                    }
                }
            }
        }
        v0 = o->position;
        v0.z += 0.5f;
        if (coll_sphere_push(&v0, morphed_player_radius_us, 4, o) != 0) {
            struct Moby *x = coll_hit_moby_mp_us[0];
            if (x != 0) {
                s16 id = x->oclass;
                if (id == 0x107C || id == 0x107E) {
                    MorphedPlayerUpdateView *e = (MorphedPlayerUpdateView *)moby_get_guber(x);
                    if (fabs_asm(e->unk_310) > 0.05000000447034836f) {
                        s32 *p = e->unk_2D8;
                        *(u32 *)&w->killer_uid = (p != 0) ? *p : -1;
                        w->unk_24D0 = -1;
                        hero_morph_end_send_mp(w, 0, 1, 0);
                    }
                }
            }
        }
        break;
    case 5:
        mp_hero_clear_move_speeds(w);
        if (o->anim_flags & 2) {
            moby_set_state(o, 1, -1);
            if (o->cur_seq != 0) {
                moby_anim_blend_us(o, 0, 0, 4);
            }
        }
        break;
    case 3:
        timer_tick_us(&a->timer2);
        if (a->timer2 <= 0) {
            if (((MorphedPlayerPad *)w->pad)->pressed & 0x40) {
                a->timer2 = D_L39_0024B38C_00554BF0;
                o->anim_speed = morphed_player_jump_anim_speed_us;
                a->unk_7C += morphed_player_jump_speed_us * NTSC_FRAME_TIME;
            }
        }
        if (D_L39_0024B390_00554BF0 < o->state_time) {
            a->unk_7C -= morphed_player_jump_gravity_us * 0.00027777778450399637f;
        }
        if (a->unk_7C < -0.11666667461395264f) {
            a->unk_7C = -0.11666667461395264f;
        }
        if (morphed_player_jump_frames_us < o->state_time) {
            moby_set_state(o, 4, -1);
            if (o->cur_seq != 6) {
                moby_anim_blend_us(o, 6, 0, 10);
            }
        }
        hero_stick_move_mp(w, 0, D_L39_0024B394_00554BF0 * NTSC_FRAME_TIME);
        hero_turn_towards_mp_us(w, 0, 0.05000000074505806f, 0.25f, DEG_TO_RAD(400.0f) * NTSC_FRAME_TIME);
        o->rotation.z = w->rotation.z;
        hero_approach_speed_mp(w, morphed_player_accel_us * 0.010277777910232544f, morphed_player_accel_us * 0.008333333767950535f);
        hero_set_velocity_mp(w, 99999.0f);
        vec_add_ba(&v0, &o->position, &w->velocity);
        v0.z += a->unk_7C;
        if (a->unk_A4 < v0.z) {
            v0.z = a->unk_A4;
            if (0.0f < a->unk_7C) {
                a->unk_7C = 0.0f;
            }
        }
        r = moby_move_collide_mp_us(o, &v0, w, morphed_player_radius_us, morphed_player_step_height_us, morphed_player_height_us, a->unk_A4);
        if (r < 3) {
            if (r == 2) {
                if (o->state_time >= 11) {
                    moby_set_state(o, 1, -1);
                    if (o->cur_seq != 0) {
                        moby_anim_blend_us(o, 0, 0, 10);
                    }
                }
            }
        } else {
            hero_morph_end_send_mp(w, 0, 1, r == 4);
            return;
        }
        break;
    case 2:
        if (moby_state_entered(o) != 0) {
            a->unk_A8 = rand_int_mp_us(40, 200);
        }
        a->unk_A8 = a->unk_A8 - 1;
        if (o->anim_flags & 2) {
            if (a->unk_A8 <= 0) {
                if (o->cur_seq == 4) {
                    moby_anim_blend_us(o, 3, 0, 5);
                } else {
                    moby_anim_blend_us(o, 4, 0, 5);
                }
                a->unk_A8 = rand_int_mp_us(40, 200);
            }
        }
        o->anim_speed = morphed_player_walk_anim_speed_us;
        if (((MorphedPlayerPad *)w->pad)->hands_off_stick != 0) {
            moby_set_state(o, 1, -1);
            a->unk_90 = rand_int_mp_us(400, 600);
        }
        a->unk_7C = -0.03333333507180214f;
        r = hero_pad_button_for_mp_us(0x40, 0);
        if (((MorphedPlayerPad *)w->pad)->pressed & r) {
            moby_set_state(o, 3, -1);
            a->unk_A4 = o->position.z + morphed_player_jump_max_height_us;
            a->unk_7C = morphed_player_jump_speed_us * NTSC_FRAME_TIME;
            a->timer2 = D_L39_0024B38C_00554BF0;
            if (o->cur_seq != 6) {
                moby_anim_blend_us(o, 6, 0, 10);
            }
            o->anim_speed = morphed_player_jump_anim_speed_us;
        } else if (((MorphedPlayerPad *)w->pad)->pressed & 0xA0) {
            moby_set_state(o, 5, -1);
            if (o->cur_seq != 5) {
                moby_anim_blend_us(o, 5, 0, 6);
            }
        }
        hero_stick_move_mp(w, 0, D_L39_0024B394_00554BF0 * NTSC_FRAME_TIME);
        hero_turn_towards_mp_us(w, 0, 0.05000000074505806f, 0.25f, DEG_TO_RAD(400.0f) * NTSC_FRAME_TIME);
        o->rotation.z = w->rotation.z;
        hero_approach_speed_mp(w, morphed_player_accel_us * 0.010277777910232544f, morphed_player_accel_us * 0.008333333767950535f);
        hero_set_velocity_mp(w, 99999.0f);
        vec_add_ba(&v0, &o->position, &w->velocity);
        v0.z += a->unk_7C;
        v1 = o->position;
        r = moby_move_collide_mp_us(o, &v0, w, morphed_player_radius_us, morphed_player_step_height_us, morphed_player_height_us, -1.0f);
        if (r >= 3) {
            hero_morph_end_send_mp(w, 0, 1, r == 4);
            return;
        }
        if (a->unk_7C < 0.0f) {
            if (r == 0 || r == 1) {
                d = o->position.z - raycast_down_height_us(&o->position, 0, o, 0.5f);
                if (morphed_player_fall_height_us < d) {
                    a->unk_7C = 0.0f;
                    moby_set_state(o, 4, -1);
                    if (d > 0.5f) {
                        if (o->cur_seq != 6) {
                            moby_anim_blend_us(o, 6, 0, 10);
                        }
                    }
                }
            }
        }
        break;
    case 4:
        a->unk_7C -= 0.0027222223579883575f;
        if (a->unk_7C < 1.0f) {
            if (o->cur_seq != 6) {
                moby_anim_blend_us(o, 6, 0, 10);
            }
        }
        hero_stick_move_mp(w, 0, D_L39_0024B394_00554BF0 * NTSC_FRAME_TIME);
        hero_turn_towards_mp_us(w, 0, 0.05000000074505806f, 0.25f, DEG_TO_RAD(400.0f) * NTSC_FRAME_TIME);
        o->rotation.z = w->rotation.z;
        hero_approach_speed_mp(w, morphed_player_accel_us * 0.010277777910232544f, morphed_player_accel_us * 0.008333333767950535f);
        hero_set_velocity_mp(w, 99999.0f);
        vec_add_ba(&v0, &o->position, &w->velocity);
        v0.z += a->unk_7C;
        r = moby_move_collide_mp_us(o, &v0, w, morphed_player_radius_us, morphed_player_step_height_us, morphed_player_height_us, -1.0f);
        if (r >= 3) {
            hero_morph_end_send_mp(w, 0, 1, r == 4);
            return;
        }
        if (r == 2) {
            a->unk_7C = 0.0f;
            moby_set_state(o, 0, -1);
        }
        break;
    }
    if (o->state == 1) {
        d = o->position.z - raycast_down_height_us(&o->position, 0, o, 0.5f);
        if (morphed_player_fall_height_us < d) {
            a->unk_7C = 0.0f;
            moby_set_state(o, 4, -1);
            if (d > 0.5f) {
                if (o->cur_seq != 6) {
                    moby_anim_blend_us(o, 6, 0, 10);
                }
            }
        }
    }
    if (w->is_local == 0) {
        vec_sub_ba(&v1, &w->received_position, &o->position);
        vec_scale_us(&v1, &v1, 0.125f);
        vec_add_ab(&o->position, &o->position, &v1);
        d = angle_between_us(o->rotation.z, w->received_rotation.z);
        {
            f32 k = 15.0f;
            if (d > DEG_TO_RAD(45.0f)) {
                k = 120.0f;
            }
            StepAngleTowardTarget(&o->rotation.z, 0, w->received_rotation.z, k * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
        }
    }
    o->state_time = o->state_time + 1;
    if (w != 0) {
        w->position = o->position;
        w->rotation = o->rotation;
        hero_l39_ground_probe_mp(w);
        hero_camera_publish_mp(w);
        ((S2530 *)w->own_camera)->moby = o;
        ((S2530 *)w->own_camera)->unk_254 = 0;
        ((S2530 *)w->own_camera)->unk_27B = 1;
    }
}
/* localdecomp:end func_L39_00554BF0 */
