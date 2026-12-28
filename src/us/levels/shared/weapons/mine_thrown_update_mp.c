#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"
#include "structs/sound.h"
#include "structs/camera.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_weapons.h"
#include "structs/globals_network.h"
#include "structs/weapons_types.h"
#include "structs/enemy.h"

extern f32 rand_range_mp_us(f32, f32);
extern s32 frame_count_mp_us;
extern s32 moby_get_guber(void *);

/* localdecomp:start func_L39_00538C08 */
#include "vu0.h"

struct MineVars;


typedef struct MineMoby {
    u8 pad0[0x10];
    vu0_v4 pos;                         /* 0x10 */
    u8 state;                           /* 0x20 */
    u8 pad21[3];
    MineMobyClass *cls;                  /* 0x24 */
    u8 pad28[4];
    f32 scale;                            /* 0x2C */
    u8 update_dist;                             /* 0x30 */
    u8 pad31[3];
    u16 flags;                          /* 0x34 */
    u8 pad36[0x43 - 0x36];
    u8 cur_seq;                             /* 0x43 */
    u8 pad44[0x68 - 0x44];
    struct MineVars *vars;         /* 0x68 */
    u8 pad6C[0x98 - 0x6C];
    s32 collision;                            /* 0x98 */
    s32 ray_coll;                            /* 0x9C */
    u8 padA0[8];
    u8 hit;                             /* 0xA8 */
    u8 padA9;
    s16 type;                           /* 0xAA */
    u8 padAC[0xB8 - 0xAC];
    struct MineMoby *parent;       /* 0xB8 */
    u8 unk_BC;                             /* 0xBC */
    u8 padBD[0xF0 - 0xBD];
    f32 rot[3];                         /* 0xF0 */
} MineMoby;

typedef struct MineVars {
    vu0_v4 vel;                         /* 0x00 */
    u8 pad10[0x10];
    vu0_v4 dir;                         /* 0x20 */
    u8 pad30[4];
    s16 arm_timer;                            /* 0x34 */
    s16 unk_36;                            /* 0x36 */
    u8 pad38[8];
    f32 unk_40;                            /* 0x40 */
    u8 pad44[4];
    s32 unk_48;                            /* 0x48 */
    MineMoby *moby;                 /* 0x4C */
    u8 in_water;                             /* 0x50 */
    u8 unk_51;                             /* 0x51 */
    s16 unk_52;                            /* 0x52 */
    MineMoby *unk_54;                 /* 0x54 */
    s32 unk_58;                            /* 0x58 */
    s32 unk_5C;                            /* 0x5C */
    f32 unk_60;                            /* 0x60 */
    f32 unk_64;                            /* 0x64 */
    s32 slot;                           /* 0x68 */
    f32 unk_6C;                            /* 0x6C */
    f32 angle;                            /* 0x70 */
    s32 frame_count;                            /* 0x74 */
    u8 pad78[4];
    u16 idx;                            /* 0x7C */
    s16 shot_id;                            /* 0x7E */
} MineVars;

typedef struct MineOwnerHero {
    u8 pad0[0xE0];
    vu0_v4 body_center;                         /* 0xE0 */
    u8 padF0[0x450 - 0xF0];
    MineMoby *item_moby;                /* 0x450 */
    u8 pad454[0x1310 - 0x454];
    s32 look_cam_mode;                          /* 0x1310 */
    u8 pad1314[0x1A08 - 0x1314];
    unsigned long unk_1A08;                          /* 0x1A08 */
    u8 pad1A10[4];
    u8 is_local;                           /* 0x1A14 */
    u8 pad1A15[0x23A0 - 0x1A15];
    vu0_v4 camera_pos;                       /* 0x23A0 */
    u8 pad23B0[0x2488 - 0x23B0];
    s16 unk_2488;                          /* 0x2488 */
    u8 pad248A[0x24C9 - 0x248A];
    u8 local_player;                           /* 0x24C9 */
    u8 pad24CA[0x2524 - 0x24CA];
    MineMoby *body_moby;               /* 0x2524 */
    u8 pad2528[0x2544 - 0x2528];
    s32 player_index;                          /* 0x2544 */
    s32 team;                          /* 0x2548 */
} MineOwnerHero;


typedef struct MineDamageRecord {
    MineMoby *owner;               /* 0x00 */
    s32 mask;                           /* 0x04 */
    u8 a;                               /* 0x08 */
    u8 b;                               /* 0x09 */
    u16 type;                           /* 0x0A */
    f32 damage;                            /* 0x0C */
    s32 unk_10;                            /* 0x10 */
    s32 unk_14;                            /* 0x14 */
    s32 unk_18;                            /* 0x18 */
} MineDamageRecord;




extern struct MpNetworkState mp_network_state_us;
extern u8 mp_sound_state_us[];
extern u8 hero_value_decode_table_us[];
extern struct MpWeaponTable mp_weapon_table_us[];
extern struct CollResult coll_result_mp_us;
extern MineMoby *mp_target_mobys_us[];
extern MineMoby *coll_query_moby_list_us[];

