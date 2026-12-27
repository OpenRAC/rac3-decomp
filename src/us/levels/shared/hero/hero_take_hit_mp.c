#include "common.h"
#include "structs/enemy.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/shared_gameplay_records.h"
#include "structs/shared_camera_records.h"
#include "structs/hero_types.h"
#include "structs/moby.h"

extern u8 hero_value_decode_table_us[];
extern void hero_scale_up_component_mp(void *, void *, void *, f32);

/* localdecomp:start func_L39_00624560 */
#include "vu0.h"


typedef struct Rec_00626D38 {
    u8 pad0[0x10];
    vu0_v4 pos;
    TakeHitMoby *unk_20;
    s32 unk_24;
    u8 unk_28;
    u8 pad29[7];
    s32 unk_30;
    u8 pad34[4];
    TakeHitMoby *unk_38;
    u8 pad3C[4];
} Rec_00626D38;


extern u8 hero_value_spare_handle_us[];
extern u32 mp_menu_frame_count_us;
extern s32 D_001D5A18_sda_00624560;
extern s32 D_001DA8E0_sda_00624560;
extern Rec_00626D38 D_L39_00263AC0[];
extern void hero_clear_attacker_mp(struct MpHero *);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern s32 guber_event_find(void *, s32, s32);
extern void *guber_event_new_us(void *, s32, s32, s32);
extern void guber_event_write(void *, void *, s32);
extern s32 hero_record_attacker_mp(void *, void *, s32);
extern u8 *guber_find(s32);
extern void hero_take_damage_mp_us(void *, s32);
extern void hero_loop_sounds_stop_mp(void *);
extern void hero_point_local_mp(void *, void *, s32, f32, f32, f32);
extern s32 rumble_start_id(s32, s32);
extern void hero_play_sound_mp(void *, s32, s32);
extern void hero_shape_knockback_mp(void *, void *, s32, f32, f32);
extern void func_003BF4F8(s32, void *);
struct Ret_00628428;
extern struct DamageRecord *moby_damage_record_us(void *);

/* An unused handle reads as 0. */
static __inline__ u32 DecU_00626D38(u8 *q) {
    TakeHitDecodeBuf buf;
    u32 a;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    buf.w[0] = a;
    buf.w[1] ^= a;
    return buf.w[1];
}

/* Reads a protected float from the pool. An unused handle reads as 0. */
static __inline__ f32 DecF_00626D38(u8 *q) {
    TakeHitDecodeBuf buf;
    u32 a;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0.0f;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    buf.w[0] = a;
    buf.w[1] ^= a;
    return buf.f[1];
}

/* Reads a protected 16-bit value from the pool; the value is stored twice and copies that
   disagree are divided away. An unused handle reads as 0. */
static __inline__ s16 Dec16_00626D38(u8 *q) {
    TakeHitDecodeBuf buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

static __inline__ void Prep_00626D38(u8 *q) {
    s32 t;
    if (*q == 0) {
        *q = ++hero_value_decode_table_us[0];
    } else {
        t = *q;
        *q = hero_value_spare_handle_us[0];
        hero_value_spare_handle_us[0] = t;
    }
}

static __inline__ void Set16_00626D38(u8 *q, s16 v) {
    u8 *hk = q;
    TakeHitDecodeBuf buf;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    Prep_00626D38(q);
    buf.h[2] = v;
    key = ((u32 *)hero_value_decode_table_us)[((u32)hk * mp_menu_frame_count_us) % 510];
    k = ((u32)q - *q) & 7;
    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
    buf.w[0] = (u32)q ^ key;
    m = *q + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        hero_value_decode_table_us[m + ((k + i) & 7) * 255] = *d++;
    }
}

static __inline__ void PutByte_00626D38(struct EventRecord *x, u8 b) {
    guber_event_write(x, &b, 1);
}

/* Tests whether a protected float is above v. */
static __inline__ s32 GtF_00626D38(u8 *q, f32 v) {
    return DecF_00626D38(q) > v;
}

/* Tests whether a protected 16-bit value is above v. */
static __inline__ s32 Gt16_00626D38(u8 *q, s16 v) {
    return Dec16_00626D38(q) > v;
}

/* Tests whether a protected float equals v. */
static __inline__ s32 EqF_00626D38(u8 *q, f32 v) {
    return DecF_00626D38(q) == v;
}

/* Tests whether the hero belongs to this console. */
static __inline__ s32 IsLocal_00626D38(struct MpHero *g) {
    return g->is_local != 0;
}

/* Handles the hit pending on the hero's moby: ignores it when he is dead or protected, otherwise
   damages him, changes his state and adds the knockback to his velocity. Returns 1 when the hit
   counts; with apply 0 it stops there without applying it. */
