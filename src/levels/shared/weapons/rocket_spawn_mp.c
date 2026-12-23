#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"
#include "names/variants/levels/shared/weapons/rocket_spawn_mp.h"

/* declared by functions of L39_0054A250.c, which this file was cut from */
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x21];
    s8 b21;
    u8 pad22[0x28 - 0x22];
    f32 f28;
    u8 pad2C[0x80 - 0x2C];
} T_0054A250;
extern f32 *moby_damage_record(void *);
extern s32 hero_weapon_upgraded_mp(void *, s32);
extern u8 hero_value_decode_table[];
extern T_0054A250 mp_weapon_table[];
extern s32 rocket_by_id_table_mp[][24];

/* localdecomp:start func_L39_0054AC10 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_0054AC10;

typedef struct {
    s32 team;
    s32 w4;
    u8 pad8[0xC30];
    s32 wC38;
} RocketPlayerInfo;

typedef struct {
    s32 w0;
    u8 pad4[0x9C];
    V4_0054AC10 pos;
    u8 padB0[0x3A0 - 0xB0];
    V4_0054AC10 v3A0;
    u8 pad3B0[0x1310 - 0x3B0];
    s32 w1310;
    u8 pad1314[0x19E4 - 0x1314];
    u8 chk;
    u8 pad19E5[0x1A08 - 0x19E5];
    u8 b1A08;
    u8 pad1A09[0x1A14 - 0x1A09];
    u8 b1A14;
    u8 pad1A15[0x2524 - 0x1A15];
    u8 *w2524;
    u8 pad2528[0x2544 - 0x2528];
    s32 w2544;
    s32 w2548;
    u8 pad254C[0x2558 - 0x254C];
    RocketPlayerInfo *info;
} RocketHero;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    struct RocketMoby *w0C;
    struct RocketMoby *target;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    s16 h24;
    u8 b26;
    u8 b27;
    f32 f28;
    s32 slot;
    V4_0054AC10 v30;
    V4_0054AC10 v40;
    s32 w50;
    s32 w54;
    u8 *owner;
    f32 f5C;
    f32 f60;
    s32 w64;
    s32 w68;
    u8 b6C;
    u8 b6D;
    u8 b6E;
    u8 b6F;
} RocketVars;

typedef struct RocketMoby {
    u8 pad0[0x10];
    V4_0054AC10 pos;
    u8 state;
    u8 pad21[0xB];
    f32 scale;
    u8 b30;
    u8 b31;
    s16 h32;
    u16 h34;
    u8 pad36[0x32];
    RocketVars *vars;
    u8 pad6C[0x24];
    s32 w90;
    u8 pad94[0x24];
    struct RocketMoby *parent;
    u8 bBC;
    u8 padBD[3];
    V4_0054AC10 mat[3];
} RocketMoby;

extern u8 *moby_spawn(s32, s32);
extern u8 *moby_get_guber(void *);
extern f32 vec_distance(void *, void *);
extern void vec_scale(u128_t *, u128_t *, f32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void direction_clamped_to_cone(u8 *, f32 *, void *, f32, f32, f32);
extern f32 rand_range_mp(f32, f32);
extern f32 rand_range_signed_mp(f32, f32);
extern f32 rand_angle_mp(void);
extern void gravity_up_at_mp(void *, void *, s32);
extern f32 vec3_dot(void *, void *);
extern void player_moby_lists_coll_on(s32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void player_moby_lists_coll_off(void);
extern void annihilator_missile_tail_point(u8 *a0, u8 *a1);
extern void moby_update_bounds(void *);
extern void func_L01_0044BE50(void *p, short *a, short n);
extern s32 gravity_slot_alloc(void *, void *, f32, f32, f32);
extern void dme_get_median_ping(u32 *, s32);

extern u32 rocket_trail_next_slot_mp __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B078, 4");
typedef struct {
    u8 pad0[0x21];
    s8 b21;
    u8 pad22[2];
    f32 f24;
    u8 pad28[0x58];
} MpRocketSpeedRow;
extern u8 hero_value_decode_table[];

/* Returns row weapon_id of the multiplayer weapon table. */
static __inline__ MpRocketSpeedRow *Entry_0054AC10(s32 weapon_id) {
    return &((MpRocketSpeedRow *)mp_weapon_table)[weapon_id];
}
extern s32 non_flat_gravity_mp;
__asm__(".extern D_L39_002429BC, 16");
extern RocketHero *mp_player_objects_0054AC10[2] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024CE20_0054AC10, 16");
extern V4_0054AC10 coll_hit_point_mp;
extern u8 rocket_trail_history_mp[];
extern short rocket_moby_list_mp[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024C040, 16");

/* Whether the hero's state is not 0x92 and the word at +4 of his player info is set; decides
   whether he takes part in rocket ids and lag compensation. */
static __inline__ s32 Check_0054AC10(RocketHero *ratchet) {
    s16 result = 0;

    if (ratchet != 0) {
        u32 buf[2];
        u8 *b;
        u8 *p = &ratchet->chk;
        s32 x = 0;
        s32 i;
        long t;

        t = *p;
        if (t != 0) {
            s32 n = *p;
            s32 m = n + 1;
            s32 k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x = buf[1];
        }
        if ((x ^ 0x92) != 0) {
            RocketPlayerInfo *q = ratchet->info;
            if (q != 0) {
                if (q->w4 != 0) {
                    result++;
                }
            }
        }
    }
    return (u8)result;
}

/* Whether the hero belongs to this console (+0x1A14). */
static __inline__ s32 Dead_0054AC10(RocketHero *ratchet) {
    return ratchet->b1A14 != 0;
}

/* Copies a quadword. */
static __inline__ void vcopy_0054AC10(void *out, void *in) {
    *(vu0_q *)out = *(vu0_q *)in;
}

/* Line test with the collision of the mobys listed for the player index in team turned on. */
static __inline__ s32 Los_0054AC10(void *from, void *to, u8 *ignore, s32 team) {
    s32 hit;

    player_moby_lists_coll_on(team);
    hit = coll_line(from, to, 0, ignore, 0);
    player_moby_lists_coll_off();
    return hit;
}

/* Spawns a homing rocket at pos aimed at target (or along the given direction), registers it
   under the owner's rocket id and returns it. Speed comes from the weapon table; it is reduced
   to compensate for a remote target's ping. */
RocketMoby *rocket_spawn_mp(RocketMoby *launcher, V4_0054AC10 *pos, RocketMoby *target, V4_0054AC10 aim_dir, RocketHero *ratchet, s32 rocket_id, f32 target_height, f32 lock_strength) {
    RocketMoby *rocket;
    RocketVars *vars;
    RocketHero *target_hero;
    f32 speed;
    f32 turn_scale;
    MpRocketSpeedRow *weapon_row;
    s32 trail_slot;
    u8 *r0;
    u8 *r1;
    V4_0054AC10 *p30;
    u8 *r2;

    if (ratchet == 0) {
        return 0;
    }
    rocket = (RocketMoby *)moby_spawn(0x108C, 0x80);
    if (rocket != 0) {
    rocket->b30 = 0xFF;
    rocket->b31 = 1;
    rocket->state = 0;
    rocket->h32 = 0xFF;
    rocket->h34 |= 0x100;
    rocket->parent = launcher;
    vars = rocket->vars;
    if (rocket_trail_next_slot_mp >= 0xC1) {
        rocket_trail_next_slot_mp = 0;
    }
    trail_slot = rocket_trail_next_slot_mp;
    vars->slot = trail_slot;
    rocket_trail_next_slot_mp = (s32)(trail_slot + 1) % 192;
    vars->owner = (u8 *)ratchet;
    rocket->w90 = ratchet->w0;
    if (hero_weapon_upgraded_mp((u8 *)ratchet, 4) != 0) {
        weapon_row = Entry_0054AC10(Entry_0054AC10(4)->b21);
    } else {
        weapon_row = Entry_0054AC10(4);
    }
    speed = weapon_row->f24 * 0.020000001f;
    vars->w68 = -1;
    vars->w64 = -1;
    if (ratchet->b1A14 != 0) {
        rocket_id_unreserve_mp(rocket_id);
    }
    r0 = (u8 *)&rocket->mat[0];
    r1 = (u8 *)&rocket->mat[1];
    r2 = (u8 *)&rocket->mat[2];
    p30 = &vars->v30;
    turn_scale = lock_strength * lock_strength;
    if (target != 0) {
        u8 *r = moby_get_guber(target);

        target_hero = 0;
        if (r != 0 && (r[3] & 0xF) == 0) {
            target_hero = (RocketHero *)r;
        }
        if (target_hero != 0) {
            if (Check_0054AC10(ratchet) && rocket_id != -1) {
                s32 team = ratchet->info->team;
                vars->w64 = rocket_id;
                vars->w68 = team;
                rocket_by_id_table_mp[team][rocket_id] = (s32)rocket;
            }
            if (target_hero->b1A14 == 0 && Check_0054AC10(target_hero)) {
                f32 d = vec_distance(&target_hero->pos, pos);

                if (d > 6.0f) {
                    u32 tmp = 0;
                    f32 r6;
                    f32 c;
                    f32 c2;
                    f32 lim;

                    dme_get_median_ping(&tmp, target_hero->info->team);
                    r6 = 6.0f / d;
                    tmp += (s32)((f32)(target_hero->info->wC38 * 4) * 20.0f);
                    c = r6 * 3.0f;
                    if (c > 3.0f) {
                        c = 3.0f;
                    }
                    c2 = ((f32)tmp * 50.0f / 1000.0f + c) / d;
                    if (c2 > 0.6f / speed) {
                        vars->b6F = 1;
                    }
                    lim = 0.65f / speed;
                    if (c2 > lim) {
                        c2 = lim;
                    }
                    speed = 1.0f / (1.0f / speed + c2);
                } else {
                    vars->b6F = 1;
                }
            } else if (Dead_0054AC10(target_hero)) {
                vars->b6D = 1;
            }
        }
    }
    rocket->pos = *pos;
    {
        V4_0054AC10 v10;
        V4_0054AC10 v20;
        V4_0054AC10 v30;

        if (target != 0) {
            vec_scale((u128_t *)&v20, (u128_t *)&target->mat[2], target_height);
            vec_add_ba(&v10, &target->pos, &v20);
        } else {
            qzero(&v10);
        }
        if (target != 0) {
            vec_sub_ab(&rocket->mat[0], &v10, &rocket->pos);
            vec_set_length(r0, r0, 1.0f);
            vec3_cross(r1, r0, ratchet->w2524 + 0xE0);
            vec_set_length(r1, r1, 1.0f);
            vec3_cross(r2, r1, r0);
        } else {
            rocket->mat[0] = aim_dir;
            if (ratchet->w1310 != 0 && ratchet->b1A08 == 0) {
                direction_clamped_to_cone((u8 *)ratchet, (f32 *)(r0), pos, 1.0f, 75.0f, 0.52359879f);
            }
            vec3_cross(r1, r0, &ratchet->v3A0);
            vec_set_length(r1, r1, 1.0f);
            vec3_cross(r2, r1, r0);
        }
    rocket->mat[0].w = rocket->mat[1].w = rocket->mat[2].w = 0.0f;
    vars->f60 = turn_scale;
    vars->w0C = launcher;
    vars->f1C = rand_range_mp(2.0f, 5.0f);
    if (target != 0) {
        vars->f1C = 0.0f;
    }
    vars->f20 = rand_range_signed_mp(6.0f, 10.0f);
    vars->f18 = speed;
    vars->f28 = rand_angle_mp();
    vars->target = target;
    vars->b27 = 1;
    vars->b26 = 1;
    vars->f5C = 3.0f;
    if (ratchet->b1A14 != 0) {
        vars->f5C = 1.0f;
    }
    vcopy_0054AC10(&vars->v30, &rocket->mat[0]);
    qzero(&vars->v40);
    if (non_flat_gravity_mp != 0) {
        f32 k;

        gravity_up_at_mp(&rocket->pos, &v20, 1);
        k = vec3_dot(&v20, p30);
        vec_scale((u128_t *)&v30, (u128_t *)&v20, k);
        vec_sub_ab(&vars->v30, &vars->v30, &v30);
    }
    if (target != 0) {
        u8 *r = (u8 *)moby_damage_record(target);

        if (r != 0) {
            *(u16 *)(r + 0x1E) |= 0x80;
            if (r[0xB] != 0) {
                vars->b26 = 0;
            }
        }
    }
    vars->h24 = 95.0f / speed;
    if (target != 0) {
        vec_scale((u128_t *)&v20, (u128_t *)&target->mat[2], target_height);
        vec_add_ab(&v20, &target->pos, &v20);
        vars->x = v20.x;
        vars->y = v20.y;
        vars->z = v20.z;
        vars->f14 = target_height;
    }
    {
        RocketHero *s;
        u8 *w;
        s32 k;

        v20 = launcher->pos;
        v20.z = pos->z;
        k = ratchet->w2544;
        s = mp_player_objects_0054AC10[k];
        w = ratchet->w2524;
        k = -1;
        if (s != 0) {
            k = s->w2548;
        }
        if (Los_0054AC10(&v20, pos, w, k) != 0) {
            rocket->bBC = 1;
            rocket->pos = coll_hit_point_mp;
        }
    }
    annihilator_missile_tail_point((u8 *)rocket, rocket_trail_history_mp + vars->slot * 64);
    moby_update_bounds(rocket);
    func_L01_0044BE50(rocket, rocket_moby_list_mp, 0x1F);
    rocket->scale *= 2.5f;
    vars->w50 = gravity_slot_alloc(rocket, 0, 1.0f, 1.0f, 1.0f);
    }
    }
    return rocket;
}
/* localdecomp:end func_L39_0054AC10 */

/* localdecomp:start func_L39_0054B4B8 */
extern u8 hero_value_decode_table[];
extern s32 non_flat_gravity_mp;
extern RocketHero *mp_player_objects_0054AC10[2] __attribute__((section(".sdata")));
extern V4_0054AC10 coll_hit_point_mp;
extern u8 rocket_trail_history_mp[];
extern short rocket_moby_list_mp[] __attribute__((section(".sdata")));

/* ---- draft body ---- */
typedef struct {
    u8 pad0[0x21];
    s8 b21;
    u8 pad22[0x30 - 0x22];
    f32 f30;
    u8 pad34[0x80 - 0x34];
} MpRocketDamageRow;

typedef struct {
    u8 pad0[0x18];
    struct RocketMoby *hit;
    s32 w1C;
    V4_0054AC10 v20;
    V4_0054AC10 v30;
    V4_0054AC10 v40;
} RocketCollResult;

typedef struct {
    V4_0054AC10 dir;
    struct RocketMoby *m;
    s32 w14;
    u8 b18;
    u8 b19;
    u16 h1A;
    f32 f1C;
    s32 w20;
    s32 w24;
    s32 w28;
    s32 w2C;
} RocketDamageRecord;

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    u8 padC[0x170 - 0xC];
    s32 w170;
    u8 pad174[0x7D4 - 0x174];
    u8 b7D4;
} RocketNetState;