extern struct GameCamera mp_game_cameras_us[];
extern s32 current_level_mp_us;
__asm__(".extern D_L39_0024145C, 16");
extern s32 mp_app_channel_1_us;
__asm__(".extern D_L39_0024072C, 16");
extern s32 D_L39_0024CBF8_00538C08;
__asm__(".extern D_L39_0024CBF8_00538C08, 16");
extern s16 player_mine_lists_mp_us[][64];
extern s32 D_L39_0024AEB8_00538C08;
__asm__(".extern D_L39_0024AEB8_00538C08, 4");
extern void *D_L39_0024CBF0_00538C08;
__asm__(".extern D_L39_0024CBF0_00538C08, 4");
extern s16 mine_blast_duration_a_us;
__asm__(".extern D_L39_0024AEB0, 2");
extern s16 mine_blast_duration_b_us;
__asm__(".extern D_L39_0024AEB4, 2");
extern u8 *mp_player_objects_us[8] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024CF20, 32");

extern void moby_remove_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_scale_us(f32 *, void *, f32);
extern f32 vec3_dot_us(void *, void *);
extern void vec3_cross_us(void *, void *, void *);
extern f32 vec_length_us(void *);
extern f32 vec_distance_us(void *, void *);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern s32 timer_tick_us(void *);
extern s32 timer_tick_short_us(void *);
extern s32 coll_line_us(f32 *, u8 *, s32, u8 *, s32);
extern s32 ball_damage_us(void *, s32, f32, void *, void *);
extern s32 collision_hit_material_us(void);
extern struct DamageRecord *moby_damage_record_us(void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern f32 surface_height_at_us(void *, void *);
extern f32 approach_float_us(f32 *, f32, f32);
extern struct Moby *moby_moving_collision_us(u8 *);
extern void dme_send_app_us(s32, s32, s32, s32, s32, void *);
extern s32 mine_aim_predict_us(u8 *, u8 *, u8 *);
extern s32 mine_find_surface(void *, void *, void *);
extern void mine_offset_up(void *, void *, f32);
extern f32 mine_height_of_point(void *, void *);
extern void func_L39_0053BB08_00538C08(void *);
extern void mine_water_blast_fx_us(void *);
extern f32 angle_l39_approach(f32, f32, f32);
extern s32 gravity_step_magnetic(void *, void *, void *, s32, f32);
extern s32 rand_below_mp_us(s32);
extern s32 rand_int_mp_us(s32, s32);
extern f32 func_L39_005B25C8_00538C08(void);
extern void *particle_type_34_spawn_mp_us(void *, void *, u32, f32, f32);
extern s32 hero_weapon_upgraded_mp_us(u8 *, s32);
extern u8 *hero_local_get_us(s32);
extern s32 sound_slot_is_playing_mp(void *, s32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern void sound_stop_mp(s32);
extern void spawn_explosion_effects_mp_us(void *, void *, void *, f32, f32, s32, s32, s32, f32, f32, f32, f32, s32, f32, s32, s32, s32, s32, s32);
extern u8 *fx_ring_spawn_level(void *, s32, f32, f32);
extern void water_grid_disturb(void *, s32, u32, f32, f32, f32, f32);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern f32 ground_height_under(void *);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_queue(void *, void *);
extern void blob_shadow_add(void *, f32);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern void small_blast_spawn_us(void *, void *, s32, f32, f32);
extern void RemoveMobyFromIndexList(void *, void *);
extern s32 moby_carry_pose(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
extern void moby_wobble(void *, void *, void *, f32, f32, f32);
extern void *particle_spawn_falling_us(void *, void *, s32, s32);
extern void hero_raise_along_up(void *, void *, void *, f32);
extern void vec_reflect(void *, void *, void *);
extern void mine_blast_spawn_us(void *, f32, f32, f32, s32, u8, f32, s32, s32, s32, s32);


/* the weapon table row of id, or its upgraded row */
static __inline__ struct MpWeaponTable *ent_00539398(u8 *p, s32 id) {
    if (hero_weapon_upgraded_mp_us(p, id)) {
        return &mp_weapon_table_us[mp_weapon_table_us[id].mp_weapon_index2];
    }
    return &mp_weapon_table_us[id];
}


/* Returns the network unit of moby if it is a player (unit type 0), else 0. */
static __inline__ MineTargetUnit *live_00539398(void *m) {
    MineTargetUnit *t = (MineTargetUnit *)moby_get_guber(m);
    MineTargetUnit *r = 0;

    if (t != 0) {
        r = (t->unk_03 & 0xF) ? 0 : t;
    }
    return r;
}

/* Returns the network unit of moby if it is a player (unit type 0), else 0. */
static __inline__ MineTargetUnit *tgt_00539398(void *m) {
    MineTargetUnit *t = (MineTargetUnit *)moby_get_guber(m);
    MineTargetUnit *r = 0;

    if (t != 0 && !(t->unk_03 & 0xF)) {
        r = t;
    }
    return r;
}

static __inline__ u32 decode_00539398(u8 *p) {
    MineThrownUpdateView buf;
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
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)p;
    buf.w[1] ^= buf.w[0];
    return buf.w[1];
}

/* Puts a stuck shot back into flight: stops its sound and removes the velocity along its up
   direction. */
static __inline__ void release_00539398(MineMoby *a0, MineVars *v) {
    s32 slot;

    a0->state = 1;
    slot = v->slot;
    if (slot != -1) {
        struct SoundSlot *e = mp_sound_state_us + slot * 128;
        if (e->owner == a0 && e->state != 0) {
            sound_stop_mp(slot);
        }
    }
    v->slot = -1;
    func_L39_0053BB08_00538C08(a0);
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
void mine_thrown_update_mp_us(MineMoby *a0) {
    vu0_v4 grav = { 0.0f, 0.0f, 0.033333335f, 0.0f };
    vu0_v4 from;
    vu0_v4 dir;
    vu0_v4 up;
    vu0_v4 fwd;
    MineDamageRecord probe;
    vu0_v4 side;
    vu0_v4 push;
    MineVars *v;
    MineOwnerHero *pl;
    struct Moby *found;
    s32 hit;
    f32 f;
    f32 k;

    found = 0;
    v = a0->vars;
    if (v->idx >= 8) {
        moby_remove_us(a0);
        return;
    }
    pl = (MineOwnerHero *)mp_player_objects_us[(s16)v->idx];
    vec_set_length_us(&dir, &v->dir, 1.0f);
    if (pl != 0 && ((pl->unk_1A08 & 0xFFFF0000) != 0 || pl->look_cam_mode == 2 || pl->unk_2488 != 0) && a0->state == 0) {
        a0->flags |= 0x41;
    } else {
        a0->flags &= ~0x41;
    }
    if (pl == 0 || !((pl->item_moby != 0 && pl->item_moby->type == 0x1098) || a0->state != 0)) {
        moby_remove_us(a0);
        return;
    }
    if (a0->parent != 0 && a0->parent->state != 0xFE && a0->parent->state != 0xFD &&
        a0->parent->type == 0x1098 && v->unk_36 == 0 && 0.0f < vec_length_us(v)) {
        mine_aim_predict_us((u8 *)v, (u8 *)a0, (u8 *)a0->parent->vars);
    }
    if (a0->state == 0) {
        MineMoby *p;

        if (pl->item_moby == 0 || pl->item_moby->type != 0x1098) {
            moby_remove_us(a0);
        return;
        }
        p = a0->parent;
        if (p == 0 || p->state == 0xFE || p->state == 0xFD) {
            return;
        }
        if (p->type == 0x1098) {
            a0->collision = 0;
        }
        return;
    }

    a0->flags &= ~0x100;
    from = a0->pos;
    if (!(a0->state & 4)) {
        if (v->in_water == 0) {
            if (gravity_step_magnetic(&v->dir, &a0->pos, v, v->unk_36 == -1, 0.0032777779f)) {
                v->unk_36 = -1;
            } else {
                v->unk_36 = 1;
            }
            vec_add_ab(&a0->pos, &v->vel, &a0->pos);
        } else {
            v->vel.z -= 0.00027222223f;
            if (rand_below_mp_us(5) == 0) {
                f = surface_height_at_us(&a0->pos, &up);
                vec_scale_us((f32 *)&up, v, 0.25f);
                particle_type_34_spawn_mp_us(&a0->pos, &up, 0x88A0A0A0, rand_range_mp_us(0.05f, 0.1f) * 210000.0f, f);
            }
        }
    }
    probe.owner = a0;
    probe.mask = 0x01030001;
    probe.damage = ent_00539398((u8 *)pl, 6)->damage;
    probe.unk_10 = 1;
    fwd = v->vel;
    if (v->unk_36 == -1) {
        up = v->dir;
        vec_set_length_us(&up, &up, 1.0f);
    } else {
        up_00539398(&up);
    }
    vec_set_length_us(&fwd, &fwd, 1.0f);
    vec3_cross_us(&side, &fwd, &up);
    vec3_cross_us(&fwd, &side, &up);
    vec_set_length_us(&fwd, &fwd, 1.0f);
    vec_add_ab(&fwd, &fwd, &up);
    fwd.w = 5627.925f;
    probe.a = 2;
    probe.b = 3;
    probe.type = a0->type;
    if ((a0->state & 4) || v->arm_timer < 0x6E) {
        if (v->unk_36 == -1) {
            push = v->dir;
        } else {
            up_00539398(&push);
        }
        vec_set_length_us(&push, &push, 0.4f);
        f = (f32)(frame_count_mp_us - v->frame_count) / 6.0f;
        if (f > 1.0f) {
            f = 1.0f;
        } else if (f < 0.0f) {
            f = 0.0f;
        }
        {
            vu0_v4 t;

            {
                vec_set_length_us(&t, &push, v->unk_6C * fast_sin_us(v->angle) * f);
                vec_add_ba(&push, &push, &t);
            }
        }
        vec_sub_ab(&a0->pos, &a0->pos, &push);
    } else {
        qzero(&push);
    }

    if (!(a0->state & 4)) {
        hit = coll_line_us((f32 *)&from, (u8 *)&a0->pos, D_L39_0024AEB8_00538C08 | 0x10, (u8 *)a0, 0);
        vec_add_ab(&a0->pos, &a0->pos, &push);
    }
    if (!(a0->state & 4)) {
        if (hit != 0) {
            vu0_v4 vel;
            s32 near;
            f32 vz;
            MineMoby *h;

            near = team_can_damage_moby(pl->team, (struct Moby *)(struct MineMoby *)coll_result_mp_us.moby, 0) != 0;
            if (near) {
                damage_queue((struct MineMoby *)coll_result_mp_us.moby, &fwd);
            }
            vel = v->vel;
            if (collision_hit_material_us() == 2) {
                vu0_v4 n;
{

                vec_set_length_us(&n, &coll_result_mp_us.normal, 1.0f);
                vz = vec3_dot_us(v, &n);
            }
} else {
                vz = vel.z;
            }
            if (v->in_water == 0 && (collision_hit_material_us() == 0 || collision_hit_material_us() == 0xD || collision_hit_material_us() == 0xB) && vz < 0.0f) {
                vu0_v4 sp;
                vu0_v4 off;
                u8 *fx;
                s32 i;
                f32 ang;
                f32 r;
                s32 n;
{

                water_grid_disturb(D_L39_0024CBF0_00538C08, D_L39_0024CBF8_00538C08, 1, a0->pos.x, a0->pos.y, 0.5f, -0.35f);
                qzero(&v->vel);
                v->in_water = 1;
                v->vel.z = -0.025000002f;
                sp.x = a0->pos.x;
                sp.y = a0->pos.y;
                sp.z = coll_result_mp_us.pos.z;
                fx = fx_ring_spawn_level(&sp, 3, 2.0f, 1.025f);
                if (fx != 0) {
                    fx[0x23] = 0x70;
                }
                for (i = 0; i < 16; i++) {
                    ang = func_L39_005B25C8_00538C08();
                    r = rand_range_mp_us(0.0f, 0.050000004f);
                    off.x = fast_cos_us(ang) * r;
                    off.y = fast_sin_us(ang) * r;
                    off.z = rand_range_mp_us(0.050000004f, 0.10833334f);
                    n = rand_int_mp_us(0x5A, 0x78);
                    particle_spawn_falling_us(&sp, &off, rand_below_mp_us(2), n);
                }
            }
} else if (v->in_water != 0 || collision_hit_material_us() != 0) {
                if ((struct MineMoby *)coll_result_mp_us.moby != 0 && near && ((struct MineMoby *)coll_result_mp_us.moby)->type != a0->type && pl != 0 && (struct MineMoby *)coll_result_mp_us.moby != pl->body_moby && (struct MineMoby *)coll_result_mp_us.moby != a0->parent) {
                    MineTargetUnit *t;

                    a0->unk_BC = 1;
                    if (a0->state != 1) {
                        a0->pos = coll_result_mp_us.pos;
                        t = live_00539398(a0);
                        if (t == 0 || t->unk_1A06 == 0) {
                            a0->pos.z = raycast_down_height_us(&a0->pos, 0, 0, 0.5f);
                        }
                        vec_add_ab(&a0->pos, &a0->pos, &push);
                    }
                } else if ((struct MineMoby *)coll_result_mp_us.moby != 0 && ((struct MineMoby *)coll_result_mp_us.moby)->type == a0->type) {
                    vu0_v4 c;
                    vu0_v4 d;
                    vu0_v4 o;
                    vu0_v4 w;
{

                    vec_sub_ba(&coll_result_mp_us.normal, &a0->pos, &((struct MineMoby *)coll_result_mp_us.moby)->pos);
                    if (vz < -0.16333334f) {
                        a0->unk_BC = 1;
                        a0->pos = coll_result_mp_us.pos;
                        vec_add_ba(&a0->pos, &a0->pos, &push);
                        vec_reflect(&grav, v, &coll_result_mp_us.normal);
                        vec_set_length_us(&grav, &grav, 0.033333335f);
                        vec_set_length_us(&dir, &coll_result_mp_us.normal, 1.0f);
                    } else {
                        a0->pos = coll_result_mp_us.pos;
                        vec_add_ba(&a0->pos, &a0->pos, &push);
                        vec_set_length_us(&w, &coll_result_mp_us.normal, 0.0026944445f);
                        vec_add_ab(&a0->pos, &a0->pos, &w);
                        vec_set_length_us(&w, &coll_result_mp_us.normal, 0.01f);
                        vec_add_ab(&c, &w, &coll_result_mp_us.pos);
                        if (coll_line_us((f32 *)&c, (u8 *)&a0->pos, D_L39_0024AEB8_00538C08 | 2, 0, 0)) {
                            a0->pos = coll_result_mp_us.pos;
                        }
                        vec_reflect(v, v, &w);
                        vec_scale_us((f32 *)v, v, 0.4f);
                        vec_set_length_us(&c, &w, 1.0f);
                        vec3_dot_us(&c, &dir);
                        d = coll_result_mp_us.normal;
                        k = DEG_TO_RAD(3.0f);
                        {
                            f32 cs;
                            f32 sn;

                            cs = fast_cos_us(a0->rot[2]);
                            sn = fast_sin_us(a0->rot[2]);
                            o.x = d.x * cs + d.y * sn;
                            cs = fast_cos_us(a0->rot[2]);
                            sn = fast_sin_us(a0->rot[2]);
                            o.y = d.y * cs - d.x * sn;
                            o.z = d.z;
                            a0->rot[0] = angle_l39_approach(a0->rot[0], -fast_atan2_us(sqrt_asm(o.x * o.x + o.z * o.z), o.y), k);
                            a0->rot[1] = angle_l39_approach(a0->rot[1], fast_atan2_us(o.z, o.x), k);
                        }
                    }
                }
} else if (((struct MineMoby *)coll_result_mp_us.moby != 0 && pl != 0 && (struct MineMoby *)coll_result_mp_us.moby != pl->body_moby && (struct MineMoby *)coll_result_mp_us.moby != a0->parent) || coll_result_mp_us.surface > 0) {
                    if (v->in_water != 0 || collision_hit_material_us() == 0 || collision_hit_material_us() == 0xD || collision_hit_material_us() == 0xB || vz < -0.16333334f) {
                        a0->unk_BC = 1;
                        *(vu0_q *)&a0->pos = *(vu0_q *)&coll_result_mp_us.pos;
                        vec_add_ba(&a0->pos, &a0->pos, &push);
                        vec_reflect(&grav, v, &coll_result_mp_us.normal);
                        vec_set_length_us(&grav, &grav, 0.033333335f);
                        vec_set_length_us(&dir, &coll_result_mp_us.normal, 1.0f);
                    } else {
                        vu0_v4 c;
                        vu0_v4 d;
                        vu0_v4 o;
                        vu0_v4 w;
                        vu0_v4 land;
                        f32 dot;
                        s32 flip;
{

                        *(vu0_q *)&land = *(vu0_q *)&coll_result_mp_us.pos;
                        if ((struct MineMoby *)coll_result_mp_us.moby != 0) {
                            found = moby_moving_collision_us((u8 *)(struct MineMoby *)coll_result_mp_us.moby);
                        }
                        *(vu0_q *)&a0->pos = *(vu0_q *)&coll_result_mp_us.pos;
                        vec_set_length_us(&w, &coll_result_mp_us.normal, 0.0026944445f);
                        vec_add_ba(&a0->pos, &a0->pos, &w);
                        vec_reflect(v, v, &coll_result_mp_us.normal);
                        vec_scale_us((f32 *)v, v, 0.6f);
                        vec_set_length_us(&c, &coll_result_mp_us.normal, 1.0f);
                        dot = vec3_dot_us(&c, &dir);
                        if (collision_hit_material_us() == 2) {
                            vu0_v4 b;
{

                            vec_set_length_us(&v->dir, &coll_result_mp_us.normal, 0.0032777779f);
                            f = vec3_dot_us(v, &c) * 0.5f;
                            vec_set_length_us(&b, &coll_result_mp_us.normal, -f);
                            vec_add_ab(&v->vel, &v->vel, &b);
                            if (v->unk_6C == 0.0f) {
                                v->unk_6C = f * 4.0f;
                                v->angle = 0.0f < vz ? DEG_TO_RAD(45.0f) : -DEG_TO_RAD(135.0f);
                                v->frame_count = frame_count_mp_us;
                            }
                        }
} else {
                            v->vel.z *= 0.5f;
                            if (v->unk_6C == 0.0f) {
                                f32 a;

                                v->unk_6C = fabs_asm(vel.z) + fabs_asm(vel.z);
                                a = -DEG_TO_RAD(135.0f);
                                if (0.0f < vel.z) {
                                    a = DEG_TO_RAD(45.0f);
                                }
                                v->angle = a;
                                v->frame_count = frame_count_mp_us;
                            }
                        }
                        flip = 0;
                        if (dot > 0.707f && vz < 0.0f) {
                            if (collision_hit_material_us() == 2) {
                                vu0_v4 g;
                                vu0_v4 r;
                                vu0_v4 b;
{

                                mine_find_surface(a0, &g, &a0->pos);
                                vec_sub_ab(&r, &g, &a0->pos);
                                if (vec3_dot_us(&r, &c) > 0.0f) {
                                    a0->pos = g;
                                }
                                flip = 1;
                                f = vec3_dot_us(v, &c) * -2.0f;
                                vec_set_length_us(&b, &coll_result_mp_us.normal, f);
                                vec_add_ab(&v->vel, &v->vel, &b);
                            }
} else {
                                f32 z = raycast_down_height_us(&a0->pos, 0, 0, 0.5f);
                                if (current_level_mp_us == 0x30) {
                                    z = ground_height_under(&a0->pos);
                                }
                                if (a0->pos.z < z) {
                                    a0->pos.z = z;
                                }
                                v->vel.z = -v->vel.z;
                            }
                            if (vec_length_us(v) < 0.0083333338f || found != 0) {
                                qzero(&v->vel);
                                a0->state |= 4;
                                if (pl->is_local != 0) {
                                    {
                                        MineNetMessage ev;

                                        {
                                            ev.d = 0xD;
                                            ev.c = (pl->player_index << 16) | v->shot_id;
                                            ev.a = 0x40;
                                            ev.b = -1;
                                            ((s32 *)&ev.pos)[3] = mp_network_state_us.time;
                                            ev.pos = a0->pos;
                                            if (mp_network_state_us.offline == 0) {
                                                dme_send_app_us(mp_network_state_us.reliable | 0x40, mp_network_state_us.connection, -1, mp_app_channel_1_us, 0x20, &ev);
                                            }
                                        }
                                    }
                                }
                                a0->update_dist = 0x40;
                                if (a0->cur_seq != 2) {
                                    moby_anim_blend_us(a0, 2, 0, 10);
                                }
                                a0->collision = a0->cls->collision;
                                a0->ray_coll = 0;
                                if ((struct MineMoby *)coll_result_mp_us.moby != 0 && found != 0) {
                                    v->moby = (struct MineMoby *)coll_result_mp_us.moby;
                                }
                                if (flip) {
                                    v->unk_36 = -1;
                                }
                            } else {
                                vec_add_ab(&a0->pos, &a0->pos, &push);
                            }
                        } else {
                            vec_add_ab(&a0->pos, &a0->pos, &push);
                        }
                        vec_set_length_us(&w, &w, 0.01f);
                        vec_add_ab(&c, &w, &land);
                        if (coll_line_us((f32 *)&c, (u8 *)&a0->pos, D_L39_0024AEB8_00538C08 | 2, 0, 0)) {
                            *(vu0_q *)&a0->pos = *(vu0_q *)&coll_result_mp_us.pos;
                        }
                        *(vu0_q *)&d = *(vu0_q *)&coll_result_mp_us.normal;
                        k = DEG_TO_RAD(3.0f);
                        {
                            f32 cs;
                            f32 sn;

                            cs = fast_cos_us(a0->rot[2]);
                            sn = fast_sin_us(a0->rot[2]);
                            o.x = d.x * cs + d.y * sn;
                            cs = fast_cos_us(a0->rot[2]);
                            sn = fast_sin_us(a0->rot[2]);
                            o.y = d.y * cs - d.x * sn;
                            o.z = d.z;
                            a0->rot[0] = angle_l39_approach(a0->rot[0], -fast_atan2_us(sqrt_asm(o.x * o.x + o.z * o.z), o.y), k);
                            a0->rot[1] = angle_l39_approach(a0->rot[1], fast_atan2_us(o.z, o.x), k);
                        }
                    }
}
                }
            }
        }
    } else {
        vu0_v4 tgt;
{

        approach_float_us(&a0->scale, a0->cls->unk_24 * 1.25f, a0->cls->unk_24 * 0.05f);
        mine_find_surface(a0, &tgt, &a0->pos);
        if (v->moby != 0) {
            if (v->moby->state == 0xFE) {
                a0->unk_BC = 1;
                v->moby = 0;
            } else if (v->moby->state == 0xFD) {
                a0->unk_BC = 1;
                v->moby = 0;
            } else if ((struct MineMoby *)coll_result_mp_us.moby != 0) {
                found = moby_moving_collision_us((u8 *)(struct MineMoby *)coll_result_mp_us.moby);
                if (found != 0) {
                    moby_carry_pose((u8 *)a0, (u8 *)v->moby, (u8 *)&a0->pos, (u8 *)a0->rot, (u8 *)&a0->pos, (u8 *)a0->rot);
                }
            }
            if (found == 0) {
                release_00539398(a0, v);
                v->moby = 0;
                v->arm_timer = 120;
            }
        } else if (!(a0->state & 0x10)) {
            vu0_v4 d;
{

            vec_sub_ba(&d, &a0->pos, &tgt);
            if (vec_length_us(&d) < 0.011111111f) {
                a0->pos = tgt;
                v->arm_timer = 0;
                if ((struct MineMoby *)coll_result_mp_us.moby != 0 && moby_moving_collision_us((u8 *)(struct MineMoby *)coll_result_mp_us.moby) != 0) {
                    v->moby = (struct MineMoby *)coll_result_mp_us.moby;
                }
            } else {
                release_00539398(a0, v);
                v->arm_timer = 120;
            }
        }
}
        {
            s32 flag = 0;
            MineTargetUnit *t;

            if (v->unk_54 != 0) {
                t = tgt_00539398(v->unk_54);
                if (t != 0) {
                    if ((decode_00539398(&t->unk_19E6) ^ 0x14) == 0 || (decode_00539398(&t->unk_19E4) ^ 0x7A) == 0) {
                        flag = 1;
                    }
                }
            }
            if (!(v->unk_54 != 0 && v->unk_54->state != 0xFE && v->unk_54->state != 0xFD && flag == 0 && (v->unk_54->flags & 0x1000))) {
                if (a0->state & 0x10) {
                    release_00539398(a0, v);
                    v->unk_54 = 0;
                    v->arm_timer = 120;
                }
            }
        }
        if (v->unk_54 != 0 && (a0->state & 0x10)) {
            vu0_v4 d;
            vu0_v4 saved;
            MineHomingDamageRecord out;
            vu0_v4 p;
            vu0_v4 q;
{

            saved = a0->pos;
            if (sound_slot_is_playing_mp(a0, v->slot) == 0) {
                v->slot = moby_play_sound_mp(1, 4, a0);
            }
            v->unk_40 += 0.0022222223f;
            if (v->unk_40 > 0.13333334f) {
                v->unk_40 = 0.13333334f;
            }
            if (v->unk_52 == 1) {
                mine_offset_up(a0, &a0->pos, 0.05f);
                if (timer_tick_us(&v->unk_48)) {
                    v->unk_48 = 7;
                    v->unk_52 = 2;
                }
            } else if (v->unk_52 == 2) {
                mine_offset_up(a0, &a0->pos, -0.05f);
                if (timer_tick_us(&v->unk_48)) {
                    v->unk_52 = 0;
                }
            }
            vec_sub_ba(&d, &v->unk_54->pos, &a0->pos);
            vec_set_length_us(&d, &d, v->unk_40);
            vec_add_ab(&a0->pos, &a0->pos, &d);
            out.unk_19 = 3;
            {
                f32 w = pl != 0 ? ent_00539398((u8 *)pl, 6)->damage : ent_00539398(hero_local_get_us(0), 6)->damage;

                damage_info_fill(&out, a0, 0x10001, w, &d);
            }
            p = a0->pos;
            mine_offset_up(a0, &p, 0.35f);
            if (ball_damage_us(&p, 0x10, 0.35f, a0, &out)) {
                struct Moby *h = (struct MineMoby *)coll_result_mp_us.moby;
                if (h != 0 && (h->mode_flags & 0x1000) && h->oclass != 0x363 && h->oclass != 0x1099 &&
                    h->oclass != 0x458 && h->oclass != 0x365 && h->oclass != 0x367) {
                    a0->unk_BC = 1;
                }
            }
            p = a0->pos;
            mine_offset_up(a0, &p, 0.25f);
            if (coll_sphere_push(&p, D_L39_0024AEB8_00538C08, (u8 *)a0, 0.25f)) {
                vec_sub_ba(&q, &coll_result_mp_us.corrected, &p);
                vec_add_ab(&a0->pos, &a0->pos, &q);
            }
            if (timer_tick_us(&v->unk_58)) {
                a0->unk_BC = 1;
            }
        }
}
        moby_wobble(a0, &v->unk_60, &v->unk_64, DEG_TO_RAD(30.0f), DEG_TO_RAD(30.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(17.0f) * NTSC_FRAME_TIME);
        if (a0->state & 4) {
            vu0_v4 c;
            vu0_v4 dd;
{

            vec_sub_ba(&dd, &a0->pos, &from);
            c = dd;
            v->vel = c;
        }
}
    }
}

    if (!(a0->state & 2) && timer_tick_short_us(&v->arm_timer)) {
        a0->state |= 2;
        v->unk_54 = 0;
    }
    {
        struct MobyHit *r = damage_queue_get(a0, 0x01030000, 0);
        if (r != 0 && r->attacker != 0 && ((MineMoby *)r->attacker)->type != a0->type) {
            a0->unk_BC = 1;
        }
    }
    a0->hit = 0xFF;
    if (a0->state & 4) {
        if (v->unk_6C > 0.05f) {
            v->unk_6C *= 0.988f;
            if (v->unk_6C < 0.05f) {
                v->unk_6C = 0.05f;
            }
        }
        f = (f32)(frame_count_mp_us - v->frame_count) / 6.0f;
        if (f > 1.0f) {
            f = 1.0f;
        } else if (f < 0.0f) {
            f = 0.0f;
        }
        v->angle = angle_add_us(v->angle, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
        if (v->unk_36 == -1) {
            vu0_v4 b;
{

            b = v->dir;
            vec_set_length_us(&b, &b, 0.4f);
            vec_add_ba(&a0->pos, &a0->pos, &b);
            vec_set_length_us(&b, &b, v->unk_6C * fast_sin_us(v->angle) * f);
            vec_add_ab(&a0->pos, &a0->pos, &b);
        }
} else {
            a0->pos.z = a0->pos.z + v->unk_6C * fast_sin_us(v->angle) * f + 0.4f;
        }
    }
    if (a0->state & 2) {
        if (!(a0->state & 4)) {
            a0->unk_BC = 1;
            goto skip;
        }
        if (pl != 0 && vec_distance_xy_us(&pl->body_center, &a0->pos) < 1.4f &&
            fabs_asm(mine_height_of_point(a0, &pl->body_center)) < 0.9f && (a0->state & 0x10)) {
            a0->unk_BC = 1;
            goto skip;
        }
        if ((frame_count_mp_us & 3) == (((s32)a0 >> 8) & 3)) {
            vu0_v4 b;
            s32 j;
            struct Moby *m;
            struct Moby *best = 0;
            f32 bestd = 0.0f;
            f32 range = 10.0f;
{

            for (j = 0; (m = mp_target_mobys_us[j]) != 0; j++) {
                {
                    if (m->collision != 0) {
                        struct DamageRecord *r = moby_damage_record_us(m);
                        f32 d;

                        if (r != 0) {
                            MineTargetUnit *t2;
                            vu0_v4 *mp = &m->position;

                            b = *mp;
                            t2 = tgt_00539398(m);
                            if (t2 != 0) {
                                hero_raise_along_up(t2, &b, mp, ((MineThrownUpdateMpData *)r)->unk_10);
                            } else {
                                b.z += ((MineThrownUpdateMpData *)r)->unk_10;
                            }
                        } else {
                            b = m->position;
                        }
                        if (((vec_distance_us(&a0->pos, &b) > range + 4.0f) == 0) &&
                            team_can_damage_moby(pl->team, (struct Moby *)m, 0) != 0) {
                            if (vec_distance_us(&a0->pos, &b) < 2.0f) {
                                a0->unk_BC = 1;
                                break;
                            }
                            d = vec_distance_xy_us(&a0->pos, &b);
                            if (d < range && fabs_asm(mine_height_of_point(a0, &b)) < 2.65f &&
                                (v->unk_54 == 0 || v->unk_54->state == 0xFE || v->unk_54->state == 0xFD) &&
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

                b = a0->pos;
                mine_offset_up(a0, &b, 1.0f);
                c = best->position;
                mine_offset_up(a0, &c, 2.0f);
                if (coll_line_us((f32 *)&b, (u8 *)&c, D_L39_0024AEB8_00538C08, (u8 *)a0, 0) == 0 || (struct MineMoby *)coll_result_mp_us.moby == best) {
                    MineTargetUnit *t2;

                    a0->state |= 0x10;
                    moby_play_sound_mp(0, 0, a0);
                    v->unk_54 = best;
                    v->unk_40 = 0.0f;
                    v->unk_58 = 600;
                    v->unk_52 = 1;
                    v->unk_48 = 7;
                    t2 = (MineTargetUnit *)moby_get_guber(best);
                    if (t2 != 0 && ((t2->unk_03 & 0xF) == 0 || (t2->unk_03 & 0xF) == 3)) {
                        s32 ok = 0;

                        if ((t2->unk_03 & 0xF) == 0) {
                            ok = t2->unk_1A14 != 0;
                        } else if ((t2->unk_03 & 0xF) == 3 && t2->unk_2D8 != 0) {
                            ok = t2->unk_2D8->unk_1A14 != 0;
                        }
                        if (ok) {
                            MineNetMessage ev;
{

                            ev.d = 0xD;
                            ev.c = (pl->player_index << 16) | v->shot_id;
                            ev.a = 0x20;
                            ev.b = *(s32 *)t2;
                            ((s32 *)&ev.pos)[3] = mp_network_state_us.time;
                            ev.pos = best->position;
                            if (mp_network_state_us.offline == 0) {
                                dme_send_app_us(mp_network_state_us.reliable | 0x40, mp_network_state_us.connection, -1, mp_app_channel_1_us, 0x20, &ev);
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
    if (v->unk_5C < 0) {
        small_blast_spawn_us(a0, &a0->pos, -1, 0.33f, 0.0f);
        if (v->unk_5C == -2) {
            {
                MineNetMessage ev;

                {
                    ev.d = 0xD;
                    ev.c = (pl->player_index << 16) | v->shot_id;
                    ev.a = 0x10;
                    ev.b = 1;
                    ((s32 *)&ev.pos)[3] = mp_network_state_us.time;
                    ev.pos = a0->pos;
                    if (mp_network_state_us.offline == 0) {
                        dme_send_app_us(mp_network_state_us.reliable | 0x40, mp_network_state_us.connection, -1, mp_app_channel_1_us, 0x20, &ev);
                    }
                }
            }
        }
        RemoveMobyFromIndexList(a0, player_mine_lists_mp_us[pl->player_index]);
        moby_remove_us(a0);
        return;
    }
    if (coll_line_us((f32 *)&from, (u8 *)&a0->pos, D_L39_0024AEB8_00538C08 | 2, 0, 0)) {
        a0->unk_BC = 1;
        a0->pos = from;
    }
    if (a0->unk_BC != 0 && pl != 0) {
        vu0_v4 b;
        f32 dist = vec_distance_xy_us(&a0->pos, &pl->camera_pos);
{

        if (v->in_water == 0) {
            MineDamageRecord pr;
            vu0_v4 u;
            vu0_v4 s;
            vu0_v4 x;
            s32 n;
            s32 i;
{

            n = ball_damage_us(&a0->pos, 0x10, 2.0f, a0, 0);
            pr.damage = ent_00539398((u8 *)pl, 6)->damage;
            pr.owner = a0;
            pr.mask = 0x01010001;
            pr.unk_10 = 0x01010001;
            pr.a = 4;
            pr.b = 3;
            pr.type = a0->type;
            pr.unk_18 = -1;
            if (v->unk_36 == -1) {
                u = v->dir;
                vec_set_length_us(&u, &u, 1.0f);
            } else {
                up_00539398(&u);
            }
            for (i = 0; i < n; i++) {
                vec_sub_ba(&s, &coll_query_moby_list_us[i]->pos, &a0->pos);
                vec_set_length_us(&s, &s, 1.0f);
                vec3_cross_us(&x, &s, &u);
                vec3_cross_us(&s, &x, &u);
                vec_set_length_us(&b, &s, 0.25f);
                vec_set_length_us(&u, &u, 1.5f);
                vec_add_ab(&b, &b, &u);
                b.w = 5627.925f;
                damage_queue(coll_query_moby_list_us[i], &b);
            }
        }
}
        mine_find_surface(a0, &b, &a0->pos);
        if (v->in_water != 0) {
            mine_water_blast_fx_us(a0);
        } else if (v->unk_51 == 0 && vec_distance_us(&a0->pos, &b) > 2.0f) {
            vu0_v4 z;
{

            qzero(&z);
            spawn_explosion_effects_mp_us(a0, &z, 0, 0.0f, 0.0f, 3, 3, 5, 2.0f, 1.0f, 4.0f, 1.0f, 2, 7.0f, 0, 1, -1, 0, 0x01010001);
        }
} else {
            vu0_v4 dd;
            vu0_v4 *dp = 0;
{

            if (v->unk_36 == -1) {
                dd = v->dir;
                vec_set_length_us(&dd, &dd, 1.0f);
                dp = &dd;
            }
            mine_blast_spawn_us(&a0->pos, 1.0f, 2.0f, 1.0f, 0, 0x7F, 1.4f, 0x30, mine_blast_duration_a_us, mine_blast_duration_b_us, (s32)dp);
        }
}
        a0->unk_BC = 0;
        moby_play_sound_mp(2, 0, a0);
        if (pl != 0 && pl->is_local != 0) {
            {
                struct GameCamera *h = mp_game_cameras_us + pl->local_player;

                *(f32 *)&h->shake[0][0] = dist < 8.0f ? 0.55f - dist * 0.0225f : 0.100000024f;
            }
            (mp_game_cameras_us + pl->local_player)->shake[0][2] = 0x41;
            (mp_game_cameras_us + pl->local_player)->shake[0][3] = 0;
        }
        {
            MineNetMessage ev;

            {
                ev.d = 0xD;
                ev.c = (pl->player_index << 16) | v->shot_id;
                ev.a = 0x10;
                ev.b = 0;
                ((s32 *)&ev.pos)[3] = mp_network_state_us.time;
                ev.pos = a0->pos;
                if (mp_network_state_us.offline == 0) {
                    dme_send_app_us(mp_network_state_us.reliable | 0x40, mp_network_state_us.connection, -1, mp_app_channel_1_us, 0x20, &ev);
                }
            }
        }
        RemoveMobyFromIndexList(a0, player_mine_lists_mp_us[pl->player_index]);
        moby_remove_us(a0);
        return;
    }
}
    blob_shadow_add(a0, 0.25f);
}
/* localdecomp:end func_L39_00538C08 */
