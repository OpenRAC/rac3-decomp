#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"
#include "structs/sound.h"
#include "structs/camera.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_weapons.h"
#include "structs/weapons_types.h"

/* declared by functions of L39_00537998.c, which this file was cut from */
extern f32 rand_range_mp_us(f32, f32);
extern s32 frame_count_mp_us;

/* localdecomp:start func_L39_00537398 */
#include "vu0.h"

typedef struct MineShotVarsMp MineShotVarsMp;


struct MineShotVarsMp {
    vu0_v4 vel;              /* 0x00 */
    u8 pad10[0x24];
    s16 unk_34;                 /* 0x34 */
    u8 pad36[0xA];
    f32 unk_40;                 /* 0x40 */
    u8 pad44[4];
    s32 timer;                 /* 0x48 */
    struct Moby *moby;         /* 0x4C */
    u8 unk_50;                  /* 0x50 */
    u8 unk_51;                  /* 0x51 */
    s16 unk_52;                 /* 0x52 */
    struct Moby *moby2;         /* 0x54 */
    s32 timer2;                 /* 0x58 */
    u8 pad5C[4];
    f32 unk_60;               /* 0x60 */
    f32 unk_64;               /* 0x64 */
    s32 slot;                 /* 0x68 */
    f32 unk_6C;                 /* 0x6C */
    f32 unk_70;                 /* 0x70 */
    s32 frame_count;                 /* 0x74 */
    u8 pad78[4];
    u16 mp_player_object_index;                 /* 0x7C */
};

typedef struct {
    vu0_v4 vel;
    struct Moby *moby;
    s32 unk_14;
    u8 unk_18;
    u8 unk_19;
    u16 oclass;
    f32 damage;
    s32 unk_20;
    s32 unk_24;
    s32 frame_count;
    s32 unk_2C;
} __attribute__((aligned(16))) A_00537B28;


extern u8 *mp_player_objects_us[8] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024CF20, 32");
extern f32 hover_bomb_gravity_us;
extern f32 hover_vehicle_bomb_damage_us;
__asm__(".extern D_L39_0024AEA4, 4");
extern f32 D_L39_0024AEA8;
__asm__(".extern D_L39_0024AEA8, 4");
extern f32 D_L39_0024AEAC;
__asm__(".extern D_L39_0024AEAC, 4");
extern s16 mine_blast_duration_a_us;
__asm__(".extern D_L39_0024AEB0, 2");
extern s16 mine_blast_duration_b_us;
__asm__(".extern D_L39_0024AEB4, 2");
extern void *D_L39_0024CBF0_00538C08;
__asm__(".extern D_L39_0024CBF0_00538C08, 4");
extern s32 D_L39_0024CBF8_00538C08;
extern struct MpWeaponTable mp_weapon_table_us[];
extern struct CollResult coll_result_mp_us;
extern u8 mp_sound_state_us[];
extern u8 hero_value_decode_table_us[];
extern struct Moby *coll_query_moby_list_us[];
extern struct GameCamera mp_game_cameras_us[];
extern u16 player_mine_lists_mp_us[][64];
extern u8 *particle_texture_table_mp_us[];

