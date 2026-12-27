#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_weapons.h"
#include "structs/weapons_types.h"
#include "structs/enemy.h"

/* localdecomp:start func_L39_00549930 */


extern void moby_point_position_us(void *, s32, void *);
extern void moby_anim_blend_flags(void *, s32, s32, s32, s32);
extern struct DamageRecord *moby_damage_record_us(void *);
extern s32 hero_team_mobys_mp(void *);
extern void *gun_aim_target_mp(void *, void *, void *, s32, s32, f32, f32, f32, f32, f32, s32, s32, void *, s32, s32, s32);
extern void throw_velocity_solve_mp(f32, f32, f32, f32, void *, void *, void *, void *, s32);
extern s32 projectile_path_trace_us(void *, void *, void *, void *, void *, void *, s32, s32, s32, s32, f32);
extern void mp_player_find_by_moby(void *, void *);
extern void hero_fire_anim_stop_mp(void *);
extern s32 gadget_event_take_us(void *, s32, s32, void *);
extern BombTargetGuber *guber_find(s32);
extern void hero_fire_anim_start_mp_us(void *, s32);
extern s32 rumble_start(void *, void *);
extern void bomb_spawn_mp_us(void *, void *, void *, s32, s32, void *);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern s32 hero_weapon_upgraded_mp_us(void *, s32);
extern void rumble_stop(s32, void *);
extern void draw_callback_add(void *, void *);
extern void bomb_arc_preview_draw_mp(u8 *);

extern f32 bomb_max_range_mp_us;
__asm__(".extern D_L39_0024B120, 4");
extern f32 bomb_min_range_mp_us;
__asm__(".extern D_L39_0024B124, 4");
extern f32 bomb_gravity_mp_us;
__asm__(".extern D_L39_0024B128, 4");
extern f32 bomb_throw_speed_mp_us;
__asm__(".extern D_L39_0024B12C, 4");

extern u8 hero_value_decode_table_us[];

static inline u32 Dec_0054A250(u8 *q, BombScratchBuffer *bp) {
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
    d = bp->b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = bp->w[0] ^ (u32)q;
    b = bp->w[1] ^ a;
    bp->w[0] = a;
    bp->w[1] = b;
    return b;
}

static inline s32 DecEq_0054A250(u8 *q, s32 v, BombScratchBuffer *bp) {
    return Dec_0054A250(q, bp) == v;
}

static inline s32 Busy_0054A250(BombLauncherHero *s, BombScratchBuffer *bp) {
    return DecEq_0054A250(&s->state, 1, bp) || DecEq_0054A250(&s->state, 0x1D, bp) ||
           s->unk_24FE != 0 || s->unk_2500 != 0;
}
extern BombLauncherUpdateView D_L39_0024B130;
extern s32 bomb_release_sound_pending_mp_us[8] __attribute__((section(".sdata")));
extern u8 bomb_rumble_pattern_mp_us[];
extern struct MpWeaponTable mp_weapon_table_us[];

/* Per-frame update of the held bomb launcher: finds a target, shows the throwing arc to the local
   player, throws a bomb when the shot event arrives and handles rumble and the reload timer. */
