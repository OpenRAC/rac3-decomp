#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"

/* declared by functions of L39_00537998.c, which this file was cut from */
extern f32 rand_range_mp(f32, f32);
extern s32 frame_count_mp;
typedef struct {
    u8 pad0[0xAA];
    s16 hAA;
    u8 padAC[0xBE - 0xAC];
    u8 bBE;
} TeamDamageTargetMoby;
extern s32 moby_get_guber(void *);

/* localdecomp:start func_L39_00539398 */
#include "vu0.h"

struct MineVars;

typedef struct MineMobyClass {
    u8 pad0[0x10];
    s32 i10;
    u8 pad14[0x10];
    f32 f24;
} MineMobyClass;

typedef struct MineMoby {
    u8 pad0[0x10];
    vu0_v4 pos;                         /* 0x10 */
    u8 state;                           /* 0x20 */
    u8 pad21[3];
    MineMobyClass *cls;                  /* 0x24 */
    u8 pad28[4];
    f32 f2C;                            /* 0x2C */
    u8 b30;                             /* 0x30 */
    u8 pad31[3];
    u16 flags;                          /* 0x34 */
    u8 pad36[0x43 - 0x36];
    u8 b43;                             /* 0x43 */
    u8 pad44[0x68 - 0x44];
    struct MineVars *vars;         /* 0x68 */
    u8 pad6C[0x98 - 0x6C];
    s32 i98;                            /* 0x98 */
    s32 i9C;                            /* 0x9C */
    u8 padA0[8];
    u8 bA8;                             /* 0xA8 */
    u8 padA9;
    s16 type;                           /* 0xAA */
    u8 padAC[0xB8 - 0xAC];
    struct MineMoby *parent;       /* 0xB8 */
    u8 bBC;                             /* 0xBC */
    u8 padBD[0xF0 - 0xBD];
    f32 rot[3];                         /* 0xF0 */
} MineMoby;

typedef struct MineVars {
    vu0_v4 vel;                         /* 0x00 */
    u8 pad10[0x10];
    vu0_v4 dir;                         /* 0x20 */
    u8 pad30[4];
    s16 arm_timer;                      /* 0x34 */
    s16 s36;                            /* 0x36 */
    u8 pad38[8];
    f32 homing_speed;                            /* 0x40 */
    u8 pad44[4];
    s32 t48;                            /* 0x48 */
    MineMoby *stuck_to;            /* 0x4C */
    u8 in_water;                        /* 0x50 */
    u8 lobbed;                          /* 0x51 */
    s16 s52;                            /* 0x52 */
    MineMoby *target;              /* 0x54 */
    s32 t58;                            /* 0x58 */
    s32 launch_tick;                    /* 0x5C */
    f32 f60;                            /* 0x60 */
    f32 f64;                            /* 0x64 */
    s32 sound_slot;                     /* 0x68 */
    f32 f6C;                            /* 0x6C */
    f32 f70;                            /* 0x70 */
    s32 i74;                            /* 0x74 */
    u8 pad78[4];
    u16 player_index;                   /* 0x7C */
    s16 shot_id;                        /* 0x7E */
} MineVars;

typedef struct MineOwnerHero {
    u8 pad0[0xE0];
    vu0_v4 vE0;                         /* 0xE0 */
    u8 padF0[0x450 - 0xF0];
    MineMoby *m450;                /* 0x450 */
    u8 pad454[0x1310 - 0x454];
    s32 i1310;                          /* 0x1310 */
    u8 pad1314[0x1A08 - 0x1314];
    unsigned long l1A08;                          /* 0x1A08 */
    u8 pad1A10[4];
    u8 b1A14;                           /* 0x1A14 */
    u8 pad1A15[0x23A0 - 0x1A15];
    vu0_v4 v23A0;                       /* 0x23A0 */
    u8 pad23B0[0x2488 - 0x23B0];
    s16 s2488;                          /* 0x2488 */
    u8 pad248A[0x24C9 - 0x248A];
    u8 b24C9;                           /* 0x24C9 */
    u8 pad24CA[0x2524 - 0x24CA];
    MineMoby *body_moby;               /* 0x2524 */
    u8 pad2528[0x2544 - 0x2528];
    s32 i2544;                          /* 0x2544 */
    s32 team;                           /* 0x2548 */
} MineOwnerHero;

typedef struct MineTargetUnit {
    u8 pad0[3];
    u8 b3;                              /* 0x03 */
    u8 pad4[0x2D8 - 4];
    struct MineTargetUnit *p2D8;          /* 0x2D8 */
    u8 pad2DC[0x19E4 - 0x2DC];
    u8 b19E4;                           /* 0x19E4 */
    u8 pad19E5;
    u8 b19E6;                           /* 0x19E6 */
    u8 pad19E7[0x1A06 - 0x19E7];
    u8 b1A06;                           /* 0x1A06 */
    u8 pad1A07[0x1A14 - 0x1A07];
    u8 b1A14;                           /* 0x1A14 */
} MineTargetUnit;

typedef struct MineCollResult {
    u8 pad0[0x18];
    MineMoby *hit;                 /* 0x18 */
    s32 count;                          /* 0x1C */
    vu0_v4 pos;                         /* 0x20 */
    vu0_v4 v30;                         /* 0x30 */
    vu0_v4 normal;                      /* 0x40 */
} MineCollResult;

typedef struct MineWeaponRow {
    u8 pad0[0x21];
    s8 b21;                             /* 0x21 */
    u8 pad22[0x30 - 0x22];
    f32 f30;                            /* 0x30 */
    u8 pad34[0x80 - 0x34];
} MineWeaponRow;

