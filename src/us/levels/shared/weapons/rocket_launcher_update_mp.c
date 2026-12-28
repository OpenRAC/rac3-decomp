#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/shared_hero_records.h"
#include "structs/enemy.h"

#include "vu0.h"
#include "structs/guber.h"
extern void vec_scale_us(void *, void *, f32);
#include "vu0.h"
#include "structs/guber.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_weapons.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L39_00548BE0 */
#include "vu0.h"
#include "structs/guber.h"

extern u8 hero_value_decode_table_us[];
extern u8 *coll_query_moby_list_us[];
extern struct CollResult coll_result_mp_us;
extern RocketDynamicLight D_L39_002668C0_00548BE0[];
extern struct MpWeaponTable mp_weapon_table_us[];
extern u8 D_L39_00470600_00548BE0[];

extern void mp_player_find_by_moby(struct Moby *, u8 **);
extern s32 timer_tick_seconds(void *);
extern void moby_anim_blend_flags(struct Moby *, s32, s32, s32, s32);
extern void mp_hero_target_apply(struct GetStateRecord *);
extern s32 pulse_color_step_us(f32, f32 *, s32 *, s32);
extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void *hero_aim_target_mp(void *, s32, s32, f32, f32, f32, f32, f32, s32);
extern struct DamageRecord *moby_damage_record_us(void *);
extern s32 hero_camera_option_active_mp_us(void *);
extern s32 timer_tick_us(void *);
extern f32 vec_distance_us(void *, void *);
extern s32 colour_lerp_us(s32, s32, f32);
extern s32 gadget_event_take_us(void *, s32, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 ball_damage_us(void *, s32, void *, s32, f32);
extern s32 moby_is_class_type_9_mp(void *);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern void rocket_launcher_fire_mp(struct Moby *, void *);
extern void hero_fire_anim_start_mp_us(void *, s32);
extern s32 rumble_start(void *, void *);
extern s32 hero_weapon_upgraded_mp_us(struct GetStateRecord *, s32);
extern void rumble_stop(s32, void *);
extern void moby_point_position_us(void *, s32, void *);
extern s32 point_light_add_mp(void *, f32, f32, f32, f32, f32);
extern s32 timer_tick_short_us(void *);
extern void light_remove(s32);



static __inline__ s32 decode_00549510(u8 *p) {
    u32 buf[2];
    u8 *bp;
    s32 i;
    if (*p == 0) {
        return 0;
    } else {
        s32 n = *p;
        s32 m = n + 1;
        s32 k = ((s32)p - n) & 7;
        bp = (u8 *)buf;
        for (i = 0; i < 40; i += 5) {
            *bp++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
        }
        buf[0] ^= (u32)p;
        buf[1] ^= buf[0];
        return buf[1];
    }
}

/* Stores the target's height offset (+0x10 of its damage record, 0.1 without one) at pvars+0x28.
   */
static __inline__ void radius_00549510(struct RocketLauncherVars *v, u8 *m) {
    struct DamageRecord *info = moby_damage_record_us(m);
    if (info == 0) {
        v->scale = 0.1f;
    } else {
        v->scale = info->aim_height;
    }
}

/* Returns row weapon_id of the multiplayer weapon table. */
static __inline__ struct MpWeaponTable *cfgAt_00549510(s32 i) {
    return &mp_weapon_table_us[i];
}

/* Sets the color and position of dynamic light slot; radius is stored as the position's w,
   probably the radius. */
static __inline__ void light_00549510(s32 i, void *pos, f32 a, f32 c, f32 d, f32 e) {
    RocketDynamicLight *l = &D_L39_002668C0_00548BE0[i];
    l->pos = *(vu0_v4 *)pos;
    l->pos.w = a;
    l->r = c;
    l->g = d;
    l->b = e;
}

/* Queues a reticle marker at pos, only for the local player. */
static __inline__ void sprite_00549510(u8 *g, u8 *self, u32 col, void *pos, s32 id, f32 scale) {
    if (g[0x1A14] != 0) {
        reticle_marker_add(g[0x24C9], self, col, pos, id, -1, 4, scale, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
    }
}

/* the target search of `hero_aim_target_mp` with its last argument 0 */
static __inline__ u8 *aim_00549510(u8 *g, vu0_v4 *from, vu0_v4 *dir, f32 a, f32 b, f32 r, f32 c, f32 d) {
    return hero_aim_target_mp(g, (s32)from, (s32)dir, a, b, r, c, d, 0);
}

/* Per-frame update of the held homing rocket launcher: finds the hero, picks and locks a target
   and draws the reticle, fires a rocket (with effects, rumble and reload timer) when the shot
   event arrives, and runs the muzzle light. */
void rocket_launcher_update_mp_us(struct Moby *self) {
    struct RocketLauncherVars *v;
    struct GetStateRecord *g;
    u8 *target;
    u8 *cur;
    struct DamageRecord *info;
    u8 *c;
    s32 x;
    s32 i;
    s32 st;
    s32 n;
    f32 f;
    f32 d;
    f32 cr;
    f32 cg;
    f32 cb;
    struct MpWeaponTable *cfg;
    vu0_v4 *dir;

    v = self->pvar;
    if (self->state == 0) {
        mp_player_find_by_moby(self, (u8 **)&v->ratchet);
        self->state = 1;
        v->slot = -1;
        v->timer_34 = 5;
        v->unk_3C = -1;
        v->timer_2E = 0;
        v->unk_20 = 0;
        v->target = 0;
        v->unk_38 = 0;
    }
    g = v->ratchet;
    if (g == 0) {
        return;
    }
    rocket_launcher_smoke_fx_mp_us(self);
    timer_tick_seconds(&v->timer_10);
    x = decode_00549510(g->unk_19E4);
    if ((x ^ 1) == 0) {
        (((struct GuberVtable *) g->vtable)->set_state)(g, 0x1D, 0, 0, 1);
    }
    {
    vu0_v4 w;
    vu0_v4 a;
    vu0_v4 b;
    RocketShotData ent;
    vu0_v4 pos;
    vu0_v4 off;
    vu0_v4 off2;
    if (self->prev_seq == self->cur_seq) {
        if (self->anim_flags & 2) {
            moby_anim_blend_flags(self, 1, 0, 2, 0);
        }
    }
    if (g->lockon_target != 0) {
        *(s32 *)&g->target_1078 = g->lockon_target;
    }
    if (g->is_local == 0) {
        mp_hero_target_apply(g);
    }
    v->lock_strength = 0.0f;
    target = 0;
    if (g->look_cam_mode != 0) {
        if (g->is_local != 0) {
            if (v->unk_38 == 0) {
                v->unk_20 = 0;
                v->timer_34 = 5;
            }
            v->unk_38 = 1;
            f = (g->look_cam_weight - 0.85f) / 0.14999998f;
            if (f > 1.0f) {
                f = 1.0f;
            } else if (f < 0.0f) {
                f = 0.0f;
            }
            v->lock_strength = f;
            if (f != 0.0f) {
                sprite_00549510(g, self, pulse_color_step_us(150.0f, (f32 *)g->unk_1338, (s32 *)g->unk_133C, 1), 0, 0x27, 0.7f);
                target = (u8 *)g->target_122C;
            } else {
                sprite_00549510(g, self, pulse_color_step_us(150.0f, (f32 *)g->unk_1338, (s32 *)g->unk_133C, 0), 0, 0x27, 0.7f);
                target = 0;
            }
        }
    } else if (g->is_local != 0) {
        v->unk_38 = 0;
        if (g->wading != 0) {
            vec_scale_us(&a, &self->matrix[1], -1.0f);
        } else {
            a = g->aim_dir;
        }
        vec_scale_us(&b, (u8 *)g->body_moby + 0xE0, 0.75f);
        vec_add_ab(&b, &g->position, &b);
        dir = &a;
        target = aim_00549510(g, &b, dir, DEG_TO_RAD(18.0f), DEG_TO_RAD(17.0f), 75.0f, DEG_TO_RAD(18.0f), DEG_TO_RAD(18.0f));
        v->lock_strength = 0.5f;
    }
    if (g->wading != 0) {
        vec_scale_us(&a, &self->matrix[1], -1.0f);
        target = 0;
    }
    if ((u8 *)(void *)v->unk_20 != 0) {
        info = moby_damage_record_us(v->unk_20);
        c = v->unk_20;
        if (c == 0 || c[0x20] == 0xFE || c[0x20] == 0xFD || (info != 0 && *(f32 *)info <= 0.0f) ||
            c[0x31] == 0 || (g->wading != 0 && hero_camera_option_active_mp_us(g) == 0)) {
            v->unk_20 = 0;
            v->timer_34 = 5;
        } else if (target != (u8 *)(void *)v->unk_20) {
            if (timer_tick_us(&v->timer_24) != 0) {
                v->unk_20 = 0;
                v->timer_34 = 5;
            }
        } else {
            v->timer_24 = 5;
            d = vec_distance_us(g->own_camera, target + 0x10) / 150.0f;
            radius_00549510(v, target);
            vec_scale_us(&w, target + 0xE0, v->scale);
            vec_add_ab(&w, target + 0x10, &w);
            sprite_00549510(g, self, colour_lerp_us(0xFF0FFFFF, 0xFF0F0FFF, v->lock_strength), &w, 0x26, fabs_asm(0.9f - d * 0.65f));
            g->target_1078 = target;
        }
    } else if (g->is_local != 0 && target == (u8 *)(void *)v->target) {
        if (timer_tick_us(&v->timer_34) != 0) {
            v->unk_20 = target;
            v->timer_24 = 5;
            radius_00549510(v, target);
        }
    } else {
        v->timer_34 = 5;
    }
    v->target = target;
    cur = v->unk_20;
    st = gadget_event_take_us(g->owned_items, 0, 1, (s32)&ent);
    if (st == 8) {
        if (self->cur_seq == 0) {
            moby_anim_blend_us(self, 1, 0, 4);
        }
        v->unk_48 = 1;
        if (cur == 0) {
            vec_scale_us(&pos, &self->matrix[1], -1.0f);
            vec_add_ab(&pos, &pos, &self->position);
            vec_scale_us(&off, self->matrix, 0.275f);
            vec_add_ab(&pos, &pos, &off);
            n = ball_damage_us(&pos, 1, g->body_moby, 0, 1.0f);
            if (n != 0) {
                for (i = 0; i < n; i++) {
                    struct Moby *m = coll_query_moby_list_us[i];
                    struct DamageRecord *mi = moby_damage_record_us(m);
                    u8 *t;
                    if (m->in_view != 0 && m->draw_dist > 0 && m != 0 && m->state != 0xFE && m->state != 0xFD &&
                        m->oclass != 0xC87 && m->oclass != 0xECC && mi != 0 &&
                        (*(f32 *)mi > 0.0f || moby_is_class_type_9_mp(m) != 0)) {
                        t = (u8 *)m->pclass;
                        if (t == 0 || t[0x46] != 5) {
                            cur = (u8 *)coll_result_mp_us.moby;
                            v->unk_20 = cur;
                            break;
                        }
                    }
                }
            }
        }
        moby_play_sound_mp(0, 0, self);
        v->timer_2E = 0xF;
        rocket_launcher_fire_fx_mp_us(self);
        rocket_launcher_fire_mp(self, &ent);
        hero_fire_anim_start_mp_us(g, -1);
        moby_anim_blend_us(self, 2, 0, 0);
        v->unk_3C = rumble_start(D_L39_00470600_00548BE0, g->unk_2534);
        if (hero_weapon_upgraded_mp_us(g, 4) != 0) {
            cfg = cfgAt_00549510(mp_weapon_table_us[4].mp_weapon_index2);
        } else {
            cfg = cfgAt_00549510(4);
        }
        v->timer_10 = 1.0f / cfg->rate;
    } else if (st == 4) {
        if (v->unk_48 == 1) {
            moby_play_sound_mp(1, 0, self);
            v->unk_48 = 0;
        }
    }
    if ((st != 8 || g->firing == 0) && v->unk_3C >= 0) {
        rumble_stop(v->unk_3C, g->unk_2534);
        v->unk_3C = -1;
    }
    if (self->prev_seq != 2 && v->timer_2E > 0) {
        n = v->timer_2E;
        if (n > 12) {
            f32 t = (f32)(15 - n);
            cr = t * 0.33333334f;
            cg = t * 0.8f * 0.33333334f;
            cb = t * 0.5f * 0.33333334f;
        } else {
            f32 t = (f32)n;
            cr = t * 0.083333336f;
            cg = t * 0.8f * 0.083333336f;
            cb = t * 0.5f * 0.083333336f;
        }
        if (g->wading != 0) {
            vec_scale_us(&off, &self->matrix[1], -1.0f);
            moby_point_position_us(self, 0, &pos);
        } else {
            off = g->aim_dir;
            moby_point_position_us(self, 0, &pos);
        }
        vec_add_ba(&pos, &pos, &off);
        vec_scale_us(&off2, (u8 *)g->body_moby + 0xE0, 0.3f);
        vec_add_ab(&pos, &pos, &off2);
        if (v->slot == -1) {
            v->slot = point_light_add_mp(&pos, 8.0f, 0.0f, cr, cg, cb);
        } else {
            light_00549510(v->slot, &pos, 8.0f, cr, cg, cb);
        }
        timer_tick_short_us(&v->timer_2E);
    } else if (v->slot != -1) {
        light_remove(v->slot);
        v->slot = -1;
        v->timer_2E = 0;
    }
    if (self->cur_seq == 2) {
        if (v->slot != -1) {
            light_remove(v->slot);
        }
        v->slot = -1;
        v->timer_2E = 0;
    }
    }
}
/* localdecomp:end func_L39_00548BE0 */
