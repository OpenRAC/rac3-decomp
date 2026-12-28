#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_weapons_records.h"
#include "structs/globals_weapons.h"
#include "structs/weapons_types.h"
#include "structs/moby.h"
#include "structs/enemy.h"

extern struct DamageRecord *moby_damage_record_us(void *);
extern s32 hero_weapon_upgraded_mp_us(void *, s32);
extern u8 hero_value_decode_table_us[];
extern struct MpWeaponTable mp_weapon_table_us[];
extern s32 rocket_by_id_table_mp_us[][24];

/* localdecomp:start func_L39_0054A2F0 */
#include "vu0.h"


typedef struct {
    f32 x;
    f32 y;
    f32 z;
    struct RocketSpawnRocketMoby *unk_0C;
    struct RocketSpawnRocketMoby *target;
    f32 unk_14;
    f32 scale;
    f32 unk_1C;
    f32 unk_20;
    s16 unk_24;
    u8 unk_26;
    u8 unk_27;
    f32 unk_28;
    s32 slot;
    vu0_v4 unk_30;
    vu0_v4 unk_40;
    s32 gravity;
    u8 pad54[4];
    u8 *owner;
    f32 unk_5C;
    f32 unk_60;
    s32 unk_64;
    s32 team;
    u8 pad6C;
    u8 unk_6D;
    u8 pad6E;
    u8 unk_6F;
} RocketSpawnRocketVars;

typedef struct RocketSpawnRocketMoby {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0xB];
    f32 scale;
    u8 update_dist;
    u8 in_view;
    s16 draw_dist;
    u16 mode_flags;
    u8 pad36[0x32];
    RocketSpawnRocketVars *vars;
    u8 pad6C[0x24];
    s32 collector_uid;
    u8 pad94[0x24];
    struct RocketSpawnRocketMoby *parent;
    u8 unk_BC;
    u8 padBD[3];
    vu0_v4 mat[3];
} RocketSpawnRocketMoby;

extern struct Moby *moby_spawn_us(s32, s32);
extern struct RocketRecord *moby_get_guber(void *);
extern f32 vec_distance_us(void *, void *);
extern void vec_scale_us(vu0_q *, vu0_q *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);
extern void direction_clamped_to_cone(u8 *, f32 *, void *, f32, f32, f32);
extern f32 rand_range_mp_us(f32, f32);
extern f32 rand_range_signed_mp_us(f32, f32);
extern f32 func_L39_005B25C8_0054A2F0(void);
extern void gravity_up_at_mp(void *, void *, s32);
extern f32 vec3_dot_us(void *, void *);
extern void player_moby_lists_coll_on(s32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void player_moby_lists_coll_off(void);
extern void annihilator_missile_tail_point(u8 *a0, u8 *a1);
extern void moby_update_bounds_us(void *);
extern void append_unique_moby_index(void *p, short *a, short n);
extern s32 gravity_slot_alloc(void *, void *, f32, f32, f32);
extern void dme_get_median_ping_us(u32 *, s32);

extern u32 D_L39_0024B188_0054A2F0 __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B188_0054A2F0, 4");

/* Returns row weapon_id of the multiplayer weapon table. */
static __inline__ MpRocketSpeedRow *Entry_0054AC10(s32 i) {
    return &((MpRocketSpeedRow *)mp_weapon_table_us)[i];
}
extern s32 non_flat_gravity_mp_us;
__asm__(".extern D_L39_00242B3C, 16");
extern RocketHero *D_L39_0024CF20_0054A2F0[2] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024CF20_0054A2F0, 16");
extern vu0_v4 coll_hit_point_mp_us;
extern u8 rocket_trail_history_mp_us[];
extern short rocket_moby_list_mp_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024C140, 16");

/* Whether the hero's state is not 0x92 and the word at +4 of his player info is set; decides
   whether he takes part in rocket ids and lag compensation. */
static __inline__ s32 Check_0054AC10(RocketHero *g) {
    s16 flag = 0;

    if (g != 0) {
        u32 buf[2];
        u8 *b;
        u8 *p = &g->chk;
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
                *b++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x = buf[1];
        }
        if ((x ^ 0x92) != 0) {
            RocketPlayerInfo *q = g->info;
            if (q != 0) {
                if (q->unk_04 != 0) {
                    flag++;
                }
            }
        }
    }
    return (u8)flag;
}