/* Returns row weapon_id of the multiplayer weapon table. */
static __inline__ MpRocketDamageRow *Entry_0054B4B8(s32 weapon_id) {
    return &((MpRocketDamageRow *)mp_weapon_table)[weapon_id];
}

extern RocketHero *mp_player_objects[] __attribute__((section(".sdata")));
/* The rocket's line test, with collision turned on for the mobys listed under the index at
   +0x2548 of player a's record. */
static __inline__ s32 Los_0054B4B8(void *from, void *to, s32 mask, void *ignore, s32 info, s32 player_index) {
    RocketHero *b = mp_player_objects[player_index];
    s32 hit;

    player_index = -1;
    if (b != 0) {
        player_index = b->w2548;
    }
    player_moby_lists_coll_on(player_index);
    hit = coll_line(from, to, mask, ignore, info);
    player_moby_lists_coll_off();
    return hit;
}

extern RocketCollResult coll_result;
extern RocketHero *mp_player_objects[];
extern RocketNetState mp_network_state;
extern s32 rocket_status_message_id_mp;
__asm__(".extern D_L39_0024112C, 4");
extern s32 frame_count_mp;

extern f32 vec_length(void *);
extern void quat_rotate_vec(void *, void *, void *);
extern f32 fast_asin(f32);
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern f32 vec_distance_xy(void *, void *);
extern s32 timer_tick_short(void *);
extern void func_L19_003B1A70(s32, void *, s32);
extern void damage_queue(void *, void *);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void big_blast_spawn(void *, void *, void *, s32, f32);
extern void rocket_explode_mp(void *, void *, void *, s32);
extern void rocket_trail_fx_mp(void *, void *, s32);
extern void rocket_incoming_check_mp(void *, void *, void *, f32);
extern void annihilator_missile_draw_callback(void *);
extern s32 sphere_in_view_mp(void *, void *, f32);
extern void draw_callback_add(void *, void *);
extern void projectile_curve_release(s32);
extern void RemoveMobyFromIndexList(void *, void *);
extern void rocket_id_release_mp(void *);
extern void moby_remove(void *);
extern void dme_send_app(s32, s32, s32, s32, s32, void *);

