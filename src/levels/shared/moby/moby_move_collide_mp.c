#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"

/* localdecomp:start func_L39_00554E60 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00554E60;
typedef struct { u8 pad0[0x10]; s32 f10; } MoveCollideMobyClass;
typedef struct {
    u8 pad0[0x10];
    V_00554E60 pos;      /* 0x10 */
    u8 pad20[0x4];
    MoveCollideMobyClass *f24;     /* 0x24 */
    u8 pad28[0x70];
    s32 f98;             /* 0x98 */
    u8 pad9c[0xE];
    s16 hAA;             /* 0xAA */
} MoveCollideMoby;
typedef struct {
    s32 flags;
    u8 pad4[0x2D4];
    u32 *f2D8;           /* 0x2D8 */
    u8 pad2dc[0x34];
    f32 f310;            /* 0x310 */
} MoveCollideGuber;
typedef struct {
    u8 pad0[0x18];
    MoveCollideMoby *f18;     /* 0x18 */
    u8 pad1c[0x14];
    V_00554E60 v30;      /* 0x30 */
    V_00554E60 v40;      /* 0x40 */
} MoveCollideCollOutput;
typedef struct {
    u8 pad0[0x24CC];
    u32 f24CC;
    s32 f24D0;
} MoveCollidePlayer;

