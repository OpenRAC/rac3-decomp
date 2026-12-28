#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/shotgun_damage_ranges.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/mp_hero.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_weapons.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L39_00546F30 */
typedef struct {
    char pad0[0x3];
    u8 flags;
} Ent;

extern Ent *moby_get_guber(s32);

/* Gives the two distance limits of the shotgun's damage falloff for a target moby: 4 and 7 when
   its guber is a player, else 7 and 15. Either output may be null. */
void shotgun_damage_ranges(s32 target, f32 *near_range, f32 *far_range) {
    Ent *guber = moby_get_guber(target);
    Ent *player;

    player = 0;
    if (guber != 0) {
        if (guber->flags & 0xF) {
            player = 0;
        } else {
            player = guber;
        }
    }

    if (player != 0) {
        if (near_range != 0) {
            *near_range = 4.0f;
        }
        if (far_range != 0) {
            *far_range = 7.0f;
        }
    } else {
        if (near_range != 0) {
            *near_range = 7.0f;
        }
        if (far_range != 0) {
            *far_range = 15.0f;
        }
    }
}
/* localdecomp:end func_L39_00546F30 */

/* localdecomp:start func_L39_00546FE0 */
#include "vu0.h"


typedef struct ShotgunPlayer ShotgunPlayer;


extern u8 hero_value_decode_table[];
extern struct MpWeaponTable mp_weapon_table[];
extern ShotgunCamera mp_game_cameras[];
extern ShotgunPlayer *mp_player_objects[] __attribute__((section(".sdata")));
extern s32 coll_query_moby_list[];
extern u8 shotgun_fire_rumble[];
extern s32 shotgun_upgraded_beam_ticks __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AFB0, 4");
extern s32 shotgun_upgraded_fire_delay __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AFA0, 4");
extern s32 shotgun_flash_ticks __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AFA4, 4");
extern s32 shotgun_upgraded_flash_ticks __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AFA8, 4");
extern s32 shotgun_beam_ticks __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AFAC, 4");
extern s32 shotgun_screen_glow_ticks __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AFD4, 4");
extern s32 D_L39_0024AF90 __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AF90, 4");

