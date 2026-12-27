#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"
#include "names/variants/levels/shared/weapons/mine_update_mp.h"
#include "structs/mp_hero.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"
#include "structs/sound.h"
#include "structs/camera.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_weapons.h"
#include "structs/weapons_types.h"

/* declared by functions of L39_00537998.c, which this file was cut from */
extern f32 rand_range_mp(f32, f32);
extern s32 frame_count_mp;

/* localdecomp:start func_L39_00537B28 */
#include "vu0.h"

typedef struct MineShotVarsMp MineShotVarsMp;

typedef struct MineShotMobyMp {
    u8 pad0[0x10];
    vu0_v4 pos;              /* 0x10 */
    u8 unk_20;                  /* 0x20 */
    u8 pad21[3];
    u8 *cls;                 /* 0x24 */
    u8 pad28[4];
    u8 unk_2C[8];               /* 0x2C */
    u16 unk_34;                 /* 0x34 */
    u8 pad36[0xD];
    u8 unk_43;                  /* 0x43 */
    u8 pad44[0x24];
    MineShotVarsMp *vars;        /* 0x68 */
    u8 pad6C[0x2C];
    s32 collision;                 /* 0x98 */
    s32 unk_9C;                 /* 0x9C */
    u8 padA0[0xA];
    s16 unk_AA;                 /* 0xAA */
    u8 padAC[0xC];
    s32 unk_B8;                 /* 0xB8 */
    u8 unk_BC;                  /* 0xBC */
    u8 padBD[0x33];
    f32 angle;                 /* 0xF0 */
    f32 angle2;                 /* 0xF4 */
    f32 angle3;                 /* 0xF8 */
} MineShotMobyMp;

struct MineShotVarsMp {
    vu0_v4 vel;              /* 0x00 */
    u8 pad10[0x24];
    s16 unk_34;                 /* 0x34 */
    u8 pad36[0xA];
    f32 unk_40;                 /* 0x40 */
    u8 pad44[4];
    s32 unk_48;                 /* 0x48 */
    MineShotMobyMp *moby;         /* 0x4C */
    u8 unk_50;                  /* 0x50 */
    u8 unk_51;                  /* 0x51 */
    s16 unk_52;                 /* 0x52 */
    MineShotMobyMp *moby2;         /* 0x54 */
    s32 unk_58;                 /* 0x58 */
    u8 pad5C[4];
    u8 phase[4];               /* 0x60 */
    u8 turn[4];               /* 0x64 */
    s32 slot;                 /* 0x68 */
    f32 unk_6C;                 /* 0x6C */
    f32 unk_70;                 /* 0x70 */
    s32 frame_count;                 /* 0x74 */
    u8 pad78[4];
    u16 mp_player_object_index;                 /* 0x7C */
};

typedef struct {
    vu0_v4 vel;
    MineShotMobyMp *moby;
    s32 unk_14;
    u8 unk_18;
    u8 unk_19;
    u16 unk_1A;
    f32 damage;
    s32 unk_20;
    s32 unk_24;
    s32 frame_count;
    s32 unk_2C;
} __attribute__((aligned(16))) A_00537B28;


extern u8 *mp_player_objects[8] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024CE20, 32");
extern f32 hover_bomb_gravity;
extern f32 hover_vehicle_bomb_damage;
__asm__(".extern D_L39_0024AD94, 4");
extern f32 hover_vehicle_bomb_blast_radius;
__asm__(".extern D_L39_0024AD98, 4");
extern f32 D_L39_0024AD9C;
__asm__(".extern D_L39_0024AD9C, 4");
extern s16 mine_blast_duration_a;
__asm__(".extern D_L39_0024ADA0, 2");
extern s16 mine_blast_duration_b;
__asm__(".extern D_L39_0024ADA4, 2");
extern s32 mp_water_tiles;
__asm__(".extern D_L39_0024CAF0, 4");
extern s32 mp_water_tile_count;
extern struct MpWeaponTable mp_weapon_table[];
extern struct CollResult coll_result;
extern u8 mp_sound_state[];
extern u8 hero_value_decode_table[];
extern void *coll_query_moby_list[];
extern struct GameCamera mp_game_cameras[];
extern s16 player_mine_lists_mp[][64];
extern u8 *particle_texture_table[];