s32 hero_take_hit_mp_us(struct MpHero *g, s32 a1) {
    Rec_00626D38 *rec;
    TakeHitMoby *m;
    s32 bit;
    s32 wait;
    struct DamageRecord *r;
    s32 flag;
    s32 open;
    TakeHitMoby *o;
    s32 team;

    if ((DecU_00626D38(g->state_type) ^ 0x14) == 0) {
        return 0;
    }
    if ((DecU_00626D38(&g->state) ^ 0x7A) == 0) {
        return 0;
    }
    if ((DecU_00626D38(&g->state) ^ 0x31) == 0) {
        return 0;
    }
    if (D_001D5A18_sda_00624560 != 0) {
        return 0;
    }
    if (Dec16_00626D38(g->unk_311) == 0 && (u8)GtF_00626D38(g->health, 0.0f) &&
        (DecU_00626D38(&g->state) ^ 6) != 0 && (DecU_00626D38(&g->state) ^ 0x16) != 0 &&
        (DecU_00626D38(&g->state) ^ 0x8F) != 0 && (DecU_00626D38(&g->state) ^ 0x8E) != 0) {
        hero_clear_attacker_mp(g);
    }

    rec = 0;
    m = 0;
    if (((TakeHitMoby *)g->body_moby)->hit != 0xFF) {
        rec = &D_L39_00263AC0[((TakeHitMoby *)g->body_moby)->hit];
        m = rec->unk_20;
    }
    if (rec != 0) {
        bit = rec->unk_24 >> 3;
        bit &= 1;
    } else {
        bit = 0;
    }
    wait = 0;
    if (bit == 0) {
        if (m == 0 || (m->oclass != 0x1099 && (m->oclass != 0x18AB || g->unk_24D0 != 10))) {
            if ((DecU_00626D38(g->state_type) ^ 7) == 0 || Dec16_00626D38(g->unk_311) != 0) {
                struct MobyHit *h = damage_queue_get((void *)g->body_moby, 1, 1);
                if (h != 0 && g->unk_24D4 < (s32)h->damage) {
                    wait = g->unk_24D4;
                }
                if (wait == 0) {
                    return 0;
                }
            }
        }
    }
    if (bit == 0 && m != 0 && m->oclass == 0x18AB && g->unk_24D0 == 10 &&
        Gt16_00626D38(g->unk_311, 0x28)) {
        return 0;
    }

    r = moby_damage_record_us((void *)g->body_moby);
    if (r != 0 && (r->life_state == 2 || r->life_state == 4)) {
        if (IsLocal_00626D38(g) &&
            (g->vehicle_mode == 0 ||
             (g->vehicle_mode == 5 && (u8 *)g->vehicle != 0 &&
              ((struct CameraVehicle *)g->vehicle)->unk_2FC == 2))) {
            if (r->life_state == 2) {
                if (guber_event_find(g, 5, 0) == 0) {
                    void *x = guber_event_new_us(g, 5, 0, 0);
                    if ((u8 *)g->unk_2460 != 0) {
                        PutByte_00626D38(x, ((u8 *)g->unk_2460)[0x2544]);
                    } else {
                        PutByte_00626D38(x, 0xFF);
                    }
                    if (g->unk_2464 != 0) {
                        PutByte_00626D38(x, 0x2D);
                    } else {
                        PutByte_00626D38(x, 0xF);
                    }
                    g->unk_2460 = 0;
                }
            } else {
                if (guber_event_find(g, 7, 0) == 0) {
                    void *x = guber_event_new_us(g, 7, 0, 0);
                    if ((u8 *)g->unk_2460 != 0) {
                        PutByte_00626D38(x, ((u8 *)g->unk_2460)[0x2544]);
                    } else {
                        PutByte_00626D38(x, 0xFF);
                    }
                    if (g->unk_2464 != 0) {
                        PutByte_00626D38(x, 0x2D);
                    } else {
                        PutByte_00626D38(x, 0xF);
                    }
                    g->unk_2460 = 0;
                }
            }
        }
        r->life_state = 1;
        return 0;
    }

    if (((TakeHitMoby *)g->body_moby)->hit == 0xFF) {
        return 0;
    }
    if (rec->unk_38 != (TakeHitMoby *)g->body_moby) {
        return 0;
    }
    if ((rec->unk_24 & 9) == 0) {
        return 0;
    }
    if (D_001DA8E0_sda_00624560 != 0 && hero_record_attacker_mp(g, m, bit) == 0 && bit == 0) {
        return 0;
    }
    o = rec->unk_20;
    flag = 1;
    g->attacker = o;
    if (IsLocal_00626D38(g)) {
        flag = 0;
    } else if (g->unk_24D0 == 3 && (rec->unk_24 & 0x1000000) == 0) {
        s32 isx = o != 0 && o->oclass == 0x1097 && o->pvar != 0 && o->pvar->unk_39 != 0;
        if (!IsLocal_00626D38(g) && isx) {
            flag = 0;
        }
    }
    g->team_2502 = -1;
    team = -1;
    if (g->unk_24D0 == 4) {
        TakeHitMoby *t = g->attacker;
        if (t != 0 && t->oclass == 0x108C) {
            u8 *p;
            team = t->team;
            p = guber_find(g->killer_uid);
            if (p != 0 && (p[3] & 0xF) == 0 && p[0x1A14] != 0) {
                g->team_2502 = team;
            }
        }
    }
    if (bit == 0) {
        if (flag != 0) {
            return 0;
        }
        if (wait != 0) {
            hero_take_damage_mp_us(g, wait);
            return 0;
        }
    }
    open = g->unk_24D0 == 3 && (rec->unk_24 & 0x1000000) == 0;
    if (a1 == 0) {
        return 1;
    }
    {
        s32 zero;
        s32 big;
        s32 stop;
        vu0_v4 v;

        hero_loop_sounds_stop_mp(g);
        zero = 0;
        big = 0;
        stop = 0;
        if (rec->unk_30 & 1) {
            v = rec->pos;
            if (rec->pos.w == 5627.9248f) {
                big = 1;
            }
        } else if (rec->unk_20 != 0) {
            vec_sub_ba(&v, &g->position, &rec->unk_20->pos);
        } else {
            hero_point_local_mp(g, &v, 0, -1.0f, 0.0f, 0.0f);
        }
        if ((DecU_00626D38(&g->state) ^ 0x37) == 0) {
            ((TakeHitMoby *)g->body_moby)->mode_flags &= 0x7FFF;
        }
        if ((DecU_00626D38(&g->state) ^ 0x8F) == 0 && !(rec->unk_24 & 8)) {
            struct MobyHit *h = damage_queue_get((void *)g->body_moby, 1, 0);
            if (h != 0) {
                hero_take_damage_mp_us(g, (s32)h->damage);
                rumble_start_id(0x12, (s32)g->pad);
            }
            if ((u8)EqF_00626D38(g->health, 0.0f)) {
                ((TakeHitHeroVtable *)g->vtable)->unk_34(g, 0x16, 1, 0, 1);
            }
            Set16_00626D38(g->unk_311, 0x2F);
            if (g->timer_342 == 0) {
                g->timer_342 = 18;
            }
            hero_play_sound_mp(g, 0x14, 0);
            return 0;
        }
        if (rec->unk_24 & 8) {
            ((TakeHitHeroVtable *)g->vtable)->unk_34(g, 0x8E, 1, 0, 1);
            g->timer_320 = 0xC8;
        } else {
            struct MobyHit *h = damage_queue_get((void *)g->body_moby, 1, 1);
            if (!((g->unk_24D0 == 2 && (h == 0 || (s32)h->damage < 2)) ||
                  (!IsLocal_00626D38(g) && open != 0 && (DecU_00626D38(&g->state) ^ 0x7D) == 0))) {
                ((TakeHitHeroVtable *)g->vtable)->unk_34(g, 0x16, 1, 0, 1);
            } else {
                hero_take_damage_mp_us(g, (s32)h->damage);
                zero = 1;
                rumble_start_id(0x12, (s32)g->pad);
                ((TakeHitMoby *)g->body_moby)->hit = 0xFF;
            }
        }
        if ((DecU_00626D38(&g->state) ^ 0x8E) == 0) {
            qzero(&v);
            stop = 1;
        } else {
            hero_shape_knockback_mp(g, &v, big, g->on_magnet_ground != 0 ? 0.0f : 0.055000003427267075f, 0.028333336114883423f);
            if (big != 0 && rec->unk_28 == 4) {
                hero_scale_up_component_mp(g, &v, &v, 2.0f);
            }
        }
        if (zero != 0) {
            qzero(&v);
        }
        {
            vu0_q qv;
            vu0_q qa;
            vu0_q qb;

            __asm__("lqc2 %0, %1" : "=j"(qv) : "m"(v));
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(g->velocity));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qv));
            __asm__("sqc2 %1, %0" : "=m"(g->velocity) : "j"(qa));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(g->outside_push));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qb) : "j"(qb), "j"(qv));
            __asm__("sqc2 %1, %0" : "=m"(g->outside_push) : "j"(qb));
        }
        if (g->is_local != 0 && open == 0) {
            ((TakeHitHeroVtable *)g->vtable)->unk_38(g, &v, stop, team, zero);
        }
        if (!IsLocal_00626D38(g) && open != 0) {
            func_003BF4F8((s32)g->body_moby, &g->unk_2504);
        }
    }
    return 1;
}
/* localdecomp:end func_L39_00624560 */