extern void mine_thrown_update_mp_us(struct Moby *);
extern s32 team_can_damage_moby(s32, struct Moby *, void *);
extern s32 hero_weapon_upgraded_mp_us(void *, s32);
extern void set_vector_length_xy_us(void *, void *, f32);
extern s32 coll_line_us(f32 *, u8 *, s32, u8 *, void *);
extern void damage_queue(void *, void *);
extern void vec_reflect(f32 *, f32 *, f32 *);
extern void vec_set_length_us(void *, void *, f32);
extern s32 collision_hit_material_us(void);
extern void water_grid_disturb(void *, s32, s32, f32, f32, f32, f32);
extern u8 *fx_ring_spawn_level(void *, u8, f32, f32);
extern f32 rand_angle_mp_us(void);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern s32 rand_int_mp_us(s32, s32);
extern s32 rand_below_mp_us(s32);
extern void *particle_spawn_falling_us(void *, void *, s32, s32);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern s32 moby_moving_collision_us(struct Moby *);
extern void vec_scale_us(f32 *, void *, f32);
extern f32 vec3_dot_us(void *, void *);
extern f32 vec_length_us(void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_l39_approach(f32, f32, f32);
extern f32 approach_float_us(f32 *, f32, f32);
extern s32 moby_carry_pose(s32, u8 *, vu0_q *, vu0_q *, vu0_q *, vu0_q *);
extern void sound_stop_mp(s32);
extern s32 moby_get_guber(void *);
extern s32 sound_slot_is_playing_mp(s32, s32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern s32 timer_tick_us(void *);
extern u8 *hero_local_get_us(s32);
extern void damage_info_fill(void *, s32, s32, f32, void *);
extern s32 ball_damage_us(void *, s32, void *, void *, f32);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void moby_wobble(void *, f32 *, f32 *, f32, f32, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern void blast_damage_apply(struct Moby *, vu0_v4 *, struct Moby **, s32, struct Moby *, s32, s32, s32, s32, f32, f32, f32);
extern u8 *particle_type_34_spawn_mp_us(void *, f32 *, f32, f32, s32);
extern void *particle_type_64_spawn_mp(void *, void *, s32, f32, f32, f32, u32, u32, s32);
extern s32 colour_lerp_forward(s32, s32, f32);
extern u32 colour_swap_channels(u32, s32);
typedef struct FirePuff_465738 FirePuff_465738;
extern FirePuff_465738 *particle_spawn_fire_smoke_us(vu0_q *, vu0_q *, s32, s32, f32, s32, s32, s32, s32, s32);
extern void mine_blast_spawn_us(void *, f32, f32, f32, s32, f32, u8, u8, s16, s16, s32);
extern void RemoveMobyFromIndexList(s32, u16 *);
extern void moby_remove_us(s32);
extern void blob_shadow_add(void *, f32);

static __inline__ u32 decode_00537B28(u8 *p, MineDecodeBufferMp *buf) {
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*p == 0) {
        return 0;
    }
    n = *p;
    k = ((u32)p - n) & 7;
    m = n + 1;
    d = buf->b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    buf->w[0] ^= (u32)p;
    buf->w[1] ^= buf->w[0];
    return buf->w[1];
}

/* Turns the shot's rotation toward the surface direction dir, at most rate radians per angle. d
   and e are work vectors. */
static __inline__ void face_00537B28(struct Moby *moby, vu0_v4 *d, vu0_v4 *e, vu0_v4 *dir, f32 rate) {
    f32 s;
    f32 c;

    *(vu0_q *)d = *(vu0_q *)dir;
    s = fast_cos_us(moby->rotation.z);
    c = fast_sin_us(moby->rotation.z);
    e->x = d->x * s + d->y * c;
    s = fast_cos_us(moby->rotation.z);
    c = fast_sin_us(moby->rotation.z);
    e->y = d->y * s - d->x * c;
    e->z = d->z;
    moby->rotation.x = angle_l39_approach(moby->rotation.x, -fast_atan2_us(sqrt_asm(e->x * e->x + e->z * e->z), e->y), rate);
    moby->rotation.y = angle_l39_approach(moby->rotation.y, fast_atan2_us(e->z, e->x), rate);
}

/* Puts a stuck shot back into flight: stops its sound, sets the arming timer to 120 and clears
   its vertical speed. */
static __inline__ void detach_00537B28(struct Moby *moby, MineShotVarsMp *vars) {
    moby->state = 1;
    if (vars->slot != -1) {
        struct SoundSlot *e = mp_sound_state_us + vars->slot * 128;
        if (e->owner == moby && e->state != 0) {
            sound_stop_mp(vars->slot);
        }
    }
    vars->slot = -1;
    vars->unk_34 = 120;
    vars->vel.z = 0.0f;
}

/* Returns the weapon table entry for item item_id of the player, or the upgraded entry it links
   to when the player has the upgrade. */
static __inline__ struct MpWeaponTable *row_00537B28(struct MpHero *player, s32 mode) {
    struct MpWeaponTable *e;

    if (hero_weapon_upgraded_mp_us(player, mode)) {
        e = &mp_weapon_table_us[((struct MpWeaponTable *)((u8 *)mp_weapon_table_us + (mode << 7)))->mp_weapon_index2];
    } else {
        e = (struct MpWeaponTable *)((u8 *)mp_weapon_table_us + (mode << 7));
    }
    return e;
}

/* Per-tick update of a shot (class 0x1099, probably a mine). Shots not lobbed by a vehicle or
   turret go to `mine_thrown_update_mp`. A lobbed one falls under gravity, damages what it hits,
   sinks in water, bounces or sticks, homes on a target, and finally explodes with particles and
   is removed. */
void mine_update_mp_us(struct Moby *moby) {
    MineShotVarsMp *vars;

    vars = moby->pvar;
    if (vars->unk_51 == 0) {
        mine_thrown_update_mp_us(moby);
        return;
    }
    {
    struct MpHero *player;
    s32 grab;
    vu0_v4 v10 = { 0.0f, 0.0f, 0.033333335f, 0.0f };
    vu0_v4 saved;
    vu0_v4 v30 = { 0.0f, 0.0f, 1.0f, 0.0f };
    A_00537B28 args;
    vu0_v4 t70;
    union {
        vu0_v4 v;
        f32 xyz[4];
    } t80;
    vu0_v4 t90;
    vu0_v4 tA0;
    A_00537B28 hb;
    f32 dist;
    f32 rate;

    grab = 0;
    if (vars->mp_player_object_index >= 8) {
        moby_remove_us((s32)moby);
        return;
    }
    player = mp_player_objects_us[(s16)vars->mp_player_object_index];
    moby->mode_flags &= ~0x100;
    saved = moby->position;
    if (!(moby->state & 4) && vars->unk_51 != 0) {
        vec_add_ab(&moby->position, &moby->position, &vars->vel);
        vars->vel.z -= hover_bomb_gravity_us;
    }
    args.moby = moby;
    args.unk_14 = 0x1030001;
    if (vars->unk_51 != 0) {
        args.damage = hover_vehicle_bomb_damage_us;
    } else {
        args.damage = row_00537B28(player, 6)->damage;
    }
    args.unk_20 = 1;
    args.vel = vars->vel;
    set_vector_length_xy_us(&args, &args, 1.0f);
    args.vel.w = 5627.9248f;
    args.unk_18 = 2;
    args.unk_19 = 3;
    args.oclass = moby->oclass;
    args.vel.z = 1.0f;
    if (vars->unk_51 != 0) {
        args.frame_count = vars->frame_count;
    }

    if (!(moby->state & 4) && coll_line_us((f32 *)&saved, (u8 *)&moby->position, 0x10, (u8 *)moby, 0)) {
        if ((s32)moby->parent == (s32)(struct Moby *)coll_result_mp_us.moby && vars->unk_51 != 0) {
            return;
        }
        if (team_can_damage_moby(player->team, (struct Moby *)coll_result_mp_us.moby, 0)) {
            damage_queue((struct Moby *)coll_result_mp_us.moby, &args);
        }
        if (vars->unk_51 != 0) {
            moby->class_byte = 1;
            moby->position = coll_result_mp_us.pos;
            vec_reflect((f32 *)&v10, (f32 *)vars, (f32 *)&coll_result_mp_us.normal);
            vec_set_length_us(&v10, &v10, 0.033333335f);
            vec_set_length_us(&v30, &coll_result_mp_us.normal, 1.0f);
        }
        if (vars->unk_50 == 0 && collision_hit_material_us() == 0 && vars->vel.z < 0.0f) {
            u8 *fx;
            s32 i;
            s32 n;

            water_grid_disturb(D_L39_0024CBF0_00538C08, D_L39_0024CBF8_00538C08, 1, moby->position.x, moby->position.y, 0.5f, -0.35f);
            qzero(&vars->vel);
            vars->unk_50 = 1;
            vars->vel.z = -0.025000002f;
            t70.x = moby->position.x;
            t70.y = moby->position.y;
            t70.z = coll_result_mp_us.pos.z;
            fx = fx_ring_spawn_level(&t70, 3, 2.0f, 1.025f);
            if (fx != 0) {
                fx[0x23] = 0x70;
            }
            for (i = 0; i < 16; i++) {
                f32 ang = rand_angle_mp_us();
                f32 r = rand_range_mp_us(0.0f, 0.050000004f);
                t80.v.x = fast_cos_us(ang) * r;
                t80.v.y = fast_sin_us(ang) * r;
                t80.v.z = rand_range_mp_us(0.050000004f, 0.10833334f);
                n = rand_int_mp_us(0x5A, 0x78);
                particle_spawn_falling_us(&t70, &t80, rand_below_mp_us(2), n);
            }
        } else if (vars->unk_50 != 0 || collision_hit_material_us() != 0) {
            if ((struct Moby *)coll_result_mp_us.moby != 0
                && team_can_damage_moby(player->team, (struct Moby *)coll_result_mp_us.moby, 0)
                && coll_result_mp_us.moby->oclass != moby->oclass
                && player != 0
                && (struct Moby *)coll_result_mp_us.moby != (struct Moby *)player->body_moby
                && (struct Moby *)coll_result_mp_us.moby != (struct Moby *)(s32)moby->parent) {
                moby->class_byte = 1;
                if (moby->state != 1) {
                    moby->position = coll_result_mp_us.pos;
                    moby->position.z = raycast_down_height_us(&moby->position, 0, 0, 0.5f);
                }
            } else if ((struct Moby *)coll_result_mp_us.moby != 0 && coll_result_mp_us.moby->oclass == moby->oclass) {
                vec_sub_ba(&coll_result_mp_us.normal, &moby->position, &coll_result_mp_us.moby->position);
                if (vars->vel.z < -0.16333334f) {
                    moby->class_byte = 1;
                    moby->position = coll_result_mp_us.pos;
                    vec_reflect((f32 *)&v10, (f32 *)vars, (f32 *)&coll_result_mp_us.normal);
                    vec_set_length_us(&v10, &v10, 0.033333335f);
                    vec_set_length_us(&v30, &coll_result_mp_us.normal, 1.0f);
                } else {
                    moby->position = coll_result_mp_us.pos;
                    vec_set_length_us(&t70, &coll_result_mp_us.normal, 0.0026944445f);
                    rate = DEG_TO_RAD(3.0f);
                    vec_add_ba(&moby->position, &moby->position, &t70);
                    vec_reflect((f32 *)vars, (f32 *)vars, (f32 *)&coll_result_mp_us.normal);
                    vec_scale_us((f32 *)vars, vars, 0.4f);
                    vec_set_length_us(&t70, &coll_result_mp_us.normal, 1.0f);
                    vec3_dot_us(&t70, &v30);
                    face_00537B28(moby, &t80.v, &t90, &coll_result_mp_us.normal, rate);
                }
            } else if (((struct Moby *)coll_result_mp_us.moby != 0 && player != 0
                        && (struct Moby *)coll_result_mp_us.moby != (struct Moby *)player->body_moby
                        && (struct Moby *)coll_result_mp_us.moby != (struct Moby *)(s32)moby->parent)
                       || coll_result_mp_us.surface > 0) {
                if (vars->unk_50 != 0 || collision_hit_material_us() == 0 || vars->vel.z < -0.16333334f) {
                    moby->class_byte = 1;
                    *(vu0_q *)&moby->position = *(vu0_q *)&coll_result_mp_us.pos;
                    vec_reflect((f32 *)&v10, (f32 *)vars, (f32 *)&coll_result_mp_us.normal);
                    vec_set_length_us(&v10, &v10, 0.033333335f);
                    vec_set_length_us(&v30, &coll_result_mp_us.normal, 1.0f);
                } else {
                    if ((struct Moby *)coll_result_mp_us.moby != 0) {
                        grab = moby_moving_collision_us((struct Moby *)coll_result_mp_us.moby);
                    }
                    moby->position = coll_result_mp_us.pos;
                    vec_set_length_us(&t70, &coll_result_mp_us.normal, 0.0026944445f);
                    vec_add_ba(&moby->position, &moby->position, &t70);
                    tA0 = vars->vel;
                    vec_reflect((f32 *)vars, (f32 *)vars, (f32 *)&coll_result_mp_us.normal);
                    vec_scale_us((f32 *)vars, vars, 0.6f);
                    vars->vel.z *= 0.5f;
                    if (vars->unk_6C == 0.0f) {
                        f32 a;
                        vars->unk_6C = fabs_asm(tA0.z) * 2.0f;
                        a = -DEG_TO_RAD(135.0f);
                        if (0.0f < tA0.z) {
                            a = DEG_TO_RAD(45.0f);
                        }
                        vars->unk_70 = a;
                        vars->frame_count = frame_count_mp_us;
                    }
                    vec_set_length_us(&t70, &coll_result_mp_us.normal, 1.0f);
                    if (vec3_dot_us(&t70, &v30) > 0.707f && tA0.z < 0.0f) {
                        f32 h = raycast_down_height_us(&moby->position, 0, 0, 0.5f);
                        if (moby->position.z < h) {
                            moby->position.z = h;
                        }
                        vars->vel.z = -vars->vel.z;
                        if (vec_length_us(vars) < 0.008333334f || grab != 0) {
                            qzero(&vars->vel);
                            moby->state |= 4;
                            if (moby->cur_seq != 2) {
                                moby_anim_blend_us(moby, 2, 0, 10);
                            }
                            moby->collision = ((struct MobyClass *)moby->pclass)->collision;
                            moby->ray_coll = 0;
                            if ((struct Moby *)coll_result_mp_us.moby != 0 && grab != 0) {
                                vars->moby = (struct Moby *)coll_result_mp_us.moby;
                            }
                        }
                    }
                    rate = DEG_TO_RAD(3.0f);
                    face_00537B28(moby, &t80.v, &t90, &coll_result_mp_us.normal, rate);
                }
            }
        }
    } else if (moby->state & 4) {
        f32 h;
        s32 flag;

        approach_float_us(&moby->scale, ((struct MobyClass *)moby->pclass)->scale * 1.25f, ((struct MobyClass *)moby->pclass)->scale * 0.05f);
        h = raycast_down_height_us(&moby->position, 0, 0, 0.5f);
        if (vars->moby != 0) {
            struct Moby *o = vars->moby;
            if (o->state == 0xFE || vars->moby->state == 0xFD) {
                moby->class_byte = 1;
                vars->moby = 0;
            } else if ((struct Moby *)coll_result_mp_us.moby != 0) {
                grab = moby_moving_collision_us((struct Moby *)coll_result_mp_us.moby);
                if (grab != 0) {
                    moby_carry_pose((s32)moby, (u8 *)vars->moby, (vu0_q *)&moby->position, (vu0_q *)&moby->rotation,
                                      (vu0_q *)&moby->position, (vu0_q *)&moby->rotation);
                }
            }
            if (grab == 0) {
                detach_00537B28(moby, vars);
                vars->moby = 0;
            }
        } else if (!(moby->state & 0x10)) {
            if (moby->position.z - h < 0.011111111f) {
                moby->position.z = h;
                vars->unk_34 = 0;
                if ((struct Moby *)coll_result_mp_us.moby != 0 && moby_moving_collision_us((struct Moby *)coll_result_mp_us.moby) != 0) {
                    vars->moby = (struct Moby *)coll_result_mp_us.moby;
                }
            } else {
                detach_00537B28(moby, vars);
            }
        }

        flag = 0;
        if (vars->moby2 != 0) {
            u8 *r = (u8 *)moby_get_guber(vars->moby2);
            u8 *q = 0;
            if (r != 0 && (r[3] & 0xF) == 0) {
                q = r;
            }
            if (q != 0) {
                if ((decode_00537B28(q + 0x19E6, (MineDecodeBufferMp *)&t70) ^ 0x14) == 0
                    || (decode_00537B28(q + 0x19E4, (MineDecodeBufferMp *)&t70) ^ 0x7A) == 0) {
                    flag = 1;
                }
            }
        }
        if (vars->moby2 == 0 || vars->moby2->state == 0xFE || vars->moby2->state == 0xFD || flag != 0
            || !(vars->moby2->mode_flags & 0x1000)) {
            if (moby->state & 0x10) {
                detach_00537B28(moby, vars);
                vars->moby2 = 0;
            }
        }
        if (vars->moby2 != 0 && (moby->state & 0x10)) {
            struct MpWeaponTable *row;

            *(vu0_q *)&t80 = *(vu0_q *)&moby->position;
            if (sound_slot_is_playing_mp((s32)moby, vars->slot) == 0) {
                vars->slot = moby_play_sound_mp(1, 4, moby);
            }
            vars->unk_40 += 0.0022222223f;
            if (vars->unk_40 > 0.13333334f) {
                vars->unk_40 = 0.13333334f;
            }
            if (vars->unk_52 == 1) {
                moby->position.z += 0.05f;
                if (timer_tick_us(&vars->timer)) {
                    vars->timer = 7;
                    vars->unk_52 = 2;
                }
            } else if (vars->unk_52 == 2) {
                moby->position.z -= 0.05f;
                if (timer_tick_us(&vars->timer)) {
                    vars->unk_52 = 0;
                }
            }
            vec_sub_ba(&t70, &vars->moby2->position, &moby->position);
            vec_set_length_us(&t70, &t70, vars->unk_40);
            vec_add_ab(&moby->position, &moby->position, &t70);
            if (player != 0 ? hero_weapon_upgraded_mp_us(player, 6) : hero_weapon_upgraded_mp_us(hero_local_get_us(0), 6)) {
                row = mp_weapon_table_us + mp_weapon_table_us[6].mp_weapon_index2;
            } else {
                row = mp_weapon_table_us;
                row += 6;
            }
            damage_info_fill(&hb, (s32)moby, 0x30001, row->damage, &t70);
            if (vars->unk_51 != 0) {
                hb.unk_19 = 3;
            }
            t90 = moby->position;
            t90.z += 0.35f;
            if (ball_damage_us(&t90, 0x10, moby, &hb, 0.35f) && (struct Moby *)coll_result_mp_us.moby != 0
                && (coll_result_mp_us.moby->mode_flags & 0x1000)
                && coll_result_mp_us.moby->oclass != 0x363 && coll_result_mp_us.moby->oclass != 0x1099
                && coll_result_mp_us.moby->oclass != 0x458 && coll_result_mp_us.moby->oclass != 0x365
                && coll_result_mp_us.moby->oclass != 0x367) {
                moby->class_byte = 1;
            }
            t90 = moby->position;
            t90.z += 0.25f;
            if (coll_sphere_push(&t90, 0, moby, 0.25f)) {
                vec_sub_ba(&tA0, &coll_result_mp_us.corrected, &t90);
                vec_add_ba(&moby->position, &moby->position, &tA0);
            }
            if (timer_tick_us(&vars->timer2)) {
                moby->class_byte = 1;
            }
        }
        moby_wobble(moby, &vars->unk_60, &vars->unk_64, DEG_TO_RAD(30.0f), DEG_TO_RAD(30.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(17.0f) * NTSC_FRAME_TIME);
        if (moby->state & 4) {
            vec_sub_ba(&t80, &moby->position, &saved);
            *(vu0_q *)&t70 = *(vu0_q *)&t80;
            vars->vel = t70;
        }
    }
    if (moby->class_byte != 0 && player != 0) {
        dist = vec_distance_xy_us(&moby->position, &player->camera_pos);
        if (vars->unk_50 == 0) {
            s32 r;
            struct MpWeaponTable *row;
            f32 f;

            r = ball_damage_us(&moby->position, 0x10, moby, 0, vars->unk_51 != 0 ? D_L39_0024AEA8 : 2.0f);
            row = row_00537B28(player, 6);
            f = row->damage;
            t70 = moby->position;
            blast_damage_apply(moby, &t70, coll_query_moby_list_us, r, vars->unk_51 != 0 ? (struct Moby *)(s32)moby->parent : 0, 0x1010001, 4, 3, -1,
                              vars->unk_51 != 0 ? hover_vehicle_bomb_damage_us : f, 0.25f, 1.5f);
        }
        if (vars->unk_50 != 0) {
            f32 gz;
            s32 i;
            s32 j;
            s32 k;
            s32 r;
            s32 g;
            s32 b;

            t70 = moby->position;
            t70.z += 3.5f;
            gz = raycast_down_height_us(&t70, 0, 0, 0.5f);
            for (i = 0; i < 150; i++) {
                *(vu0_q *)&t90 = 0;
                t90.x = rand_range_mp_us(-1.0f, 1.0f);
                t90.y = rand_range_mp_us(-1.0f, 1.0f);
                t90.z = rand_range_mp_us(-0.5f, -2.0f);
                *(vu0_q *)&t80 = *(vu0_q *)&t90;
                vec_set_length_us(&t80, &t80, rand_range_mp_us(0.06666667f, 0.13333334f));
                particle_type_34_spawn_mp_us(&moby->position, t80.xyz, rand_range_mp_us(0.05f, 0.1f) * 210000.0f, gz, 0x88A0A0A0);
            }
            r = 0x60;
            g = 0x60;
            b = 0x7F;
            for (j = 0; j < 150; j++) {
                f32 rr;
                f32 ang;
                *(vu0_q *)&t90 = 0;
                t90.x = rand_range_mp_us(-0.012500001f, 0.012500001f);
                t90.y = rand_range_mp_us(-0.012500001f, 0.012500001f);
                t90.z = rand_range_mp_us(0.06666667f, 0.26666668f);
                *(vu0_q *)&t80 = *(vu0_q *)&t90;
                rr = rand_range_mp_us(0.0f, 0.35f);
                ang = rand_angle_mp_us();
                t90.x = fast_cos_us(ang) * rr;
                t90.y = fast_sin_us(ang) * rr;
                t90.z = 0.0f;
                vec_add_ba(&t90, &t90, &moby->position);
                t90.z = gz + 0.5f;
                t80.v.z -= rr * NTSC_FRAME_TIME * 8.0f;
                particle_type_64_spawn_mp(&t90, &t80, 0, rand_range_mp_us(0.35f, 1.25f), gz, 0.0055555557f, ((0x16 << 24) | (b << 16) | (g << 8) | r), ((b << 16) | (g << 8) | r), 1);
            }
            for (k = 0; k < 20; k++) {
                s32 ca;
                s32 cb;
                f32 size;
                s32 life;
                ca = colour_lerp_forward(0x7F000000, ((0x7F << 24) | (b << 16) | (g << 8) | r), rand_range_mp_us(0.25f, 1.0f));
                cb = colour_lerp_forward(0, (((b / 2) << 16) | ((g / 2) << 8) | (r / 2)), rand_range_mp_us(0.5f, 1.0f));
                t90.x = rand_range_mp_us(-3.0f, 3.0f);
                t90.y = rand_range_mp_us(-3.0f, 3.0f);
                t90.z = rand_range_mp_us(0.06666667f, 0.23333335f);
                vec_set_length_us(&t90, &t90, rand_range_mp_us(1.5f, 3.0f) * NTSC_FRAME_TIME);
                t90.z = rand_range_mp_us(3.0f, 6.0f) * NTSC_FRAME_TIME;
                *(vu0_q *)&t80 = *(vu0_q *)&moby->position;
                t80.v.z = gz;
                ca = colour_swap_channels(ca, 0);
                cb = colour_swap_channels(cb, 0);
                size = rand_range_mp_us(31500.002f, 52500.0f);
                life = rand_int_mp_us(90, 150);
                particle_spawn_fire_smoke_us((vu0_q *)&t80, (vu0_q *)&t90, ca, cb, size, life, 1, *particle_texture_table_mp_us[11], -1, 0);
            }
        } else {
            mine_blast_spawn_us(&moby->position, vars->unk_51 != 0 ? D_L39_0024AEAC : 1.0f, 2.0f, 1.0f, 0, 1.4f, 0x7F, 0x30,
                              mine_blast_duration_a_us, mine_blast_duration_b_us, 0);
        }
        moby->class_byte = 0;
        moby_play_sound_mp(2, 0, moby);
        if (player != 0 && player->is_local != 0) {
            struct GameCamera *e = &mp_game_cameras_us[player->local_player];
            if (dist < 8.0f) {
                *(f32 *)&e->shake[0][0] = 0.55f - dist * 0.0225f;
            } else {
                *(f32 *)&e->shake[0][0] = 0.100000024f;
            }
            (mp_game_cameras_us + player->local_player)->shake[0][2] = 65;
            (mp_game_cameras_us + player->local_player)->shake[0][3] = 0;
        }
        RemoveMobyFromIndexList((s32)moby, player_mine_lists_mp_us[player->player_index]);
        moby_remove_us((s32)moby);
    } else {
        blob_shadow_add(moby, 0.25f);
    }
    }
}
/* localdecomp:end func_L39_00537398 */