/* Whether the hero belongs to this console. */
static __inline__ s32 Dead_0054AC10(RocketHero *p) {
    return p->is_local != 0;
}

static __inline__ void vcopy_0054AC10(void *d, void *s) {
    *(vu0_q *)d = *(vu0_q *)s;
}

/* Line test with the collision of the mobys listed for the player index in team turned on. */
static __inline__ s32 Los_0054AC10(void *from, void *to, u8 *ignore, s32 team) {
    s32 hit;

    player_moby_lists_coll_on(team);
    hit = coll_line_us(from, to, 0, ignore, 0);
    player_moby_lists_coll_off();
    return hit;
}

/* Spawns a homing rocket at pos aimed at target (or along the given direction), registers it
   under the owner's rocket id and returns it. Speed comes from the weapon table; it is reduced to
   compensate for a remote target's ping. */
RocketSpawnRocketMoby *rocket_spawn_mp_us(struct Moby *a0, vu0_v4 *a1, struct Moby *a2, vu0_v4 a3, RocketHero *a4, s32 a5, f32 f12, f32 f13) {
    struct Moby *m;
    RocketSpawnRocketVars *vars;
    RocketHero *t;
    f32 scale;
    f32 sq;
    MpRocketSpeedRow *e;
    s32 cnt;
    u8 *r0;
    u8 *r1;
    vu0_v4 *p30;
    u8 *r2;

    if (a4 == 0) {
        return 0;
    }
    m = moby_spawn_us(0x108C, 0x80);
    if (m != 0) {
    m->update_dist = 0xFF;
    m->in_view = 1;
    m->state = 0;
    m->draw_dist = 0xFF;
    m->mode_flags |= 0x100;
    m->parent = a0;
    vars = m->pvar;
    if (D_L39_0024B188_0054A2F0 >= 0xC1) {
        D_L39_0024B188_0054A2F0 = 0;
    }
    cnt = D_L39_0024B188_0054A2F0;
    vars->slot = cnt;
    D_L39_0024B188_0054A2F0 = (s32)(cnt + 1) % 192;
    vars->owner = (u8 *)a4;
    m->guber = a4->collector_uid;
    if (hero_weapon_upgraded_mp_us((u8 *)a4, 4) != 0) {
        e = Entry_0054AC10(Entry_0054AC10(4)->weapon_id);
    } else {
        e = Entry_0054AC10(4);
    }
    scale = e->unk_24 * NTSC_FRAME_TIME;
    vars->team = -1;
    vars->unk_64 = -1;
    if (a4->is_local != 0) {
        rocket_id_unreserve_mp_us(a5);
    }
    r0 = (u8 *)&m->matrix[0];
    r1 = (u8 *)&m->matrix[1];
    r2 = (u8 *)&m->matrix[2];
    p30 = &vars->unk_30;
    sq = f13 * f13;
    if (a2 != 0) {
        struct RocketRecord *r = moby_get_guber(a2);

        t = 0;
        if (r != 0 && (r->unk_03 & 0xF) == 0) {
            t = (RocketHero *)r;
        }
        if (t != 0) {
            if (Check_0054AC10(a4) && a5 != -1) {
                s32 team = a4->info->team;
                vars->unk_64 = a5;
                vars->team = team;
                rocket_by_id_table_mp_us[team][a5] = (s32)m;
            }
            if (t->is_local == 0 && Check_0054AC10(t)) {
                f32 d = vec_distance_us(&t->pos, a1);

                if (d > 6.0f) {
                    u32 tmp = 0;
                    f32 r6;
                    f32 c;
                    f32 c2;
                    f32 lim;

                    dme_get_median_ping_us(&tmp, t->info->team);
                    r6 = 6.0f / d;
                    tmp += (s32)((f32)(t->info->unk_C38 * 4) * (1000.0f / 60.0f));
                    c = r6 * 3.0f;
                    if (c > 3.0f) {
                        c = 3.0f;
                    }
                    c2 = ((f32)tmp * 60.0f / 1000.0f + c) / d;
                    if (c2 > 0.6f / scale) {
                        vars->unk_6F = 1;
                    }
                    lim = 0.65f / scale;
                    if (c2 > lim) {
                        c2 = lim;
                    }
                    scale = 1.0f / (1.0f / scale + c2);
                } else {
                    vars->unk_6F = 1;
                }
            } else if (Dead_0054AC10(t)) {
                vars->unk_6D = 1;
            }
        }
    }
    m->position = *a1;
    {
        vu0_v4 v10;
        vu0_v4 v20;
        vu0_v4 v30;

        if (a2 != 0) {
            vec_scale_us((vu0_q *)&v20, (vu0_q *)&a2->matrix[2], f12);
            vec_add_ba(&v10, &a2->position, &v20);
        } else {
            qzero(&v10);
        }
        if (a2 != 0) {
            vec_sub_ab(&m->matrix[0], &v10, &m->position);
            vec_set_length_us(r0, r0, 1.0f);
            vec3_cross_us(r1, r0, a4->body_moby + 0xE0);
            vec_set_length_us(r1, r1, 1.0f);
            vec3_cross_us(r2, r1, r0);
        } else {
            m->matrix[0] = a3;
            if (a4->look_cam_mode != 0 && a4->wading == 0) {
                direction_clamped_to_cone((u8 *)a4, (f32 *)(r0), a1, 1.0f, 75.0f, DEG_TO_RAD(30.0f));
            }
            vec3_cross_us(r1, r0, &a4->unk_3A0);
            vec_set_length_us(r1, r1, 1.0f);
            vec3_cross_us(r2, r1, r0);
        }
    m->matrix[0].w = m->matrix[1].w = m->matrix[2].w = 0.0f;
    vars->unk_60 = sq;
    vars->unk_0C = a0;
    vars->unk_1C = rand_range_mp_us(2.0f, 5.0f);
    if (a2 != 0) {
        vars->unk_1C = 0.0f;
    }
    vars->unk_20 = rand_range_signed_mp_us(6.0f, 10.0f);
    vars->scale = scale;
    vars->unk_28 = func_L39_005B25C8_0054A2F0();
    vars->target = a2;
    vars->unk_27 = 1;
    vars->unk_26 = 1;
    vars->unk_5C = 3.0f;
    if (a4->is_local != 0) {
        vars->unk_5C = 1.0f;
    }
    vcopy_0054AC10(&vars->unk_30, &m->matrix[0]);
    qzero(&vars->unk_40);
    if (non_flat_gravity_mp_us != 0) {
        f32 k;

        gravity_up_at_mp(&m->position, &v20, 1);
        k = vec3_dot_us(&v20, p30);
        vec_scale_us((vu0_q *)&v30, (vu0_q *)&v20, k);
        vec_sub_ab(&vars->unk_30, &vars->unk_30, &v30);
    }
    if (a2 != 0) {
        struct DamageRecord *r = moby_damage_record_us(a2);

        if (r != 0) {
            r->target_flags |= 0x80;
            if (r->no_homing != 0) {
                vars->unk_26 = 0;
            }
        }
    }
    vars->unk_24 = 95.0f / scale;
    if (a2 != 0) {
        vec_scale_us((vu0_q *)&v20, (vu0_q *)&a2->matrix[2], f12);
        vec_add_ab(&v20, &a2->position, &v20);
        vars->x = v20.x;
        vars->y = v20.y;
        vars->z = v20.z;
        vars->unk_14 = f12;
    }
    {
        RocketHero *s;
        u8 *w;
        s32 k;

        v20 = a0->position;
        v20.z = a1->z;
        k = a4->player_index;
        s = D_L39_0024CF20_0054A2F0[k];
        w = a4->body_moby;
        k = -1;
        if (s != 0) {
            k = s->team;
        }
        if (Los_0054AC10(&v20, a1, w, k) != 0) {
            m->class_byte = 1;
            m->position = coll_hit_point_mp_us;
        }
    }
    annihilator_missile_tail_point((u8 *)m, rocket_trail_history_mp_us + vars->slot * 64);
    moby_update_bounds_us(m);
    append_unique_moby_index(m, rocket_moby_list_mp_us, 0x1F);
    m->scale *= 2.5f;
    vars->gravity = gravity_slot_alloc(m, 0, 1.0f, 1.0f, 1.0f);
    }
    }
    return m;
}
/* localdecomp:end func_L39_0054A2F0 */
