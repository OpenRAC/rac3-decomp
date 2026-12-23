#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00555548 (src/levels/shared/L39_00554E60.c) */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00554E60;
typedef struct { u8 pad0[0x10]; s32 f10; } MoveCollideMobyClass;
typedef struct {
    u8 pad0[0x10];
    V_00554E60 pos;      
    u8 pad20[0x4];
    MoveCollideMobyClass *f24;     
    u8 pad28[0x70];
    s32 f98;             
    u8 pad9c[0xE];
    s16 hAA;             
} MoveCollideMoby;
typedef struct {
    s32 flags;
    u8 pad4[0x2D4];
    u32 *f2D8;           
    u8 pad2dc[0x34];
    f32 f310;            
} MoveCollideGuber;
typedef struct {
    u8 pad0[0x24CC];
    u32 f24CC;
    s32 f24D0;
} MoveCollidePlayer;
extern MoveCollideGuber *moby_get_guber(void *);
extern void func_003886E8(void *, void *, f32);
extern s32 coll_sphere_push(void *, f32, s32, void *);

/* localdecomp:start func_L39_00554BF0 */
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
extern MorphedPlayerHero *mp_player_objects_us[1];
extern u8 mp_game_cameras_us[];
extern MorphedPlayerTouchedMoby *coll_hit_moby_mp_us[];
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