extern void mine_thrown_update_mp(MineShotMobyMp *);
/* `team_can_damage_moby` is defined later in this file with struct types of its own: a per-function alias */
extern s32 team_can_damage_moby(s32, MineShotMobyMp *, void *);
extern s32 hero_weapon_upgraded_mp(void *, s32);
extern void set_vector_length_xy(void *, void *, f32);
extern s32 coll_line(f32 *, u8 *, s32, u8 *, s32);
extern void damage_queue(void *, void *);
extern void vec_reflect(f32 *, f32 *, f32 *);
extern void vec_set_length(void *, void *, f32);
extern s32 collision_hit_material(void);
extern void water_grid_disturb(s32, s32, s32, f32, f32, f32, f32);
extern u8 *fx_ring_spawn_level(void *, s32, f32, f32);
extern f32 rand_angle_mp(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 rand_int_mp(s32, s32);
extern s32 rand_below_mp(s32);
extern void particle_spawn_falling(void *, void *, s32, s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern struct Moby *moby_moving_collision(MineShotMobyMp *);
extern void vec_scale(f32 *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_l39_approach(f32, f32, f32);
extern void approach_float(void *, f32, f32);
extern void moby_carry_pose(void *, void *, void *, void *, void *, void *);
extern void sound_stop_mp(s32);
extern s32 moby_get_guber(void *);
extern s32 sound_slot_is_playing_mp(void *, s32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern s32 timer_tick(void *);
extern u8 *hero_local_get(s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 ball_damage(void *, s32, void *, void *, f32);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void moby_wobble(void *, void *, void *, f32, f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern void blast_damage_apply(void *, void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void particle_type_34_spawn_mp(void *, void *, f32, f32, s32);
extern void particle_type_64_spawn_mp(void *, void *, s32, f32, f32, f32, s32, s32, s32);
extern s32 colour_lerp_forward(s32, s32, f32);
extern s32 colour_swap_channels(s32, s32);
extern void particle_spawn_with_velocity_mp(void *, void *, s32, s32, f32, s32, s32, s32, s32, s32);
extern void mine_blast_spawn(void *, f32, f32, f32, s32, f32, u8, u8, s16, s16, s32);
extern void RemoveMobyFromIndexList(void *, s16 *);
extern void moby_remove(void *);
extern void blob_shadow_add(void *, f32);

/* Reads a scrambled value of the player, using buf as work space: returns 0 when the byte at p
   is 0, otherwise the word rebuilt from the table `hero_value_decode_table`. */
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
        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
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
    s = fast_cos(moby->rotation.z);
    c = fast_sin(moby->rotation.z);
    e->x = d->x * s + d->y * c;
    s = fast_cos(moby->rotation.z);
    c = fast_sin(moby->rotation.z);
    e->y = d->y * s - d->x * c;
    e->z = d->z;
    moby->rotation.x = angle_l39_approach(moby->rotation.x, -fast_atan2(sqrt_asm(e->x * e->x + e->z * e->z), e->y), rate);
    moby->rotation.y = angle_l39_approach(moby->rotation.y, fast_atan2(e->z, e->x), rate);
}

/* Puts a stuck shot back into flight: stops its sound, sets the arming timer to 100 and clears
   its vertical speed. */
static __inline__ void detach_00537B28(struct Moby *moby, MineShotVarsMp *vars) {
    moby->state = 1;
    if (vars->slot != -1) {
        struct SoundSlot *e = mp_sound_state + vars->slot * 128;
        if (e->owner == moby && e->state != 0) {
            sound_stop_mp(vars->slot);
        }
    }
    vars->slot = -1;
    vars->unk_34 = 100;
    vars->vel.z = 0.0f;
}

/* Returns the weapon table entry for item item_id of the player, or the upgraded entry it links
   to when the player has the upgrade. */
static __inline__ struct MpWeaponTable *row_00537B28(struct MpHero *player, s32 item_id) {
    struct MpWeaponTable *e;

    if (hero_weapon_upgraded_mp(player, item_id)) {
        e = &mp_weapon_table[((struct MpWeaponTable *)((u8 *)mp_weapon_table + (item_id << 7)))->mp_weapon_index2];
    } else {
        e = (struct MpWeaponTable *)((u8 *)mp_weapon_table + (item_id << 7));
    }
    return e;
}

/* Per-tick update of a shot (class 0x1099, probably a mine). Shots not lobbed by a vehicle or
   turret go to `mine_thrown_update_mp`. A lobbed one falls under gravity, damages what it hits, sinks
   in water, bounces or sticks, homes on a target, and finally explodes with particles and is
   removed. */
void mine_update_mp(struct Moby *moby) {
    MineShotVarsMp *pvars;

    pvars = moby->pvar;
    if (pvars->unk_51 == 0) {
        mine_thrown_update_mp(moby);
        return;
    }
    {
    struct MpHero *player;
    struct Moby *moving_surface;
    vu0_v4 v10 = { 0.0f, 0.0f, 0.040000003f, 0.0f };
    vu0_v4 prev_pos;
    vu0_v4 v30 = { 0.0f, 0.0f, 1.0f, 0.0f };
    A_00537B28 damage;
    vu0_v4 t70;
    vu0_v4 t80;
    vu0_v4 t90;
    vu0_v4 tA0;
    A_00537B28 homing_damage;
    f32 player_dist;
    f32 turn_rate;

    moving_surface = 0;
    if (pvars->mp_player_object_index >= 8) {
        moby_remove(moby);
        return;
    }
    player = mp_player_objects[(s16)pvars->mp_player_object_index];
    moby->mode_flags &= ~0x100;
    prev_pos = moby->position;
    if (!(moby->state & 4) && pvars->unk_51 != 0) {
        vec_add_ab(&moby->position, &moby->position, &pvars->vel);
        pvars->vel.z -= hover_bomb_gravity;
    }
    damage.moby = moby;
    damage.unk_14 = 0x1030001;
    if (pvars->unk_51 != 0) {
        damage.damage = hover_vehicle_bomb_damage;
    } else {
        damage.damage = row_00537B28(player, 6)->damage;
    }
    damage.unk_20 = 1;
    damage.vel = pvars->vel;
    set_vector_length_xy(&damage, &damage, 1.0f);
    damage.vel.w = 5627.9248f;
    damage.unk_18 = 2;
    damage.unk_19 = 3;
    damage.unk_1A = moby->oclass;
    damage.vel.z = 1.0f;
    if (pvars->unk_51 != 0) {
        damage.frame_count = pvars->frame_count;
    }

    if (!(moby->state & 4) && coll_line((f32 *)&prev_pos, (u8 *)&moby->position, 0x10, (u8 *)moby, 0)) {
        if ((s32)moby->parent == (s32)(struct MineShotMobyMp *)coll_result.moby && pvars->unk_51 != 0) {
            return;
        }
        if (team_can_damage_moby(player->team, (struct MineShotMobyMp *)coll_result.moby, 0)) {
            damage_queue((struct MineShotMobyMp *)coll_result.moby, &damage);
        }
        if (pvars->unk_51 != 0) {
            moby->class_byte = 1;
            moby->position = coll_result.pos;
            vec_reflect((f32 *)&v10, (f32 *)pvars, (f32 *)&coll_result.normal);
            vec_set_length(&v10, &v10, 0.040000003f);
            vec_set_length(&v30, &coll_result.normal, 1.0f);
        }
        if (pvars->unk_50 == 0 && collision_hit_material() == 0 && pvars->vel.z < 0.0f) {
            u8 *fx;
            s32 i;
            s32 n;

            water_grid_disturb(mp_water_tiles, mp_water_tile_count, 1, moby->position.x, moby->position.y, 0.5f, -0.35f);
            qzero(&pvars->vel);
            pvars->unk_50 = 1;
            pvars->vel.z = -0.030000001f;
            t70.x = moby->position.x;
            t70.y = moby->position.y;
            t70.z = coll_result.pos.z;
            fx = fx_ring_spawn_level(&t70, 3, 2.0f, 1.025f);
            if (fx != 0) {
                fx[0x23] = 0x70;
            }
            for (i = 0; i < 16; i++) {
                f32 ang = rand_angle_mp();
                f32 r = rand_range_mp(0.0f, 0.060000002f);
                t80.x = fast_cos(ang) * r;
                t80.y = fast_sin(ang) * r;
                t80.z = rand_range_mp(0.060000002f, 0.13000001f);
                n = rand_int_mp(0x5A, 0x78);
                particle_spawn_falling(&t70, &t80, rand_below_mp(2), n);
            }
        } else if (pvars->unk_50 != 0 || collision_hit_material() != 0) {
            if ((struct MineShotMobyMp *)coll_result.moby != 0
                && team_can_damage_moby(player->team, (struct MineShotMobyMp *)coll_result.moby, 0)
                && ((struct MineShotMobyMp *)coll_result.moby)->unk_AA != moby->oclass
                && player != 0
                && (struct MineShotMobyMp *)coll_result.moby != (struct MineShotMobyMp *)player->body_moby
                && (struct MineShotMobyMp *)coll_result.moby != (MineShotMobyMp *)(s32)moby->parent) {
                moby->class_byte = 1;
                if (moby->state != 1) {
                    moby->position = coll_result.pos;
                    moby->position.z = raycast_down_height_front(&moby->position, 0, 0, 0.5f);
                }
            } else if ((struct MineShotMobyMp *)coll_result.moby != 0 && ((struct MineShotMobyMp *)coll_result.moby)->unk_AA == moby->oclass) {
                vec_sub_ba(&coll_result.normal, &moby->position, &((struct MineShotMobyMp *)coll_result.moby)->pos);
                if (pvars->vel.z < -0.19600002f) {
                    moby->class_byte = 1;
                    moby->position = coll_result.pos;
                    vec_reflect((f32 *)&v10, (f32 *)pvars, (f32 *)&coll_result.normal);
                    vec_set_length(&v10, &v10, 0.040000003f);
                    vec_set_length(&v30, &coll_result.normal, 1.0f);
                } else {
                    moby->position = coll_result.pos;
                    vec_set_length(&t70, &coll_result.normal, 0.0038800002f);
                    turn_rate = 0.05235988f;
                    vec_add_ba(&moby->position, &moby->position, &t70);
                    vec_reflect((f32 *)pvars, (f32 *)pvars, (f32 *)&coll_result.normal);
                    vec_scale((f32 *)pvars, pvars, 0.4f);
                    vec_set_length(&t70, &coll_result.normal, 1.0f);
                    vec3_dot(&t70, &v30);
                    face_00537B28(moby, &t80, &t90, &coll_result.normal, turn_rate);
                }
            } else if (((struct MineShotMobyMp *)coll_result.moby != 0 && player != 0
                        && (struct MineShotMobyMp *)coll_result.moby != (struct MineShotMobyMp *)player->body_moby
                        && (struct MineShotMobyMp *)coll_result.moby != (MineShotMobyMp *)(s32)moby->parent)
                       || coll_result.count > 0) {
                if (pvars->unk_50 != 0 || collision_hit_material() == 0 || pvars->vel.z < -0.19600002f) {
                    moby->class_byte = 1;
                    *(vu0_q *)&moby->position = *(vu0_q *)&coll_result.pos;
                    vec_reflect((f32 *)&v10, (f32 *)pvars, (f32 *)&coll_result.normal);
                    vec_set_length(&v10, &v10, 0.040000003f);
                    vec_set_length(&v30, &coll_result.normal, 1.0f);
                } else {
                    if ((struct MineShotMobyMp *)coll_result.moby != 0) {
                        moving_surface = moby_moving_collision((struct MineShotMobyMp *)coll_result.moby);
                    }
                    moby->position = coll_result.pos;
                    vec_set_length(&t70, &coll_result.normal, 0.0038800002f);
                    vec_add_ba(&moby->position, &moby->position, &t70);
                    tA0 = pvars->vel;
                    vec_reflect((f32 *)pvars, (f32 *)pvars, (f32 *)&coll_result.normal);
                    vec_scale((f32 *)pvars, pvars, 0.6f);
                    pvars->vel.z *= 0.5f;
                    if (pvars->unk_6C == 0.0f) {
                        f32 a;
                        pvars->unk_6C = fabs_asm(tA0.z) * 2.0f;
                        a = -2.3561945f;
                        if (0.0f < tA0.z) {
                            a = 0.7853982f;
                        }
                        pvars->unk_70 = a;
                        pvars->frame_count = frame_count_mp;
                    }
                    vec_set_length(&t70, &coll_result.normal, 1.0f);
                    if (vec3_dot(&t70, &v30) > 0.707f && tA0.z < 0.0f) {
                        f32 h = raycast_down_height_front(&moby->position, 0, 0, 0.5f);
                        if (moby->position.z < h) {
                            moby->position.z = h;
                        }
                        pvars->vel.z = -pvars->vel.z;
                        if (vec_length(pvars) < 0.010000001f || moving_surface != 0) {
                            qzero(&pvars->vel);
                            moby->state |= 4;
                            if (moby->cur_seq != 2) {
                                moby_anim_blend(moby, 2, 0, 10);
                            }
                            moby->collision = ((struct MobyClass *)moby->pclass)->collision;
                            moby->ray_coll = 0;
                            if ((struct MineShotMobyMp *)coll_result.moby != 0 && moving_surface != 0) {
                                pvars->moby = (struct MineShotMobyMp *)coll_result.moby;
                            }
                        }
                    }
                    turn_rate = 0.05235988f;
                    face_00537B28(moby, &t80, &t90, &coll_result.normal, turn_rate);
                }
            }
        }
    } else if (moby->state & 4) {
        f32 h;
        s32 flag;

        approach_float(&moby->scale, ((struct MobyClass *)moby->pclass)->scale * 1.25f, ((struct MobyClass *)moby->pclass)->scale * 0.05f);
        h = raycast_down_height_front(&moby->position, 0, 0, 0.5f);
        if (pvars->moby != 0) {
            struct Moby *o = pvars->moby;
            if (o->state == 0xFE || pvars->moby->unk_20 == 0xFD) {
                moby->class_byte = 1;
                pvars->moby = 0;
            } else if ((struct MineShotMobyMp *)coll_result.moby != 0) {
                moving_surface = moby_moving_collision((struct MineShotMobyMp *)coll_result.moby);
                if (moving_surface != 0) {
                    moby_carry_pose(moby, pvars->moby, &moby->position, &moby->rotation.x, &moby->position, &moby->rotation.x);
                }
            }
            if (moving_surface == 0) {
                detach_00537B28(moby, pvars);
                pvars->moby = 0;
            }
        } else if (!(moby->state & 0x10)) {
            if (moby->position.z - h < 0.016f) {
                moby->position.z = h;
                pvars->unk_34 = 0;
                if ((struct MineShotMobyMp *)coll_result.moby != 0 && moby_moving_collision((struct MineShotMobyMp *)coll_result.moby) != 0) {
                    pvars->moby = (struct MineShotMobyMp *)coll_result.moby;
                }
            } else {
                detach_00537B28(moby, pvars);
            }
        }

        flag = 0;
        if (pvars->moby2 != 0) {
            u8 *r = (u8 *)moby_get_guber(pvars->moby2);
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
        if (pvars->moby2 == 0 || pvars->moby2->unk_20 == 0xFE || pvars->moby2->unk_20 == 0xFD || flag != 0
            || !(pvars->moby2->unk_34 & 0x1000)) {
            if (moby->state & 0x10) {
                detach_00537B28(moby, pvars);
                pvars->moby2 = 0;
            }
        }
        if (pvars->moby2 != 0 && (moby->state & 0x10)) {
            struct MpWeaponTable *row;

            t80 = moby->position;
            if (sound_slot_is_playing_mp(moby, pvars->slot) == 0) {
                pvars->slot = moby_play_sound_mp(1, 4, moby);
            }
            pvars->unk_40 += 0.0032000002f;
            if (pvars->unk_40 > 0.16000001f) {
                pvars->unk_40 = 0.16000001f;
            }
            if (pvars->unk_52 == 1) {
                moby->position.z += 0.060000002f;
                if (timer_tick(&pvars->unk_48)) {
                    pvars->unk_48 = 6;
                    pvars->unk_52 = 2;
                }
            } else if (pvars->unk_52 == 2) {
                moby->position.z -= 0.060000002f;
                if (timer_tick(&pvars->unk_48)) {
                    pvars->unk_52 = 0;
                }
            }
            vec_sub_ba(&t70, &pvars->moby2->pos, &moby->position);
            vec_set_length(&t70, &t70, pvars->unk_40);
            vec_add_ab(&moby->position, &moby->position, &t70);
            if (player != 0 ? hero_weapon_upgraded_mp(player, 6) : hero_weapon_upgraded_mp(hero_local_get(0), 6)) {
                row = mp_weapon_table + mp_weapon_table[6].mp_weapon_index2;
            } else {
                row = mp_weapon_table;
                row += 6;
            }
            damage_info_fill(&homing_damage, moby, 0x30001, row->damage, &t70);
            if (pvars->unk_51 != 0) {
                homing_damage.unk_19 = 3;
            }
            t90 = moby->position;
            t90.z += 0.35f;
            if (ball_damage(&t90, 0x10, moby, &homing_damage, 0.35f) && (struct MineShotMobyMp *)coll_result.moby != 0
                && (((struct MineShotMobyMp *)coll_result.moby)->unk_34 & 0x1000)
                && ((struct MineShotMobyMp *)coll_result.moby)->unk_AA != 0x363 && ((struct MineShotMobyMp *)coll_result.moby)->unk_AA != 0x1099
                && ((struct MineShotMobyMp *)coll_result.moby)->unk_AA != 0x458 && ((struct MineShotMobyMp *)coll_result.moby)->unk_AA != 0x365
                && ((struct MineShotMobyMp *)coll_result.moby)->unk_AA != 0x367) {
                moby->class_byte = 1;
            }
            t90 = moby->position;
            t90.z += 0.25f;
            if (coll_sphere_push(&t90, 0, moby, 0.25f)) {
                vec_sub_ba(&tA0, &coll_result.corrected, &t90);
                vec_add_ba(&moby->position, &moby->position, &tA0);
            }
            if (timer_tick(&pvars->unk_58)) {
                moby->class_byte = 1;
            }
        }
        moby_wobble(moby, pvars->phase, pvars->turn, 0.5235988f, 0.010471976f, 0.0059341197f);
        if (moby->state & 4) {
            vec_sub_ba(&t80, &moby->position, &prev_pos);
            t70 = t80;
            pvars->vel = t70;
        }
    }
    if (moby->class_byte != 0 && player != 0) {
        player_dist = vec_distance_xy(&moby->position, &player->camera_pos);
        if (pvars->unk_50 == 0) {
            s32 r;
            struct MpWeaponTable *row;
            f32 f;

            r = ball_damage(&moby->position, 0x10, moby, 0, pvars->unk_51 != 0 ? hover_vehicle_bomb_blast_radius : 2.0f);
            row = row_00537B28(player, 6);
            f = row->damage;
            t70 = moby->position;
            blast_damage_apply(moby, &t70, coll_query_moby_list, r, pvars->unk_51 != 0 ? (s32)moby->parent : 0, 0x1010001, 4, 3, -1,
                              pvars->unk_51 != 0 ? hover_vehicle_bomb_damage : f, 0.25f, 1.5f);
        }
        if (pvars->unk_50 != 0) {
            f32 gz;
            s32 i;
            s32 j;
            s32 k;
            s32 r;
            s32 g;
            s32 b;

            t70 = moby->position;
            t70.z += 3.5f;
            gz = raycast_down_height_front(&t70, 0, 0, 0.5f);
            for (i = 0; i < 150; i++) {
                *(vu0_q *)&t90 = 0;
                t90.x = rand_range_mp(-1.0f, 1.0f);
                t90.y = rand_range_mp(-1.0f, 1.0f);
                t90.z = rand_range_mp(-0.5f, -2.0f);
                t80 = t90;
                vec_set_length(&t80, &t80, rand_range_mp(0.080000006f, 0.16000001f));
                particle_type_34_spawn_mp(&moby->position, &t80, rand_range_mp(0.05f, 0.1f) * 210000.0f, gz, 0x88A0A0A0);
            }
            r = 0x60;
            g = 0x60;
            b = 0x7F;
            for (j = 0; j < 150; j++) {
                f32 rr;
                f32 ang;
                *(vu0_q *)&t90 = 0;
                t90.x = rand_range_mp(-0.015000001f, 0.015000001f);
                t90.y = rand_range_mp(-0.015000001f, 0.015000001f);
                t90.z = rand_range_mp(0.080000006f, 0.32000002f);
                t80 = t90;
                rr = rand_range_mp(0.0f, 0.35f);
                ang = rand_angle_mp();
                t90.x = fast_cos(ang) * rr;
                t90.y = fast_sin(ang) * rr;
                t90.z = 0.0f;
                vec_add_ba(&t90, &t90, &moby->position);
                t90.z = gz + 0.5f;
                t80.z -= rr * 0.020000001f * 8.0f;
                particle_type_64_spawn_mp(&t90, &t80, 0, rand_range_mp(0.35f, 1.25f), gz, 0.008f, ((0x16 << 24) | (b << 16) | (g << 8) | r), ((b << 16) | (g << 8) | r), 1);
            }
            for (k = 0; k < 20; k++) {
                s32 ca;
                s32 cb;
                f32 life;
                s32 n;
                ca = colour_lerp_forward(0x7F000000, ((0x7F << 24) | (b << 16) | (g << 8) | r), rand_range_mp(0.25f, 1.0f));
                cb = colour_lerp_forward(0, (((b / 2) << 16) | ((g / 2) << 8) | (r / 2)), rand_range_mp(0.5f, 1.0f));
                t90.x = rand_range_mp(-3.0f, 3.0f);
                t90.y = rand_range_mp(-3.0f, 3.0f);
                t90.z = rand_range_mp(0.080000006f, 0.28000003f);
                vec_set_length(&t90, &t90, rand_range_mp(1.5f, 3.0f) * 0.020000001f);
                t90.z = rand_range_mp(3.0f, 6.0f) * 0.020000001f;
                t80 = moby->position;
                t80.z = gz;
                ca = colour_swap_channels(ca, 0);
                cb = colour_swap_channels(cb, 0);
                life = rand_range_mp(31500.002f, 52500.0f);
                n = rand_int_mp(0x4B, 0x7D);
                particle_spawn_with_velocity_mp(&t80, &t90, ca, cb, life, n, 1, *particle_texture_table[11], -1, 0);
            }
        } else {
            mine_blast_spawn(&moby->position, pvars->unk_51 != 0 ? D_L39_0024AD9C : 1.0f, 2.0f, 1.0f, 0, 1.4f, 0x7F, 0x30,
                              mine_blast_duration_a, mine_blast_duration_b, 0);
        }
        moby->class_byte = 0;
        moby_play_sound_mp(2, 0, moby);
        if (player != 0 && player->is_local != 0) {
            struct GameCamera *e = &mp_game_cameras[player->local_player];
            if (player_dist < 8.0f) {
                *(f32 *)&e->shake[0][0] = 0.55f - player_dist * 0.0225f;
            } else {
                *(f32 *)&e->shake[0][0] = 0.100000024f;
            }
            (mp_game_cameras + player->local_player)->shake[0][2] = 0x36;
            (mp_game_cameras + player->local_player)->shake[0][3] = 0;
        }
        RemoveMobyFromIndexList(moby, player_mine_lists_mp[player->player_index]);
        moby_remove(moby);
    } else {
        blob_shadow_add(moby, 0.25f);
    }
    }
}
/* localdecomp:end func_L39_00537B28 */
