#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_00425BF0 */
#include "vu0.h"

typedef union {
    vu0_q q;
    f32 f[4];
} GatlingVec4;

typedef struct {
    GatlingVec4 dir;
    GatlingVec4 start;
    GatlingVec4 end;
} GatlingShotRay;

typedef struct {
    GatlingVec4 a;
    GatlingVec4 dir;
    GatlingVec4 c;
    GatlingVec4 pos;
} GatlingBarrelFrame;

typedef struct GatlingGuber GatlingGuber;
typedef struct {
    u8 pad0[0x1C];
    s32 (*check)(GatlingGuber *, s32);
} GatlingGuberVtable;
struct GatlingGuber {
    u8 pad0[0x14];
    GatlingGuberVtable *vt;
    u8 pad18[0x28 - 0x18];
    s32 f28;
};

typedef struct {
    u32 a;
    s32 b;
    s32 c;
    s32 d;
} S220_00425BF0;

typedef struct {
    u8 pad0[0x30];
    f32 f30;
    s16 f34;
    u8 pad36[2];
    u8 f38;
    u8 pad39[0x3E - 0x39];
    u8 f3E;
    u8 pad3F[0x70 - 0x3F];
    u8 f70[0x10];
    u8 f80[0x70];
    f32 fF0;
    u8 padF4[0x100 - 0xF4];
    u8 f100[0x70];
    f32 f170;
    u8 pad174[0x180 - 0x174];
    u8 f180[0x64];
    f32 f1E4;
    u8 pad1E8[0x1F0 - 0x1E8];
    f32 f1F0;
    u8 pad1F4[0x220 - 0x1F4];
    S220_00425BF0 f220;
    u8 *f230;
    s32 f234;
    s32 f238;
    s32 f23C;
    f32 f240;
    f32 f244;
    f32 f248;
    f32 f24C;
    f32 f250;
    f32 f254;
    f32 f258;
    f32 f25C;
    u8 f260[0x10];
    s32 f270;
    u8 pad274[0x27C - 0x274];
    s32 f27C;
    s32 f280;
    s32 f284;
    s32 f288;
    s32 f28C;
    s32 f290;
    s32 f294;
    s32 f298;
    s32 f29C;
    s32 f2A0;
} GatlingTurretVars;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 f21;
    u8 pad22[0x34 - 0x22];
    u16 f34;
    u8 pad36[0x43 - 0x36];
    u8 f43;
    u8 pad44[0x48 - 0x44];
    f32 f48;
    u8 pad4C[0x60 - 0x4C];
    u8 f60;
    u8 pad61[0x68 - 0x61];
    GatlingTurretVars *vars;
    u8 pad6C[0x78 - 0x6C];
    u32 f78;
    u8 pad7C[0x96 - 0x7C];
    u16 f96;
    s32 f98;
    u8 pad9C[0xBE - 0x9C];
    u8 fBE;
} GatlingTurretMoby;

typedef struct {
    u8 pad0[0x34];
    u16 f34;
    u8 pad36[0x68 - 0x36];
    s32 *f68;
    u8 pad6C[0x98 - 0x6C];
    s32 f98;
    u8 pad9C[0x100 - 0x9C];
} GatlingLinkedMoby;

typedef struct {
    u8 pad[0x1F8];
    f32 f1F8[1];
} GatlingSiegeState;

typedef struct {
    u8 pad0[0xD0];
    u8 active;
    u8 padD1[0xDC - 0xD1];
    void *owner;
} GatlingSoundSlot;

extern s32 gatling_team_from_light(GatlingTurretVars *);
extern GatlingGuber *moby_get_guber(GatlingTurretMoby *);
extern void gatling_turret_check_target_alive(GatlingTurretMoby *);
extern void draw_callback2_add(void *, void *);
extern void moby_colour_pulse_update(void *, void *);
extern void moby_sounds_stop_mp(void *, s32);
extern void tie_hide_nearest(void *, s32);
extern void moby_remove(void *);
extern GatlingGuber *moby_make_guber(void *, s32, s32);
extern void func_L39_0061C1E0(void *, s32);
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
extern void *func_L39_005C5FC8(void *, void *, s32, s32, s32, s32, s32, s32);
extern void moby_joint_matrix(void *, s32, void *);
extern void laser_bolt_spawn(void *, void *, void *, s32, void *, s32, u32, f32, f32);
extern void particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern void particle_spawn_burst(void *, s32, f32, f32, s32, s32, s32, void *, s32, s32, s32, s32);
extern f32 vec_distance_squared(void *, void *);
extern void ball_damage_pushed(void *, void *, s32, s32, s32, s32, f32, f32, f32);
extern void gatling_turret_range_ring_draw();
extern void gatling_turret_muzzle_step();