extern MoveCollideCollOutput coll_result;
extern MoveCollideMoby *coll_query_moby_list[];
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
static __inline__ MoveCollideGuber *alive_00554E60(MoveCollideMoby *moby) {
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
s32 moby_move_collide_mp(MoveCollideMoby *moby, V_00554E60 *target, MoveCollidePlayer *player, f32 radius, f32 step, f32 height, f32 ceil) {
    V_00554E60 goal;
    V_00554E60 *goal_ptr;
    V_00554E60 move;
    V_00554E60 slide;
    V_00554E60 normal;
    V_00554E60 push;
    V_00554E60 start_pos;
    MoveCollideMoby *touched[4];
    V_00554E60 next;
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
    MoveCollideMoby *hit_moby;

    result = 0;
    goal_ptr = &goal;
    *(vu0_q *)goal_ptr = *(vu0_q *)target;
    *(vu0_q *)&start_pos = *(vu0_q *)&moby->pos;
    /* Live mobys nearby have their collision switched off while this one moves; it is restored
       at the end. */
    hit_count = ball_damage(&moby->pos, 0, 1.5f, moby, 0);
    retried = 0;
    touched_count = 0;
    for (cnt = 0, i = 0; i < hit_count; i++) {
        if (alive_00554E60(coll_query_moby_list[i]) != 0) {
            touched_count++;
            coll_query_moby_list[i]->f98 = 0;
            touched[cnt++] = coll_query_moby_list[i];
        }
    }
    moby->pos.z += height + step;
    goal_ptr->z += height + step;
    vec_sub_ab(&move, goal_ptr, &moby->pos);
    t = coll_sphere_cast(&moby->pos, goal_ptr, radius, 0x84, moby);
retry:
        k = collision_hit_material();
        if (k == 13 || k == 11 || k == 3) {
            result = 3;
        }
        if (k == 12) {
            *(vu0_q *)&moby->pos = *(vu0_q *)&start_pos;
            return 1;
        }
        if (0.0f < t && t < 1.0f) {
            hit_moby = coll_result.f18;
            if (hit_moby != 0 && (hit_moby->hAA == 0x107C || hit_moby->hAA == 0x107E)) {
                guber = moby_get_guber(hit_moby);
                if (fabs_asm(guber->f310) > 0.040000003f) {
                    if (player != 0) {
                        player->f24CC = guber->f2D8 != 0 ? *guber->f2D8 : 0xFFFFFFFF;
                        player->f24D0 = -1;
                    }
                    result = 3;
                }
            }
            *(vu0_q *)&normal = *(vu0_q *)&coll_result.v40;
            k = collision_hit_material();
            if (k == 13 || k == 11 || k == 3) {
                result = 3;
            }
            if (result != 3) {
                if (coll_result.v40.z > 0.7f && k != 12) {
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
            vec_add_ab(&moby->pos, &moby->pos, &slide);
            if (retried == 0) {
                vec_scale(&move, &move, 1.0f - t);
                vec_add_ba(&next, &moby->pos, &move);
                t = coll_sphere_cast(&moby->pos, &next, radius, 0x84, moby);
                if (t < 1.0f) {
                    if (0.0f <= t) {
                        retried = 1;
                        goto retry;
                    }
                } else {
                    vec_add_ab(&moby->pos, &moby->pos, &move);
                }
            }
        } else if (t == 0.0f) {
            if (coll_sphere_push(goal_ptr, radius, 4, moby) == 0 && func_L01_003FDCA0(goal_ptr, radius, 0) == 0) {
                *(vu0_q *)&moby->pos = *(vu0_q *)goal_ptr;
            } else {
                hit_moby = coll_result.f18;
                if (hit_moby != 0 && (hit_moby->hAA == 0x107C || hit_moby->hAA == 0x107E)) {
                    if (fabs_asm(moby_get_guber(hit_moby)->f310) > 0.040000003f) {
                        result = 3;
                    }
                }
            }
        } else {
            vec_add_ab(&moby->pos, &moby->pos, &move);
            {
                hit_moby = coll_result.f18;
                if (hit_moby != 0 && (hit_moby->hAA == 0x107C || hit_moby->hAA == 0x107E)) {
                    if (fabs_asm(moby_get_guber(hit_moby)->f310) > 0.040000003f) {
                        result = 3;
                    }
                }
            }
        }
    if (result < 2) {
        moby->pos.z -= step;
    }
    if (ceil != -1.0f) {
        max_z = ceil + height;
        if (max_z < moby->pos.z) {
            moby->pos.z = max_z;
        }
    }
    for (j = 0; j < 3; j++) {
        hit = 0;
        if (result != 2) {
            if (coll_sphere_push(&moby->pos, radius, 0, moby) != 0) {
                hit = 1;
                k = collision_hit_material();
                hit_moby = coll_result.f18;
                if (hit_moby != 0 && (hit_moby->hAA == 0x107C || hit_moby->hAA == 0x107E)) {
                    if (fabs_asm(moby_get_guber(hit_moby)->f310) > 0.040000003f) {
                        result = 3;
                    }
                }
                vec_set_length(&normal, &coll_result.v40, 1.0f);
                if (k == 13 || k == 11 || k == 3) {
                    result = 3;
                } else if (result != 3 && normal.z > 0.7f && k != 12) {
                    result = 2;
                } else if (result == 0) {
                    result = 1;
                }
                *(vu0_q *)&moby->pos = *(vu0_q *)&coll_result.v30;
            }
        }
        if (func_L01_003FDCA0(&moby->pos, radius, 0) != 0) {
            *(vu0_q *)&moby->pos = *(vu0_q *)&coll_result.v30;
            hit = 1;
        }
        if (hit == 0) {
            break;
        }
    }
    moby->pos.z -= height;
    if (moby->pos.z <= level_death_height) {
        result = 4;
    }
    for (i = 0; i < touched_count; i++) {
        touched[i]->f98 = touched[i]->f24->f10;
    }
    return result;
}
/* localdecomp:end func_L39_00554E60 */

/* localdecomp:start func_L39_00555548 */
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00555548;

struct MorphedPlayerMoby;
typedef struct { u8 pad0[0x7C]; f32 f7C; s32 s80; s32 s84; u8 pad88[8]; s32 s90; u8 pad94[8]; s32 s9C; s32 sA0; f32 fA4; s32 sA8; } MorphedPlayerVars;
typedef struct { u8 pad0[0x240]; struct MorphedPlayerMoby *p240; u8 pad244[0x254 - 0x244]; s32 i254; u8 pad258[0x27B - 0x258]; u8 b27B; } S2530_00555548;
typedef struct { u8 pad0[0x1A4]; s32 i1A4; u8 pad1A8[0x1D4 - 0x1A8]; s32 i1D4; } MorphedPlayerPad;
typedef struct {
    u8 pad0[0x20];
    u8 m20[0x80];
    V4_00555548 vA0;
    V4_00555548 vB0;
    u8 padC0[0x60];
    V4_00555548 v120;
    u8 pad130[0x1A0A - 0x130];
    u8 b1A0A;
    u8 pad1A0B[9];
    u8 b1A14;
    u8 pad1A15[0x2458 - 0x1A15];
    s32 i2458;
    u8 pad245C[0x24CC - 0x245C];
    u32 i24CC;
    s32 i24D0;
    u8 pad24D4[0x2530 - 0x24D4];
    S2530_00555548 *p2530;
    MorphedPlayerPad *p2534;
    u8 pad2538[0x2548 - 0x2538];
    s32 i2548;
    u8 pad254C[0x4D30 - 0x254C];
    V4_00555548 v4D30;
    u8 pad4D40[0x4D68 - 0x4D40];
    f32 f4D68;
} MorphedPlayerHero;
typedef struct MorphedPlayerMoby {
    u8 pad0[0x10];
    V4_00555548 pos;
    u8 state;
    u8 pad21[0x10];
    u8 b31;
    u8 pad32[0x43 - 0x32];
    u8 b43;
    u8 pad44[4];
    f32 f48;
    u8 pad4C[0x60 - 0x4C];
    u8 b60;
    u8 pad61[7];
    MorphedPlayerVars *a68;
    u8 pad6C[3];
    u8 b6F;
    u8 pad70[0x96 - 0x70];
    u16 h96;
    u8 pad98[0xA8 - 0x98];
    u8 bA8;
    u8 padA9[0xF0 - 0xA9];
    V4_00555548 vF0;
} MorphedPlayerMoby;
typedef struct { u8 pad0[0xAA]; s16 hAA; } MorphedPlayerTouchedMoby;
typedef struct MorphedPlayerAttackerGuber { u32 i0; u8 pad4[0x10]; struct { u8 pad[0x1C]; s32 (*f1C)(struct MorphedPlayerAttackerGuber *, s32); } *vt14; } MorphedPlayerAttackerGuber;
typedef struct { u8 pad0[0x20]; MorphedPlayerTouchedMoby *p20; } MorphedPlayerHit;
typedef struct { u8 pad0[0x2D8]; s32 *p2D8; u8 pad2DC[0x310 - 0x2DC]; f32 f310; } E_00555548;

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
extern MorphedPlayerHero *mp_player_objects[1];
extern u8 mp_game_cameras[];
extern MorphedPlayerTouchedMoby *coll_hit_moby[];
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
extern s32 moby_move_collide_mp(MoveCollideMoby *, V_00554E60 *, MoveCollidePlayer *, f32, f32, f32, f32);
extern MorphedPlayerHit *damage_queue_get(void *, s32, s32);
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
extern void vec_scale(void *, void *, f32);
extern f32 angle_between(f32, f32);
extern void StepAngleTowardTarget(void *, s32, f32, f32);
extern void hero_l39_ground_probe_mp(void *);
extern void hero_camera_publish_mp(void *);

/* Update of the animal a player is turned into, probably by the Morph-o-Ray: the hero's pad
   drives walking, jumping and falling, the camera and hero follow the moby, and it ends the
   change when its time is up or the player dies or is hit. */
void morphed_player_update_mp(MorphedPlayerMoby *moby) {
    MorphedPlayerVars *pvars = moby->a68;
    MorphedPlayerHero *ratchet = mp_player_objects[pvars->s9C];
    V4_00555548 target;
    V4_00555548 offset;
    f32 dist;
    s32 result;
    u8 is_local;

    if (pvars->s84 > 0 || ratchet == 0 || ratchet->i2458 == 0) {
        morphed_player_end_mp(moby, pvars->s84 == 2, pvars->s84 == 3);
        return;
    }
    if (ratchet->b1A14 != 0) {
        MorphedPlayerHit *s18 = damage_queue_get(moby, 0x0B030001, 0);
        if (s18 != 0) {
            MorphedPlayerAttackerGuber *s17 = (s18->p20 != 0) ? moby_owner_guber(s18->p20) : 0;
            if (s17 == 0 || s17->vt14->f1C(s17, ratchet->i2548) == 0 || (s18->p20 != 0 && s18->p20->hAA == 0x18AB)) {
                ratchet->i24CC = (s17 != 0) ? s17->i0 : 0xFFFFFFFF;
                ratchet->i24D0 = -1;
                hero_morph_end_send_mp(ratchet, 0, 1, 0);
                return;
            }
        }
    }
    moby->bA8 = 0xFF;
    blob_shadow_add(moby, 0.5f);
    timer_tick(&pvars->s80);
    if (pvars->s80 == 0) {
        if (ratchet != 0 && ratchet->b1A14 != 0) {
            hero_morph_end_send_mp(ratchet, 1, 1, 0);
            return;
        }
    }
    is_local = ratchet->b1A14;
    if (is_local != 0) {
        V4_00555548 *p = &moby->pos;
        *(u128_t *)&ratchet->vA0 = *(u128_t *)p;
        *(u128_t *)&ratchet->vB0 = *(u128_t *)&moby->vF0;
        ratchet->b1A0A = 2;
        matrix_from_angles(ratchet->m20, &ratchet->vB0);
        if (moby->b31 != 0) {
            dist = vec_distance_squared(mp_game_cameras, p);
            if (dist < 144.0f) {
                moby_ground_probe(moby);
                moby->b6F = 0xB;
            }
        }
    } else {
        if (moby->b31 != 0) {
            dist = vec_distance_squared(mp_game_cameras, &moby->pos);
            if (dist < 144.0f) {
                moby_ground_probe(moby);
                moby->b6F = 0xB;
            }
        }
    }
    switch (moby->state) {
    case 0:
        dist = moby->pos.z - raycast_down_height_front(&moby->pos, 0, moby, 0.5f);
        if (morphed_player_fall_height < dist) {
            pvars->f7C = 0.0f;
            moby_set_state(moby, 4, -1);
            if (dist > 0.5f) {
                if (moby->b43 != 6) {
                    moby_anim_blend(moby, 6, 0, 8);
                }
            }
        } else {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        moby->f48 = 1.0f;
        if (ratchet->p2534->i1D4 == 0) {
            moby_set_state(moby, 2, -1);
            pvars->s90 = (rand_int_mp(400, 600) * 5 + 2) / 6;
            if (moby->b43 != 3) {
                moby_anim_blend(moby, 3, 0, 3);
            }
            moby->f48 = morphed_player_walk_anim_speed;
        } else {
            result = hero_pad_button_for_mp(0x40, 0);
            if (ratchet->p2534->i1A4 & result) {
                moby_set_state(moby, 3, -1);
                pvars->fA4 = moby->pos.z + morphed_player_jump_max_height;
                pvars->f7C = morphed_player_jump_speed * 0.020000001f;
                pvars->sA0 = (morphed_player_jump_boost_frames * 5 + 2) / 6;
                if (moby->b43 != 6) {
                    moby_anim_blend(moby, 6, 0, 8);
                }
                moby->f48 = morphed_player_jump_anim_speed;
            } else if (ratchet->p2534->i1A4 & 0xA0) {
                moby_set_state(moby, 5, -1);
                pvars->s90 = (rand_int_mp(180, 360) * 5 + 2) / 6;
                if (moby->b43 != 5) {
                    moby_anim_blend(moby, 5, 0, 5);
                }
            } else if (moby->b60 & 2) {
                f32 f20 = 0.0f;
                f32 f21 = rand_range_mp(f20, 150.0f);
                if (f20 <= f21 && f21 < 50.0f) {
                    if (moby->b43 != 0) {
                        moby_anim_blend(moby, 0, 0, 8);
                    }
                }
                if (50.0f <= f21 && f21 < 100.0f) {
                    if (moby->b43 != 1) {
                        moby_anim_blend(moby, 1, 0, 8);
                    }
                }
                if (150.0f <= f21 && f21 < 150.0f) {
                    if (moby->b43 != 2) {
                        moby_anim_blend(moby, 2, 0, 8);
                    }
                }
            }
        }
        *(u128_t *)&target = *(u128_t *)&moby->pos;
        target.z += 0.5f;
        if (coll_sphere_push(&target, morphed_player_radius, 4, moby) != 0) {
            MorphedPlayerTouchedMoby *x = coll_hit_moby[0];
            if (x != 0) {
                s16 id = x->hAA;
                if (id == 0x107C || id == 0x107E) {
                    E_00555548 *e = (E_00555548 *)moby_get_guber(x);
                    if (fabs_asm(e->f310) > 0.060000002f) {
                        s32 *p = e->p2D8;
                        ratchet->i24CC = (p != 0) ? *p : -1;
                        ratchet->i24D0 = -1;
                        hero_morph_end_send_mp(ratchet, 0, 1, 0);
                    }
                }
            }
        }
        break;
    case 5:
        mp_hero_clear_move_speeds(ratchet);
        if (moby->b60 & 2) {
            moby_set_state(moby, 1, -1);
            if (moby->b43 != 0) {
                moby_anim_blend(moby, 0, 0, 3);
            }
        }
        break;
    case 3:
        timer_tick(&pvars->sA0);
        if (pvars->sA0 <= 0) {
            if (ratchet->p2534->i1A4 & 0x40) {
                pvars->sA0 = (morphed_player_jump_boost_frames * 5 + 2) / 6;
                moby->f48 = morphed_player_jump_anim_speed;
                pvars->f7C += morphed_player_jump_speed * 0.020000001f;
            }
        }
        if ((morphed_player_jump_gravity_delay * 5 + 2) / 6 < moby->h96) {
            pvars->f7C -= morphed_player_jump_gravity * 0.00040000002f;
        }
        if (pvars->f7C < -0.14000002f) {
            pvars->f7C = -0.14000002f;
        }
        if ((morphed_player_jump_frames * 5 + 2) / 6 < moby->h96) {
            moby_set_state(moby, 4, -1);
            if (moby->b43 != 6) {
                moby_anim_blend(moby, 6, 0, 8);
            }
        }
        hero_stick_move_mp(ratchet, 0, morphed_player_move_speed * 0.020000001f);
        hero_turn_towards_mp(ratchet, 0, 0.072000004f, 0.36f, 0.13962635f);
        moby->vF0.z = ratchet->vB0.z;
        hero_approach_speed_mp(ratchet, morphed_player_accel * 0.014800001f, morphed_player_accel * 0.012f);
        hero_set_velocity_mp(ratchet, 99999.0f);
        vec_add_ba(&target, &moby->pos, &ratchet->v120);
        target.z += pvars->f7C;
        if (pvars->fA4 < target.z) {
            target.z = pvars->fA4;
            if (0.0f < pvars->f7C) {
                pvars->f7C = 0.0f;
            }
        }
        result = moby_move_collide_mp((MoveCollideMoby *)moby, (V_00554E60 *)&target, (MoveCollidePlayer *)ratchet, morphed_player_radius, morphed_player_step_height, morphed_player_height, pvars->fA4);
        if (result < 3) {
            if (result == 2) {
                if (moby->h96 >= 9) {
                    moby_set_state(moby, 1, -1);
                    if (moby->b43 != 0) {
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
            pvars->sA8 = rand_int_mp(40, 200);
        }
        pvars->sA8 = pvars->sA8 - 1;
        if (moby->b60 & 2) {
            if (pvars->sA8 <= 0) {
                if (moby->b43 == 4) {
                    moby_anim_blend(moby, 3, 0, 4);
                } else {
                    moby_anim_blend(moby, 4, 0, 4);
                }
                pvars->sA8 = rand_int_mp(40, 200);
            }
        }
        moby->f48 = morphed_player_walk_anim_speed;
        if (ratchet->p2534->i1D4 != 0) {
            moby_set_state(moby, 1, -1);
            pvars->s90 = (rand_int_mp(400, 600) * 5 + 2) / 6;
        }
        pvars->f7C = -0.040000003f;
        result = hero_pad_button_for_mp(0x40, 0);
        if (ratchet->p2534->i1A4 & result) {
            moby_set_state(moby, 3, -1);
            pvars->fA4 = moby->pos.z + morphed_player_jump_max_height;
            pvars->f7C = morphed_player_jump_speed * 0.020000001f;
            pvars->sA0 = (morphed_player_jump_boost_frames * 5 + 2) / 6;
            if (moby->b43 != 6) {
                moby_anim_blend(moby, 6, 0, 8);
            }
            moby->f48 = morphed_player_jump_anim_speed;
        } else if (ratchet->p2534->i1A4 & 0xA0) {
            moby_set_state(moby, 5, -1);
            if (moby->b43 != 5) {
                moby_anim_blend(moby, 5, 0, 5);
            }
        }
        hero_stick_move_mp(ratchet, 0, morphed_player_move_speed * 0.020000001f);
        hero_turn_towards_mp(ratchet, 0, 0.072000004f, 0.36f, 0.13962635f);
        moby->vF0.z = ratchet->vB0.z;
        hero_approach_speed_mp(ratchet, morphed_player_accel * 0.014800001f, morphed_player_accel * 0.012f);
        hero_set_velocity_mp(ratchet, 99999.0f);
        vec_add_ba(&target, &moby->pos, &ratchet->v120);
        target.z += pvars->f7C;
        *(u128_t *)&offset = *(u128_t *)&moby->pos;
        result = moby_move_collide_mp((MoveCollideMoby *)moby, (V_00554E60 *)&target, (MoveCollidePlayer *)ratchet, morphed_player_radius, morphed_player_step_height, morphed_player_height, -1.0f);
        if (result >= 3) {
            hero_morph_end_send_mp(ratchet, 0, 1, result == 4);
            return;
        }
        if (pvars->f7C < 0.0f) {
            if (result == 0 || result == 1) {
                dist = moby->pos.z - raycast_down_height_front(&moby->pos, 0, moby, 0.5f);
                if (morphed_player_fall_height < dist) {
                    pvars->f7C = 0.0f;
                    moby_set_state(moby, 4, -1);
                    if (dist > 0.5f) {
                        if (moby->b43 != 6) {
                            moby_anim_blend(moby, 6, 0, 8);
                        }
                    }
                }
            }
        }
        break;
    case 4:
        pvars->f7C -= 0.00392f;
        if (pvars->f7C < 1.2f) {
            if (moby->b43 != 6) {
                moby_anim_blend(moby, 6, 0, 8);
            }
        }
        hero_stick_move_mp(ratchet, 0, morphed_player_move_speed * 0.020000001f);
        hero_turn_towards_mp(ratchet, 0, 0.072000004f, 0.36f, 0.13962635f);
        moby->vF0.z = ratchet->vB0.z;
        hero_approach_speed_mp(ratchet, morphed_player_accel * 0.014800001f, morphed_player_accel * 0.012f);
        hero_set_velocity_mp(ratchet, 99999.0f);
        vec_add_ba(&target, &moby->pos, &ratchet->v120);
        target.z += pvars->f7C;
        result = moby_move_collide_mp((MoveCollideMoby *)moby, (V_00554E60 *)&target, (MoveCollidePlayer *)ratchet, morphed_player_radius, morphed_player_step_height, morphed_player_height, -1.0f);
        if (result >= 3) {
            hero_morph_end_send_mp(ratchet, 0, 1, result == 4);
            return;
        }
        if (result == 2) {
            pvars->f7C = 0.0f;
            moby_set_state(moby, 0, -1);
        }
        break;
    }
    if (moby->state == 1) {
        dist = moby->pos.z - raycast_down_height_front(&moby->pos, 0, moby, 0.5f);
        if (morphed_player_fall_height < dist) {
            pvars->f7C = 0.0f;
            moby_set_state(moby, 4, -1);
            if (dist > 0.5f) {
                if (moby->b43 != 6) {
                    moby_anim_blend(moby, 6, 0, 8);
                }
            }
        }
    }
    if (ratchet->b1A14 == 0) {
        vec_sub_ba(&offset, &ratchet->v4D30, &moby->pos);
        vec_scale(&offset, &offset, 0.125f);
        vec_add_ab(&moby->pos, &moby->pos, &offset);
        dist = angle_between(moby->vF0.z, ratchet->f4D68);
        {
            f32 k = 15.0f;
            if (dist > 0.7853982f) {
                k = 120.0f;
            }
            StepAngleTowardTarget(&moby->vF0.z, 0, ratchet->f4D68, k * 0.017453292f * 0.020000001f);
        }
    }
    moby->h96 = moby->h96 + 1;
    if (ratchet != 0) {
        *(u128_t *)&ratchet->vA0 = *(u128_t *)&moby->pos;
        *(u128_t *)&ratchet->vB0 = *(u128_t *)&moby->vF0;
        hero_l39_ground_probe_mp(ratchet);
        hero_camera_publish_mp(ratchet);
        ratchet->p2530->p240 = moby;
        ratchet->p2530->i254 = 0;
        ratchet->p2530->b27B = 1;
    }
}
/* localdecomp:end func_L39_00555548 */

/* localdecomp:start func_L39_00556448 */
#include "vu0.h"

extern s32 net_time[];
extern vu0_v4 coll_hit_point_mp[];
extern u8 *moby_spawn(s32, s32);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 rand_int_mp(s32, s32);
extern void morphed_player_list_add(void *);
extern void moby_update_bounds(void *);

/* Spawns the animal (class 0x10AD) that replaces a player, at the body moby's position (nudged
   ahead on some surfaces and dropped onto what is below), lasting until the given network time.
   Adds it to the list of such animals and returns it, or 0. */
u8 *morphed_player_spawn_mp(u8 *body, u8 *ratchet, s32 end_time) {
    u8 *moby;
    u8 *pvars;
    f32 seconds_left;
    vu0_v4 above;

    moby = moby_spawn(0x10AD, 0xC0);
    if (moby != 0) {
        moby[0x30] = 0x7F;
        *(s16 *)(moby + 0x32) = 0x7F;
        moby[0x31] = 1;
        pvars = *(u8 **)(moby + 0x68);
        *(vu0_q *)(moby + 0x10) = *(vu0_q *)(body + 0x10);
        *(vu0_q *)(moby + 0xF0) = *(vu0_q *)(body + 0xF0);
        *(f32 *)(moby + 0xF0) = 0.0f;
        *(f32 *)(moby + 0xF4) = 0.0f;
        if (*(s16 *)(ratchet + 0x2D8) != 0) {
            vec_set_length(moby + 0x10, ratchet + 0x40, 1.5f);
            vec_add_ab(moby + 0x10, moby + 0x10, ratchet + 0xA0);
        }
        above = *(vu0_v4 *)(moby + 0x10);
        above.z += 1.0f;
        if (coll_line(&above, moby + 0x10, 2, 0, 0) != 0) {
            vec_set_length(&above, &coll_hit_point_mp[2], 0.005f);
            vec_add_ab(moby + 0x10, &coll_hit_point_mp[0], &above);
        }
        moby[0x20] = 0;
        *(s16 *)(pvars + 0x76) = 0;
        *(s16 *)(pvars + 0x74) = rand_int_mp(100, 250);
        *(s32 *)(pvars + 0x90) = 500;
        *(s32 *)(pvars + 0x94) = 25;
        *(s32 *)(pvars + 0x7C) = 0;
        *(s32 *)(pvars + 0x98) = 0;
        *(s32 *)(pvars + 0x9C) = *(s32 *)(ratchet + 0x2544);
        morphed_player_list_add(moby);
        *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        *(f32 *)(pvars + 0x88) = 1.0f;
        seconds_left = (f32)(end_time - net_time[0]) / 1000.0f;
        if (seconds_left < 0.0f) {
            seconds_left = 0.017f;
        }
        *(s32 *)(pvars + 0x80) = (s32)(seconds_left * 50.0f);
        moby_update_bounds(moby);
    }
    return moby;
}
/* localdecomp:end func_L39_00556448 */

/* localdecomp:start func_L39_00556638 */
#include "vu0.h"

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

/* Ends a player's animal form: hands the position back to the hero, restores or ends the hero's
   state according to place_hero, bursts the animal into particles and debris, takes it off the
   list and removes it. The third argument is unused. */
void morphed_player_end_mp(void *moby_arg, s32 place_hero, s32 a2) {
    u8 *moby = moby_arg;
    vu0_v4 point;
    vu0_v4 point2;
    u8 *ratchet;
    s32 i;
    s32 j2;

    ratchet = (u8 *)mp_player_objects[*(s32 *)(*(u8 **)(moby + 0x68) + 0x9C)];
    if (ratchet != 0) {
        *(s32 *)(ratchet + 0x2458) = 0;
        if (ratchet[0x1A14] != 0) {
            *(vu0_q *)&point = *(vu0_q *)(moby + 0x10);
            *(vu0_q *)&point2 = *(vu0_q *)&point;
            point2.z += 2.0f;
            point.z -= 0.5f;
            if (coll_sphere_cast(&point2, &point, *(f32 *)(ratchet + 0x1F4), 0x80, moby) < 1.0f) {
                *(vu0_q *)(moby + 0x10) = coll_hit_position;
            }
            *(vu0_q *)(ratchet + 0xA0) = *(vu0_q *)(moby + 0x10);
            *(vu0_q *)(ratchet + 0xB0) = *(vu0_q *)(moby + 0xF0);
        }
        if (place_hero != 0) {
            u8 *q;
            hero_clear_weapons_mp(ratchet);
            q = (u8 *)moby_damage_record(*(u8 **)(ratchet + 0x2524));
            if (q != 0) {
                q[0xE] = 1;
            }
            if (ratchet[0x1A14] != 0) {
                ratchet[0x1A0A] = 1;
                hero_place_mp(ratchet, moby + 0x10, moby + 0xF0, 0, 1, 1, 0);
            }
        } else {
            s16 flag;
            if (*(u8 **)(ratchet + 0x2530) != 0 && (*(u8 **)(ratchet + 0x2530))[0x27B] != 0) {
                u8 *q;
                long t;
                s32 x;
                flag = 0;
                q = ratchet + 0x19E4;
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
                (*(s32 (**)(void *, s32, s32, s32, s32))(*(u8 **)(ratchet + 0x14) + 0x34))(ratchet, 0x76, 0, 1, 0);
                if (ratchet[0x1A14] == 0) {
                    ratchet[0x1A0A] = 2;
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
        vec_add_ba(&point2, &point2, moby + 0x10);
        x = rand_range_mp(0.0030000002f, 0.024000002f);
        y = rand_angle_mp();
        z = rand_angle_mp();
        dir_from_angles(&point, x, y, z);
        particle_spawn_growing_mp(&point2, &point, 0x4F7F7F7F, 0x202020, rand_int_mp(0x19, 0x2F), 150000.0f);
    }

    for (i = 0; i < 20; i++) {
        f32 r, ang, t, h;
        ang = fast_atan2(game_camera[0x50] - *(f32 *)(moby + 0x10), game_camera[0x51] - *(f32 *)(moby + 0x14));
        rand_range_signed_mp(1.0f, 2.0f);
        point.x = *(f32 *)(moby + 0x10) + rand_range_signed_mp(0.0f, 0.15f);
        point.y = *(f32 *)(moby + 0x14) + rand_range_signed_mp(0.0f, 0.15f);
        point.z = *(f32 *)(moby + 0x18) + rand_range_signed_mp(0.0f, 0.15f);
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
        vec_add_ba(&point2, &point2, moby + 0x10);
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
