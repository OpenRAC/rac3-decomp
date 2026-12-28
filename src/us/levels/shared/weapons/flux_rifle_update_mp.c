#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/enemy.h"

#include "vu0.h"
extern void vec_set_length_us(void *, void *, f32);
#include "vu0.h"
extern s32 timer_tick_us(void *);
#include "vu0.h"
extern void vec_scale_us(void *, void *, f32);
#include "vu0.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"
#include "structs/sound.h"
#include "structs/globals_movie.h"
#include "structs/weapons_types.h"
extern f32 fast_atan2_us(f32, f32);

/* localdecomp:start func_L39_0054D6F8 */
#include "vu0.h"


typedef struct {
    f32 unk_00;
    f32 unk_04;
    f32 unk_08;
    f32 unk_0C;
    vu0_v4 unk_10;
} FluxRifleUpdateInfo;

extern u8 hero_value_decode_table_us[];
extern f32 D_L39_0024B1B8[] __attribute__((section(".sdata")));
extern f32 D_L39_0024B1C8_0054D6F8[] __attribute__((section(".sdata")));
extern f32 D_L39_0024B1D8[] __attribute__((section(".sdata")));
extern f32 D_L39_0024B1E8_0054D6F8[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B1B8, 4");
__asm__(".extern D_L39_0024B1C8_0054D6F8, 4");
__asm__(".extern D_L39_0024B1D8, 4");
__asm__(".extern D_L39_0024B1E8_0054D6F8, 4");
extern f32 D_L39_0024B810_0054D6F8[] __attribute__((section(".sdata")));
extern f32 D_L39_0024B820[] __attribute__((section(".sdata")));
extern f32 D_L39_0024B830[] __attribute__((section(".sdata")));
extern f32 D_L39_0024B840_0054D6F8[] __attribute__((section(".sdata")));
extern s32 D_001D7AA8_sda;
extern s32 *mp_local_player_count_us;
__asm__(".extern D_L39_002412A0, 16");
extern s32 D_L39_0024BE14[2];
extern f32 view_fov_tangent_mp_us[];
extern struct MpPlayerSettings mp_player_settings_us;
extern u8 mp_sound_state_us[];
extern u8 D_L39_00470700[];
extern FluxRifleUpdateInfo D_L39_002668C0_0054D6F8[];

extern void moby_anim_blend_flags(u8 *, s32, s32, s32, s32);
extern void camera_fov_set_us(s32, s32, s32, f32, f32, f32, f32);
extern void zoom_scaled_distances_set(s32);
extern void frame_draw_callback_add(void *, void *);
extern void flux_scope_draw_mp(u8 *);
extern s32 hero_ammo_mp(u8 *, s32);
extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern s32 hero_camera_option_active_mp_us(void *);
extern u32 pulse_color_step_us(void *, void *, s32, f32);
extern void mp_player_find_by_moby(u8 *, u8 **);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern void sound_stop_mp(s32);
extern s32 gadget_event_take_us(void *p, s32 a1, s32 a2, s32 a3);
extern void hero_fire_anim_start_mp_us(void *, s32);
extern s32 rumble_start(void *, void *);
extern u8 *guber_find(s32);
extern void moby_point_position_us(void *, s32, void *);
extern f32 vec_distance_us(void *, void *);
extern s32 point_near_local_hero_in_view_mp(u8 *, f32 *);
extern struct DamageRecord *moby_damage_record_us(void *);
extern void hero_raise_along_up(void *, void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern f32 hero_up_component_mp(u8 *, f32 *);
extern f32 vec3_dot_us(void *, void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void flux_rifle_fire_mp_us(u8 *, u8 *, s32, s32, s32);
extern void rumble_stop(s32, void *);
extern s32 timer_tick_seconds(void *);
extern void light_remove(s32);
extern s32 point_light_add_rgb_mp(void *, s32, f32, f32);

/* the obfuscated byte at p, decoded (key table `hero_value_decode_table_us`) */
static __inline__ u32 decode_0054E010(u8 *p) {
    MineLauncherUpdateView buf;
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

/* player state (o->b19E4, decoded) == 0x1D */
static __inline__ s32 respawning_0054E010(SniperRifleHero *o) {
    MineLauncherUpdateView buf;
    u8 *p = &o->state;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;
    u32 r;

    if (*p == 0) {
        r = 0;
    } else {
        n = *p;
        k = ((u32)p - n) & 7;
        m = n + 1;
        d = buf.b;
        for (i = 0; i < 40; i += 5) {
            *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
        }
        buf.w[0] ^= (u32)p;
        r = buf.w[1] ^ buf.w[0];
        buf.w[1] = r;
    }
    return (r ^ 0x1D) == 0;
}

/* the player is on this console */
static __inline__ s32 isLocal_0054E010(SniperRifleHero *o) {
    return o->is_local;
}

/* set the local player's camera field of view */
static __inline__ void camera_0054E010(SniperRifleHero *o, f32 fov, f32 speed, f32 b) {
    if (o->is_local != 0) {
        camera_fov_set_us(o->player, 0, 3, fov, speed, b, 0.0f);
    }
}

/* Builds a vector from 3 floats with w = 0. */
static __inline__ void vset_0054E010(vu0_v4 *v, f32 *src) {
    v->x = src[0];
    v->y = src[1];
    v->z = src[2];
    v->w = 0.0f;
}

/* Per-frame update of the held Flux Rifle: handles the scope (zoom, turn sensitivity, hiding the
   gun), works out the aim of a shot event and fires it, and runs the reload timer and muzzle
   light. */
void flux_rifle_update_mp_us(u8 *moby) {
    struct Moby *self = (struct Moby *)moby;
    vu0_v4 pos0;
    SniperRifleVars *m;
    SniperRifleHero *o;
    struct FluxRifleTargetGuber *ent;
    struct Moby *obj;
    SniperRifleHero *hero;
    struct DamageRecord *q;
    f32 dist;
    f32 f;
    f32 k;
    s32 snd;
    s32 busy;
    s32 idx;
    s32 flag;
    s32 res;
    SniperRifleHero *veh;
    s32 fl;
    s32 flag2;

    m = self->pvar;
    o = m->o;
    if (self->prev_seq == self->cur_seq && (self->anim_flags & 2)) {
        moby_anim_blend_flags(moby, 1, 0, 2, 0);
    }
    if (o != 0 && o->unk_474 == 3) {
        if (self->state == 0) {
            return;
        }
        idx = o->player;
        if (isLocal_0054E010(o)) {
            D_L39_0024B820[idx] = D_L39_0024B1B8[idx];
            D_L39_0024B830[idx] = D_L39_0024B1C8_0054D6F8[idx];
            D_L39_0024B840_0054D6F8[idx] = D_L39_0024B1D8[idx];
            D_L39_0024B810_0054D6F8[idx] = D_L39_0024B1E8_0054D6F8[idx];
            camera_fov_set_us(idx, 0, 3, DEG_TO_RAD(63.6f), 0.005f, 0.2f, 0.0f);
            D_001D7AA8_sda = 0xE0;
            zoom_scaled_distances_set(1);
        }
        if (m->unk_10 >= 0) {
            light_remove(m->unk_10);
        }
        m->unk_10 = -1;
        return;
    }
    pos0 = self->position;
    if (o != 0 && respawning_0054E010(o) && self->state != 0) {
        if (isLocal_0054E010(o)) {
            self->in_view = 0;
            self->mode_flags |= 1;
            frame_draw_callback_add(flux_scope_draw_mp, moby);
            if (*mp_local_player_count_us == 1) {
                D_L39_0024BE14[1] = 1;
            }
        }
        if (o->wading == 0 && o->look_cam_weight >= 1.0f) {
            m->unk_2C = 1;
            m->unk_30 = o->look_cam_target;
        } else {
            m->unk_2C = 0;
            m->unk_30 = 0;
        }
        if (o->unk_2470 == 0 && m->unk_2C != 0) {
            m->counter++;
            if (m->counter >= 0x1F) {
                m->counter = 0;
            }
            if (m->unk_04 <= 0.0f && hero_ammo_mp((u8 *)o, -1) != 0 && m->counter >= 6 && isLocal_0054E010(o)) {
                reticle_marker_add(o->player, self, 0x200000FF, 0, 0x20, -1, 4, 0.8f, 0.0f, 90.0f, 0.5f, 0.5f,
                                  40.0f, 40.0f);
            }
        }
    } else if (o != 0) {
        if (hero_camera_option_active_mp_us(o) != 0) {
            u32 c = pulse_color_step_us(&o->unk_1338, &o->unk_133C, 0, 150.0f);

            if (isLocal_0054E010(o)) {
                reticle_marker_add(o->player, self, c, 0, 0x20, -1, 4, 0.5f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f,
                                  40.0f);
            }
        }
        if (o != 0 && isLocal_0054E010(o)) {
            D_L39_0024BE14[1] = 0;
        }
    }
    switch (self->state) {
    case 0:
        m->unk_00 = 0;
        m->unk_04 = 0.36666667f;
        self->state = 2;
        {
            f32 t = fast_atan2_us(1.0f, view_fov_tangent_mp_us[0]) * 2.0f;

            m->fov = t;
            m->fov2 = t + (DEG_TO_RAD(10.0f) - t) * 0.25f;
        }
        mp_player_find_by_moby(moby, (u8 **)&m->o);
        o = m->o;
        if (isLocal_0054E010(o)) {
            s32 n = o->player;

            D_L39_0024B1B8[n] = D_L39_0024B820[n];
            D_L39_0024B1C8_0054D6F8[n] = D_L39_0024B830[n];
            D_L39_0024B1D8[n] = D_L39_0024B840_0054D6F8[n];
            D_L39_0024B1E8_0054D6F8[n] = D_L39_0024B810_0054D6F8[n];
        }
        m->timer = 0;
        m->unk_10 = -1;
        m->snd = -1;
        m->unk_24 = -1;
        m->unk_2C = 0;
        m->counter = 0;
        m->unk_30 = 0;
        break;
    case 1: {
        vu0_v4 a;
        vu0_v4 b;

        flag = 0;
        if ((decode_0054E010(&o->state) ^ 1) == 0) {
            ((void (*)(void *, s32, s32, s32, s32))o->vt[0x34 / 4])(o, 0x1D, 1, 0, 1);
        }
        busy = 0;
        if ((decode_0054E010(&o->state) ^ 1) == 0 || respawning_0054E010(o) || o->unk_24FE != 0 ||
            o->unk_2500 != 0) {
            busy = 1;
        }
        if ((u8)busy) {
            if (m->unk_00 == 0 && isLocal_0054E010(o)) {
                D_001D7AA8_sda = 0;
            }
            m->unk_00 = 1;
        }
        if (o->lockon_target != 0) {
            o->hand_gun_target = o->lockon_target;
        }
        busy = 0;
        if ((decode_0054E010(&o->state) ^ 1) == 0 || respawning_0054E010(o) || o->unk_24FE != 0 ||
            o->unk_2500 != 0) {
            busy = 1;
        }
        if ((u8)busy) {
            f32 x;

            if (mp_player_settings_us.time[o->player_index] != 0) {
                x = -o->pad->unk_10C;
            } else {
                x = o->pad->unk_134;
                if (x < o->pad->unk_13C) {
                    x = -o->pad->unk_13C;
                }
            }
            if (fabs_asm(x) >= 1.0f) {
                x += x;
            }
            if (x > 0.0f && m->fov2 > DEG_TO_RAD(10.0f)) {
                s32 snd = m->snd;

                if (snd == -1 || ((struct SoundSlot *)(mp_sound_state_us + (snd << 7)))->owner != self ||
                    ((struct SoundSlot *)(mp_sound_state_us + (snd << 7)))->state == 0) {
                    m->snd = moby_play_sound_mp(2, 4, self);
                }
                m->fov2 -= x * 0.02f;
            } else if (x < 0.0f && m->fov2 < m->fov) {
                s32 snd = m->snd;

                if (snd == -1 || ((struct SoundSlot *)(mp_sound_state_us + (snd << 7)))->owner != self ||
                    ((struct SoundSlot *)(mp_sound_state_us + (snd << 7)))->state == 0) {
                    m->snd = moby_play_sound_mp(3, 4, self);
                }
                m->fov2 -= x * 0.02f;
            } else {
                snd = m->snd;
                if (snd != -1) {
                    struct SoundSlot *slot = (struct SoundSlot *)(mp_sound_state_us + (snd << 7));
                    if (slot->owner == self && slot->state != 0) {
                        sound_stop_mp(snd);
                    }
                }
                m->snd = -1;
            }
            if (m->fov2 > m->fov) {
                m->fov2 = m->fov;
            } else if (m->fov2 < DEG_TO_RAD(10.0f)) {
                m->fov2 = DEG_TO_RAD(10.0f);
            }
            camera_0054E010(o, m->fov2, 0.02f, 0.2f);
            if (isLocal_0054E010(o)) {
                zoom_scaled_distances_set(0);
            }
            m->o->look_cam_range = 200.0f;
            m->o->look_cam_flags |= 0x20;
        } else {
            snd = m->snd;
            if (snd != -1) {
                struct SoundSlot *slot = (struct SoundSlot *)(mp_sound_state_us + (snd << 7));
                if (slot->owner == self && slot->state != 0) {
                    sound_stop_mp(snd);
                }
            }
            m->snd = -1;
            if (m->unk_00 != 0) {
                m->fov2 = m->fov + (DEG_TO_RAD(10.0f) - m->fov) * 0.25f;
                camera_0054E010(o, m->fov, 0.005f, 0.2f);
                m->unk_00 = 0;
                if (isLocal_0054E010(o)) {
                    D_001D7AA8_sda = 0xE0;
                    zoom_scaled_distances_set(1);
                }
            }
            m->o->look_cam_range = 75.0f;
            m->o->look_cam_flags &= ~0x20;
        }
        k = (m->fov2 - DEG_TO_RAD(10.0f)) / (m->fov - DEG_TO_RAD(10.0f));
        if (isLocal_0054E010(o)) {
            D_L39_0024B820[o->player] = (D_L39_0024B1B8[o->player] - 0.03f) * k + 0.03f;
            D_L39_0024B830[o->player] = (D_L39_0024B1C8_0054D6F8[o->player] - 0.4f) * k + 0.4f;
            D_L39_0024B810_0054D6F8[o->player] = (D_L39_0024B1E8_0054D6F8[o->player] - DEG_TO_RAD(0.6f)) * k + DEG_TO_RAD(0.6f);
        }
        {
        vu0_v4 pos;
        SniperShotEvent s;
        vu0_v4 v;

        res = gadget_event_take_us(o->unk_1A40, 0, 1, (s32)&s);
        if (res == 8) {
            hero_fire_anim_start_mp_us(o, -1);
            m->unk_24 = rumble_start(D_L39_00470700, o->pad);
            ent = (struct FluxRifleTargetGuber *)guber_find(s.uid);
            if (ent != 0) {
                obj = (struct Moby *)((u8 * (*)(u8 *))(((void **)ent->unk_14))[0x10 / 4])(ent);
            } else {
                obj = 0;
            }
            hero = 0;
            if (ent != 0 && (ent->unk_03 & 0xF) == 0) {
                hero = (SniperRifleHero *)ent;
            }
            veh = 0;
            if (ent != 0 && (ent->unk_03 & 0xF) == 3) {
                veh = (SniperRifleHero *)ent;
            }
            if (!isLocal_0054E010(o)) {
                moby_point_position_us(self, 0, &pos);
                dist = 0.0f;
                flag2 = 0;
                if (obj != 0) {
                    dist = vec_distance_us(&pos, &obj->position);
                }
                if (s.unk_26 & 0x40) {
                    if (obj != 0) {
                        fl = 1;
                    } else {
                        fl = 0;
                    }
                } else {
                    fl = 1;
                }
                if (s.unk_26 & 0x80) {
                    if (point_near_local_hero_in_view_mp(moby, (f32 *)&pos) == 0) {
                        flag2 = 1;
                        vset_0054E010(&pos, &s.unk_30);
                    }
                }
                if (obj == 0 || obj->state == 0xFE || obj->state == 0xFD || dist > 190.0f) {
                    if (o->wading == 1) {
                        vec_set_length_us(&m->unk_40, &self->matrix[1], -1.0f);
                    } else if (s.unk_26 & 0x40) {
                        if (obj != 0 && s.uid != 0xFFFFFFFF) {
                            vset_0054E010(&v, &s.unk_3C);
                            vec_add_ab(&m->unk_40, &obj->position, &v);
                        } else {
                            vset_0054E010(&m->unk_40, &s.unk_3C);
                        }
                        vec_sub_ab(&m->unk_40, &m->unk_40, &pos);
                        vec_set_length_us(&m->unk_40, &m->unk_40, 1.0f);
                    } else {
                        vset_0054E010(&m->unk_40, &s.unk_3C);
                    }
                } else {
                    if (s.unk_26 & 0x40) {
                        vset_0054E010(&v, &s.unk_3C);
                        vec_add_ab(&v, &v, &obj->position);
                    } else {
                        q = moby_damage_record_us(obj);
                        if (q != 0) {
                            if (hero != 0) {
                                f = q->aim_height;
                                if ((decode_0054E010(&hero->unk_19E6) ^ 0xC) == 0) {
                                    f -= 0.1f;
                                } else {
                                    f += 0.5f;
                                }
                                hero_raise_along_up(hero, &v, &obj->position, f);
                            } else {
                                v = obj->position;
                                v.z += q->aim_height;
                            }
                        }
                    }
                    {
                    vu0_v4 d;
                    vu0_v4 e;

                    if (flag2 == 0 && coll_line_us(&pos, &v, 2, 0, 0) != 0) {
                        vset_0054E010(&e, &s.unk_30);
                        vec_sub_ab(&d, &e, &pos);
                        hero_raise_along_up(o, &pos, &pos, hero_up_component_mp((u8 *)o, (f32 *)&d));
                    }
                    if (hero != 0) {
                        *(vu0_q *)&a = hero->level_velocity;
                    } else if (veh != 0) {
                        a = veh->last_ground;
                    } else {
                        qzero(&a);
                    }
                    flag = 1;
                    vec_scale_us(&a, &a, (f32)(s32)(dist / 26.666668f + 0.9f));
                    vec_add_ba(&b, &v, &a);
                    vec_sub_ab(&d, &b, &pos);
                    vec_set_length_us(&m->unk_40, &d, 1.0f);
                    if (vec3_dot_us(&m->unk_40, &self->matrix[1]) > 0.4f) {
                        vec_set_length_us(&m->unk_40, &self->matrix[1], -1.0f);
                        flag = 0;
                        moby_point_position_us(self, 0, &pos);
                    }
                    }
                }
            } else {
                vset_0054E010(&m->unk_40, &s.unk_3C);
                vset_0054E010(&pos, &s.unk_30);
                if (s.unk_26 & 0x40) {
                    fl = 1;
                } else {
                    fl = 0;
                }
            }
            moby_anim_blend_us(self, 2, 0, 0);
            snd = m->snd;
            if (snd != -1) {
                struct SoundSlot *slot = (struct SoundSlot *)(mp_sound_state_us + (snd << 7));
                if (slot->owner == self && slot->state != 0) {
                    sound_stop_mp(snd);
                }
            }
            m->snd = -1;
            moby_play_sound_mp(0, 0, self);
            flux_rifle_fire_mp_us(moby, (u8 *)&pos, (s32)obj, fl, flag ? (s32)&b : 0);
        } else if (res == 4) {
            moby_play_sound_mp(1, 0, self);
        }
        if ((res != 8 || o->firing == 0) && m->unk_24 >= 0) {
            rumble_stop(m->unk_24, o->pad);
            m->unk_24 = -1;
        }
        }
        break;
    }
    case 2:
        o->unk_1A0D = 1;
        if (timer_tick_seconds(&m->unk_04) != 0) {
            o->unk_1A0D = 0;
            self->state = 1;
        }
        break;
    }
    if (m->timer == 0) {
        return;
    }
    if (timer_tick_us(&m->timer) != 0) {
        if (m->unk_10 >= 0) {
            light_remove(m->unk_10);
        }
        m->unk_10 = -1;
    } else {
        if (m->unk_10 == -1) {
            m->unk_10 = ((s32 (*)(void *, f32, f32, s32))point_light_add_rgb_mp)(&self->position, 10.0f, 0.0f, 0xFF0000FF);
        }
        if (m->unk_10 >= 0) {
            vu0_v4 a;
            vu0_v4 b;

            if (o->wading == 1) {
                moby_point_position_us(self, 0, &a);
                vec_set_length_us(&b, &self->matrix[1], -1.5f);
            } else {
                moby_point_position_us(self, 0, &a);
                vec_set_length_us(&b, &o->aim_dir, 1.5f);
            }
            vec_add_ab(&D_L39_002668C0_0054D6F8[m->unk_10].unk_10, &a, &b);
            D_L39_002668C0_0054D6F8[m->unk_10].unk_10.w = 10.0f;
            {
                f32 t = (f32)m->timer / 30.0f;

                D_L39_002668C0_0054D6F8[m->unk_10].unk_04 = t;
                D_L39_002668C0_0054D6F8[m->unk_10].unk_00 = t * 0.75f;
            }
            D_L39_002668C0_0054D6F8[m->unk_10].unk_08 = 0.0f;
        }
    }
}
/* localdecomp:end func_L39_0054D6F8 */