extern s8 *mp_match_settings_l40;
__asm__(".extern D_L40_00241640, 16");
extern s32 frame_counter;
__asm__(".extern D_L40_0024112C, 16");
extern GatlingLinkedMoby *moby_array;
extern char mp_sound_state[];
extern GatlingSiegeState siege_match_state;
extern int *team_code_table[];
extern u8 ranger_debris_pieces[8];
typedef struct { u8 v[1]; } GatlingColourChannel;
extern GatlingColourChannel team_colour_red_table;
extern GatlingColourChannel team_colour_green_table;
extern GatlingColourChannel team_colour_blue_table;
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

/* gatling_turret_update: the gatling turret's moby update (class 0x1AD6). Takes its team from the linked Base Light, adds the frame counter, queues its draw callback, applies the hit table, then by state: 0 sets up (removed when the match setting +0x194 is off),
 * 1 idle, 2 rising to aim, 4 sinking back, 3 firing (spawns tracer particles and, every few frames, a beam shot with damage to the target in range), 5 destroyed. The aim angles are driven by gatling_aim_step.
 * @param turret the turret moby */
void gatling_turret_update(GatlingTurretMoby *turret) {
    GatlingTurretVars *vars = turret->vars;
    s32 team;
    GatlingLinkedMoby *o;
    GatlingGuber *guber;
    GatlingSoundSlot *sound_slot;
    s32 i;
    GatlingVec4 muzzle;
    GatlingShotRay ray;
    GatlingBarrelFrame barrel;
    GatlingVec4 beam_start;
    GatlingVec4 flash_pos;

    if (turret->f96 < 0xFFFF) {
        turret->f96++;
    }
    team = gatling_team_from_light(vars);
    if (turret->state != 0) {
        if (team != vars->f27C) {
            guber = moby_get_guber(turret);
            vars->f27C = team;
            guber->f28 = team;
        }
        gatling_turret_check_target_alive(turret);
        if (turret->state != 0 && turret->state != 5) {
            if (vars->f23C > 0 || vars->f230 == 0 || vars->f2A0 != 0) {
                draw_callback2_add(gatling_turret_range_ring_draw, turret);
            }
        }
    }
    if (turret->state != 5) {
        moby_colour_pulse_update(turret, vars->f70);
    }

    switch (turret->state) {
    case 0:
        if (mp_match_settings_l40[0x194] == 0) {
            if (vars->f284 >= 0) {
                o = moby_array;
                o += vars->f284;
                o->f98 = 0;
                o->f34 = (o->f34 | 0x41) & ~0x1000;
                moby_sounds_stop_mp(o, 1);
                tie_hide_nearest(o, vars->f290);
            }
            if (vars->f288 >= 0) {
                o = moby_array;
                o += vars->f288;
                o->f98 = 0;
                o->f34 = (o->f34 | 0x41) & ~0x1000;
                moby_sounds_stop_mp(o, 1);
                tie_hide_nearest(o, vars->f294);
            }
            if (vars->f28C >= 0) {
                o = moby_array;
                o += vars->f28C;
                o->f98 = 0;
                o->f34 = (o->f34 | 0x41) & ~0x1000;
                moby_sounds_stop_mp(o, 1);
                tie_hide_nearest(o, vars->f298);
            }
            moby_remove(turret);
            return;
        } else {
            GatlingGuber *new_guber = moby_make_guber(turret, -1, 1);
            guber = moby_get_guber(turret);
            vars->f27C = team;
            new_guber->f28 = team;
            vars->f2A0 = 0;
            if (guber->vt->check(guber, 0)) {
                turret->fBE = (turret->fBE | 0x10) & ~0x8;
            } else if (guber->vt->check(guber, 1)) {
                turret->fBE = (turret->fBE | 0x8) & ~0x10;
            } else {
                turret->fBE &= ~0x18;
            }
            turret->f34 &= ~0x1000;
            func_L39_0061C1E0(turret, -1);
            mat4_scale_uniform(&muzzle, 1.0f);
            {
                S220_00425BF0 *q = &vars->f220;
                q->a = 0xFFFFFFFF;
                q->c = 0;
                q->d = 0;
                q->b = -1;
            }
            vars->f3E = 3;
            vars->f234 = 0;
            turret->f34 |= 0x4000;
            fill_words(vars->f80, 0, 0x80);
            fill_words(vars->f100, 0, 0x80);
            fill_words(vars->f180, 0, 0x80);
            vars->f248 = vars->f248 * 0.0174532924f * 0.0200000014f;
            vars->f24C = vars->f24C * 0.0174532924f * 0.0200000014f;
            vars->f244 = vars->f244 * 0.0174532924f * 0.0200000014f;
            {
                f32 r = vars->f254 * 0.75f;
                vars->f258 = r * r;
            }
            vars->f30 = vars->f34;
            vars->fF0 = 1.0f;
            vars->f170 = 1.0f;
            vars->f280 = -1;
            vars->f250 = 0.0f;
            vars->f1F0 = 1.0f;
            vars->f23C = 0x80;
            vars->f29C = -1;
            if (vars->f284 >= 0) {
                GatlingLinkedMoby *t = moby_array;
                t += vars->f284;
                t->f34 |= 0x41;
            }
            if (vars->f288 >= 0) {
                GatlingLinkedMoby *t = moby_array;
                t += vars->f288;
                t->f34 |= 0x41;
            }
            if (vars->f28C >= 0) {
                GatlingLinkedMoby *t = moby_array;
                t += vars->f28C;
                t->f34 |= 0x41;
            }
            moby_anim_cut(turret, 1, 0);
            moby_set_state(turret, 1, -1);
        }
        break;
    case 1:
        if (moby_state_entered(turret)) {
            o = moby_array + vars->f238;
            if (gatling_link_is_base_light(o)) {
                turret_link_add_base_light(o->f68[7], turret->f21);
            }
            turret->f34 &= ~0x1000;
        }
        if (vars->f29C == -1 || (sound_slot = (GatlingSoundSlot *)(mp_sound_state + vars->f29C * 128))->owner != turret || sound_slot->active == 0) {
            vars->f29C = moby_play_sound_mp(2, 4, turret);
        }
        if (turret->f60 & 2) {
            moby_anim_cut(turret, 1, 0);
        }
        if (vars->f280 != -1 && (sound_slot = (GatlingSoundSlot *)(mp_sound_state + vars->f280 * 128))->owner == turret && sound_slot->active != 0) {
            sound_stop_mp(vars->f280);
        }
        vars->f280 = -1;
        vars->f38 = vars->f27C;
        gatling_aim_step(turret);
        gatling_turret_take_hit(turret);
        break;
    case 2:
        if (moby_state_entered(turret)) {
            turret->f48 = 1.0f;
            if (turret->f43 != 2) {
                moby_anim_blend(turret, 2, 0, 10);
            }
            if (vars->f280 == -1 || (sound_slot = (GatlingSoundSlot *)(mp_sound_state + vars->f280 * 128))->owner != turret || sound_slot->active == 0) {
                vars->f280 = moby_play_sound_mp(0, 4, turret);
            }
            turret->f34 |= 0x1000;
        }
        if (turret->f60 & 2) {
            moby_anim_cut(turret, 3, 0);
        }
        gatling_aim_step(turret);
        gatling_turret_take_hit(turret);
        vars->f240 += vars->f248;
        if (vars->f240 > vars->f244) {
            vars->f240 = vars->f244;
        }
        if (vars->f240 < 0.0f) {
            vars->f240 = 0.0f;
        }
        if (vars->f240 >= vars->f244) {
            vars->f240 = vars->f244;
            moby_set_state(turret, 3, -1);
        }
        {
            f32 t = angle_add(vars->f250, vars->f240);
            vars->f250 = t;
            vars->f1E4 = t;
        }
        joint_layer_drive(turret, vars->f180, 2, 0.0432000011f, 0.432000041f);
        if (vars->f29C != -1 && (sound_slot = (GatlingSoundSlot *)(mp_sound_state + vars->f29C * 128))->owner == turret && sound_slot->active != 0) {
            sound_stop_mp(vars->f29C);
        }
        vars->f29C = -1;
        break;
    case 4:
        if (moby_state_entered(turret)) {
            if (turret->f43 != 2) {
                moby_anim_blend(turret, 2, 0, 10);
            }
            turret->f48 = -1.0f;
            if (vars->f29C == -1 || (sound_slot = (GatlingSoundSlot *)(mp_sound_state + vars->f29C * 128))->owner != turret || sound_slot->active == 0) {
                vars->f29C = moby_play_sound_mp(2, 4, turret);
            }
            turret->f34 &= ~0x1000;
        }
        if (turret->f60 & 2) {
            moby_anim_cut(turret, 1, 0);
        }
        gatling_aim_step(turret);
        gatling_turret_take_hit(turret);
        vars->f240 -= vars->f248;
        if (vars->f240 > vars->f244) {
            vars->f240 = vars->f244;
        }
        if (vars->f240 < 0.0f) {
            vars->f240 = 0.0f;
        }
        if (vars->f240 <= 0.0f) {
            vars->f240 = 0.0f;
            moby_set_state(turret, 1, -1);
        }
        {
            f32 t = angle_add(vars->f250, vars->f240);
            vars->f250 = t;
            vars->f1E4 = t;
        }
        joint_layer_drive(turret, vars->f180, 2, 0.0432000011f, 0.432000041f);
        if (vars->f280 != -1 && (sound_slot = (GatlingSoundSlot *)(mp_sound_state + vars->f280 * 128))->owner == turret && sound_slot->active != 0) {
            sound_stop_mp(vars->f280);
        }
        vars->f280 = -1;
        break;
    case 3:
        if (moby_state_entered(turret)) {
            turret->f34 |= 0x1000;
        }
        if (turret->f60 & 2) {
            moby_anim_cut(turret, 3, 0);
        }
        if (vars->f29C != -1 && (sound_slot = (GatlingSoundSlot *)(mp_sound_state + vars->f29C * 128))->owner == turret && sound_slot->active != 0) {
            sound_stop_mp(vars->f29C);
        }
        vars->f29C = -1;
        gatling_aim_step(turret);
        gatling_turret_take_hit(turret);
        {
            f32 t = angle_add(vars->f250, vars->f240);
            vars->f250 = t;
            vars->f1E4 = t;
        }
        joint_layer_drive(turret, vars->f180, 2, 0.0432000011f, 0.432000041f);
        turret->f96++;
        if (vars->f270 > 0) {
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
            func_L39_005C5FC8(&muzzle, &ray.dir,
                              (gatling_tracer_alpha << 24) | (gatling_tracer_blue << 16) | (gatling_tracer_green << 8) | gatling_tracer_red,
                              (gatling_tracer_blue << 16) | (gatling_tracer_green << 8) | gatling_tracer_red,
                              D_L40_00247794, D_L40_00247798, D_L40_0024779C, D_L40_002477A8);
        }
        if ((gatling_turret_shot_period * 5 + 2) / 6 < turret->f96) {
            vars->f270 = 5;
            turret->f96 = 0;
            moby_joint_matrix(turret, 3, &barrel);
            ray.dir = barrel.dir;
            ray.start = barrel.pos;
            vec_set_length(&ray.dir, &ray.dir, gatling_bolt_speed * 0.0200000014f);
            beam_start = barrel.pos;
            flash_pos = barrel.pos;
            vec_add_ab(&ray.end, &beam_start, &ray.dir);
            laser_bolt_spawn(&beam_start, &ray, turret, 4, vars->f260, -1, 0xFFFFFFFF, D_L40_002477C0,
                              vars->f25C + siege_match_state.f1F8[vars->f27C] * 2.5f);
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
            if (vec_distance_squared(&muzzle, vars->f230 + 0x10) < r) {
                ball_damage_pushed(turret, vars->f230 + 0x10, 0x10001, 1, 1, 0, 0.5f,
                                  vars->f25C + siege_match_state.f1F8[vars->f27C] * 2.5f, 1.0f);
            }
        }
        break;
    case 5:
        if (vars->f280 != -1 && (sound_slot = (GatlingSoundSlot *)(mp_sound_state + vars->f280 * 128))->owner == turret && sound_slot->active != 0) {
            sound_stop_mp(vars->f280);
        }
        vars->f280 = -1;
        if (vars->f29C != -1 && (sound_slot = (GatlingSoundSlot *)(mp_sound_state + vars->f29C * 128))->owner == turret && sound_slot->active != 0) {
            sound_stop_mp(vars->f29C);
        }
        vars->f29C = -1;
        if (moby_state_entered(turret)) {
            turret->f98 = 0;
            turret->f34 = (turret->f34 | 0x41) & ~0x1000;
            moby_sounds_stop_mp(turret, 1);
        }
        break;
    }

    if (vars->f238 >= 0) {
        if (gatling_link_is_base_light(moby_array + vars->f238)) {
            s32 *light_pvar = (moby_array + vars->f238)->f68;
            int *q = team_code_table[0] + light_pvar[7];
            s32 c = q[0x22];
            if (c >= 0) {
                s32 o = c * 3;
                turret->f78 = 0x80000000 | (team_colour_blue_table.v[o] << 16) | (team_colour_green_table.v[o] << 8) | team_colour_red_table.v[o];
            } else {
                turret->f78 = 0x80FFFFFF;
            }
        }
    }
}
/* localdecomp:end func_L40_00425BF0 */
