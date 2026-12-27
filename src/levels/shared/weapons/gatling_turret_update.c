#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/sound.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_weapons.h"
#include "structs/hero_types.h"
#include "structs/weapons_types.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L40_00425BF0 */
#include "vu0.h"


typedef struct GatlingGuber GatlingGuber;
typedef struct {
    u8 pad0[0x1C];
    s32 (*check)(GatlingGuber *, s32);
} GatlingGuberVtable;
struct GatlingGuber {
    u8 pad0[0x14];
    GatlingGuberVtable *vt;
    u8 pad18[0x28 - 0x18];
    s32 team;
};


typedef struct {
    u8 pad0[0x30];
    f32 health;
    s16 max_health;
    u8 pad36[2];
    u8 team2;
    u8 pad39[0x3E - 0x39];
    u8 life_state;
    u8 pad3F[0x70 - 0x3F];
    u8 pulse[0x10];
    u8 unk_80[0x70];
    f32 unk_F0;
    u8 padF4[0x100 - 0xF4];
    u8 unk_100[0x70];
    f32 unk_170;
    u8 pad174[0x180 - 0x174];
    u8 layer[0x64];
    f32 unk_1E4;
    u8 pad1E8[0x1F0 - 0x1E8];
    f32 unk_1F0;
    u8 pad1F4[0x220 - 0x1F4];
    S220 unk_220;
    u8 *unk_230;
    s32 unk_234;
    s32 unk_238;
    s32 unk_23C;
    f32 angle;
    f32 angle3;
    f32 unk_248;
    f32 unk_24C;
    f32 angle2;
    f32 unk_254;
    f32 unk_258;
    f32 unk_25C;
    u8 colors[0x10];
    s32 unk_270;
    u8 pad274[0x27C - 0x274];
    s32 team;
    s32 slot;
    s32 unk_284;
    s32 unk_288;
    s32 unk_28C;
    s32 group;
    s32 group2;
    s32 group3;
    s32 slot2;
    s32 unk_2A0;
} GatlingTurretVars;


