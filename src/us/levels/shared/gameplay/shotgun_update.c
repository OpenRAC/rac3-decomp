#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/globals_weapons.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L39_00546750 */
#include "vu0.h"


typedef struct ShotgunPlayer ShotgunPlayer;


extern u8 hero_value_decode_table_us[];
extern struct MpWeaponTable mp_weapon_table_us[];
extern ShotgunCamera mp_game_cameras_us[];
extern ShotgunPlayer *mp_player_objects_us[] __attribute__((section(".sdata")));
extern s32 coll_query_moby_list_us[];
extern u8 D_L39_00470580_00546750[];
extern s32 shotgun_upgraded_beam_ticks_us __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B0C0, 4");
extern s32 shotgun_upgraded_fire_delay_us __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B0B0, 4");
extern s32 shotgun_flash_ticks_us __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B0B4, 4");
extern s32 D_L39_0024B0B8_00546750 __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B0B8_00546750, 4");
extern s32 shotgun_beam_ticks_us __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B0BC, 4");
extern s32 shotgun_screen_glow_ticks_us __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B0E4, 4");
extern s32 D_L39_0024B0A0_00546750 __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B0A0_00546750, 4");

extern void mp_player_find_by_moby(u8 *, u8 **);
extern s32 timer_tick_short_us(void *);
extern s32 timer_tick_us(void *);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern void moby_anim_blend_flags(u8 *, s32, s32, s32, s32);
extern s32 timer_tick_seconds(void *);
extern s32 hero_camera_option_active_mp_us(void *);
extern void shotgun_damage_ranges(s32 id, f32 *a, f32 *b);
extern f32 vec_distance_us(void *, void *);
extern s32 pulse_color_step_us(f32, f32 *, s32 *, s32);
extern s16 hero_ammo_mp(u8 *, s32);
extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void mp_hero_target_apply(void *);
extern s32 gadget_event_take_us(void *p, s32 a1, s32 a2, s32 a3);
extern s32 hero_weapon_upgraded_mp_us(u8 *, s32);
extern void hero_fire_anim_start_mp_us(void *, s32);
extern s32 rumble_start(void *, void *);
extern f32 func_L39_005B25C8_00546750(void);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void rumble_stop(s32, void *);
extern void draw_callback_add(void *, void *);
extern void aim_at_target(u8 *, void *, void *, f32);
extern void moby_point_position_us(void *, s32, void *);
extern void weapon_muzzle_blast_fx_mp_us(void *, void *);
extern void weapon_muzzle_beam_draw_mp(void *);
extern void vec_scale_us(void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void player_moby_lists_coll_on(s32);
extern s32 ball_damage_us(void *, s32, void *, s32, f32);
extern void player_moby_lists_coll_off(void);
extern void damage_queue(void *, void *);
extern void matrix_from_angles_us(void *, void *);
extern void copy_matrix_rows3_us(void *, void *);
extern void matrix_multiply_us(void *, void *, void *);
extern void quat_rotate_vec_us(void *out, void *a, void *b);
extern void quaternion_from_axis_angle_us(f32 *q, void *axis, f32 angle);
extern f32 rand_range_mp_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern ShotgunUpdateView *func_L39_005474F8_00546750(void *, void *, void *, void *, f32);

static __inline__ u32 decode_00546FE0(u8 *p) {
    ShotgunDecodeBuf buf;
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

/* Returns 1 if the player's scrambled state equals st. */
static __inline__ u8 state_00546FE0(ShotgunPlayer *o, u32 st) {
    s32 r = 0;

    if (decode_00546FE0(&o->unk_19E4) == st) {
        r = 1;
    }
    return r;
}

/* Returns 1 if the player's scrambled value is not zero. */
static __inline__ u8 bonus_00546FE0(ShotgunPlayer *o) {
    s32 r = 0;

    if (decode_00546FE0(&o->unk_19E6) != 0) {
        r = 1;
    }
    return r;
}

static __inline__ u8 aim_00546FE0(ShotgunPlayer *o) {
    return o->unk_1A08 != 0;
}

static __inline__ u8 busy_00546FE0(ShotgunPlayer *o) {
    return o->unk_1A07 != 0;
}

/* Returns 1 if the player is on this console. */
static __inline__ u8 net_00546FE0(ShotgunPlayer *o) {
    return o->unk_1A14 != 0;
}

/* Returns the weapon table row of a weapon, or its upgraded row when the player has the upgrade.
   */
static __inline__ struct MpWeaponTable *ent_00546FE0(ShotgunPlayer *o, s32 id) {
    if (hero_weapon_upgraded_mp_us((u8 *)o, id) != 0) {
        return &mp_weapon_table_us[mp_weapon_table_us[id].mp_weapon_index2];
    }
    return &mp_weapon_table_us[id];
}

/* Runs the damage ball query around a point with the collision of the player's team lists
   switched on, and returns the number of mobys found. */
static __inline__ s32 query_00546FE0(void *pos, s32 flags, void *ign, s32 info, f32 r, s32 player) {
    ShotgunPlayer *p = mp_player_objects_us[player];
    s32 n;

    player = -1;
    if (p != 0) {
        player = p->team;
    }
    player_moby_lists_coll_on(player);
    n = ball_damage_us(pos, flags, ign, info, r);
    player_moby_lists_coll_off();
    return n;
}

/* Update of a multiplayer player's shotgun: draws the reticle, takes the fire input, runs the
   firing delay and muzzle effects, then damages what is right at the muzzle and fires a spread of
   20 pellets. */
void shotgun_update_us(struct Moby *a0) {
    ShotgunPvars *m;
    ShotgunPlayer *o;
    u32 color;
    s32 res;
    f32 dist;

    m = *(ShotgunPvars **)&a0->pvar;
    if (a0->state == 0) {
        a0->state = 1;
        m->timer3 = 0;
        m->timer4 = 0;
        m->unk_4C = -1;
        mp_player_find_by_moby((u8 *)a0, (u8 **)&m->player_out);
    }
    if (m->player_out == 0) {
        return;
    }
    o = m->player_out;
    if (a0->state == 6 && timer_tick_short_us(&m->timer) != 0) {
        moby_play_sound_mp(2, 0, a0);
        a0->state = 1;
    }
    if (a0->prev_seq == a0->cur_seq && (a0->anim_flags & 2)) {
        moby_anim_blend_flags((u8 *)a0, 1, 0, 2, 0);
    }
    if (state_00546FE0(o, 1)) {
        o->vt->unk_34(o, 0x1D, 0, 0, 1);
    }
    timer_tick_seconds(m);
    if (net_00546FE0(o) && hero_camera_option_active_mp_us(o) != 0) {
        if (o->unk_1250 >= 0.8f) {
            o->unk_1078 = o->unk_122C;
            shotgun_damage_ranges(o->unk_122C, &dist, 0);
            if (dist > vec_distance_us(o->unk_A0, (u8 *)o->unk_122C + 0x10)) {
                color = 0x700000FF;
            } else {
                color = 0x601080FF;
            }
        } else {
            color = pulse_color_step_us(150.0f, &o->unk_1338, &o->unk_133C, 0);
        }
        if (net_00546FE0(o)) {
            reticle_marker_add(o->mp_game_camera_index, a0, color, 0, 0x20, -1, 4, 1.0f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        }
    } else if (net_00546FE0(o) && state_00546FE0(o, 0x1D)) {
        if (m->unk_00 > 0.0f && hero_ammo_mp((u8 *)o, -1) != 0) {
            color = 0x600000FF;
        } else {
            color = 0x600FFF0F;
        }
        if (net_00546FE0(o)) {
            reticle_marker_add(o->mp_game_camera_index, a0, color, 0, 0x20, -1, 4, 1.0f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        }
    } else if (!net_00546FE0(o)) {
        mp_hero_target_apply(o);
    }
    if (o->unk_3E0 != 0) {
        o->unk_1078 = o->unk_3E0;
    }
    if (a0->state == 1) {
        o->unk_1A0D = 0;
    } else {
        o->unk_1A0D = 1;
    }
    {
    ShotgunFireInput s;

    res = gadget_event_take_us(o->unk_1A40, 0, 1, (s32)&s);
    if (res == 8) {
        s32 v = o->unk_2524->cur_seq;

        if (v == ent_00546FE0(o, 2)->unk_0C || bonus_00546FE0(o) || aim_00546FE0(o)) {
            m->timer2 = shotgun_upgraded_fire_delay_us;
            m->timer3 = D_L39_0024B0B8_00546750;
            m->timer4 = shotgun_upgraded_beam_ticks_us;
            m->unk_48 = 1;
        } else {
            m->timer2 = 2;
            m->unk_48 = 0;
            m->timer3 = shotgun_flash_ticks_us;
            m->timer4 = shotgun_beam_ticks_us;
        }
        if (!net_00546FE0(o)) {
            Vec3f *v = &m->unk_54;

            v->x = s.x;
            v->y = s.y;
            v->z = s.z;
        }
        hero_fire_anim_start_mp_us(o, -1);
        m->unk_4C = rumble_start(D_L39_00470580_00546750, o->unk_2534);
        a0->state = 2;
        m->angle = func_L39_005B25C8_00546750();
        moby_anim_blend_us(a0, 2, 0, 0);
        m->unk_20 = 1.0f / (f32)m->timer3;
        m->unk_24 = 1.0f / (f32)m->timer4;
        m->angle2 = func_L39_005B25C8_00546750();
        m->angle3 = func_L39_005B25C8_00546750();
        m->timer5 = shotgun_screen_glow_ticks_us;
        m->unk_44 = 1.0f / (f32)m->timer5;
    } else if (res == 4) {
        moby_play_sound_mp(4, 0, a0);
    }
    }
    if ((res != 8 || !busy_00546FE0(o)) && m->unk_4C >= 0) {
        rumble_stop(m->unk_4C, o->unk_2534);
        m->unk_4C = -1;
    }
    if (m->timer2 == 0) {
        timer_tick_short_us(&m->timer4);
        timer_tick_short_us(&m->timer3);
        timer_tick_us(&m->timer5);
        {
        unsigned long t8 = *(u32 *)&m->timer3;
        if (t8 != 0) {
            draw_callback_add(weapon_muzzle_beam_draw_mp, a0);
        }
        }
    }
    if ((a0->state == 2 || a0->state == 3) && timer_tick_short_us(&m->timer2) != 0) {
        if (o->unk_1078 != 0) {
            aim_at_target((u8 *)o->unk_1078, &m->pos, &o->cam2, 1.0f);
            o->cam = o->cam2;
        } else if (!net_00546FE0(o)) {
            Vec3f *src = &m->unk_54;
            vu0_v4 *v = (vu0_v4 *)&o->cam2;

            v->x = src->x;
            v->y = src->y;
            v->z = src->z;
            v->w = 0.0f;
            o->cam = o->cam2;
        }
        if (a0->state == 2) {
            a0->state = 3;
            moby_point_position_us(a0, 0, &m->pos);
            weapon_muzzle_blast_fx_mp_us(a0, &m->pos);
            m->cam = o->cam2;
            draw_callback_add(weapon_muzzle_beam_draw_mp, a0);
            moby_play_sound_mp(0, 0, a0);
            if (m->unk_48 != 0) {
                if (net_00546FE0(o)) {
                    (&mp_game_cameras_us[o->mp_game_camera_index])->unk_20 = 0.12f;
                    (&mp_game_cameras_us[o->mp_game_camera_index])->unk_28 = 0x1e;
                    (&mp_game_cameras_us[o->mp_game_camera_index])->unk_2C = 0;
                }
                if (net_00546FE0(o)) {
                    (&mp_game_cameras_us[o->mp_game_camera_index])->unk_20 = 0.12f;
                    (&mp_game_cameras_us[o->mp_game_camera_index])->unk_28 = 0x1e;
                    (&mp_game_cameras_us[o->mp_game_camera_index])->unk_2C = 0;
                }
            } else {
                if (net_00546FE0(o)) {
                    (&mp_game_cameras_us[o->mp_game_camera_index])->unk_20 = 0.06f;
                    (&mp_game_cameras_us[o->mp_game_camera_index])->unk_28 = 0x1e;
                    (&mp_game_cameras_us[o->mp_game_camera_index])->unk_2C = 0;
                }
                if (net_00546FE0(o)) {
                    (&mp_game_cameras_us[o->mp_game_camera_index])->unk_20 = 0.06f;
                    (&mp_game_cameras_us[o->mp_game_camera_index])->unk_28 = 0x1e;
                    (&mp_game_cameras_us[o->mp_game_camera_index])->unk_2C = 0;
                }
            }
        } else {
            vu0_v4 pos __attribute__((aligned(16)));
            ShotgunDamageRecord l;
            vu0_v4 off __attribute__((aligned(16)));
            vu0_v4 mtx[6];
            vu0_v4 m100[3];
            vu0_v4 m130[4];
            vu0_v4 base __attribute__((aligned(16)));
            vu0_v4 fwd __attribute__((aligned(16)));
            ShotgunUpdateView *hits[20];
            s32 saved[20];
            vu0_v4 quat __attribute__((aligned(16)));
            vu0_v4 dir __attribute__((aligned(16)));
            vu0_v4 from __attribute__((aligned(16)));
            vu0_v4 to __attribute__((aligned(16)));
            s32 n;
            s32 i;
            s32 count;
            f32 ang;
            f32 roll;
            f32 range;

            a0->state = 6;
            m->timer = 0x1c;
            l.a = a0;
            l.w74 = 0x10001;
            l.w80 = 1;
            l.b78 = 3;
            l.b79 = 2;
            l.h7A = *(u16 *)&a0->oclass;
            l.f7C = ent_00546FE0(o, 2)->damage * 2.0f;
            l.w88 = 0;
            vec_scale_us(&pos, &a0->matrix[1], -1.35f);
            vec_add_ba(&pos, &pos, &a0->position);
            vec_scale_us(&off, &a0->matrix[0], 0.275f);
            vec_add_ab(&pos, &pos, &off);
            n = query_00546FE0(&pos, 1, o->unk_2524, 0, 1.5f, o->unk_2544);
            {
                s32 k;

                for (k = 0; k < n; k++) {
                    if (coll_query_moby_list_us[k] != (s32)o->unk_2524) {
                        vec_scale_us(&l.v, &a0->matrix[1], -1.5f);
                        l.v.w = 5627.925f;
                        damage_queue((void *)coll_query_moby_list_us[k], &l);
                    }
                }
            }
            matrix_from_angles_us(m130, &D_L39_0024B0A0_00546750);
            copy_matrix_rows3_us(m100, m130);
            moby_point_position_us(a0, 0, &base);
            if (hero_camera_option_active_mp_us(o) != 0 && !aim_00546FE0(o)) {
                vu0_q *cam = &o->cam;

                *(vu0_q *)&mtx[0] = o->cam;
                *(vu0_q *)&mtx[1] = o->attach_anchor_alt_pos;
                vec_set_length_us(&mtx[2], &o->unk_3A0, -0.1f);
                matrix_multiply_us(&mtx[3], cam, m100);
            } else if (o->unk_1A08 == 1) {
                vec_scale_us(&mtx[0], &a0->matrix[1], -1.0f);
                vec_scale_us(&mtx[1], &a0->matrix[0], -1.0f);
                vec_scale_us(&mtx[2], &a0->matrix[2], 0.1f);
                matrix_multiply_us(&mtx[3], &a0->matrix[0], m100);
            } else {
                vu0_q *cam = &o->cam;

                *(vu0_q *)&mtx[0] = o->cam;
                *(vu0_q *)&mtx[1] = o->attach_anchor_alt_pos;
                vec_scale_us(&mtx[2], &o->unk_3A0, -0.1f);
                matrix_multiply_us(&mtx[3], cam, m100);
            }
            count = 0;
            m->cam = *(vu0_q *)&mtx[0];
            range = DEG_TO_RAD(60.0f);
            roll = 0.0f;
            {
                s32 j;

                for (j = 0; j < 20; j++) {
                    hits[j] = 0;
                    saved[j] = 0;
                }
            }
            for (i = 0; i < 20; i++) {
                ShotgunUpdateView *r;

                ang = DEG_TO_RAD(18.75f);
                ang = (f32)i * ang / 20.0f;
                quaternion_from_axis_angle_us((f32 *)&quat, &mtx[1], ang);
                quat_rotate_vec_us(&dir, &mtx[0], &quat);
                quat_rotate_vec_us(&fwd, &mtx[2], &quat);
                roll = angle_add_us(rand_range_mp_us(range * 0.5f, range * 1.5f), roll);
                quaternion_from_axis_angle_us((f32 *)&quat, &mtx[0], roll);
                quat_rotate_vec_us(&dir, &dir, &quat);
                quat_rotate_vec_us(&fwd, &fwd, &quat);
                vec_scale_us(&dir, &dir, 32.0f);
                vec_add_ab(&from, &base, &fwd);
                vec_add_ab(&to, &from, &dir);
                r = func_L39_005474F8_00546750(a0, &from, &to, &l, ang);
                if (r != 0) {
                    saved[count] = r->unk_98;
                    hits[count] = r;
                    count++;
                    r->unk_98 = 0;
                }
            }
            {
                s32 j;

                for (j = 0; j < count; j++) {
                    hits[j]->unk_98 = saved[j];
                }
            }
            m->unk_00 = 1.0f / ent_00546FE0(o, 2)->rate;
        }
    }
}
/* localdecomp:end func_L39_00546750 */