typedef struct MineDamageRecord {
    MineMoby *owner;               /* 0x00 */
    s32 mask;                           /* 0x04 */
    u8 a;                               /* 0x08 */
    u8 b;                               /* 0x09 */
    u16 type;                           /* 0x0A */
    f32 f0C;                            /* 0x0C */
    s32 i10;                            /* 0x10 */
    s32 i14;                            /* 0x14 */
    s32 i18;                            /* 0x18 */
} MineDamageRecord;

typedef struct MineNetMessage {
    vu0_v4 pos;                         /* 0x00 */
    s32 a;                              /* 0x10 */
    u32 b;                              /* 0x14 */
    s32 c;                              /* 0x18 */
    u8 d;                               /* 0x1C */
} MineNetMessage;

typedef struct MineHomingDamageRecord {
    vu0_v4 v;                           /* 0x00 */
    u8 pad10[9];
    u8 b19;                             /* 0x19 */
    u8 pad1A[0x16];
} MineHomingDamageRecord;

typedef struct MineIncomingDamage {
    u8 pad0[0x20];
    MineMoby *m20;                 /* 0x20 */
} MineIncomingDamage;

typedef union Buf_00539398 {
    u8 b[8];
    u32 w[2];
} Buf_00539398;

typedef struct MineNetState {
    u8 pad0[4];
    s32 i4;                             /* 0x004 */
    u8 pad8[0x128 - 8];
    s32 i128;                           /* 0x128 */
    u8 pad12C[0x170 - 0x12C];
    s32 i170;                           /* 0x170 */
    u8 pad174[0x7D4 - 0x174];
    u8 b7D4;                            /* 0x7D4 */
} MineNetState;

extern MineNetState mp_network_state;
extern u8 mp_sound_state[];
extern u8 hero_value_decode_table[];
extern MineWeaponRow mp_weapon_table[];
extern MineCollResult coll_result;
extern MineMoby *mp_target_mobys[];
extern MineMoby *coll_query_moby_list[];
typedef struct MineCameraShake {
    u8 pad0[0x20];
    f32 f20;                            /* 0x20 */
    u8 pad24[4];
    s32 i28;                            /* 0x28 */
    s32 i2C;                            /* 0x2C */
    u8 pad30[0x460 - 0x30];
} MineCameraShake;

extern MineCameraShake mp_game_cameras[];
extern s32 current_level_mp;
__asm__(".extern D_L39_002412DC, 16");
extern s32 mp_app_channel_1;
__asm__(".extern D_L39_002405AC, 16");
extern s32 mp_water_tile_count;
__asm__(".extern D_L39_0024CAF8, 16");
extern s16 player_mine_lists_mp[][64];
extern s32 mine_coll_line_flags;
__asm__(".extern D_L39_0024ADA8, 4");
extern void *mp_water_tiles;
__asm__(".extern D_L39_0024CAF0, 4");
extern s16 mine_blast_duration_a;
__asm__(".extern D_L39_0024ADA0, 2");
extern s16 mine_blast_duration_b;
__asm__(".extern D_L39_0024ADA4, 2");
extern u8 *mp_player_objects[8] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024CE20, 32");

