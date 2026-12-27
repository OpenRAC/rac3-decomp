#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"
#include "pvars/shared_moby.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/shared_moby_records.h"
#include "structs/globals_gameplay.h"
#include "structs/moby_types.h"
#include "structs/enemy.h"

/* localdecomp:start func_L39_00554E60 */
#include "vu0.h"
#include "structs/guber.h"


extern struct CollResult coll_result;
extern struct Moby *coll_query_moby_list[];
extern f32 level_death_height;

extern s32 ball_damage(void *, s32, f32, void *, s32);
extern MoveCollideGuber *moby_get_guber(void *);
extern f32 coll_sphere_cast(void *, void *, f32, s32, void *);
extern s32 collision_hit_material(void);
extern f32 vec3_dot(void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_sphere_push(void *, f32, s32, void *);
extern s32 func_L01_003FDCA0(void *, f32, s32);

/* Returns the moby's guber, or 0 when it has none or any of the flag bits 0x0F000000 is set. */
static __inline__ MoveCollideGuber *alive_00554E60(struct Moby *moby) {
    MoveCollideGuber *guber = moby_get_guber(moby);
    if (guber == 0) {
        return 0;
    }
    if (guber->flags & 0x0F000000) {
        return 0;
    }
    return guber;
}

/* Moves a moby towards a target point as a sphere of the given radius, sliding along what it
   hits, raised by height (plus step) and capped at a ceiling unless that is -1. Returns 0 for
   nothing hit, 1 for a wall or steep surface, 2 for ground, 3 for a deadly surface or a moving
   vehicle (class 0x107C or 0x107E), 4 for below the level's death height. */
s32 moby_move_collide_mp(struct Moby *moby, vu0_v4 *target, struct MpHero *player, f32 radius, f32 step, f32 height, f32 ceil) {
    vu0_v4 goal;
    vu0_v4 *goal_ptr;
    vu0_v4 move;
    vu0_v4 slide;
    vu0_v4 normal;
    vu0_v4 push;
    vu0_v4 start_pos;
    struct Moby *touched[4];
    vu0_v4 next;
    s32 retried;
    s32 touched_count;
    s32 cnt;
    u32 result;
    s32 hit_count;
    s32 i;
    s32 j;
    s32 k;
    s32 hit;
    f32 t;
    f32 max_z;
    f32 into_surface;
    MoveCollideGuber *guber;
    struct Moby *hit_moby;

    result = 0;
    goal_ptr = &goal;
    *(vu0_q *)goal_ptr = *(vu0_q *)target;
    start_pos = moby->position;
    /* Live mobys nearby have their collision switched off while this one moves; it is restored
       at the end. */
    hit_count = ball_damage(&moby->position, 0, 1.5f, moby, 0);
    retried = 0;
    touched_count = 0;
    for (cnt = 0, i = 0; i < hit_count; i++) {
        if (alive_00554E60(coll_query_moby_list[i]) != 0) {
            touched_count++;
            coll_query_moby_list[i]->collision = 0;
            touched[cnt++] = coll_query_moby_list[i];
        }
    }
    moby->position.z += height + step;
    goal_ptr->z += height + step;
    vec_sub_ab(&move, goal_ptr, &moby->position);
    t = coll_sphere_cast(&moby->position, goal_ptr, radius, 0x84, moby);
retry:
        k = collision_hit_material();
        if (k == 13 || k == 11 || k == 3) {
            result = 3;
        }
        if (k == 12) {
            moby->position = start_pos;
            return 1;
        }
        if (0.0f < t && t < 1.0f) {
            hit_moby = coll_result.moby;
            if (hit_moby != 0 && (hit_moby->oclass == 0x107C || hit_moby->oclass == 0x107E)) {
                guber = moby_get_guber(hit_moby);
                if (fabs_asm(guber->unk_310) > 0.040000003f) {
                    if (player != 0) {
                        *(u32 *)&player->killer_uid = guber->unk_2D8 != 0 ? *guber->unk_2D8 : 0xFFFFFFFF;
                        player->unk_24D0 = -1;
                    }
                    result = 3;
                }
            }
            *(vu0_q *)&normal = *(vu0_q *)&coll_result.normal;
            k = collision_hit_material();
            if (k == 13 || k == 11 || k == 3) {
                result = 3;
            }
            if (result != 3) {
                if (coll_result.normal.z > 0.7f && k != 12) {
                    result = 2;
                } else if (result != 2) {
                    result = 1;
                }
            }
            into_surface = vec3_dot(&move, &normal);
            vec_scale(&push, &normal, into_surface * -1.01f);
            vec_scale(&slide, &move, t);
            vec_add_ba(&move, &move, &push);
            vec_scale(&push, &normal, 0.007f);
            vec_add_ba(&slide, &slide, &push);
            vec_add_ab(&moby->position, &moby->position, &slide);
            if (retried == 0) {
                vec_scale(&move, &move, 1.0f - t);
                vec_add_ba(&next, &moby->position, &move);
                t = coll_sphere_cast(&moby->position, &next, radius, 0x84, moby);
                if (t < 1.0f) {
                    if (0.0f <= t) {
                        retried = 1;
                        goto retry;
                    }
                } else {
                    vec_add_ab(&moby->position, &moby->position, &move);
                }
            }
        } else if (t == 0.0f) {
            if (coll_sphere_push(goal_ptr, radius, 4, moby) == 0 && func_L01_003FDCA0(goal_ptr, radius, 0) == 0) {
                moby->position = *goal_ptr;
            } else {
                hit_moby = coll_result.moby;
                if (hit_moby != 0 && (hit_moby->oclass == 0x107C || hit_moby->oclass == 0x107E)) {
                    if (fabs_asm(moby_get_guber(hit_moby)->unk_310) > 0.040000003f) {
                        result = 3;
                    }
                }
            }
        } else {
            vec_add_ab(&moby->position, &moby->position, &move);
            {
                hit_moby = coll_result.moby;
                if (hit_moby != 0 && (hit_moby->oclass == 0x107C || hit_moby->oclass == 0x107E)) {
                    if (fabs_asm(moby_get_guber(hit_moby)->unk_310) > 0.040000003f) {
                        result = 3;
                    }
                }
            }
        }
    if (result < 2) {
        moby->position.z -= step;
    }
    if (ceil != -1.0f) {
        max_z = ceil + height;
        if (max_z < moby->position.z) {
            moby->position.z = max_z;
        }
    }
    for (j = 0; j < 3; j++) {
        hit = 0;
        if (result != 2) {
            if (coll_sphere_push(&moby->position, radius, 0, moby) != 0) {
                hit = 1;
                k = collision_hit_material();
                hit_moby = coll_result.moby;
                if (hit_moby != 0 && (hit_moby->oclass == 0x107C || hit_moby->oclass == 0x107E)) {
                    if (fabs_asm(moby_get_guber(hit_moby)->unk_310) > 0.040000003f) {
                        result = 3;
                    }
                }
                vec_set_length(&normal, &coll_result.normal, 1.0f);
                if (k == 13 || k == 11 || k == 3) {
                    result = 3;
                } else if (result != 3 && normal.z > 0.7f && k != 12) {
                    result = 2;
                } else if (result == 0) {
                    result = 1;
                }
                *(vu0_q *)&moby->position = *(vu0_q *)&coll_result.corrected;
            }
        }
        if (func_L01_003FDCA0(&moby->position, radius, 0) != 0) {
            *(vu0_q *)&moby->position = *(vu0_q *)&coll_result.corrected;
            hit = 1;
        }
        if (hit == 0) {
            break;
        }
    }
    moby->position.z -= height;
    if (moby->position.z <= level_death_height) {
        result = 4;
    }
    for (i = 0; i < touched_count; i++) {
        touched[i]->collision = ((MoveCollideMobyClass *)touched[i]->pclass)->collision;
    }
    return result;
}
/* localdecomp:end func_L39_00554E60 */

/* localdecomp:start func_L39_00555548 */
#include "vu0.h"
#include "structs/guber.h"


__asm__(".extern D_L39_0024B294, 4");
__asm__(".extern D_L39_0024B298, 4");
__asm__(".extern D_L39_0024B29C, 4");
__asm__(".extern D_L39_0024B274, 4");
__asm__(".extern D_L39_0024B278, 4");
__asm__(".extern D_L39_0024B28C, 4");
__asm__(".extern D_L39_0024B290, 4");
__asm__(".extern D_L39_0024B26C, 4");
__asm__(".extern D_L39_0024B270, 4");
__asm__(".extern D_L39_0024B284, 4");
__asm__(".extern D_L39_0024B288, 4");
__asm__(".extern D_L39_0024B268, 4");
__asm__(".extern D_L39_0024B27C, 4");
__asm__(".extern D_L39_0024B280, 4");
__asm__(".extern D_L39_0024CE20, 32");
extern struct MpHero *mp_player_objects[1];
extern u8 mp_game_cameras[];
extern struct Moby *coll_hit_moby[];
extern f32 morphed_player_height;
extern f32 morphed_player_radius;
extern f32 morphed_player_step_height;
extern f32 morphed_player_fall_height;
extern f32 morphed_player_jump_max_height;
extern f32 morphed_player_walk_anim_speed;
extern f32 morphed_player_jump_anim_speed;
extern f32 morphed_player_jump_speed;
extern f32 morphed_player_jump_gravity;
extern f32 morphed_player_move_speed;
extern f32 morphed_player_accel;
extern s32 morphed_player_jump_frames;
extern s32 morphed_player_jump_boost_frames;
extern s32 morphed_player_jump_gravity_delay;

extern void morphed_player_end_mp(void *, s32, s32);
extern s32 moby_move_collide_mp(struct Moby *, vu0_v4 *, struct MpHero *, f32, f32, f32, f32);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern MorphedPlayerAttackerGuber *moby_owner_guber(void *);
extern void blob_shadow_add(void *, f32);
extern s32 timer_tick(void *);
extern void hero_morph_end_send_mp(void *, s32, s32, s32);
extern void matrix_from_angles(void *, void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern f32 raycast_down_height_front(void *, s32, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 rand_int_mp(s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 hero_pad_button_for_mp(s32, s32);
extern f32 rand_range_mp(f32, f32);
extern void mp_hero_clear_move_speeds(void *);
extern void hero_stick_move_mp(void *, s32, f32);
extern void hero_turn_towards_mp(void *, s32, f32, f32, f32);
extern void hero_approach_speed_mp(void *, f32, f32);
extern void hero_set_velocity_mp(void *, f32);
extern s32 moby_state_entered(void *);
extern f32 angle_between(f32, f32);
extern void StepAngleTowardTarget(void *, s32, f32, f32);
extern void hero_l39_ground_probe_mp(void *);
extern void hero_camera_publish_mp(void *);

/* Update of the animal a player is turned into, probably by the Morph-o-Ray: the hero's pad
   drives walking, jumping and falling, the camera and hero follow the moby, and it ends the
   change when its time is up or the player dies or is hit. */
void morphed_player_update_mp(struct Moby *moby) {
    MorphedPlayerUpdateMorphedPlayerVars *pvars = moby->pvar;
    struct MpHero *ratchet = mp_player_objects[pvars->mp_player_object_index];
    vu0_v4 target;
    vu0_v4 offset;
    f32 dist;
    s32 result;
    u8 is_local;

    if (pvars->unk_84 > 0 || ratchet == 0 || ratchet->unk_2458 == 0) {
        morphed_player_end_mp(moby, pvars->unk_84 == 2, pvars->unk_84 == 3);
        return;
    }
    if (ratchet->is_local != 0) {
        struct MobyHit *s18 = damage_queue_get(moby, 0x0B030001, 0);
        if (s18 != 0) {
            MorphedPlayerAttackerGuber *s17 = (s18->attacker != 0) ? moby_owner_guber(s18->attacker) : 0;
            if (s17 == 0 || s17->vt14->f1C(s17, ratchet->team) == 0 || (s18->attacker != 0 && s18->attacker->oclass == 0x18AB)) {
                *(u32 *)&ratchet->killer_uid = (s17 != 0) ? s17->unk_00 : 0xFFFFFFFF;
                ratchet->unk_24D0 = -1;
                hero_morph_end_send_mp(ratchet, 0, 1, 0);
                return;
            }
        }
    }
    moby->hit = 0xFF;
    blob_shadow_add(moby, 0.5f);
    timer_tick(&pvars->unk_80);
    if (pvars->unk_80 == 0) {
        if (ratchet != 0 && ratchet->is_local != 0) {
            hero_morph_end_send_mp(ratchet, 1, 1, 0);
            return;
        }
    }
    is_local = ratchet->is_local;
    if (is_local != 0) {
        vu0_v4 *p = &moby->position;
        ratchet->position = *p;
        ratchet->rotation = moby->rotation;
        ratchet->can_look = 2;
        matrix_from_angles((&ratchet->matrix_x), &ratchet->rotation);
        if (moby->in_view != 0) {
            dist = vec_distance_squared(mp_game_cameras, p);
            if (dist < 144.0f) {
                moby_ground_probe(moby);
                moby->shadow_range = 0xB;
            }
        }
    } else {
        if (moby->in_view != 0) {
            dist = vec_distance_squared(mp_game_cameras, &moby->position);
            if (dist < 144.0f) {
                moby_ground_probe(moby);
                moby->shadow_range = 0xB;
            }
        }
    }
    switch (moby->state) {
    case 0:
        dist = moby->position.z - raycast_down_height_front(&moby->position, 0, moby, 0.5f);
        if (morphed_player_fall_height < dist) {
            pvars->unk_7C = 0.0f;
            moby_set_state(moby, 4, -1);
            if (dist > 0.5f) {
                if (moby->cur_seq != 6) {
                    moby_anim_blend(moby, 6, 0, 8);
                }
            }
        } else {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        moby->anim_speed = 1.0f;
        if (((MorphedPlayerPad *)ratchet->pad)->hands_off_stick == 0) {
            moby_set_state(moby, 2, -1);
            pvars->unk_90 = (rand_int_mp(400, 600) * 5 + 2) / 6;
            if (moby->cur_seq != 3) {
                moby_anim_blend(moby, 3, 0, 3);
            }
            moby->anim_speed = morphed_player_walk_anim_speed;
        } else {
            result = hero_pad_button_for_mp(0x40, 0);
            if (((MorphedPlayerPad *)ratchet->pad)->pressed & result) {
                moby_set_state(moby, 3, -1);
                pvars->unk_A4 = moby->position.z + morphed_player_jump_max_height;
                pvars->unk_7C = morphed_player_jump_speed * 0.020000001f;
                pvars->unk_A0 = (morphed_player_jump_boost_frames * 5 + 2) / 6;
                if (moby->cur_seq != 6) {
                    moby_anim_blend(moby, 6, 0, 8);
                }
                moby->anim_speed = morphed_player_jump_anim_speed;
            } else if (((MorphedPlayerPad *)ratchet->pad)->pressed & 0xA0) {
                moby_set_state(moby, 5, -1);
                pvars->unk_90 = (rand_int_mp(180, 360) * 5 + 2) / 6;
                if (moby->cur_seq != 5) {
                    moby_anim_blend(moby, 5, 0, 5);
                }
            } else if (moby->anim_flags & 2) {
                f32 f20 = 0.0f;
                f32 f21 = rand_range_mp(f20, 150.0f);
                if (f20 <= f21 && f21 < 50.0f) {
                    if (moby->cur_seq != 0) {
                        moby_anim_blend(moby, 0, 0, 8);
                    }
                }
                if (50.0f <= f21 && f21 < 100.0f) {
                    if (moby->cur_seq != 1) {
                        moby_anim_blend(moby, 1, 0, 8);
                    }
                }
                if (150.0f <= f21 && f21 < 150.0f) {
                    if (moby->cur_seq != 2) {
                        moby_anim_blend(moby, 2, 0, 8);
                    }
                }
            }
        }
        target = moby->position;
        target.z += 0.5f;
        if (coll_sphere_push(&target, morphed_player_radius, 4, moby) != 0) {
            struct Moby *x = coll_hit_moby[0];
            if (x != 0) {
                s16 id = x->oclass;
                if (id == 0x107C || id == 0x107E) {
                    MorphedPlayerUpdateView *e = (MorphedPlayerUpdateView *)moby_get_guber(x);
                    if (fabs_asm(e->unk_310) > 0.060000002f) {
                        s32 *p = e->unk_2D8;
                        *(u32 *)&ratchet->killer_uid = (p != 0) ? *p : -1;
                        ratchet->unk_24D0 = -1;
                        hero_morph_end_send_mp(ratchet, 0, 1, 0);
                    }
                }
            }
        }
        break;
    case 5:
        mp_hero_clear_move_speeds(ratchet);
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 1, -1);
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 3);
            }
        }
        break;
    case 3:
        timer_tick(&pvars->unk_A0);
        if (pvars->unk_A0 <= 0) {
            if (((MorphedPlayerPad *)ratchet->pad)->pressed & 0x40) {
                pvars->unk_A0 = (morphed_player_jump_boost_frames * 5 + 2) / 6;
                moby->anim_speed = morphed_player_jump_anim_speed;
                pvars->unk_7C += morphed_player_jump_speed * 0.020000001f;
            }
        }
        if ((morphed_player_jump_gravity_delay * 5 + 2) / 6 < moby->state_time) {
            pvars->unk_7C -= morphed_player_jump_gravity * 0.00040000002f;
        }
        if (pvars->unk_7C < -0.14000002f) {
            pvars->unk_7C = -0.14000002f;
        }
        if ((morphed_player_jump_frames * 5 + 2) / 6 < moby->state_time) {
            moby_set_state(moby, 4, -1);
            if (moby->cur_seq != 6) {
                moby_anim_blend(moby, 6, 0, 8);
            }
        }
        hero_stick_move_mp(ratchet, 0, morphed_player_move_speed * 0.020000001f);
        hero_turn_towards_mp(ratchet, 0, 0.072000004f, 0.36f, 0.13962635f);
        moby->rotation.z = ratchet->rotation.z;
        hero_approach_speed_mp(ratchet, morphed_player_accel * 0.014800001f, morphed_player_accel * 0.012f);
        hero_set_velocity_mp(ratchet, 99999.0f);
        vec_add_ba(&target, &moby->position, &ratchet->velocity);
        target.z += pvars->unk_7C;
        if (pvars->unk_A4 < target.z) {
            target.z = pvars->unk_A4;
            if (0.0f < pvars->unk_7C) {
                pvars->unk_7C = 0.0f;
            }
        }
        result = moby_move_collide_mp(moby, &target, (struct MpHero *)ratchet, morphed_player_radius, morphed_player_step_height, morphed_player_height, pvars->unk_A4);
        if (result < 3) {
            if (result == 2) {
                if (moby->state_time >= 9) {
                    moby_set_state(moby, 1, -1);
                    if (moby->cur_seq != 0) {
                        moby_anim_blend(moby, 0, 0, 8);
                    }
                }
            }
        } else {
            hero_morph_end_send_mp(ratchet, 0, 1, result == 4);
            return;
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            pvars->unk_A8 = rand_int_mp(40, 200);
        }
        pvars->unk_A8 = pvars->unk_A8 - 1;
        if (moby->anim_flags & 2) {
            if (pvars->unk_A8 <= 0) {
                if (moby->cur_seq == 4) {
                    moby_anim_blend(moby, 3, 0, 4);
                } else {
                    moby_anim_blend(moby, 4, 0, 4);
                }
                pvars->unk_A8 = rand_int_mp(40, 200);
            }
        }
        moby->anim_speed = morphed_player_walk_anim_speed;
        if (((MorphedPlayerPad *)ratchet->pad)->hands_off_stick != 0) {
            moby_set_state(moby, 1, -1);
            pvars->unk_90 = (rand_int_mp(400, 600) * 5 + 2) / 6;
        }
        pvars->unk_7C = -0.040000003f;
        result = hero_pad_button_for_mp(0x40, 0);
        if (((MorphedPlayerPad *)ratchet->pad)->pressed & result) {
            moby_set_state(moby, 3, -1);
            pvars->unk_A4 = moby->position.z + morphed_player_jump_max_height;
            pvars->unk_7C = morphed_player_jump_speed * 0.020000001f;
            pvars->unk_A0 = (morphed_player_jump_boost_frames * 5 + 2) / 6;
            if (moby->cur_seq != 6) {
                moby_anim_blend(moby, 6, 0, 8);
            }
            moby->anim_speed = morphed_player_jump_anim_speed;
        } else if (((MorphedPlayerPad *)ratchet->pad)->pressed & 0xA0) {
            moby_set_state(moby, 5, -1);
            if (moby->cur_seq != 5) {
                moby_anim_blend(moby, 5, 0, 5);
            }
        }
        hero_stick_move_mp(ratchet, 0, morphed_player_move_speed * 0.020000001f);
        hero_turn_towards_mp(ratchet, 0, 0.072000004f, 0.36f, 0.13962635f);
        moby->rotation.z = ratchet->rotation.z;
        hero_approach_speed_mp(ratchet, morphed_player_accel * 0.014800001f, morphed_player_accel * 0.012f);
        hero_set_velocity_mp(ratchet, 99999.0f);
        vec_add_ba(&target, &moby->position, &ratchet->velocity);
        target.z += pvars->unk_7C;
        offset = moby->position;
        result = moby_move_collide_mp((struct Moby *)moby, (vu0_v4 *)&target, (struct MpHero *)ratchet, morphed_player_radius, morphed_player_step_height, morphed_player_height, -1.0f);
        if (result >= 3) {
            hero_morph_end_send_mp(ratchet, 0, 1, result == 4);
            return;
        }
        if (pvars->unk_7C < 0.0f) {
            if (result == 0 || result == 1) {
                dist = moby->position.z - raycast_down_height_front(&moby->position, 0, moby, 0.5f);
                if (morphed_player_fall_height < dist) {
                    pvars->unk_7C = 0.0f;
                    moby_set_state(moby, 4, -1);
                    if (dist > 0.5f) {
                        if (moby->cur_seq != 6) {
                            moby_anim_blend(moby, 6, 0, 8);
                        }
                    }
                }
            }
        }
        break;
    case 4:
        pvars->unk_7C -= 0.00392f;
        if (pvars->unk_7C < 1.2f) {
            if (moby->cur_seq != 6) {
                moby_anim_blend(moby, 6, 0, 8);
            }
        }
        hero_stick_move_mp(ratchet, 0, morphed_player_move_speed * 0.020000001f);
        hero_turn_towards_mp(ratchet, 0, 0.072000004f, 0.36f, 0.13962635f);
        moby->rotation.z = ratchet->rotation.z;
        hero_approach_speed_mp(ratchet, morphed_player_accel * 0.014800001f, morphed_player_accel * 0.012f);
        hero_set_velocity_mp(ratchet, 99999.0f);
        vec_add_ba(&target, &moby->position, &ratchet->velocity);
        target.z += pvars->unk_7C;
        result = moby_move_collide_mp((struct Moby *)moby, (vu0_v4 *)&target, (struct MpHero *)ratchet, morphed_player_radius, morphed_player_step_height, morphed_player_height, -1.0f);
        if (result >= 3) {
            hero_morph_end_send_mp(ratchet, 0, 1, result == 4);
            return;
        }
        if (result == 2) {
            pvars->unk_7C = 0.0f;
            moby_set_state(moby, 0, -1);
        }
        break;
    }
    if (moby->state == 1) {
        dist = moby->position.z - raycast_down_height_front(&moby->position, 0, moby, 0.5f);
        if (morphed_player_fall_height < dist) {
            pvars->unk_7C = 0.0f;
            moby_set_state(moby, 4, -1);
            if (dist > 0.5f) {
                if (moby->cur_seq != 6) {
                    moby_anim_blend(moby, 6, 0, 8);
                }
            }
        }
    }
    if (ratchet->is_local == 0) {
        vec_sub_ba(&offset, &ratchet->received_position, &moby->position);
        vec_scale(&offset, &offset, 0.125f);
        vec_add_ab(&moby->position, &moby->position, &offset);
        dist = angle_between(moby->rotation.z, ratchet->received_rotation.z);
        {
            f32 k = 15.0f;
            if (dist > 0.7853982f) {
                k = 120.0f;
            }
            StepAngleTowardTarget(&moby->rotation.z, 0, ratchet->received_rotation.z, k * 0.017453292f * 0.020000001f);
        }
    }
    moby->state_time = moby->state_time + 1;
    if (ratchet != 0) {
        ratchet->position = moby->position;
        ratchet->rotation = moby->rotation;
        hero_l39_ground_probe_mp(ratchet);
        hero_camera_publish_mp(ratchet);
        ((S2530 *)ratchet->own_camera)->moby = moby;
        ((S2530 *)ratchet->own_camera)->unk_254 = 0;
        ((S2530 *)ratchet->own_camera)->unk_27B = 1;
    }
}
/* localdecomp:end func_L39_00555548 */

/* localdecomp:start func_L39_00556448 */
#include "vu0.h"
#include "structs/guber.h"

extern s32 net_time[];
extern vu0_v4 coll_hit_point_mp[];
extern u8 *moby_spawn(s32, s32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void morphed_player_list_add(void *);
extern void moby_update_bounds(void *);

/* Spawns the animal (class 0x10AD) that replaces a player, at the body moby's position (nudged
   ahead on some surfaces and dropped onto what is below), lasting until the given network time.
   Adds it to the list of such animals and returns it, or 0. */
u8 *morphed_player_spawn_mp(struct MorphedPlayerSpawnBody *body, struct MpHero *ratchet, s32 end_time) {
    struct Moby *moby;
    struct MorphedPlayerVars *pvars;
    f32 seconds_left;
    vu0_v4 above;

    moby = moby_spawn(0x10AD, 0xC0);
    if (moby != 0) {
        moby->update_dist = 0x7F;
        moby->draw_dist = 0x7F;
        moby->in_view = 1;
        pvars = moby->pvar;
        moby->position = body->position;
        moby->rotation = body->rotation;
        moby->rotation.x = 0.0f;
        moby->rotation.y = 0.0f;
        if (ratchet->magnet_mode != 0) {
            vec_set_length(&moby->position, &ratchet->matrix_z, 1.5f);
            vec_add_ab(&moby->position, &moby->position, &ratchet->position);
        }
        above = moby->position;
        above.z += 1.0f;
        if (coll_line(&above, &moby->position, 2, 0, 0) != 0) {
            vec_set_length(&above, &coll_hit_point_mp[2], 0.005f);
            vec_add_ab(&moby->position, &coll_hit_point_mp[0], &above);
        }
        moby->state = 0;
        pvars->unk_76 = 0;
        pvars->unk_74 = rand_int_mp(100, 250);
        pvars->unk_90 = 500;
        pvars->unk_94 = 25;
        pvars->unk_7C = 0;
        pvars->unk_98 = 0;
        pvars->player_index = ratchet->player_index;
        morphed_player_list_add(moby);
        moby->collision = moby->pclass->collision;
        pvars->unk_88 = 1.0f;
        seconds_left = (f32)(end_time - net_time[0]) / 1000.0f;
        if (seconds_left < 0.0f) {
            seconds_left = 0.017f;
        }
        pvars->unk_80 = (s32)(seconds_left * 50.0f);
        moby_update_bounds(moby);
    }
    return moby;
}
/* localdecomp:end func_L39_00556448 */

/* localdecomp:start func_L39_00556638 */
#include "vu0.h"
#include "structs/guber.h"

extern vu0_q coll_hit_position;
extern u8 hero_value_decode_table[];
extern f32 game_camera[];
extern void hero_clear_weapons_mp(void *);
extern s32 moby_damage_record(u8 *);
extern void hero_place_mp(void *, void *, void *, s32, s32, s32, s32);
extern void hero_die_mp(void *, s32);
extern f32 rand_angle_mp(void);
extern void dir_from_angles(void *, f32, f32, f32);
extern void particle_spawn_growing_mp(void *, void *, s32, s32, s32, f32);
extern f32 fast_atan2(f32, f32);
extern f32 rand_range_signed_mp(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void particle_spawn_fluttering_scrap(void *, void *, s32);
extern void flutter_burst_spawn(void *, s32, s32, s32, s32, f32, f32);
extern void mp_debris_piece_spawn(void *, void *, void *);
extern void morphed_player_list_remove(void *);
extern void moby_remove(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x9C];
    /* 0x9C */ s32 mp_player_object_index;
} MorphedPlayerEndVars;


/* Ends a player's animal form: hands the position back to the hero, restores or ends the hero's
   state according to place_hero, bursts the animal into particles and debris, takes it off the
   list and removes it. The third argument is unused. */
void morphed_player_end_mp(void *moby_arg, s32 place_hero, s32 a2) {
    struct Moby *moby = moby_arg;
    vu0_v4 point;
    vu0_v4 point2;
    struct MpHero *ratchet;
    s32 i;
    s32 j2;

    ratchet = mp_player_objects[((MorphedPlayerEndVars *)moby->pvar)->mp_player_object_index];
    if (ratchet != 0) {
        ratchet->unk_2458 = 0;
        if (ratchet->is_local != 0) {
            point = moby->position;
            point2 = point;
            point2.z += 2.0f;
            point.z -= 0.5f;
            if (coll_sphere_cast(&point2, &point, ratchet->radius, 0x80, moby) < 1.0f) {
                *(vu0_q *)&moby->position = coll_hit_position;
            }
            ratchet->position = moby->position;
            ratchet->rotation = moby->rotation;
        }
        if (place_hero != 0) {
            struct DamageRecord *q;
            hero_clear_weapons_mp(ratchet);
            q = moby_damage_record((u8 *)ratchet->body_moby);
            if (q != 0) {
                q->life_state = 1;
            }
            if (ratchet->is_local != 0) {
                ratchet->can_look = 1;
                hero_place_mp(ratchet, &moby->position, &moby->rotation, 0, 1, 1, 0);
            }
        } else {
            s16 flag;
            if (ratchet->own_camera != 0 && ((u8 *)ratchet->own_camera)[0x27B] != 0) {
                u8 *q;
                long t;
                s32 x;
                flag = 0;
                q = &ratchet->state;
                t = *q;
                x = 0;
                if (t != 0) {
                    u8 *d;
                    s32 m;
                    s32 k;
                    s32 n = *q;
                    s32 j;
                    m = n + 1;
                    k = ((s32)q - n) & 7;
                    d = (u8 *)&point;
                    for (j = 0; j < 40; j += 5) {
                        *d++ = hero_value_decode_table[m + ((k + j) & 7) * 255];
                    }
                    ((u32 *)&point)[0] ^= (u32)q;
                    ((u32 *)&point)[1] ^= ((u32 *)&point)[0];
                    x = ((u32 *)&point)[1];
                }
                if ((x ^ 0x31) == 0) {
                    flag++;
                }
            } else {
                flag = 0;
            }
            if ((u8)flag) {
                hero_die_mp(ratchet, 0);
                (((s32 (*)(void *, s32, s32, s32, s32)) ((struct GuberVtable *) ratchet->vtable)->set_state))(ratchet, 0x76, 0, 1, 0);
                if (ratchet->is_local == 0) {
                    ratchet->can_look = 2;
                }
            }
        }
    }

    for (j2 = 0; j2 < 15; j2++) {
        f32 x, y, z;
        x = rand_range_mp(0.0f, 0.37f);
        y = rand_angle_mp();
        z = rand_angle_mp();
        dir_from_angles(&point2, x, y, z);
        point2.z += rand_range_mp(0.35f, 0.6f);
        vec_add_ba(&point2, &point2, &moby->position);
        x = rand_range_mp(0.0030000002f, 0.024000002f);
        y = rand_angle_mp();
        z = rand_angle_mp();
        dir_from_angles(&point, x, y, z);
        particle_spawn_growing_mp(&point2, &point, 0x4F7F7F7F, 0x202020, rand_int_mp(0x19, 0x2F), 150000.0f);
    }

    for (i = 0; i < 20; i++) {
        f32 r, ang, t, h;
        ang = fast_atan2(game_camera[0x50] - moby->position.x, game_camera[0x51] - moby->position.y);
        rand_range_signed_mp(1.0f, 2.0f);
        point.x = moby->position.x + rand_range_signed_mp(0.0f, 0.15f);
        point.y = moby->position.y + rand_range_signed_mp(0.0f, 0.15f);
        point.z = moby->position.z + rand_range_signed_mp(0.0f, 0.15f);
        r = rand_range_mp(3.0f, 7.0f);
        t = rand_range_signed_mp(0.0f, 2.6179938f);
        r *= 0.020000001f;
        h = angle_add(ang, t);
        point2.x = fast_cos(h) * r;
        point2.y = fast_sin(h) * r;
        point2.z = 0.0f;
        point2.z = rand_range_mp(5.0f, 10.0f) * 0.020000001f;
        particle_spawn_fluttering_scrap(&point, &point2, 0x8E);
    }

    flutter_burst_spawn(moby, 0x4E, 0x4F, 0xA, 1, 1.5f, 1.2f);

    for (i = 0; i < 10; i++) {
        f32 x, y, z, w, v;
        x = rand_range_mp(0.0f, 0.35f);
        y = rand_angle_mp();
        z = rand_angle_mp();
        dir_from_angles(&point2, x, y, z);
        point2.z += 0.25f;
        vec_add_ba(&point2, &point2, &moby->position);
        w = rand_range_mp(0.060000002f, 0.120000005f);
        v = rand_angle_mp();
        dir_from_angles(&point, w, v, 1.2217305f);
        point.z = rand_range_mp(3.0f, 5.0f) * 0.020000001f;
        mp_debris_piece_spawn(moby, &point2, &point);
    }

    morphed_player_list_remove(moby);
    moby_remove(moby);
}
/* localdecomp:end func_L39_00556638 */