void bomb_launcher_update_mp_us(struct Moby *obj) {
    BombLauncherUpdateBombLauncherVars *m = obj->pvar;
    BombLauncherHero *e = m->unk_40;
    f32 vec[4];
    BombScratchBuffer v30;
    BombTargetPoint loc;
    BombShotData w;
    BombAimScratch sx;
    u8 flag;
    s32 r;

    if (e != 0) {
        if (e->is_local != 0) {
            moby_point_position_us(obj, 0, vec);
        }
    }
    if (obj->prev_seq == obj->cur_seq && (obj->anim_flags & 2)) {
        moby_anim_blend_flags(obj, 1, 0, 2, 0);
    }
    m->speed = 0;
    if (e != 0) {
        struct Moby *p = e->speed;
        if (p != 0 && p->state != 254 && p->state != 253) {
            struct DamageRecord *q = moby_damage_record_us(p);
            if (q != 0 && 0.0f < q->health) {
                m->speed = e->speed;
            }
        }
        if (e->is_local != 0) {
            flag = Busy_0054A250(e, &v30);
            if (flag == 0 && e->look_cam_mode == 0 && m->speed == 0) {
                *(BombLauncherUpdateView *)&loc = D_L39_0024B130;

                r = hero_team_mobys_mp(e);
                m->speed = gun_aim_target_mp(vec, &e->aim_dir, sx.big, 0, 0, 0.3926991f, 0.7853982f, 11.1f, 0.0f, 0.0f, r, 0, &loc, 1, e->magnet_mode, 0);
            }
        }
    }
    if (e != 0) {
        if (e->is_local != 0) {
            throw_velocity_solve_mp(bomb_min_range_mp_us, bomb_max_range_mp_us, bomb_throw_speed_mp_us * 0.01666666753590107f, bomb_gravity_mp_us * 0.00027777778450399637f, e, m->unk_20, vec, m->speed, 0);
            m->unk_34 = projectile_path_trace_us(e, vec, m->unk_20, m, m->unk_10, obj, 1, 0, 0, 0,
                                       bomb_gravity_mp_us * 0.00027777778450399637f);
        }
    }
    switch (obj->state) {
    case 0:
        mp_player_find_by_moby(obj, &m->unk_40);
        e = m->unk_40;
        obj->state = 1;
        m->unk_3C = -1;
    case 1:
        if (e == 0) {
            return;
        }
        if (e->unk_30C >= 21) {
            hero_fire_anim_stop_mp(e);
        }
        r = gadget_event_take_us(e->owned_items, 0, 1, &w);
        if (r == 8) {
            if (e->is_local == 0) {
                moby_point_position_us(obj, 0, vec);
            }
            if (w.b86 & 0x80) {
                v30.f[0] = w.f9C;
                v30.f[1] = w.fA0;
                v30.f[2] = w.fA4;
                v30.f[3] = 0;
            } else {
                loc.pos[0] = w.f90;
                loc.pos[1] = w.f94;
                loc.pos[2] = w.f98;
                loc.w = 0;
                if (w.uid != 0xFFFFFFFF) {
                    BombTargetGuber *rr = guber_find(w.uid);
                    BombTargetPosition *zz = rr ? rr->vt->fn10(rr) : 0;
                    if (zz != 0) {
                        *(vu0_q *)&loc = zz->unk_10;
                    }
                }
                sx.unk_10 = *(vu0_q *)&loc;
                throw_velocity_solve_mp(bomb_min_range_mp_us, bomb_max_range_mp_us, bomb_throw_speed_mp_us * 0.01666666753590107f, bomb_gravity_mp_us * 0.00027777778450399637f, e, &v30, vec, &sx, 0);
            }
            bomb_release_sound_pending_mp_us[e->player_index] = 1;
            hero_fire_anim_start_mp_us(e, -1);
            m->unk_3C = rumble_start(bomb_rumble_pattern_mp_us, e->unk_2534);
            moby_anim_blend_flags(obj, 2, 0, 2, 0);
            bomb_spawn_mp_us(obj, vec, &v30, 0, e->body_moby, e);
            moby_play_sound_mp(0, 0, obj);
            {
                struct MpWeaponTable *t;
                if (hero_weapon_upgraded_mp_us(e, 5)) {
                    u8 *d = (u8 *)mp_weapon_table_us;
                    t = (struct MpWeaponTable *)(d + (((s8 *)d)[0x2A1] << 7));
                } else {
                    u8 *d = (u8 *)mp_weapon_table_us;
                    t = (struct MpWeaponTable *)(d + 0x280);
                }
                m->unk_30 = 1.0f / t->rate;
            }
        } else if (r == 4) {
            if ((e->unk_2534->unk_1A4 & e->fire_button) != 0 || bomb_release_sound_pending_mp_us[e->player_index] == 1) {
                moby_play_sound_mp(1, 0, obj);
                bomb_release_sound_pending_mp_us[e->player_index] = 0;
            }
        }
        if (r != 8 || e->firing == 0) {
            if (m->unk_3C >= 0) {
                rumble_stop(m->unk_3C, e->unk_2534);
                m->unk_3C = -1;
            }
        }
        obj->state = 1;
        break;
    }
    if (e->is_local != 0) {
        draw_callback_add(bomb_arc_preview_draw_mp, obj);
    }
}
/* localdecomp:end func_L39_00549930 */