extern void mp_player_find_by_moby(u8 *, u8 **);
extern s32 timer_tick_short(void *);
extern s32 timer_tick(void *);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern void moby_anim_blend_flags(u8 *, s32, s32, s32, s32);
extern s32 timer_tick_seconds(void *);
extern s32 hero_camera_option_active_mp(void *);
extern void shotgun_damage_ranges(s32 id, f32 *a, f32 *b);
extern f32 vec_distance(void *, void *);
extern s32 pulse_color_step(f32, f32 *, s32 *, s32);
extern s16 hero_ammo_mp(u8 *, s32);
extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void mp_hero_target_apply(void *);
extern s32 gadget_event_take(void *p, s32 a1, s32 a2, s32 a3);
extern s32 hero_weapon_upgraded_mp(u8 *, s32);
extern void hero_fire_anim_start_mp(void *, s32);
extern s32 rumble_start(void *, void *);
extern f32 rand_angle_mp(void);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void rumble_stop(s32, void *);
extern void draw_callback_add(void *, void *);
extern void aim_at_target(u8 *, void *, void *, f32);
extern void moby_point_position(void *, s32, void *);
extern void weapon_muzzle_blast_fx_mp(void *, void *);
extern void weapon_muzzle_beam_draw_mp(void *);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void player_moby_lists_coll_on(s32);
extern s32 ball_damage(void *, s32, void *, s32, f32);
extern void player_moby_lists_coll_off(void);
extern void damage_queue(void *, void *);
extern void matrix_from_angles(void *, void *);
extern void copy_matrix_rows3(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern void quat_rotate_vec(void *out, void *a, void *b);
extern void quaternion_from_axis_angle(f32 *q, void *axis, f32 angle);
extern f32 rand_range_mp(f32, f32);
extern f32 angle_add(f32, f32);
extern ShotgunUpdateView *shotgun_pellet_fire_00546FE0(void *, void *, void *, void *, f32);

/* Returns the 32-bit value hidden behind a scrambled byte in the player record: the byte and its
   own address pick bytes from a table; 0 when the byte is 0. */
static __inline__ u32 decode_00546FE0(u8 *field) {
    ShotgunDecodeBuf buf;
    s32 index;
    s32 shift;
    s32 m;
    s32 i;
    u8 *d;

    if (*field == 0) {
        return 0;
    }
    index = *field;
    shift = ((u32)field - index) & 7;
    m = index + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table[m + ((shift + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)field;
    buf.w[1] ^= buf.w[0];
    return buf.w[1];
}

/* Returns 1 if the player's scrambled state equals st. */
static __inline__ u8 state_00546FE0(ShotgunPlayer *player, u32 state) {
    s32 r = 0;

    if (decode_00546FE0(&player->unk_19E4) == state) {
        r = 1;
    }
    return r;
}

/* Returns 1 if the player's scrambled value is not zero. */
static __inline__ u8 bonus_00546FE0(ShotgunPlayer *player) {
    s32 r = 0;

    if (decode_00546FE0(&player->unk_19E6) != 0) {
        r = 1;
    }
    return r;
}

/* Returns 1 if the player's byte is set. */
static __inline__ u8 aim_00546FE0(ShotgunPlayer *player) {
    return player->unk_1A08 != 0;
}

/* Returns 1 if the player's byte is set. */
static __inline__ u8 busy_00546FE0(ShotgunPlayer *player) {
    return player->unk_1A07 != 0;
}

/* Returns 1 if the player is on this console. */
static __inline__ u8 net_00546FE0(ShotgunPlayer *player) {
    return player->unk_1A14 != 0;
}

/* Returns the weapon table row of a weapon, or its upgraded row when the player has the upgrade. */
static __inline__ struct MpWeaponTable *ent_00546FE0(ShotgunPlayer *player, s32 weapon_id) {
    if (hero_weapon_upgraded_mp((u8 *)player, weapon_id) != 0) {
        return &mp_weapon_table[mp_weapon_table[weapon_id].mp_weapon_index2];
    }
    return &mp_weapon_table[weapon_id];
}

/* Runs the damage ball query around a point with the collision of the player's team lists
   switched on, and returns the number of mobys found. */
static __inline__ s32 query_00546FE0(void *center, s32 flags, void *skip_moby, s32 info, f32 radius, s32 player_index) {
    ShotgunPlayer *owner = mp_player_objects[player_index];
    s32 count;

    player_index = -1;
    if (owner != 0) {
        player_index = owner->team;
    }
    player_moby_lists_coll_on(player_index);
    count = ball_damage(center, flags, skip_moby, info, radius);
    player_moby_lists_coll_off();
    return count;
}

/* Update of a multiplayer player's shotgun: draws the reticle, takes the fire input, runs the
   firing delay and muzzle effects, then damages what is right at the muzzle and fires a spread
   of 20 pellets. */
void shotgun_update(struct Moby *moby) {
    ShotgunPvars *pvars;
    ShotgunPlayer *player;
    u32 color;
    s32 fire_event;
    f32 near_range;

    pvars = *(ShotgunPvars **)&moby->pvar;
    if (moby->state == 0) {
        moby->state = 1;
        pvars->timer3 = 0;
        pvars->timer4 = 0;
        pvars->unk_4C = -1;
        mp_player_find_by_moby((u8 *)moby, (u8 **)&pvars->player_out);
    }
    if (pvars->player_out == 0) {
        return;
    }
    player = pvars->player_out;
    if (moby->state == 6 && timer_tick_short(&pvars->timer) != 0) {
        moby_play_sound_mp(2, 0, moby);
        moby->state = 1;
    }
    if (moby->prev_seq == moby->cur_seq && (moby->anim_flags & 2)) {
        moby_anim_blend_flags((u8 *)moby, 1, 0, 2, 0);
    }
    if (state_00546FE0(player, 1)) {
        player->vt->unk_34(player, 0x1D, 0, 0, 1);
    }
    timer_tick_seconds(pvars);
    if (net_00546FE0(player) && hero_camera_option_active_mp(player) != 0) {
        if (player->unk_1250 >= 0.8f) {
            player->unk_1078 = player->unk_122C;
            shotgun_damage_ranges(player->unk_122C, &near_range, 0);
            if (near_range > vec_distance(player->unk_A0, (u8 *)player->unk_122C + 0x10)) {
                color = 0x700000FF;
            } else {
                color = 0x601080FF;
            }
        } else {
            color = pulse_color_step(150.0f, &player->unk_1338, &player->unk_133C, 0);
        }
        if (net_00546FE0(player)) {
            reticle_marker_add(player->mp_game_camera_index, moby, color, 0, 0x20, -1, 4, 1.0f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        }
    } else if (net_00546FE0(player) && state_00546FE0(player, 0x1D)) {
        if (pvars->unk_00 > 0.0f && hero_ammo_mp((u8 *)player, -1) != 0) {
            color = 0x600000FF;
        } else {
            color = 0x600FFF0F;
        }
        if (net_00546FE0(player)) {
            reticle_marker_add(player->mp_game_camera_index, moby, color, 0, 0x20, -1, 4, 1.0f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        }
    } else if (!net_00546FE0(player)) {
        mp_hero_target_apply(player);
    }
    if (player->unk_3E0 != 0) {
        player->unk_1078 = player->unk_3E0;
    }
    if (moby->state == 1) {
        player->unk_1A0D = 0;
    } else {
        player->unk_1A0D = 1;
    }
    {
    ShotgunFireInput s;

    fire_event = gadget_event_take(player->unk_1A40, 0, 1, (s32)&s);
    if (fire_event == 8) {
        s32 v = player->unk_2524->cur_seq;

        if (v == ent_00546FE0(player, 2)->unk_0C || bonus_00546FE0(player) || aim_00546FE0(player)) {
            pvars->unk_48 = 1;
            pvars->timer2 = (shotgun_upgraded_fire_delay * 5 + 2) / 6;
            pvars->timer3 = (shotgun_upgraded_flash_ticks * 5 + 2) / 6;
            pvars->timer4 = (shotgun_upgraded_beam_ticks * 5 + 2) / 6;
        } else {
            pvars->timer2 = 2;
            pvars->unk_48 = 0;
            pvars->timer3 = (shotgun_flash_ticks * 5 + 2) / 6;
            pvars->timer4 = (shotgun_beam_ticks * 5 + 2) / 6;
        }
        if (!net_00546FE0(player)) {
            Vec3f *v = &pvars->unk_54;

            v->x = s.x;
            v->y = s.y;
            v->z = s.z;
        }
        hero_fire_anim_start_mp(player, -1);
        pvars->unk_4C = rumble_start(shotgun_fire_rumble, player->unk_2534);
        moby->state = 2;
        pvars->angle = rand_angle_mp();
        moby_anim_blend(moby, 2, 0, 0);
        pvars->unk_20 = 1.0f / (f32)pvars->timer3;
        pvars->unk_24 = 1.0f / (f32)pvars->timer4;
        pvars->angle2 = rand_angle_mp();
        pvars->angle3 = rand_angle_mp();
        pvars->timer5 = (shotgun_screen_glow_ticks * 5 + 2) / 6;
        pvars->unk_44 = 1.0f / (f32)pvars->timer5;
    } else if (fire_event == 4) {
        moby_play_sound_mp(4, 0, moby);
    }
    }
    if ((fire_event != 8 || !busy_00546FE0(player)) && pvars->unk_4C >= 0) {
        rumble_stop(pvars->unk_4C, player->unk_2534);
        pvars->unk_4C = -1;
    }
    if (pvars->timer2 == 0) {
        timer_tick_short(&pvars->timer4);
        timer_tick_short(&pvars->timer3);
        timer_tick(&pvars->timer5);
        {
        unsigned long t8 = *(u32 *)&pvars->timer3;
        if (t8 != 0) {
            draw_callback_add(weapon_muzzle_beam_draw_mp, moby);
        }
        }
    }
    if ((moby->state == 2 || moby->state == 3) && timer_tick_short(&pvars->timer2) != 0) {
        if (player->unk_1078 != 0) {
            aim_at_target((u8 *)player->unk_1078, &pvars->pos, &player->cam2, 1.0f);
            player->cam = player->cam2;
        } else if (!net_00546FE0(player)) {
            Vec3f *src = &pvars->unk_54;
            vu0_v4 *v = (vu0_v4 *)&player->cam2;

            v->x = src->x;
            v->y = src->y;
            v->z = src->z;
            v->w = 0.0f;
            player->cam = player->cam2;
        }
        if (moby->state == 2) {
            moby->state = 3;
            moby_point_position(moby, 0, &pvars->pos);
            weapon_muzzle_blast_fx_mp(moby, &pvars->pos);
            pvars->cam = player->cam2;
            draw_callback_add(weapon_muzzle_beam_draw_mp, moby);
            moby_play_sound_mp(0, 0, moby);
            if (pvars->unk_48 != 0) {
                if (net_00546FE0(player)) {
                    (&mp_game_cameras[player->mp_game_camera_index])->unk_20 = 0.12f;
                    (&mp_game_cameras[player->mp_game_camera_index])->unk_28 = 0x19;
                    (&mp_game_cameras[player->mp_game_camera_index])->unk_2C = 0;
                }
                if (net_00546FE0(player)) {
                    (&mp_game_cameras[player->mp_game_camera_index])->unk_20 = 0.12f;
                    (&mp_game_cameras[player->mp_game_camera_index])->unk_28 = 0x19;
                    (&mp_game_cameras[player->mp_game_camera_index])->unk_2C = 0;
                }
            } else {
                if (net_00546FE0(player)) {
                    (&mp_game_cameras[player->mp_game_camera_index])->unk_20 = 0.06f;
                    (&mp_game_cameras[player->mp_game_camera_index])->unk_28 = 0x19;
                    (&mp_game_cameras[player->mp_game_camera_index])->unk_2C = 0;
                }
                if (net_00546FE0(player)) {
                    (&mp_game_cameras[player->mp_game_camera_index])->unk_20 = 0.06f;
                    (&mp_game_cameras[player->mp_game_camera_index])->unk_28 = 0x19;
                    (&mp_game_cameras[player->mp_game_camera_index])->unk_2C = 0;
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

            moby->state = 6;
            pvars->timer = 0x17;
            l.a = moby;
            l.w74 = 0x10001;
            l.w80 = 1;
            l.b78 = 3;
            l.b79 = 2;
            l.h7A = *(u16 *)&moby->oclass;
            l.f7C = ent_00546FE0(player, 2)->damage * 2.0f;
            l.w88 = 0;
            vec_scale(&pos, &moby->matrix[1], -1.35f);
            vec_add_ba(&pos, &pos, &moby->position);
            vec_scale(&off, &moby->matrix[0], 0.275f);
            vec_add_ab(&pos, &pos, &off);
            n = query_00546FE0(&pos, 1, player->unk_2524, 0, 1.5f, player->unk_2544);
            {
                s32 k;

                for (k = 0; k < n; k++) {
                    if (coll_query_moby_list[k] != (s32)player->unk_2524) {
                        vec_scale(&l.v, &moby->matrix[1], -1.5f);
                        l.v.w = 5627.925f;
                        damage_queue((void *)coll_query_moby_list[k], &l);
                    }
                }
            }
            matrix_from_angles(m130, &D_L39_0024AF90);
            copy_matrix_rows3(m100, m130);
            moby_point_position(moby, 0, &base);
            if (hero_camera_option_active_mp(player) != 0 && !aim_00546FE0(player)) {
                vu0_q *cam = &player->cam;

                *(vu0_q *)&mtx[0] = player->cam;
                *(vu0_q *)&mtx[1] = player->attach_anchor_alt_pos;
                vec_set_length(&mtx[2], &player->unk_3A0, -0.1f);
                matrix_multiply(&mtx[3], cam, m100);
            } else if (player->unk_1A08 == 1) {
                vec_scale(&mtx[0], &moby->matrix[1], -1.0f);
                vec_scale(&mtx[1], &moby->matrix[0], -1.0f);
                vec_scale(&mtx[2], &moby->matrix[2], 0.1f);
                matrix_multiply(&mtx[3], &moby->matrix[0], m100);
            } else {
                vu0_q *cam = &player->cam;

                *(vu0_q *)&mtx[0] = player->cam;
                *(vu0_q *)&mtx[1] = player->attach_anchor_alt_pos;
                vec_scale(&mtx[2], &player->unk_3A0, -0.1f);
                matrix_multiply(&mtx[3], cam, m100);
            }
            count = 0;
            pvars->cam = *(vu0_q *)&mtx[0];
            range = 1.0471976f;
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

                ang = 0.32724923f;
                ang = (f32)i * ang / 20.0f;
                quaternion_from_axis_angle((f32 *)&quat, &mtx[1], ang);
                quat_rotate_vec(&dir, &mtx[0], &quat);
                quat_rotate_vec(&fwd, &mtx[2], &quat);
                roll = angle_add(rand_range_mp(range * 0.5f, range * 1.5f), roll);
                quaternion_from_axis_angle((f32 *)&quat, &mtx[0], roll);
                quat_rotate_vec(&dir, &dir, &quat);
                quat_rotate_vec(&fwd, &fwd, &quat);
                vec_scale(&dir, &dir, 32.0f);
                vec_add_ab(&from, &base, &fwd);
                vec_add_ab(&to, &from, &dir);
                r = shotgun_pellet_fire_00546FE0(moby, &from, &to, &l, ang);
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
            pvars->unk_00 = 1.0f / ent_00546FE0(player, 2)->rate;
        }
    }
}
/* localdecomp:end func_L39_00546FE0 */

/* localdecomp:start func_L39_00547E10 */
#include "vu0.h"


typedef struct {
    u8 pad0[0x50];
    struct MpHero *owner;
} Q_00547E10;

typedef struct {
    u8 pad0[0x68];
    Q_00547E10 *unk_68;
} O_00547E10;

typedef struct {
    vu0_v4 v;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
} R_00547E10;


extern struct MpHero *mp_player_objects_00547E10[];
extern struct CollResult coll_result;
extern struct MpWeaponTable mp_weapon_table_00547E10[];
extern void damage_queue_00547E10(void *, void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void player_moby_lists_coll_on_00547E10(s32);
extern void player_moby_lists_coll_off_00547E10(void);
extern s32 hero_weapon_upgraded_mp_00547E10(u8 *, s32);
extern void *shot_tracer_spawn_mp(vu0_v4 *, vu0_v4 *, vu0_v4 *, s32, s32, u8 *);

/* Fires one shotgun pellet along a line segment: draws its tracer and, on a hit, queues damage
   that falls off with distance and with the pellet's angle off center. Returns the moby hit, or
   0. */
struct Moby *shotgun_pellet_fire(O_00547E10 *weapon, vu0_v4 *from, vu0_v4 *to, R_00547E10 *damage_record, f32 ang) {
    vu0_v4 d;
    f32 near_range;
    f32 far_range;
    struct MpHero *owner;
    struct MpHero *q;
    void *skip_moby;
    s32 id;
    s32 hit;
    struct MpWeaponTable *weapon_row;
    f32 base_damage;
    f32 distance;
    f32 angle_scale;
    f32 a;
    struct Moby *hit_moby;
    f32 max_range;

    owner = weapon->unk_68->owner;
    if (owner == 0) {
        return 0;
    }
    vec_sub_ab(damage_record, to, from);
    vec_set_length(damage_record, damage_record, 1.5f);
    damage_record->v.w = 5627.9248f;
    id = owner->player_index;
    skip_moby = owner->body_moby;
    q = mp_player_objects_00547E10[id];
    id = -1;
    if (q != 0) {
        id = q->team;
    }
    player_moby_lists_coll_on_00547E10(id);
    hit = coll_line(from, to, 0x10, skip_moby, 0);
    player_moby_lists_coll_off_00547E10();
    if (hit != 0) {
        vec_sub_ab(&d, to, from);
        vec_set_length(&d, &d, 1.0f);
        vec_sub_ab(&d, &coll_result.pos, from);
        shot_tracer_spawn_mp(from, &d, &coll_result.pos, 1, (s32)weapon, (u8 *)owner);
        if (coll_result.moby != 0 && coll_result.moby->collision != 0) {
            {
                s32 i = 2;

                if (hero_weapon_upgraded_mp_00547E10((u8 *)owner, i)) {
                    weapon_row = &mp_weapon_table_00547E10[mp_weapon_table_00547E10[i].mp_weapon_index2];
                } else {
                    weapon_row = &mp_weapon_table_00547E10[i];
                }
            }
            base_damage = weapon_row->damage;
            distance = vec_distance(&coll_result.pos, from);
            a = ang - DEG_TO_RAD(5.0f);
            if (a < 0.0f) {
                a = 0.0f;
            }
            angle_scale = a / DEG_TO_RAD(13.75f) * 0.5f;
            angle_scale = 1.0f - angle_scale;
            max_range = 33.0f;
            func_L39_00546F30_00547E10(coll_result.moby, &near_range, &far_range);
            if (far_range < 10.0f) {
                max_range = 11.5f;
            }
            if (distance < near_range) {
                damage_record->unk_1C = (base_damage + base_damage) * angle_scale;
            } else if (distance < far_range) {
                damage_record->unk_1C = base_damage * angle_scale;
            } else if (distance < max_range) {
                damage_record->unk_1C = base_damage * 0.6f;
            } else {
                damage_record->unk_1C = base_damage * 0.3f;
            }
            damage_queue_00547E10(coll_result.moby, damage_record);
        }
        hit_moby = coll_result.moby;
    } else {
        vec_sub_ab(&d, to, from);
        shot_tracer_spawn_mp(from, &d, to, 0, (s32)weapon, (u8 *)owner);
        hit_moby = 0;
    }
    return hit_moby;
}
/* localdecomp:end func_L39_00547E10 */