extern void morphed_player_end_mp(void *, s32, s32);
extern s32 moby_move_collide_mp(MoveCollideMoby *, V_00554E60 *, MoveCollidePlayer *, f32, f32, f32, f32);
extern MorphedPlayerHit *damage_queue_get(void *, s32, s32);
extern MorphedPlayerAttackerGuber *moby_owner_guber(void *);
extern void blob_shadow_add(void *, f32);
extern s32 func_00388398(void *);
extern void hero_morph_end_send_mp(void *, s32, s32, s32);
extern void func_00388BF0(void *, void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern f32 func_003BE7F0(void *, s32, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 rand_int_mp_us(s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern s32 hero_pad_button_for_mp_us(s32, s32);
extern f32 rand_range_mp_us(f32, f32);
extern void mp_hero_clear_move_speeds(void *);
extern void hero_stick_move_mp(void *, s32, f32);
extern void hero_turn_towards_mp_us(void *, s32, f32, f32, f32);
extern void hero_approach_speed_mp(void *, f32, f32);
extern void hero_set_velocity_mp(void *, f32);
extern s32 moby_state_entered(void *);
extern void func_003886E8(void *, void *, f32);
extern f32 func_00389468(f32, f32);
extern void StepAngleTowardTarget(void *, s32, f32, f32);
extern void hero_l39_ground_probe_mp(void *);
extern void hero_camera_publish_mp(void *);

void morphed_player_update_mp(MorphedPlayerMoby *o) {
    MorphedPlayerVars *a = o->a68;
    MorphedPlayerHero *w = mp_player_objects_us[a->s9C];
    V4_00555548 v0;
    V4_00555548 v1;
    f32 d;
    s32 r;
    u8 t2;

    if (a->s84 > 0 || w == 0 || w->i2458 == 0) {
        morphed_player_end_mp(o, a->s84 == 2, a->s84 == 3);
        return;
    }
    if (w->b1A14 != 0) {
        MorphedPlayerHit *s18 = damage_queue_get(o, 0x0B030001, 0);
        if (s18 != 0) {
            MorphedPlayerAttackerGuber *s17 = (s18->p20 != 0) ? moby_owner_guber(s18->p20) : 0;
            if (s17 == 0 || s17->vt14->f1C(s17, w->i2548) == 0 || (s18->p20 != 0 && s18->p20->hAA == 0x18AB)) {
                w->i24CC = (s17 != 0) ? s17->i0 : 0xFFFFFFFF;
                w->i24D0 = -1;
                hero_morph_end_send_mp(w, 0, 1, 0);
                return;
            }
        }
    }
    o->bA8 = 0xFF;
    blob_shadow_add(o, 0.5f);
    func_00388398(&a->s80);
    if (a->s80 == 0) {
        if (w != 0 && w->b1A14 != 0) {
            hero_morph_end_send_mp(w, 1, 1, 0);
            return;
        }
    }
    t2 = w->b1A14;
    if (t2 != 0) {
        V4_00555548 *p = &o->pos;
        *(u128_t *)&w->vA0 = *(u128_t *)p;
        *(u128_t *)&w->vB0 = *(u128_t *)&o->vF0;
        w->b1A0A = 2;
        func_00388BF0(w->m20, &w->vB0);
        if (o->b31 != 0) {
            d = vec_distance_squared(mp_game_cameras_us, p);
            if (d < 144.0f) {
                moby_ground_probe(o);
                o->b6F = 0xB;
            }
        }
    } else {
        if (o->b31 != 0) {
            d = vec_distance_squared(mp_game_cameras_us, &o->pos);
            if (d < 144.0f) {
                moby_ground_probe(o);
                o->b6F = 0xB;
            }
        }
    }
    switch (o->state) {
    case 0:
        d = o->pos.z - func_003BE7F0(&o->pos, 0, o, 0.5f);
        if (morphed_player_fall_height_us < d) {
            a->f7C = 0.0f;
            moby_set_state(o, 4, -1);
            if (d > 0.5f) {
                if (o->b43 != 6) {
                    func_003BE4F0(o, 6, 0, 10);
                }
            }
        } else {
            moby_set_state(o, 1, -1);
        }
        break;
    case 1:
        o->f48 = 1.0f;
        if (w->p2534->i1D4 == 0) {
            moby_set_state(o, 2, -1);
            a->s90 = rand_int_mp_us(400, 600);
            if (o->b43 != 3) {
                func_003BE4F0(o, 3, 0, 4);
            }
            o->f48 = morphed_player_walk_anim_speed_us;
        } else {
            r = hero_pad_button_for_mp_us(0x40, 0);
            if (w->p2534->i1A4 & r) {
                moby_set_state(o, 3, -1);
                a->fA4 = o->pos.z + morphed_player_jump_max_height_us;
                a->f7C = morphed_player_jump_speed_us * 0.01666666753590107f;
                a->sA0 = D_L39_0024B38C_00554BF0;
                if (o->b43 != 6) {
                    func_003BE4F0(o, 6, 0, 10);
                }
                o->f48 = morphed_player_jump_anim_speed_us;
            } else if (w->p2534->i1A4 & 0xA0) {
                moby_set_state(o, 5, -1);
                a->s90 = rand_int_mp_us(180, 360);
                if (o->b43 != 5) {
                    func_003BE4F0(o, 5, 0, 6);
                }
            } else if (o->b60 & 2) {
                f32 f20 = 0.0f;
                f32 f21 = rand_range_mp_us(f20, 150.0f);
                if (f20 <= f21 && f21 < 50.0f) {
                    if (o->b43 != 0) {
                        func_003BE4F0(o, 0, 0, 10);
                    }
                }
                if (50.0f <= f21 && f21 < 100.0f) {
                    if (o->b43 != 1) {
                        func_003BE4F0(o, 1, 0, 10);
                    }
                }
                if (150.0f <= f21 && f21 < 150.0f) {
                    if (o->b43 != 2) {
                        func_003BE4F0(o, 2, 0, 10);
                    }
                }
            }
        }
        *(u128_t *)&v0 = *(u128_t *)&o->pos;
        v0.z += 0.5f;
        if (coll_sphere_push(&v0, morphed_player_radius_us, 4, o) != 0) {
            MorphedPlayerTouchedMoby *x = coll_hit_moby_mp_us[0];
            if (x != 0) {
                s16 id = x->hAA;
                if (id == 0x107C || id == 0x107E) {
                    E_00555548 *e = (E_00555548 *)moby_get_guber(x);
                    if (fabs_asm(e->f310) > 0.05000000447034836f) {
                        s32 *p = e->p2D8;
                        w->i24CC = (p != 0) ? *p : -1;
                        w->i24D0 = -1;
                        hero_morph_end_send_mp(w, 0, 1, 0);
                    }
                }
            }
        }
        break;
    case 5:
        mp_hero_clear_move_speeds(w);
        if (o->b60 & 2) {
            moby_set_state(o, 1, -1);
            if (o->b43 != 0) {
                func_003BE4F0(o, 0, 0, 4);
            }
        }
        break;
    case 3:
        func_00388398(&a->sA0);
        if (a->sA0 <= 0) {
            if (w->p2534->i1A4 & 0x40) {
                a->sA0 = D_L39_0024B38C_00554BF0;
                o->f48 = morphed_player_jump_anim_speed_us;
                a->f7C += morphed_player_jump_speed_us * 0.01666666753590107f;
            }
        }
        if (D_L39_0024B390_00554BF0 < o->h96) {
            a->f7C -= morphed_player_jump_gravity_us * 0.00027777778450399637f;
        }
        if (a->f7C < -0.11666667461395264f) {
            a->f7C = -0.11666667461395264f;
        }
        if (morphed_player_jump_frames_us < o->h96) {
            moby_set_state(o, 4, -1);
            if (o->b43 != 6) {
                func_003BE4F0(o, 6, 0, 10);
            }
        }
        hero_stick_move_mp(w, 0, D_L39_0024B394_00554BF0 * 0.01666666753590107f);
        hero_turn_towards_mp_us(w, 0, 0.05000000074505806f, 0.25f, 0.1163552924990654f);
        o->vF0.z = w->vB0.z;
        hero_approach_speed_mp(w, morphed_player_accel_us * 0.010277777910232544f, morphed_player_accel_us * 0.008333333767950535f);
        hero_set_velocity_mp(w, 99999.0f);
        vec_add_ba(&v0, &o->pos, &w->v120);
        v0.z += a->f7C;
        if (a->fA4 < v0.z) {
            v0.z = a->fA4;
            if (0.0f < a->f7C) {
                a->f7C = 0.0f;
            }
        }
        r = moby_move_collide_mp((MoveCollideMoby *)o, (V_00554E60 *)&v0, (MoveCollidePlayer *)w, morphed_player_radius_us, morphed_player_step_height_us, morphed_player_height_us, a->fA4);
        if (r < 3) {
            if (r == 2) {
                if (o->h96 >= 11) {
                    moby_set_state(o, 1, -1);
                    if (o->b43 != 0) {
                        func_003BE4F0(o, 0, 0, 10);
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
            a->sA8 = rand_int_mp_us(40, 200);
        }
        a->sA8 = a->sA8 - 1;
        if (o->b60 & 2) {
            if (a->sA8 <= 0) {
                if (o->b43 == 4) {
                    func_003BE4F0(o, 3, 0, 5);
                } else {
                    func_003BE4F0(o, 4, 0, 5);
                }
                a->sA8 = rand_int_mp_us(40, 200);
            }
        }
        o->f48 = morphed_player_walk_anim_speed_us;
        if (w->p2534->i1D4 != 0) {
            moby_set_state(o, 1, -1);
            a->s90 = rand_int_mp_us(400, 600);
        }
        a->f7C = -0.03333333507180214f;
        r = hero_pad_button_for_mp_us(0x40, 0);
        if (w->p2534->i1A4 & r) {
            moby_set_state(o, 3, -1);
            a->fA4 = o->pos.z + morphed_player_jump_max_height_us;
            a->f7C = morphed_player_jump_speed_us * 0.01666666753590107f;
            a->sA0 = D_L39_0024B38C_00554BF0;
            if (o->b43 != 6) {
                func_003BE4F0(o, 6, 0, 10);
            }
            o->f48 = morphed_player_jump_anim_speed_us;
        } else if (w->p2534->i1A4 & 0xA0) {
            moby_set_state(o, 5, -1);
            if (o->b43 != 5) {
                func_003BE4F0(o, 5, 0, 6);
            }
        }
        hero_stick_move_mp(w, 0, D_L39_0024B394_00554BF0 * 0.01666666753590107f);
        hero_turn_towards_mp_us(w, 0, 0.05000000074505806f, 0.25f, 0.1163552924990654f);
        o->vF0.z = w->vB0.z;
        hero_approach_speed_mp(w, morphed_player_accel_us * 0.010277777910232544f, morphed_player_accel_us * 0.008333333767950535f);
        hero_set_velocity_mp(w, 99999.0f);
        vec_add_ba(&v0, &o->pos, &w->v120);
        v0.z += a->f7C;
        *(u128_t *)&v1 = *(u128_t *)&o->pos;
        r = moby_move_collide_mp((MoveCollideMoby *)o, (V_00554E60 *)&v0, (MoveCollidePlayer *)w, morphed_player_radius_us, morphed_player_step_height_us, morphed_player_height_us, -1.0f);
        if (r >= 3) {
            hero_morph_end_send_mp(w, 0, 1, r == 4);
            return;
        }
        if (a->f7C < 0.0f) {
            if (r == 0 || r == 1) {
                d = o->pos.z - func_003BE7F0(&o->pos, 0, o, 0.5f);
                if (morphed_player_fall_height_us < d) {
                    a->f7C = 0.0f;
                    moby_set_state(o, 4, -1);
                    if (d > 0.5f) {
                        if (o->b43 != 6) {
                            func_003BE4F0(o, 6, 0, 10);
                        }
                    }
                }
            }
        }
        break;
    case 4:
        a->f7C -= 0.0027222223579883575f;
        if (a->f7C < 1.0f) {
            if (o->b43 != 6) {
                func_003BE4F0(o, 6, 0, 10);
            }
        }
        hero_stick_move_mp(w, 0, D_L39_0024B394_00554BF0 * 0.01666666753590107f);
        hero_turn_towards_mp_us(w, 0, 0.05000000074505806f, 0.25f, 0.1163552924990654f);
        o->vF0.z = w->vB0.z;
        hero_approach_speed_mp(w, morphed_player_accel_us * 0.010277777910232544f, morphed_player_accel_us * 0.008333333767950535f);
        hero_set_velocity_mp(w, 99999.0f);
        vec_add_ba(&v0, &o->pos, &w->v120);
        v0.z += a->f7C;
        r = moby_move_collide_mp((MoveCollideMoby *)o, (V_00554E60 *)&v0, (MoveCollidePlayer *)w, morphed_player_radius_us, morphed_player_step_height_us, morphed_player_height_us, -1.0f);
        if (r >= 3) {
            hero_morph_end_send_mp(w, 0, 1, r == 4);
            return;
        }
        if (r == 2) {
            a->f7C = 0.0f;
            moby_set_state(o, 0, -1);
        }
        break;
    }
    if (o->state == 1) {
        d = o->pos.z - func_003BE7F0(&o->pos, 0, o, 0.5f);
        if (morphed_player_fall_height_us < d) {
            a->f7C = 0.0f;
            moby_set_state(o, 4, -1);
            if (d > 0.5f) {
                if (o->b43 != 6) {
                    func_003BE4F0(o, 6, 0, 10);
                }
            }
        }
    }
    if (w->b1A14 == 0) {
        vec_sub_ba(&v1, &w->v4D30, &o->pos);
        func_003886E8(&v1, &v1, 0.125f);
        vec_add_ab(&o->pos, &o->pos, &v1);
        d = func_00389468(o->vF0.z, w->f4D68);
        {
            f32 k = 15.0f;
            if (d > 0.7853982f) {
                k = 120.0f;
            }
            StepAngleTowardTarget(&o->vF0.z, 0, w->f4D68, k * 0.017453292f * 0.01666666753590107f);
        }
    }
    o->h96 = o->h96 + 1;
    if (w != 0) {
        *(u128_t *)&w->vA0 = *(u128_t *)&o->pos;
        *(u128_t *)&w->vB0 = *(u128_t *)&o->vF0;
        hero_l39_ground_probe_mp(w);
        hero_camera_publish_mp(w);
        w->p2530->p240 = o;
        w->p2530->i254 = 0;
        w->p2530->b27B = 1;
    }
}
/* localdecomp:end func_L39_00554BF0 */