extern s32 gatling_team_from_light(GatlingTurretVars *);
extern GatlingGuber *moby_get_guber(struct Moby *);
extern void gatling_turret_check_target_alive(struct Moby *);
extern void draw_callback2_add(void *, void *);
extern void moby_colour_pulse_update(void *, void *);
extern void moby_sounds_stop_mp(void *, s32);
extern void tie_hide_nearest(void *, s32);
extern void moby_remove(void *);
extern GatlingGuber *moby_make_guber(void *, s32, s32);
extern void autoaim_table_add(void *, s32);
extern void mat4_scale_uniform(void *, f32);
extern void fill_words(void *, s32, s32);
extern void moby_anim_cut(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 gatling_link_is_base_light(void *);
extern void turret_link_add_base_light(s32, s32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern void sound_stop_mp(s32);
extern void gatling_aim_step(void *);
extern void gatling_turret_take_hit(void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern f32 angle_add(f32, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern void draw_callback_add(void *, void *);
extern void moby_point_position(void *, s32, void *);
extern f32 rand_range_mp(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern void *particle_spawn_smoke_puff_mp(void *, void *, s32, s32, s32, s32, s32, s32);
extern void moby_joint_matrix(void *, s32, void *);
extern void laser_bolt_spawn(void *, void *, void *, s32, void *, s32, u32, f32, f32);
extern void particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern void particle_spawn_burst(void *, s32, f32, f32, s32, s32, s32, void *, s32, s32, s32, s32);
extern f32 vec_distance_squared(void *, void *);
extern void ball_damage_pushed(void *, void *, s32, s32, s32, s32, f32, f32, f32);
extern void gatling_turret_range_ring_draw();
extern void gatling_turret_muzzle_step();

extern struct MpMatchSettings *mp_match_settings_l40;
__asm__(".extern D_L40_00241640, 16");
extern s32 frame_counter;
__asm__(".extern D_L40_0024112C, 16");
extern struct Moby *moby_array;
extern char mp_sound_state[];
extern struct SiegeMatchState siege_match_state;
extern int *team_code_table[];
extern u8 ranger_debris_pieces[8];
extern struct TeamColourRedTable team_colour_red_table;
extern struct TeamColourRedTable team_colour_green_table;
extern struct TeamColourRedTable team_colour_blue_table;
__asm__(".extern D_L40_002462C9, 16");
__asm__(".extern D_L40_002462CA, 16");
extern s32 gatling_turret_shot_period;
extern s32 gatling_tracer_red;
extern s32 gatling_tracer_green;
extern s32 gatling_tracer_blue;
extern s32 gatling_tracer_alpha;
extern s32 D_L40_00247794;
extern s32 D_L40_00247798;
extern s32 D_L40_0024779C;
extern f32 gatling_tracer_speed;
extern s32 gatling_tracers_per_frame;
extern s32 D_L40_002477A8;
extern f32 gatling_tracer_side_min;
extern f32 gatling_tracer_side_max;
extern f32 gatling_tracer_up_min;
extern f32 gatling_tracer_up_max;
extern f32 gatling_bolt_speed;
extern f32 D_L40_002477C0;
extern f32 gatling_muzzle_flash_scale;
extern f32 gatling_turret_hit_range;

__asm__(".extern D_L40_00247750, 4");
__asm__(".extern D_L40_00247784, 4");
__asm__(".extern D_L40_00247788, 4");
__asm__(".extern D_L40_0024778C, 4");
__asm__(".extern D_L40_00247790, 4");
__asm__(".extern D_L40_00247794, 4");
__asm__(".extern D_L40_00247798, 4");
__asm__(".extern D_L40_0024779C, 4");
__asm__(".extern D_L40_002477A0, 4");
__asm__(".extern D_L40_002477A4, 4");
__asm__(".extern D_L40_002477A8, 4");
__asm__(".extern D_L40_002477AC, 4");
__asm__(".extern D_L40_002477B0, 4");
__asm__(".extern D_L40_002477B4, 4");
__asm__(".extern D_L40_002477B8, 4");
__asm__(".extern D_L40_002477BC, 4");
__asm__(".extern D_L40_002477C0, 4");
__asm__(".extern D_L40_002477C4, 4");
__asm__(".extern D_L40_002477C8, 4");

/*
 * The gatling turret's moby update (class 0x1AD6). Takes its team from the linked Base Light, adds
 * the frame counter, queues its draw callback, applies the hit table, then by state: 0 sets up
 * (removed when the match setting +0x194 is off), 1 idle, 2 rising to aim, 4 sinking back, 3
 * firing (spawns tracer particles and, every few frames, a beam shot with damage to the target in
 * range), 5 destroyed. The aim angles are driven by gatling_aim_step.
 * @param turret the turret moby.
 */
void gatling_turret_update(struct Moby *turret) {
    GatlingTurretVars *vars = turret->pvar;
    s32 team;
    struct Moby *o;
    GatlingGuber *guber;
    struct SoundSlot *sound_slot;
    s32 i;
    GatlingVec4 muzzle;
    GatlingShotRay ray;
    GatlingBarrelFrame barrel;
    GatlingVec4 beam_start;
    GatlingVec4 flash_pos;

    if (turret->state_time < 0xFFFF) {
        turret->state_time++;
    }
    team = gatling_team_from_light(vars);
    if (turret->state != 0) {
        if (team != vars->team) {
            guber = moby_get_guber(turret);
            vars->team = team;
            guber->team = team;
        }
        gatling_turret_check_target_alive(turret);
        if (turret->state != 0 && turret->state != 5) {
            if (vars->unk_23C > 0 || vars->unk_230 == 0 || vars->unk_2A0 != 0) {
                draw_callback2_add(gatling_turret_range_ring_draw, turret);
            }
        }
    }
    if (turret->state != 5) {
        moby_colour_pulse_update(turret, vars->pulse);
    }

    switch (turret->state) {
    case 0:
        if (mp_match_settings_l40->options.base_defenses == 0) {
            if (vars->unk_284 >= 0) {
                o = moby_array;
                o += vars->unk_284;
                o->collision = 0;
                o->mode_flags = (o->mode_flags | 0x41) & ~0x1000;
                moby_sounds_stop_mp(o, 1);
                tie_hide_nearest(o, vars->group);
            }
            if (vars->unk_288 >= 0) {
                o = moby_array;
                o += vars->unk_288;
                o->collision = 0;
                o->mode_flags = (o->mode_flags | 0x41) & ~0x1000;
                moby_sounds_stop_mp(o, 1);
                tie_hide_nearest(o, vars->group2);
            }
            if (vars->unk_28C >= 0) {
                o = moby_array;
                o += vars->unk_28C;
                o->collision = 0;
                o->mode_flags = (o->mode_flags | 0x41) & ~0x1000;
                moby_sounds_stop_mp(o, 1);
                tie_hide_nearest(o, vars->group3);
            }
            moby_remove(turret);
            return;
        } else {
            GatlingGuber *new_guber = moby_make_guber(turret, -1, 1);
            guber = moby_get_guber(turret);
            vars->team = team;
            new_guber->team = team;
            vars->unk_2A0 = 0;
            if (guber->vt->check(guber, 0)) {
                turret->pending_flags = (turret->pending_flags | 0x10) & ~0x8;
            } else if (guber->vt->check(guber, 1)) {
                turret->pending_flags = (turret->pending_flags | 0x8) & ~0x10;
            } else {
                turret->pending_flags &= ~0x18;
            }
            turret->mode_flags &= ~0x1000;
            autoaim_table_add(turret, -1);
            mat4_scale_uniform(&muzzle, 1.0f);
            {
                S220 *q = &vars->unk_220;
                q->a = 0xFFFFFFFF;
                q->c = 0;
                q->d = 0;
                q->b = -1;
            }
            vars->life_state = 3;
            vars->unk_234 = 0;
            turret->mode_flags |= 0x4000;
            fill_words(vars->unk_80, 0, 0x80);
            fill_words(vars->unk_100, 0, 0x80);
            fill_words(vars->layer, 0, 0x80);
            vars->unk_248 = vars->unk_248 * 0.0174532924f * 0.0200000014f;
            vars->unk_24C = vars->unk_24C * 0.0174532924f * 0.0200000014f;
            vars->angle3 = vars->angle3 * 0.0174532924f * 0.0200000014f;
            {
                f32 r = vars->unk_254 * 0.75f;
                vars->unk_258 = r * r;
            }
            vars->health = vars->max_health;
            vars->unk_F0 = 1.0f;
            vars->unk_170 = 1.0f;
            vars->slot = -1;
            vars->angle2 = 0.0f;
            vars->unk_1F0 = 1.0f;
            vars->unk_23C = 0x80;
            vars->slot2 = -1;
            if (vars->unk_284 >= 0) {
                struct Moby *t = moby_array;
                t += vars->unk_284;
                t->mode_flags |= 0x41;
            }
            if (vars->unk_288 >= 0) {
                struct Moby *t = moby_array;
                t += vars->unk_288;
                t->mode_flags |= 0x41;
            }
            if (vars->unk_28C >= 0) {
                struct Moby *t = moby_array;
                t += vars->unk_28C;
                t->mode_flags |= 0x41;
            }
            moby_anim_cut(turret, 1, 0);
            moby_set_state(turret, 1, -1);
        }
        break;
    case 1:
        if (moby_state_entered(turret)) {
            o = moby_array + vars->unk_238;
            if (gatling_link_is_base_light(o)) {
                turret_link_add_base_light(((s32 *)o->pvar)[7], turret->group);
            }
            turret->mode_flags &= ~0x1000;
        }
        if (vars->slot2 == -1 || (sound_slot = (struct SoundSlot *)(mp_sound_state + vars->slot2 * 128))->owner != turret || sound_slot->state == 0) {
            vars->slot2 = moby_play_sound_mp(2, 4, turret);
        }
        if (turret->anim_flags & 2) {
            moby_anim_cut(turret, 1, 0);
        }
        if (vars->slot != -1 && (sound_slot = (struct SoundSlot *)(mp_sound_state + vars->slot * 128))->owner == turret && sound_slot->state != 0) {
            sound_stop_mp(vars->slot);
        }
        vars->slot = -1;
        vars->team2 = vars->team;
        gatling_aim_step(turret);
        gatling_turret_take_hit(turret);
        break;
    case 2:
        if (moby_state_entered(turret)) {
            turret->anim_speed = 1.0f;
            if (turret->cur_seq != 2) {
                moby_anim_blend(turret, 2, 0, 10);
            }
            if (vars->slot == -1 || (sound_slot = (struct SoundSlot *)(mp_sound_state + vars->slot * 128))->owner != turret || sound_slot->state == 0) {
                vars->slot = moby_play_sound_mp(0, 4, turret);
            }
            turret->mode_flags |= 0x1000;
        }
        if (turret->anim_flags & 2) {
            moby_anim_cut(turret, 3, 0);
        }
        gatling_aim_step(turret);
        gatling_turret_take_hit(turret);
        vars->angle += vars->unk_248;
        if (vars->angle > vars->angle3) {
            vars->angle = vars->angle3;
        }
        if (vars->angle < 0.0f) {
            vars->angle = 0.0f;
        }
        if (vars->angle >= vars->angle3) {
            vars->angle = vars->angle3;
            moby_set_state(turret, 3, -1);
        }
        {
            f32 t = angle_add(vars->angle2, vars->angle);
            vars->angle2 = t;
            vars->unk_1E4 = t;
        }
        joint_layer_drive(turret, vars->layer, 2, 0.0432000011f, 0.432000041f);
        if (vars->slot2 != -1 && (sound_slot = (struct SoundSlot *)(mp_sound_state + vars->slot2 * 128))->owner == turret && sound_slot->state != 0) {
            sound_stop_mp(vars->slot2);
        }
        vars->slot2 = -1;
        break;
    case 4:
        if (moby_state_entered(turret)) {
            if (turret->cur_seq != 2) {
                moby_anim_blend(turret, 2, 0, 10);
            }
            turret->anim_speed = -1.0f;
            if (vars->slot2 == -1 || (sound_slot = (struct SoundSlot *)(mp_sound_state + vars->slot2 * 128))->owner != turret || sound_slot->state == 0) {
                vars->slot2 = moby_play_sound_mp(2, 4, turret);
            }
            turret->mode_flags &= ~0x1000;
        }
        if (turret->anim_flags & 2) {
            moby_anim_cut(turret, 1, 0);
        }
        gatling_aim_step(turret);
        gatling_turret_take_hit(turret);
        vars->angle -= vars->unk_248;
        if (vars->angle > vars->angle3) {
            vars->angle = vars->angle3;
        }
        if (vars->angle < 0.0f) {
            vars->angle = 0.0f;
        }
        if (vars->angle <= 0.0f) {
            vars->angle = 0.0f;
            moby_set_state(turret, 1, -1);
        }
        {
            f32 t = angle_add(vars->angle2, vars->angle);
            vars->angle2 = t;
            vars->unk_1E4 = t;
        }
        joint_layer_drive(turret, vars->layer, 2, 0.0432000011f, 0.432000041f);
        if (vars->slot != -1 && (sound_slot = (struct SoundSlot *)(mp_sound_state + vars->slot * 128))->owner == turret && sound_slot->state != 0) {
            sound_stop_mp(vars->slot);
        }
        vars->slot = -1;
        break;
    case 3:
        if (moby_state_entered(turret)) {
            turret->mode_flags |= 0x1000;
        }
        if (turret->anim_flags & 2) {
            moby_anim_cut(turret, 3, 0);
        }
        if (vars->slot2 != -1 && (sound_slot = (struct SoundSlot *)(mp_sound_state + vars->slot2 * 128))->owner == turret && sound_slot->state != 0) {
            sound_stop_mp(vars->slot2);
        }
        vars->slot2 = -1;
        gatling_aim_step(turret);
        gatling_turret_take_hit(turret);
        {
            f32 t = angle_add(vars->angle2, vars->angle);
            vars->angle2 = t;
            vars->unk_1E4 = t;
        }
        joint_layer_drive(turret, vars->layer, 2, 0.0432000011f, 0.432000041f);
        turret->state_time++;
        if (vars->unk_270 > 0) {
            draw_callback_add(gatling_turret_muzzle_step, turret);
        }
        moby_point_position(turret, 3, &muzzle);
        for (i = 0; i < gatling_tracers_per_frame; i++) {
            ray.start.q = 0;
            ray.start.f[0] = rand_range_mp(gatling_tracer_side_min, gatling_tracer_side_max);
            ray.start.f[1] = rand_range_mp(gatling_tracer_side_min, gatling_tracer_side_max);
            ray.start.f[2] = rand_range_mp(gatling_tracer_up_min, gatling_tracer_up_max);
            ray.dir = ray.start;
            vec_set_length(&ray.dir, &ray.dir, gatling_tracer_speed * 0.0200000014f);
            particle_spawn_smoke_puff_mp(&muzzle, &ray.dir,
                              (gatling_tracer_alpha << 24) | (gatling_tracer_blue << 16) | (gatling_tracer_green << 8) | gatling_tracer_red,
                              (gatling_tracer_blue << 16) | (gatling_tracer_green << 8) | gatling_tracer_red,
                              D_L40_00247794, D_L40_00247798, D_L40_0024779C, D_L40_002477A8);
        }
        if ((gatling_turret_shot_period * 5 + 2) / 6 < turret->state_time) {
            vars->unk_270 = 5;
            turret->state_time = 0;
            moby_joint_matrix(turret, 3, &barrel);
            ray.dir = barrel.dir;
            ray.start = barrel.pos;
            vec_set_length(&ray.dir, &ray.dir, gatling_bolt_speed * 0.0200000014f);
            beam_start = barrel.pos;
            flash_pos = barrel.pos;
            vec_add_ab(&ray.end, &beam_start, &ray.dir);
            laser_bolt_spawn(&beam_start, &ray, turret, 4, vars->colors, -1, 0xFFFFFFFF, D_L40_002477C0,
                              vars->unk_25C + siege_match_state.unk_1F8[vars->team] * 2.5f);
            particle_spawn_sparkle(&flash_pos, 7, gatling_muzzle_flash_scale * 7.0f, 0.1f, 0xBF204080, 2, 1, ranger_debris_pieces, 0.0f, 1);
            particle_spawn_sparkle(&flash_pos, 7, gatling_muzzle_flash_scale * 5.0f, 0.1f, 0xBF2040A0, 2, -1, ranger_debris_pieces, 0.0f, 1);
            particle_spawn_sparkle(&flash_pos, 7, gatling_muzzle_flash_scale * 3.5f, 0.1f, 0xC0FFFFFF, 2, 1, ranger_debris_pieces, 0.0f, 1);
            particle_spawn_sparkle(&flash_pos, 7, gatling_muzzle_flash_scale * 2.5f, 0.1f, 0xB0FFFFFF, 2, -1, ranger_debris_pieces, 0.0f, 1);
            particle_spawn_burst(&flash_pos, 6, 1.08000004f, 0.840000033f, 0x46787878, 2, 2, ranger_debris_pieces, 0, 2, 6, 1);
            particle_spawn_burst(&flash_pos, 8, 2.0400002f, 0.840000033f, 0x46787878, 2, -1, ranger_debris_pieces, 1, 2, 6, 1);
            particle_spawn_burst(&flash_pos, 8, 2.4000001f, 1.80000007f, 0x2D787878, 2, 1, ranger_debris_pieces, 1, 2, 6, 1);
        }
        if ((frame_counter & 0xF) == (((s32)turret >> 8) & 0xF)) {
            f32 r = gatling_turret_hit_range * gatling_turret_hit_range;
            if (vec_distance_squared(&muzzle, vars->unk_230 + 0x10) < r) {
                ball_damage_pushed(turret, vars->unk_230 + 0x10, 0x10001, 1, 1, 0, 0.5f,
                                  vars->unk_25C + siege_match_state.unk_1F8[vars->team] * 2.5f, 1.0f);
            }
        }
        break;
    case 5:
        if (vars->slot != -1 && (sound_slot = (struct SoundSlot *)(mp_sound_state + vars->slot * 128))->owner == turret && sound_slot->state != 0) {
            sound_stop_mp(vars->slot);
        }
        vars->slot = -1;
        if (vars->slot2 != -1 && (sound_slot = (struct SoundSlot *)(mp_sound_state + vars->slot2 * 128))->owner == turret && sound_slot->state != 0) {
            sound_stop_mp(vars->slot2);
        }
        vars->slot2 = -1;
        if (moby_state_entered(turret)) {
            turret->collision = 0;
            turret->mode_flags = (turret->mode_flags | 0x41) & ~0x1000;
            moby_sounds_stop_mp(turret, 1);
        }
        break;
    }

    if (vars->unk_238 >= 0) {
        if (gatling_link_is_base_light(moby_array + vars->unk_238)) {
            s32 *light_pvar = (moby_array + vars->unk_238)->pvar;
            int *q = team_code_table[0] + light_pvar[7];
            s32 c = q[0x22];
            if (c >= 0) {
                s32 o = c * 3;
                turret->glow_color = 0x80000000 | (team_colour_blue_table.unk_00[o] << 16) | (team_colour_green_table.unk_00[o] << 8) | team_colour_red_table.unk_00[o];
            } else {
                turret->glow_color = 0x80FFFFFF;
            }
        }
    }
}
/* localdecomp:end func_L40_00425BF0 */