extern void moby_remove(void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(f32 *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern void vec3_cross(void *, void *, void *);
extern f32 vec_length(void *);
extern f32 vec_distance(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern s32 timer_tick(void *);
extern s32 timer_tick_short(void *);
extern s32 coll_line(f32 *, u8 *, s32, u8 *, s32);
extern s32 ball_damage(void *, s32, f32, void *, void *);
extern s32 collision_hit_material(void);
extern u8 *moby_damage_record(void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern f32 surface_height_at(void *, void *);
extern f32 approach_float(f32 *, f32, f32);
extern u8 *moby_moving_collision(u8 *);
extern void dme_send_app(s32, s32, s32, s32, s32, void *);
extern s32 mine_aim_predict(u8 *, u8 *, u8 *);
extern s32 mine_find_surface(void *, void *, void *);
extern void mine_offset_up(void *, void *, f32);
extern f32 mine_height_of_point(void *, void *);
extern void mine_flatten_velocity(void *);
extern void mine_water_blast_fx(void *);
extern f32 angle_l39_approach(f32, f32, f32);
extern s32 gravity_step_magnetic(void *, void *, void *, s32, f32);
extern s32 rand_below_mp(s32);
extern s32 rand_int_mp(s32, s32);
extern f32 rand_angle_mp(void);
extern void *particle_type_34_spawn_mp(void *, void *, u32, f32, f32);
extern s32 hero_weapon_upgraded_mp(u8 *, s32);
extern u8 *hero_local_get(s32);
extern s32 sound_slot_is_playing_mp(void *, s32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern void sound_stop_mp(s32);
extern void spawn_explosion_effects_mp(void *, void *, void *, f32, f32, s32, s32, s32, f32, f32, f32, f32, s32, f32, s32, s32, s32, s32, s32);
extern u8 *fx_ring_spawn_level(void *, s32, f32, f32);
extern void water_grid_disturb(void *, s32, u32, f32, f32, f32, f32);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern f32 ground_height_under(void *);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_queue(void *, void *);
extern void blob_shadow_add(void *, f32);
extern void *damage_queue_get(void *, s32, s32);
extern void small_blast_spawn(void *, void *, s32, f32, f32);
extern void RemoveMobyFromIndexList(void *, void *);
extern s32 moby_carry_pose(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
extern void moby_wobble(void *, void *, void *, f32, f32, f32);
extern void *particle_spawn_falling(void *, void *, s32, s32);
extern void hero_raise_along_up(void *, void *, void *, f32);
extern void vec_reflect(void *, void *, void *);
extern void mine_blast_spawn(void *, f32, f32, f32, s32, u8, f32, s32, s32, s32, s32);

/* the weapon table row of id, or its upgraded row */
static __inline__ MineWeaponRow *ent_00539398(u8 *p, s32 id) {
    if (hero_weapon_upgraded_mp(p, id)) {
        return &mp_weapon_table[mp_weapon_table[id].b21];
    }
    return &mp_weapon_table[id];
}


/* Returns the network unit of moby if it is a player (unit type 0), else 0. */
static __inline__ MineTargetUnit *live_00539398(void *moby) {
    MineTargetUnit *guber = (MineTargetUnit *)moby_get_guber(moby);
    MineTargetUnit *player = 0;

    if (guber != 0) {
        player = (guber->b3 & 0xF) ? 0 : guber;
    }
    return player;
}

/* Returns the network unit of moby if it is a player (unit type 0), else 0. */
static __inline__ MineTargetUnit *tgt_00539398(void *moby) {
    MineTargetUnit *guber = (MineTargetUnit *)moby_get_guber(moby);
    MineTargetUnit *player = 0;

    if (guber != 0 && !(guber->b3 & 0xF)) {
        player = guber;
    }
    return player;
}

/* Reads a scrambled value of the player: returns 0 when the byte at p is 0, otherwise the word
   rebuilt from the table `hero_value_decode_table`. */
static __inline__ u32 decode_00539398(u8 *p) {
    Buf_00539398 buf;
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
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)p;
    buf.w[1] ^= buf.w[0];
    return buf.w[1];
}

/* Puts a stuck shot back into flight: stops its sound and removes the velocity along its up
   direction. */
static __inline__ void release_00539398(MineMoby *moby, MineVars *pvars) {
    s32 slot;

    moby->state = 1;
    slot = pvars->sound_slot;
    if (slot != -1) {
        u8 *e = mp_sound_state + slot * 128;
        if (*(MineMoby **)(e + 0xDC) == moby && e[0xD0] != 0) {
            sound_stop_mp(slot);
        }
    }
    pvars->sound_slot = -1;
    mine_flatten_velocity(moby);
}


/* Sets d to the world up vector (0, 0, 1, 0). */
static __inline__ void up_00539398(vu0_v4 *d) {
    vu0_q q;
    __asm__("vmr32.xyzw %0, $vf0" : "=j"(q));
    __asm__("sqc2 %1, %0" : "=m"(*d) : "j"(q));
}


/* Per-tick update of a hand-thrown shot (class 0x1099, probably a mine), from the hand through
   flight, sinking in water or sticking to a surface (state bit 4), arming when its timer ends
   (bit 2) and homing on a nearby enemy (bit 0x10) to detonation. Sends network events when it
   lands, picks a target or is destroyed. */
void mine_thrown_update_mp(MineMoby *moby) {
    vu0_v4 grav = { 0.0f, 0.0f, 0.040000003f, 0.0f };
    vu0_v4 prev_pos;
    vu0_v4 dir;
    vu0_v4 up;
    vu0_v4 fwd;
    MineDamageRecord damage;
    vu0_v4 side;
    vu0_v4 hover_offset;
    MineVars *pvars;
    MineOwnerHero *player;
    u8 *moving_surface;
    s32 line_hit;
    f32 f;
    f32 k;

    moving_surface = 0;
    pvars = moby->vars;
    if (pvars->player_index >= 8) {
        moby_remove(moby);
        return;
    }
    player = (MineOwnerHero *)mp_player_objects[(s16)pvars->player_index];
    vec_set_length(&dir, &pvars->dir, 1.0f);
    if (player != 0 && ((player->l1A08 & 0xFFFF0000) != 0 || player->i1310 == 2 || player->s2488 != 0) && moby->state == 0) {
        moby->flags |= 0x41;
    } else {
        moby->flags &= ~0x41;
    }
    if (player == 0 || !((player->m450 != 0 && player->m450->type == 0x1098) || moby->state != 0)) {
        moby_remove(moby);
        return;
    }
    if (moby->parent != 0 && moby->parent->state != 0xFE && moby->parent->state != 0xFD &&
        moby->parent->type == 0x1098 && pvars->s36 == 0 && 0.0f < vec_length(pvars)) {
        mine_aim_predict((u8 *)pvars, (u8 *)moby, (u8 *)moby->parent->vars);
    }
    if (moby->state == 0) {
        MineMoby *p;

        if (player->m450 == 0 || player->m450->type != 0x1098) {
            moby_remove(moby);
        return;
        }
        p = moby->parent;
        if (p == 0 || p->state == 0xFE || p->state == 0xFD) {
            return;
        }
        if (p->type == 0x1098) {
            moby->i98 = 0;
        }
        return;
    }

    moby->flags &= ~0x100;
    prev_pos = moby->pos;
    if (!(moby->state & 4)) {
        if (pvars->in_water == 0) {
            if (gravity_step_magnetic(&pvars->dir, &moby->pos, pvars, pvars->s36 == -1, 0.00472f)) {
                pvars->s36 = -1;
            } else {
                pvars->s36 = 1;
            }
            vec_add_ab(&moby->pos, &pvars->vel, &moby->pos);
        } else {
            pvars->vel.z -= 0.00039200002f;
            if (rand_below_mp(4) == 0) {
                f = surface_height_at(&moby->pos, &up);
                vec_scale((f32 *)&up, pvars, 0.25f);
                particle_type_34_spawn_mp(&moby->pos, &up, 0x88A0A0A0, rand_range_mp(0.05f, 0.1f) * 210000.0f, f);
            }
        }
    }
    damage.owner = moby;
    damage.mask = 0x01030001;
    damage.f0C = ent_00539398((u8 *)player, 6)->f30;
    damage.i10 = 1;
    fwd = pvars->vel;
    if (pvars->s36 == -1) {
        up = pvars->dir;
        vec_set_length(&up, &up, 1.0f);
    } else {
        up_00539398(&up);
    }
    vec_set_length(&fwd, &fwd, 1.0f);
    vec3_cross(&side, &fwd, &up);
    vec3_cross(&fwd, &side, &up);
    vec_set_length(&fwd, &fwd, 1.0f);
    vec_add_ab(&fwd, &fwd, &up);
    fwd.w = 5627.925f;
    damage.a = 2;
    damage.b = 3;
    damage.type = moby->type;
    if ((moby->state & 4) || pvars->arm_timer < 0x5C) {
        if (pvars->s36 == -1) {
            hover_offset = pvars->dir;
        } else {
            up_00539398(&hover_offset);
        }
        vec_set_length(&hover_offset, &hover_offset, 0.4f);
        f = (f32)(frame_count_mp - pvars->i74) / 5.3333335f;
        if (f > 1.0f) {
            f = 1.0f;
        } else if (f < 0.0f) {
            f = 0.0f;
        }
        {
            vu0_v4 t;

            {
                vec_set_length(&t, &hover_offset, pvars->f6C * fast_sin(pvars->f70) * f);
                vec_add_ba(&hover_offset, &hover_offset, &t);
            }
        }
        vec_sub_ab(&moby->pos, &moby->pos, &hover_offset);
    } else {
        qzero(&hover_offset);
    }

    if (!(moby->state & 4)) {
        line_hit = coll_line((f32 *)&prev_pos, (u8 *)&moby->pos, mine_coll_line_flags | 0x10, (u8 *)moby, 0);
        vec_add_ab(&moby->pos, &moby->pos, &hover_offset);
    }
    if (!(moby->state & 4)) {
        if (line_hit != 0) {
            vu0_v4 vel;
            s32 near;
            f32 vz;
            MineMoby *h;

            near = team_can_damage_moby(player->team, (TeamDamageTargetMoby *)coll_result.hit, 0) != 0;
            if (near) {
                damage_queue(coll_result.hit, &fwd);
            }
            vel = pvars->vel;
            if (collision_hit_material() == 2) {
                vu0_v4 n;
{

                vec_set_length(&n, &coll_result.normal, 1.0f);
                vz = vec3_dot(pvars, &n);
            }
} else {
                vz = vel.z;
            }
            if (pvars->in_water == 0 && (collision_hit_material() == 0 || collision_hit_material() == 0xD || collision_hit_material() == 0xB) && vz < 0.0f) {
                vu0_v4 sp;
                vu0_v4 off;
                u8 *fx;
                s32 i;
                f32 ang;
                f32 r;
                s32 n;
{

                water_grid_disturb(mp_water_tiles, mp_water_tile_count, 1, moby->pos.x, moby->pos.y, 0.5f, -0.35f);
                qzero(&pvars->vel);
                pvars->in_water = 1;
                pvars->vel.z = -0.030000001f;
                sp.x = moby->pos.x;
                sp.y = moby->pos.y;
                sp.z = coll_result.pos.z;
                fx = fx_ring_spawn_level(&sp, 3, 2.0f, 1.025f);
                if (fx != 0) {
                    fx[0x23] = 0x70;
                }
                for (i = 0; i < 16; i++) {
                    ang = rand_angle_mp();
                    r = rand_range_mp(0.0f, 0.060000002f);
                    off.x = fast_cos(ang) * r;
                    off.y = fast_sin(ang) * r;
                    off.z = rand_range_mp(0.060000002f, 0.13000001f);
                    n = rand_int_mp(0x5A, 0x78);
                    particle_spawn_falling(&sp, &off, rand_below_mp(2), n);
                }
            }
} else if (pvars->in_water != 0 || collision_hit_material() != 0) {
                if (coll_result.hit != 0 && near && coll_result.hit->type != moby->type && player != 0 && coll_result.hit != player->body_moby && coll_result.hit != moby->parent) {
                    MineTargetUnit *t;

                    moby->bBC = 1;
                    if (moby->state != 1) {
                        moby->pos = coll_result.pos;
                        t = live_00539398(moby);
                        if (t == 0 || t->b1A06 == 0) {
                            moby->pos.z = raycast_down_height_front(&moby->pos, 0, 0, 0.5f);
                        }
                        vec_add_ab(&moby->pos, &moby->pos, &hover_offset);
                    }
                } else if (coll_result.hit != 0 && coll_result.hit->type == moby->type) {
                    vu0_v4 c;
                    vu0_v4 d;
                    vu0_v4 o;
                    vu0_v4 w;
{

                    vec_sub_ba(&coll_result.normal, &moby->pos, &coll_result.hit->pos);
                    if (vz < -0.19600002f) {
                        moby->bBC = 1;
                        moby->pos = coll_result.pos;
                        vec_add_ba(&moby->pos, &moby->pos, &hover_offset);
                        vec_reflect(&grav, pvars, &coll_result.normal);
                        vec_set_length(&grav, &grav, 0.040000003f);
                        vec_set_length(&dir, &coll_result.normal, 1.0f);
                    } else {
                        moby->pos = coll_result.pos;
                        vec_add_ba(&moby->pos, &moby->pos, &hover_offset);
                        vec_set_length(&w, &coll_result.normal, 0.0038800002f);
                        vec_add_ab(&moby->pos, &moby->pos, &w);
                        vec_set_length(&w, &coll_result.normal, 0.01f);
                        vec_add_ab(&c, &w, &coll_result.pos);
                        if (coll_line((f32 *)&c, (u8 *)&moby->pos, mine_coll_line_flags | 2, 0, 0)) {
                            moby->pos = coll_result.pos;
                        }
                        vec_reflect(pvars, pvars, &w);
                        vec_scale((f32 *)pvars, pvars, 0.4f);
                        vec_set_length(&c, &w, 1.0f);
                        vec3_dot(&c, &dir);
                        d = coll_result.normal;
                        k = 0.05235988f;
                        {
                            f32 cs;
                            f32 sn;

                            cs = fast_cos(moby->rot[2]);
                            sn = fast_sin(moby->rot[2]);
                            o.x = d.x * cs + d.y * sn;
                            cs = fast_cos(moby->rot[2]);
                            sn = fast_sin(moby->rot[2]);
                            o.y = d.y * cs - d.x * sn;
                            o.z = d.z;
                            moby->rot[0] = angle_l39_approach(moby->rot[0], -fast_atan2(sqrt_asm(o.x * o.x + o.z * o.z), o.y), k);
                            moby->rot[1] = angle_l39_approach(moby->rot[1], fast_atan2(o.z, o.x), k);
                        }
                    }
                }
} else if ((coll_result.hit != 0 && player != 0 && coll_result.hit != player->body_moby && coll_result.hit != moby->parent) || coll_result.count > 0) {
                    if (pvars->in_water != 0 || collision_hit_material() == 0 || collision_hit_material() == 0xD || collision_hit_material() == 0xB || vz < -0.19600002f) {
                        moby->bBC = 1;
                        *(vu0_q *)&moby->pos = *(vu0_q *)&coll_result.pos;
                        vec_add_ba(&moby->pos, &moby->pos, &hover_offset);
                        vec_reflect(&grav, pvars, &coll_result.normal);
                        vec_set_length(&grav, &grav, 0.040000003f);
                        vec_set_length(&dir, &coll_result.normal, 1.0f);
                    } else {
                        vu0_v4 c;
                        vu0_v4 d;
                        vu0_v4 o;
                        vu0_v4 w;
                        vu0_v4 land;
                        f32 dot;
                        s32 flip;
{

                        *(vu0_q *)&land = *(vu0_q *)&coll_result.pos;
                        if (coll_result.hit != 0) {
                            moving_surface = moby_moving_collision((u8 *)coll_result.hit);
                        }
                        *(vu0_q *)&moby->pos = *(vu0_q *)&coll_result.pos;
                        vec_set_length(&w, &coll_result.normal, 0.0038800002f);
                        vec_add_ba(&moby->pos, &moby->pos, &w);
                        vec_reflect(pvars, pvars, &coll_result.normal);
                        vec_scale((f32 *)pvars, pvars, 0.6f);
                        vec_set_length(&c, &coll_result.normal, 1.0f);
                        dot = vec3_dot(&c, &dir);
                        if (collision_hit_material() == 2) {
                            vu0_v4 b;
{

                            vec_set_length(&pvars->dir, &coll_result.normal, 0.00472f);
                            f = vec3_dot(pvars, &c) * 0.5f;
                            vec_set_length(&b, &coll_result.normal, -f);
                            vec_add_ab(&pvars->vel, &pvars->vel, &b);
                            if (pvars->f6C == 0.0f) {
                                pvars->f6C = f * 4.0f;
                                pvars->f70 = 0.0f < vz ? 0.7853982f : -2.3561945f;
                                pvars->i74 = frame_count_mp;
                            }
                        }
} else {
                            pvars->vel.z *= 0.5f;
                            if (pvars->f6C == 0.0f) {
                                f32 a;

                                pvars->f6C = fabs_asm(vel.z) + fabs_asm(vel.z);
                                a = -2.3561945f;
                                if (0.0f < vel.z) {
                                    a = 0.7853982f;
                                }
                                pvars->f70 = a;
                                pvars->i74 = frame_count_mp;
                            }
                        }
                        flip = 0;
                        if (dot > 0.707f && vz < 0.0f) {
                            if (collision_hit_material() == 2) {
                                vu0_v4 g;
                                vu0_v4 r;
                                vu0_v4 b;
{

                                mine_find_surface(moby, &g, &moby->pos);
                                vec_sub_ab(&r, &g, &moby->pos);
                                if (vec3_dot(&r, &c) > 0.0f) {
                                    moby->pos = g;
                                }
                                flip = 1;
                                f = vec3_dot(pvars, &c) * -2.0f;
                                vec_set_length(&b, &coll_result.normal, f);
                                vec_add_ab(&pvars->vel, &pvars->vel, &b);
                            }
} else {
                                f32 z = raycast_down_height_front(&moby->pos, 0, 0, 0.5f);
                                if (current_level_mp == 0x30) {
                                    z = ground_height_under(&moby->pos);
                                }
                                if (moby->pos.z < z) {
                                    moby->pos.z = z;
                                }
                                pvars->vel.z = -pvars->vel.z;
                            }
                            if (vec_length(pvars) < 0.010000001f || moving_surface != 0) {
                                qzero(&pvars->vel);
                                moby->state |= 4;
                                if (player->b1A14 != 0) {
                                    {
                                        MineNetMessage ev;

                                        {
                                            ev.d = 0xD;
                                            ev.c = (player->i2544 << 16) | pvars->shot_id;
                                            ev.a = 0x40;
                                            ev.b = -1;
                                            ((s32 *)&ev.pos)[3] = mp_network_state.i128;
                                            ev.pos = moby->pos;
                                            if (mp_network_state.i170 == 0) {
                                                dme_send_app(mp_network_state.b7D4 | 0x40, mp_network_state.i4, -1, mp_app_channel_1, 0x20, &ev);
                                            }
                                        }
                                    }
                                }
                                moby->b30 = 0x40;
                                if (moby->b43 != 2) {
                                    moby_anim_blend(moby, 2, 0, 10);
                                }
                                moby->i98 = moby->cls->i10;
                                moby->i9C = 0;
                                if (coll_result.hit != 0 && moving_surface != 0) {
                                    pvars->stuck_to = coll_result.hit;
                                }
                                if (flip) {
                                    pvars->s36 = -1;
                                }
                            } else {
                                vec_add_ab(&moby->pos, &moby->pos, &hover_offset);
                            }
                        } else {
                            vec_add_ab(&moby->pos, &moby->pos, &hover_offset);
                        }
                        vec_set_length(&w, &w, 0.01f);
                        vec_add_ab(&c, &w, &land);
                        if (coll_line((f32 *)&c, (u8 *)&moby->pos, mine_coll_line_flags | 2, 0, 0)) {
                            *(vu0_q *)&moby->pos = *(vu0_q *)&coll_result.pos;
                        }
                        *(vu0_q *)&d = *(vu0_q *)&coll_result.normal;
                        k = 0.05235988f;
                        {
                            f32 cs;
                            f32 sn;

                            cs = fast_cos(moby->rot[2]);
                            sn = fast_sin(moby->rot[2]);
                            o.x = d.x * cs + d.y * sn;
                            cs = fast_cos(moby->rot[2]);
                            sn = fast_sin(moby->rot[2]);
                            o.y = d.y * cs - d.x * sn;
                            o.z = d.z;
                            moby->rot[0] = angle_l39_approach(moby->rot[0], -fast_atan2(sqrt_asm(o.x * o.x + o.z * o.z), o.y), k);
                            moby->rot[1] = angle_l39_approach(moby->rot[1], fast_atan2(o.z, o.x), k);
                        }
                    }
}
                }
            }
        }
    } else {
        vu0_v4 tgt;
{

        approach_float(&moby->f2C, moby->cls->f24 * 1.25f, moby->cls->f24 * 0.05f);
        mine_find_surface(moby, &tgt, &moby->pos);
        if (pvars->stuck_to != 0) {
            if (pvars->stuck_to->state == 0xFE) {
                moby->bBC = 1;
                pvars->stuck_to = 0;
            } else if (pvars->stuck_to->state == 0xFD) {
                moby->bBC = 1;
                pvars->stuck_to = 0;
            } else if (coll_result.hit != 0) {
                moving_surface = moby_moving_collision((u8 *)coll_result.hit);
                if (moving_surface != 0) {
                    moby_carry_pose((u8 *)moby, (u8 *)pvars->stuck_to, (u8 *)&moby->pos, (u8 *)moby->rot, (u8 *)&moby->pos, (u8 *)moby->rot);
                }
            }
            if (moving_surface == 0) {
                release_00539398(moby, pvars);
                pvars->stuck_to = 0;
                pvars->arm_timer = 100;
            }
        } else if (!(moby->state & 0x10)) {
            vu0_v4 d;
{

            vec_sub_ba(&d, &moby->pos, &tgt);
            if (vec_length(&d) < 0.016f) {
                moby->pos = tgt;
                pvars->arm_timer = 0;
                if (coll_result.hit != 0 && moby_moving_collision((u8 *)coll_result.hit) != 0) {
                    pvars->stuck_to = coll_result.hit;
                }
            } else {
                release_00539398(moby, pvars);
                pvars->arm_timer = 100;
            }
        }
}
        {
            s32 flag = 0;
            MineTargetUnit *t;

            if (pvars->target != 0) {
                t = tgt_00539398(pvars->target);
                if (t != 0) {
                    if ((decode_00539398(&t->b19E6) ^ 0x14) == 0 || (decode_00539398(&t->b19E4) ^ 0x7A) == 0) {
                        flag = 1;
                    }
                }
            }
            if (!(pvars->target != 0 && pvars->target->state != 0xFE && pvars->target->state != 0xFD && flag == 0 && (pvars->target->flags & 0x1000))) {
                if (moby->state & 0x10) {
                    release_00539398(moby, pvars);
                    pvars->target = 0;
                    pvars->arm_timer = 100;
                }
            }
        }
        if (pvars->target != 0 && (moby->state & 0x10)) {
            vu0_v4 d;
            vu0_v4 saved;
            MineHomingDamageRecord out;
            vu0_v4 p;
            vu0_v4 q;
{

            saved = moby->pos;
            if (sound_slot_is_playing_mp(moby, pvars->sound_slot) == 0) {
                pvars->sound_slot = moby_play_sound_mp(1, 4, moby);
            }
            pvars->homing_speed += 0.0032000002f;
            if (pvars->homing_speed > 0.16000001f) {
                pvars->homing_speed = 0.16000001f;
            }
            if (pvars->s52 == 1) {
                mine_offset_up(moby, &moby->pos, 0.060000002f);
                if (timer_tick(&pvars->t48)) {
                    pvars->t48 = 6;
                    pvars->s52 = 2;
                }
            } else if (pvars->s52 == 2) {
                mine_offset_up(moby, &moby->pos, -0.060000002f);
                if (timer_tick(&pvars->t48)) {
                    pvars->s52 = 0;
                }
            }
            vec_sub_ba(&d, &pvars->target->pos, &moby->pos);
            vec_set_length(&d, &d, pvars->homing_speed);
            vec_add_ab(&moby->pos, &moby->pos, &d);
            out.b19 = 3;
            {
                f32 w = player != 0 ? ent_00539398((u8 *)player, 6)->f30 : ent_00539398(hero_local_get(0), 6)->f30;

                damage_info_fill(&out, moby, 0x10001, w, &d);
            }
            p = moby->pos;
            mine_offset_up(moby, &p, 0.35f);
            if (ball_damage(&p, 0x10, 0.35f, moby, &out)) {
                MineMoby *h = coll_result.hit;
                if (h != 0 && (h->flags & 0x1000) && h->type != 0x363 && h->type != 0x1099 &&
                    h->type != 0x458 && h->type != 0x365 && h->type != 0x367) {
                    moby->bBC = 1;
                }
            }
            p = moby->pos;
            mine_offset_up(moby, &p, 0.25f);
            if (coll_sphere_push(&p, mine_coll_line_flags, (u8 *)moby, 0.25f)) {
                vec_sub_ba(&q, &coll_result.v30, &p);
                vec_add_ab(&moby->pos, &moby->pos, &q);
            }
            if (timer_tick(&pvars->t58)) {
                moby->bBC = 1;
            }
        }
}
        moby_wobble(moby, &pvars->f60, &pvars->f64, 0.5235988f, 0.010471976f, 0.0059341197f);
        if (moby->state & 4) {
            vu0_v4 c;
            vu0_v4 dd;
{

            vec_sub_ba(&dd, &moby->pos, &prev_pos);
            c = dd;
            pvars->vel = c;
        }
}
    }
}

    if (!(moby->state & 2) && timer_tick_short(&pvars->arm_timer)) {
        moby->state |= 2;
        pvars->target = 0;
    }
    {
        MineIncomingDamage *r = (MineIncomingDamage *)damage_queue_get(moby, 0x01030000, 0);
        if (r != 0 && r->m20 != 0 && r->m20->type != moby->type) {
            moby->bBC = 1;
        }
    }
    moby->bA8 = 0xFF;
    if (moby->state & 4) {
        if (pvars->f6C > 0.05f) {
            pvars->f6C *= 0.9856f;
            if (pvars->f6C < 0.05f) {
                pvars->f6C = 0.05f;
            }
        }
        f = (f32)(frame_count_mp - pvars->i74) / 5.3333335f;
        if (f > 1.0f) {
            f = 1.0f;
        } else if (f < 0.0f) {
            f = 0.0f;
        }
        pvars->f70 = angle_add(pvars->f70, 0.12566371f);
        if (pvars->s36 == -1) {
            vu0_v4 b;
{

            b = pvars->dir;
            vec_set_length(&b, &b, 0.4f);
            vec_add_ba(&moby->pos, &moby->pos, &b);
            vec_set_length(&b, &b, pvars->f6C * fast_sin(pvars->f70) * f);
            vec_add_ab(&moby->pos, &moby->pos, &b);
        }
} else {
            moby->pos.z = moby->pos.z + pvars->f6C * fast_sin(pvars->f70) * f + 0.4f;
        }
    }
    if (moby->state & 2) {
        if (!(moby->state & 4)) {
            moby->bBC = 1;
            goto skip;
        }
        if (player != 0 && vec_distance_xy(&player->vE0, &moby->pos) < 1.4f &&
            fabs_asm(mine_height_of_point(moby, &player->vE0)) < 0.9f && (moby->state & 0x10)) {
            moby->bBC = 1;
            goto skip;
        }
        if ((frame_count_mp & 3) == (((s32)moby >> 8) & 3)) {
            vu0_v4 b;
            s32 j;
            MineMoby *m;
            MineMoby *best = 0;
            f32 bestd = 0.0f;
            f32 range = 10.0f;
{

            for (j = 0; (m = mp_target_mobys[j]) != 0; j++) {
                {
                    if (m->i98 != 0) {
                        u8 *r = moby_damage_record(m);
                        f32 d;

                        if (r != 0) {
                            MineTargetUnit *t2;
                            vu0_v4 *mp = &m->pos;

                            b = *mp;
                            t2 = tgt_00539398(m);
                            if (t2 != 0) {
                                hero_raise_along_up(t2, &b, mp, *(f32 *)(r + 0x10));
                            } else {
                                b.z += *(f32 *)(r + 0x10);
                            }
                        } else {
                            b = m->pos;
                        }
                        if (!(vec_distance(&moby->pos, &b) > range + 4.0f) &&
                            team_can_damage_moby(player->team, (TeamDamageTargetMoby *)m, 0) != 0) {
                            if (vec_distance(&moby->pos, &b) < 2.0f) {
                                moby->bBC = 1;
                                break;
                            }
                            d = vec_distance_xy(&moby->pos, &b);
                            if (d < range && fabs_asm(mine_height_of_point(moby, &b)) < 2.65f &&
                                (pvars->target == 0 || pvars->target->state == 0xFE || pvars->target->state == 0xFD) &&
                                (best == 0 || d < bestd)) {
                                best = m;
                                bestd = d;
                            }
                        }
                    }
                }
            }
            if (best != 0) {
                vu0_v4 c;
{

                b = moby->pos;
                mine_offset_up(moby, &b, 1.0f);
                c = best->pos;
                mine_offset_up(moby, &c, 2.0f);
                if (coll_line((f32 *)&b, (u8 *)&c, mine_coll_line_flags, (u8 *)moby, 0) == 0 || coll_result.hit == best) {
                    MineTargetUnit *t2;

                    moby->state |= 0x10;
                    moby_play_sound_mp(0, 0, moby);
                    pvars->target = best;
                    pvars->homing_speed = 0.0f;
                    pvars->t58 = 500;
                    pvars->s52 = 1;
                    pvars->t48 = 6;
                    t2 = (MineTargetUnit *)moby_get_guber(best);
                    if (t2 != 0 && ((t2->b3 & 0xF) == 0 || (t2->b3 & 0xF) == 3)) {
                        s32 ok = 0;

                        if ((t2->b3 & 0xF) == 0) {
                            ok = t2->b1A14 != 0;
                        } else if ((t2->b3 & 0xF) == 3 && t2->p2D8 != 0) {
                            ok = t2->p2D8->b1A14 != 0;
                        }
                        if (ok) {
                            MineNetMessage ev;
{

                            ev.d = 0xD;
                            ev.c = (player->i2544 << 16) | pvars->shot_id;
                            ev.a = 0x20;
                            ev.b = *(s32 *)t2;
                            ((s32 *)&ev.pos)[3] = mp_network_state.i128;
                            ev.pos = best->pos;
                            if (mp_network_state.i170 == 0) {
                                dme_send_app(mp_network_state.b7D4 | 0x40, mp_network_state.i4, -1, mp_app_channel_1, 0x20, &ev);
                            }
                        }
}
                    }
                }
            }
}
        }
}
    }
skip:
    /* A negative launch tick marks a shot to be destroyed: -1 quietly, -2 also tells the other
       machines. */
    if (pvars->launch_tick < 0) {
        small_blast_spawn(moby, &moby->pos, -1, 0.33f, 0.0f);
        if (pvars->launch_tick == -2) {
            {
                MineNetMessage ev;

                {
                    ev.d = 0xD;
                    ev.c = (player->i2544 << 16) | pvars->shot_id;
                    ev.a = 0x10;
                    ev.b = 1;
                    ((s32 *)&ev.pos)[3] = mp_network_state.i128;
                    ev.pos = moby->pos;
                    if (mp_network_state.i170 == 0) {
                        dme_send_app(mp_network_state.b7D4 | 0x40, mp_network_state.i4, -1, mp_app_channel_1, 0x20, &ev);
                    }
                }
            }
        }
        RemoveMobyFromIndexList(moby, player_mine_lists_mp[player->i2544]);
        moby_remove(moby);
        return;
    }
    if (coll_line((f32 *)&prev_pos, (u8 *)&moby->pos, mine_coll_line_flags | 2, 0, 0)) {
        moby->bBC = 1;
        moby->pos = prev_pos;
    }
    if (moby->bBC != 0 && player != 0) {
        vu0_v4 b;
        f32 dist = vec_distance_xy(&moby->pos, &player->v23A0);
{

        if (pvars->in_water == 0) {
            MineDamageRecord pr;
            vu0_v4 u;
            vu0_v4 s;
            vu0_v4 x;
            s32 n;
            s32 i;
{

            n = ball_damage(&moby->pos, 0x10, 2.0f, moby, 0);
            pr.f0C = ent_00539398((u8 *)player, 6)->f30;
            pr.owner = moby;
            pr.mask = 0x01010001;
            pr.i10 = 0x01010001;
            pr.a = 4;
            pr.b = 3;
            pr.type = moby->type;
            pr.i18 = -1;
            if (pvars->s36 == -1) {
                u = pvars->dir;
                vec_set_length(&u, &u, 1.0f);
            } else {
                up_00539398(&u);
            }
            for (i = 0; i < n; i++) {
                vec_sub_ba(&s, &coll_query_moby_list[i]->pos, &moby->pos);
                vec_set_length(&s, &s, 1.0f);
                vec3_cross(&x, &s, &u);
                vec3_cross(&s, &x, &u);
                vec_set_length(&b, &s, 0.25f);
                vec_set_length(&u, &u, 1.5f);
                vec_add_ab(&b, &b, &u);
                b.w = 5627.925f;
                damage_queue(coll_query_moby_list[i], &b);
            }
        }
}
        mine_find_surface(moby, &b, &moby->pos);
        if (pvars->in_water != 0) {
            mine_water_blast_fx(moby);
        } else if (pvars->lobbed == 0 && vec_distance(&moby->pos, &b) > 2.0f) {
            vu0_v4 z;
{

            qzero(&z);
            spawn_explosion_effects_mp(moby, &z, 0, 0.0f, 0.0f, 3, 3, 5, 2.0f, 1.0f, 4.0f, 1.0f, 2, 7.0f, 0, 1, -1, 0, 0x01010001);
        }
} else {
            vu0_v4 dd;
            vu0_v4 *dp = 0;
{

            if (pvars->s36 == -1) {
                dd = pvars->dir;
                vec_set_length(&dd, &dd, 1.0f);
                dp = &dd;
            }
            mine_blast_spawn(&moby->pos, 1.0f, 2.0f, 1.0f, 0, 0x7F, 1.4f, 0x30, mine_blast_duration_a, mine_blast_duration_b, (s32)dp);
        }
}
        moby->bBC = 0;
        moby_play_sound_mp(2, 0, moby);
        if (player != 0 && player->b1A14 != 0) {
            {
                MineCameraShake *h = mp_game_cameras + player->b24C9;

                h->f20 = dist < 8.0f ? 0.55f - dist * 0.0225f : 0.100000024f;
            }
            (mp_game_cameras + player->b24C9)->i28 = 0x36;
            (mp_game_cameras + player->b24C9)->i2C = 0;
        }
        {
            MineNetMessage ev;

            {
                ev.d = 0xD;
                ev.c = (player->i2544 << 16) | pvars->shot_id;
                ev.a = 0x10;
                ev.b = 0;
                ((s32 *)&ev.pos)[3] = mp_network_state.i128;
                ev.pos = moby->pos;
                if (mp_network_state.i170 == 0) {
                    dme_send_app(mp_network_state.b7D4 | 0x40, mp_network_state.i4, -1, mp_app_channel_1, 0x20, &ev);
                }
            }
        }
        RemoveMobyFromIndexList(moby, player_mine_lists_mp[player->i2544]);
        moby_remove(moby);
        return;
    }
}
    blob_shadow_add(moby, 0.25f);
}
/* localdecomp:end func_L39_00539398 */