/* Loads a quadword vector into a VU0 register. */
static __inline__ vu0_q vq_load(void *s) {
    vu0_q q;
    __asm__("lqc2 %0, %1" : "=j"(q) : "m"(*(vu0_v4 *)s));
    return q;
}
/* Stores qa plus the vector at b into out (x, y and z). */
static __inline__ void vq_add_qb(void *out, vu0_q qa, void *b) {
    vu0_q qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)out) : "j"(qr));
}
/* Stores the vector at a minus qb into out (x, y and z). */
static __inline__ void vq_sub_aq(void *out, void *a, vu0_q qb) {
    vu0_q qa, qr;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)out) : "j"(qr));
}
/* Per-frame update of a homing rocket: steers towards the target with a limited turn rate,
   moves, leaves its trail, tests for hits and explodes. When the target is a local hero, this
   console reports the outcome to the others. */
void rocket_update_mp(RocketMoby *rocket) {
    V4_0054AC10 old_pos;
    V4_0054AC10 up;
    V4_0054AC10 target_pos;
    V4_0054AC10 aim_point;
    V4_0054AC10 to_target;
    V4_0054AC10 v50;
    V4_0054AC10 v60;
    V4_0054AC10 v70;
    union {
        V4_0054AC10 v;
        u8 b[16];
    } u80;
    RocketDamageRecord damage_desc;
    union {
        V4_0054AC10 v;
        u8 b[16];
    } uC0;
    f32 dist;
    s32 can_hit;
    s32 proximity_hit;
    s32 remote_forced;
    RocketVars *vars;
    RocketMoby *target;
    RocketMoby *ignore_moby;
    MpRocketDamageRow *weapon_row;
    V4_0054AC10 *dirv;
    f32 turn_threshold;
    f32 max_climb;
    f32 max_turn_degrees;
    f32 lead_length;
    f32 dot;
    f32 steer_length;
    f32 range;
    s32 detail;
    s32 hit_target;
    s32 coll_mask;
    s32 i;
    /* hitpos: the 1 that m->bBC gets when the shot ends at a point (2: it hit an object). A local, not
     * the literal, for reload: it lives across calls (39) and is only ever set to 1, so local-alloc.c's
     * update_equiv_regs makes it REG_EQUIV to 1 and global.c leaves it without a register; reload1.c
     * then loads the 1 at each store. At the store in the b6E block v0 (&`coll_result`.v20) and v1
     * (the v20 copy) are live, so find_reload_regs takes a0 (order_regs_for_reload, REG_ALLOC_ORDER):
     * a0 joins the spill registers, finish_spills offers it at every insn where it is free, and the
     * round robin of allocate_reload_reg over {v0, v1, a0, vf1, vf2} gives the other reloads retail's
     * registers (with the literal a0 is never a spill register: 13 rows). Precedent for a local
     * holding a stored constant: `hero_hold_layers_update`
     * (src/levels/shared/L01_004E8EE0.c, `u8 v = 1; p->active = v; ... v = 0;`, for loop.c). */
    s32 hitpos = 1; /* FAKEMATCH: extra temporary holding the stored 1, so reload picks retail's spill registers */

    vars = rocket->vars;
    target = vars->target;
    old_pos = rocket->pos;
    gravity_up_at_mp(&rocket->pos, &up, 1);
    can_hit = 1;
    if (target != 0) {
        f32 *hp = moby_damage_record(target);

        if (target->state == 0xFE || (target->state == 0xFD || (hp != 0 && hp[0] <= 0.0f))) {
            vars->target = 0;
            target = 0;
        } else {
            target_pos = target->pos;
            if (hp != 0) {
                vec_scale((u128_t *)&aim_point, (u128_t *)&target->mat[2], hp[4]);
                vec_add_ab(&target_pos, &target_pos, &aim_point);
            }
        }
    }
    proximity_hit = 0;
    remote_forced = 0;
    if (vars->w64 != -1 && vars->b6D == 0 && vars->b6F == 0 && vars->b6C != 2) {
        if (vars->b6C != 4) can_hit = 0;
    }
    if (target != 0 && ((frame_count_mp & 3) != 0 || (vars->b6C == 2 && vars->b6D == 0)) && vars->h24 < 0x128
        && (s8)target->state >= 0 && vars->b26 != 0) {
        vu0_q vE0;
        vu0_q vF0;

        aim_point.x = vars->x;
        aim_point.y = vars->y;
        aim_point.z = vars->z;
        aim_point.w = 0.0f;
        turn_threshold = 2.0f;
        max_climb = 0.0187199991f;
        max_turn_degrees = 15.0f;
        vec_sub_ba(&to_target, &target_pos, &aim_point);
        vec_add_ab(&v50, &target_pos, &to_target);
        lead_length = vec_length(&to_target);
        vF0 = vq_load(&v50);
        vE0 = vq_load(&rocket->pos);
        vq_add_qb(&v60, vF0, &vars->v40);
        vq_sub_aq(&v70, &v60, vE0);
        if (vars->w64 != -1 && vars->b6D == 0) {
            switch (vars->b6C) {
            case 2:
                turn_threshold = -7.0f;
                max_climb = 6.28318548f;
                max_turn_degrees = 360.0f;
                can_hit = 1;
                break;
            case 3:
                turn_threshold = 7.0f;
                break;
            case 4:
                can_hit = 1;
                turn_threshold = 7.0f;
                break;
            }
        }
        dot = vec3_dot(&vars->v30, &v70);
        steer_length = vec_length(&v70);
        range = vec_distance(&target_pos, &rocket->pos);
        if (turn_threshold < dot && steer_length != 0.0f && lead_length != 0.0f) {
            f32 z = rocket->mat[0].z;
            f32 d;

            vec3_cross(&u80.v, &v70, &vars->v30);
            vec_set_length(&u80.v, &u80.v, 1.0f);
            d = vec_length(&vars->v30) * vec_length(&v70);
            if (d == 0.0f) {
                rocket->mat[0] = vars->v30;
            } else {
                f32 a = 1.57079637f - fast_asin(dot / d);
                f32 lim = max_turn_degrees * 0.0174532924f;
                f32 h;

                if (lim < a) {
                    a = lim;
                } else if (a < -lim) {
                    a = -lim;
                }
                h = a * 0.5f * vars->f60;
                vec_scale((u128_t *)&u80.v, (u128_t *)&u80.v, fast_sin(h));
                u80.v.w = fast_cos(h);
                quat_rotate_vec(&rocket->mat[0], &vars->v30, &u80.v);
            }
            {
                f32 dz = rocket->mat[0].z - z;

                if (max_climb < fabs_asm(dz)) {
                    rocket->mat[0].z = (0.0f < dz) ? z + max_climb : z - max_climb;
                }
            }
            vec3_cross(&rocket->mat[1], &rocket->mat[0], &up);
            vec_set_length(&rocket->mat[1], &rocket->mat[1], 1.0f);
            vec3_cross(&rocket->mat[2], &rocket->mat[1], &rocket->mat[0]);
            vars->v30 = rocket->mat[0];
            if (range <= vars->f18 && can_hit != 0) {
                if (coll_line(&rocket->pos, &target_pos, 0x12, ((RocketHero *)vars->owner)->w2524, 0) == 0) {
                    *(u128_t *)&coll_result.v20 = *(u128_t *)&target_pos;
                    coll_result.w1C = -1;
                    proximity_hit = 1;
                    coll_result.hit = target;
                }
            }
        } else if (dot < 0.0f) {
            vars->b6E = 1;
            if (vars->w64 != 0 && vars->b6D != 0 && vars->b6C == 0) {
                u80.b[2] = vars->w68;
                u80.b[0] = vars->w64;
                u80.b[1] = 3;
                if (mp_network_state.w170 == 0) {
                    dme_send_app(mp_network_state.b7D4 | 0x80, mp_network_state.w4, -1, rocket_status_message_id_mp, 3, u80.b);
                }
                vars->b6C = 3;
            }
        }
        rocket_incoming_check_mp(rocket, &target_pos, &to_target, range);
    } else {
        func_L19_003B1A70(vars->w50, &vars->v30, 0);
        rocket->mat[0] = vars->v30;
        vec3_cross(&rocket->mat[1], &rocket->mat[0], &up);
        vec_set_length(&rocket->mat[1], &rocket->mat[1], 1.0f);
        vec3_cross(&rocket->mat[2], &rocket->mat[1], &rocket->mat[0]);
    }
    if (target != 0) {
        vars->x = target_pos.x;
        vars->y = target_pos.y;
        vars->z = target_pos.z;
    }
    rocket->mat[0].w = rocket->mat[1].w = rocket->mat[2].w = 0.0f;
    vec_scale((u128_t *)&aim_point, (u128_t *)&rocket->mat[0], vars->f18);
    vec_add_ab(&rocket->pos, &rocket->pos, &aim_point);
    if (rocket->pos.x < 2.0f || 1021.0f < rocket->pos.x || rocket->pos.y < 2.0f || 1021.0f < rocket->pos.y
        || rocket->pos.z < 2.0f || 1021.0f < rocket->pos.z) {
        RemoveMobyFromIndexList(rocket, rocket_moby_list_mp);
        projectile_curve_release(vars->w50);
        rocket_id_release_mp(rocket);
        moby_remove(rocket);
        return;
    }
    annihilator_missile_tail_point((u8 *)rocket, (u8 *)&to_target);
    {
        V4_0054AC10 *trail = (V4_0054AC10 *)(rocket_trail_history_mp + (vars->slot << 6));

        for (i = 3; i > 0; i--) {
            trail[i] = trail[i - 1];
        }
        trail[0] = to_target;
    }
    detail = 4;
    v50 = rocket->pos;
    v50.w = 1.0f;
    if (sphere_in_view_mp(&v50, &dist, 96.0f) != -1) {
        if (dist < 1024.0f) {
            detail = 1;
        } else if (dist < 4096.0f) {
            detail = 2;
        } else {
            detail = 3;
        }
    }
    vars->b27++;
    if (detail < 4) {
        if (vars->b27 >= 4) {
            draw_callback_add(annihilator_missile_draw_callback, rocket);
        }
        rocket_trail_fx_mp(rocket, &old_pos, detail);
    }
    v60 = rocket->pos;
    vec_scale((u128_t *)&v70, (u128_t *)&up, -0.25f);
    vec_add_ba(&v70, &rocket->pos, &v70);
    if (coll_line(&v60, &v70, 2, 0, 0) != 0) {
        vec_scale((u128_t *)&v60, (u128_t *)&up, 0.25f);
        vec_add_ba(&rocket->pos, &coll_result.v20, &v60);
    }
    damage_desc.m = rocket;
    hit_target = 0;
    damage_desc.w14 = 0x1030001;
    if (hero_weapon_upgraded_mp(vars->owner, 4) != 0) {
        weapon_row = Entry_0054B4B8(Entry_0054B4B8(4)->b21);
    } else {
        weapon_row = Entry_0054B4B8(4);
    }
    damage_desc.f1C = weapon_row->f30;
    damage_desc.w20 = 1;
    coll_mask = 0;
    damage_desc.dir = aim_point;
    vec_set_length(&damage_desc.dir, &damage_desc.dir, 1.5f);
    damage_desc.dir.w = 5627.9248f;
    damage_desc.b18 = 3;
    damage_desc.b19 = 3;
    damage_desc.h1A = *(u16 *)((u8 *)rocket + 0xAA);
    damage_desc.w28 = vars->w54;
    ignore_moby = (RocketMoby *)((RocketHero *)vars->owner)->w2524;
    if (can_hit == 0) {
        coll_mask = 2;
    } else if (vars->b6C == 3) {
        ignore_moby = target;
    }
    if (proximity_hit == 0) {
        s32 r;

        r = Los_0054B4B8(&old_pos, &rocket->pos, coll_mask, ignore_moby, (s32)&damage_desc, ((RocketHero *)vars->owner)->w2544);
        if (r == 0) {
            goto checked;
        }
    }
    ignore_moby = 0;
    if (proximity_hit != 0 && target != 0) {
        hit_target = 1;
        damage_queue(target, &damage_desc);
    }
    if (coll_result.hit != 0) {
        if ((u8 *)coll_result.hit != ((RocketHero *)vars->owner)->w2524 && coll_result.hit != vars->w0C) {
            rocket->bBC = 2;
            ignore_moby = rocket;
            rocket->pos = coll_result.v20;
            if (coll_result.hit == target) {
                hit_target = 1;
            }
        }
    } else if (coll_result.w1C > 0) {
        rocket->bBC = hitpos;
        rocket->pos = coll_result.v20;
    }
checked:
    if (rocket->bBC == 0 && vars->b6C == 1) {
        remote_forced = 1;
        rocket->bBC = 1;
        *(u128_t *)&coll_result.v20 = *(u128_t *)&rocket->pos;
        coll_result.hit = rocket;
        coll_result.w1C = -1;
    }
    if (vars->b6E != 0 && vars->b6C == 2) {
        /* Dead store (hitpos is 1 already), for sched1: with a set of hitpos in this block sched1 keeps
         * retail's order here (the v20 copy loaded after the lo_sum of &`coll_result`.v20), so
         * local-alloc gives v0/v1/a1/a0 as retail; reload deletes the set (reload1.c deletes the insns
         * that made the equivalence of a pseudo without a register). Without it: 23 rows (21 for the
         * best order of the four statements). Precedents: `shock_blaster_update`, `shuttle_fly_path`. */
        rocket->bBC = hitpos = 1; /* FAKEMATCH: dead store to hitpos (already 1), keeps sched1's order in this block */
        *(u128_t *)&coll_result.v20 = *(u128_t *)&target_pos;
        coll_result.hit = target;
        coll_result.w1C = -1;
    }
    if (rocket->bBC != 0) {
        s32 aim;

        if (vars->w64 != -1) {
            if (vars->b6D != 0) {
                u80.b[0] = vars->w64;
                u80.b[2] = vars->w68;
                u80.b[1] = hit_target ? 2 : 4;
                if (mp_network_state.w170 == 0) {
                    dme_send_app(mp_network_state.b7D4 | 0xC0, mp_network_state.w4, -1, rocket_status_message_id_mp, 3, u80.b);
                }
            } else if (vars->w68 == mp_network_state.w8) {
                u80.b[0] = vars->w64;
                u80.b[2] = vars->w68;
                u80.b[1] = 1;
                if (mp_network_state.w170 == 0) {
                    dme_send_app(mp_network_state.b7D4 | 0x80, mp_network_state.w4, -1, rocket_status_message_id_mp, 3, u80.b);
                }
            }
        }
        moby_play_sound_mp(0, 0, rocket);
        gravity_up_at_mp(&rocket->pos, &u80.v, 1);
        aim = 1;
        if (coll_result.hit != 0 && coll_result.w1C <= 0) {
            vec_sub_ba(&uC0.v, (u8 *)vars->owner + 0x23A0, &rocket->pos);
            vec_set_length(&uC0.v, &uC0.v, 1.0f);
        } else {
            vec_set_length(&uC0.v, &coll_result.v40, 1.0f);
            if (0.1f <= fabs_asm(vec3_dot(&uC0.v, &u80.v))) {
                aim = 0;
            }
        }
        {
            f32 h = 0.0f;

            if (aim != 0) {
                h = raycast_down_height_front(&rocket->pos, 0, 0, 0.5f);
            }
            big_blast_spawn(rocket, &rocket->pos, &uC0.v, detail, h);
        }
        rocket_explode_mp(rocket, &u80.v, ignore_moby, remote_forced);
        RemoveMobyFromIndexList(rocket, rocket_moby_list_mp);
        projectile_curve_release(vars->w50);
        rocket_id_release_mp(rocket);
        moby_remove(rocket);
        return;
    }
    if (timer_tick_short(&vars->h24) == 0 && !(90.0f < vec_distance_xy(&rocket->pos, &((RocketHero *)vars->owner)->pos))) {
        return;
    }
    if (vars->w64 != -1 && vars->b6D != 0) {
        uC0.b[0] = vars->w64;
        uC0.b[2] = vars->w68;
        uC0.b[1] = 4;
        if (mp_network_state.w170 == 0) {
            dme_send_app(mp_network_state.b7D4 | 0x80, mp_network_state.w4, -1, rocket_status_message_id_mp, 3, uC0.b);
        }
    }
    RemoveMobyFromIndexList(rocket, rocket_moby_list_mp);
    projectile_curve_release(vars->w50);
    rocket_id_release_mp(rocket);
    moby_remove(rocket);
}
/* localdecomp:end func_L39_0054B4B8 */
