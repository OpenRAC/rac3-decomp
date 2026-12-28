#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "structs/sound.h"
#include "structs/globals_gameplay.h"
#include "structs/moby.h"
#include "structs/hero_types.h"
#include "structs/weapons_types.h"
#include "structs/mp_match.h"
#include "structs/globals_weapons.h"

/* NTSC-U version of `gatling_turret_update`: with 60 Hz timing. */
/* localdecomp:start func_L40_004252F8 */
#include "vu0.h"


typedef struct O_004252F8 O_004252F8;
typedef struct {
    u8 pad0[0x1C];
    s32 (*check)(O_004252F8 *, s32);
} VT_004252F8;
struct O_004252F8 {
    u8 pad0[0x14];
    VT_004252F8 *vt;
    u8 pad18[0x28 - 0x18];
    s32 team;
};


typedef struct {
    u8 pad0[0x30];
    f32 health;
    s16 max_health;
    u8 pad36[2];
    u8 unk_38;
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
} V_004252F8;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 group;
    u8 pad22[0x34 - 0x22];
    u16 mode_flags;
    u8 pad36[0x43 - 0x36];
    u8 cur_seq;
    u8 pad44[0x48 - 0x44];
    f32 anim_speed;
    u8 pad4C[0x60 - 0x4C];
    u8 anim_flags;
    u8 pad61[0x68 - 0x61];
    V_004252F8 *vars;
    u8 pad6C[0x78 - 0x6C];
    u32 glow_color;
    u8 pad7C[0x96 - 0x7C];
    u16 counter;
    s32 collision;
    u8 pad9C[0xBE - 0x9C];
    u8 pending_flags;
} M_004252F8;


extern s32 gatling_team_from_light(V_004252F8 *);
extern O_004252F8 *moby_get_guber(M_004252F8 *);
extern void gatling_turret_check_target_alive(M_004252F8 *);
extern void draw_callback2_add(void *, void *);
extern void moby_colour_pulse_update_us(void *, void *);
extern void moby_sounds_stop_mp(void *, s32);
extern void tie_hide_nearest(void *, s32);
extern void moby_remove_us(void *);
extern O_004252F8 *moby_make_guber(void *, s32, s32);
extern void autoaim_table_add(void *, s32);
extern void mat4_scale_uniform_us(void *, f32);
extern void fill_words_us(void *, s32, s32);
extern void moby_anim_cut_us(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 gatling_link_is_base_light(void *);
extern void turret_link_add_base_light(s32, s32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern void sound_stop_mp(s32);
extern void gatling_aim_step_us(void *);
extern void gatling_turret_take_hit(void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern f32 angle_add_us(f32, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern void draw_callback_add(void *, void *);
extern void moby_point_position_us(void *, s32, void *);
extern f32 rand_range_mp_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void *particle_spawn_drifting_smoke_us(void *, void *, s32, s32, s32, s32, s32, s32);
extern void moby_joint_matrix_us(void *, s32, void *);
extern void laser_bolt_spawn_us(void *, void *, void *, s32, void *, s32, u32, f32, f32);
extern void particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern void particle_spawn_burst(void *, s32, f32, f32, s32, s32, s32, void *, s32, s32, s32, s32);
extern f32 vec_distance_squared(void *, void *);
extern void ball_damage_pushed(void *, void *, s32, s32, s32, s32, f32, f32, f32);
extern void gatling_turret_range_ring_draw();
extern void gatling_turret_muzzle_step();

extern struct MpMatchSettings *D_L40_002417C0;
__asm__(".extern D_L40_002417C0, 16");
extern s32 frame_counter_l40_us;
__asm__(".extern D_L40_002412AC, 16");
extern struct Moby *moby_array_base_us;
extern char D_L40_001FE1A0[];
extern struct SiegeMatchState siege_match_state_us;
extern int *team_code_table_us[];
extern u8 ranger_debris_pieces_us[8];
extern struct TeamColourRedTable team_colour_red_table_us;
extern struct TeamColourRedTable D_L40_00246449;
extern struct TeamColourRedTable D_L40_0024644A;
__asm__(".extern D_L40_00246449, 16");
__asm__(".extern D_L40_0024644A, 16");
extern s32 D_L40_002478D0;
extern s32 D_L40_00247904;
extern s32 D_L40_00247908;
extern s32 D_L40_0024790C;
extern s32 D_L40_00247910;
extern s32 D_L40_00247914;
extern s32 D_L40_00247918;
extern s32 D_L40_0024791C;
extern f32 shock_bolt_lifetime;
extern s32 shock_bolt_bend_depth;
extern s32 D_L40_00247928;
extern f32 D_L40_0024792C;
extern f32 shock_bolt_muzzle_offset;
extern f32 D_L40_00247934;
extern f32 D_L40_00247938;
extern f32 D_L40_0024793C;
/* These three fields have different PAL and NTSC-U linker bindings. */
extern f32 D_L40_00247940_004252F8;
extern f32 D_L40_00247944_004252F8;
extern f32 D_L40_00247948_004252F8;

__asm__(".extern D_L40_002478D0, 4");
__asm__(".extern D_L40_00247904, 4");
__asm__(".extern D_L40_00247908, 4");
__asm__(".extern D_L40_0024790C, 4");
__asm__(".extern D_L40_00247910, 4");
__asm__(".extern D_L40_00247914, 4");
__asm__(".extern D_L40_00247918, 4");
__asm__(".extern D_L40_0024791C, 4");
__asm__(".extern D_L40_00247920, 4");
__asm__(".extern D_L40_00247924, 4");
__asm__(".extern D_L40_00247928, 4");
__asm__(".extern D_L40_0024792C, 4");
__asm__(".extern D_L40_00247930, 4");
__asm__(".extern D_L40_00247934, 4");
__asm__(".extern D_L40_00247938, 4");
__asm__(".extern D_L40_0024793C, 4");
__asm__(".extern D_L40_00247940_004252F8, 4");
__asm__(".extern D_L40_00247944_004252F8, 4");
__asm__(".extern D_L40_00247948_004252F8, 4");

/* The gatling turret's moby update (class 0x1AD6). Takes its team from the linked Base Light,
   adds the frame counter, queues its draw callback, applies the hit table, then by state: 0 sets
   up (removed when the match setting +0x194 is off), 1 idle, 2 rising to aim, 4 sinking back, 3
   firing (spawns tracer particles and, every few frames, a beam shot with damage to the target in
   range), 5 destroyed. The aim angles are driven by gatling_aim_step. @param turret the turret
   moby */
void gatling_turret_update_us(struct Moby *m) {
    V_004252F8 *v = m->pvar;
    s32 s;
    struct Moby *o;
    O_004252F8 *p;
    struct SoundSlot *e;
    s32 i;
    GatlingVec4 pos;
    GatlingShotRay ray;
    GatlingBarrelFrame info;
    GatlingVec4 tmp;
    GatlingVec4 at;

    if (m->state_time < 0xFFFF) {
        m->state_time++;
    }
    s = gatling_team_from_light(v);
    if (m->state != 0) {
        if (s != v->team) {
            p = moby_get_guber(m);
            v->team = s;
            p->team = s;
        }
        gatling_turret_check_target_alive(m);
        if (m->state != 0 && m->state != 5) {
            if (v->unk_23C > 0 || v->unk_230 == 0 || v->unk_2A0 != 0) {
                draw_callback2_add(gatling_turret_range_ring_draw, m);
            }
        }
    }
    if (m->state != 5) {
        moby_colour_pulse_update_us(m, v->pulse);
    }

    switch (m->state) {
    case 0:
        if (D_L40_002417C0->options.base_defenses == 0) {
            if (v->unk_284 >= 0) {
                o = moby_array_base_us;
                o += v->unk_284;
                o->collision = 0;
                o->mode_flags = (o->mode_flags | 0x41) & ~0x1000;
                moby_sounds_stop_mp(o, 1);
                tie_hide_nearest(o, v->group);
            }
            if (v->unk_288 >= 0) {
                o = moby_array_base_us;
                o += v->unk_288;
                o->collision = 0;
                o->mode_flags = (o->mode_flags | 0x41) & ~0x1000;
                moby_sounds_stop_mp(o, 1);
                tie_hide_nearest(o, v->group2);
            }
            if (v->unk_28C >= 0) {
                o = moby_array_base_us;
                o += v->unk_28C;
                o->collision = 0;
                o->mode_flags = (o->mode_flags | 0x41) & ~0x1000;
                moby_sounds_stop_mp(o, 1);
                tie_hide_nearest(o, v->group3);
            }
            moby_remove_us(m);
            return;
        } else {
            O_004252F8 *a = moby_make_guber(m, -1, 1);
            p = moby_get_guber(m);
            v->team = s;
            a->team = s;
            v->unk_2A0 = 0;
            if (p->vt->check(p, 0)) {
                m->pending_flags = (m->pending_flags | 0x10) & ~0x8;
            } else if (p->vt->check(p, 1)) {
                m->pending_flags = (m->pending_flags | 0x8) & ~0x10;
            } else {
                m->pending_flags &= ~0x18;
            }
            m->mode_flags &= ~0x1000;
            autoaim_table_add(m, -1);
            mat4_scale_uniform_us(&pos, 1.0f);
            {
                S220 *q = &v->unk_220;
                q->a = 0xFFFFFFFF;
                q->c = 0;
                q->d = 0;
                q->b = -1;
            }
            v->life_state = 3;
            v->unk_234 = 0;
            m->mode_flags |= 0x4000;
            fill_words_us(v->unk_80, 0, 0x80);
            fill_words_us(v->unk_100, 0, 0x80);
            fill_words_us(v->layer, 0, 0x80);
            v->unk_248 = v->unk_248 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
            v->unk_24C = v->unk_24C * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
            v->angle3 = v->angle3 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
            {
                f32 r = v->unk_254 * 0.75f;
                v->unk_258 = r * r;
            }
            v->health = v->max_health;
            v->unk_F0 = 1.0f;
            v->unk_170 = 1.0f;
            v->slot = -1;
            v->angle2 = 0.0f;
            v->unk_1F0 = 1.0f;
            v->unk_23C = 0x80;
            v->slot2 = -1;
            if (v->unk_284 >= 0) {
                struct Moby *t = moby_array_base_us;
                t += v->unk_284;
                t->mode_flags |= 0x41;
            }
            if (v->unk_288 >= 0) {
                struct Moby *t = moby_array_base_us;
                t += v->unk_288;
                t->mode_flags |= 0x41;
            }
            if (v->unk_28C >= 0) {
                struct Moby *t = moby_array_base_us;
                t += v->unk_28C;
                t->mode_flags |= 0x41;
            }
            moby_anim_cut_us(m, 1, 0);
            moby_set_state(m, 1, -1);
        }
        break;
    case 1:
        if (moby_state_entered(m)) {
            o = moby_array_base_us + v->unk_238;
            if (gatling_link_is_base_light(o)) {
                turret_link_add_base_light(((s32 *)o->pvar)[7], m->group);
            }
            m->mode_flags &= ~0x1000;
        }
        if (v->slot2 == -1 || (e = (struct SoundSlot *)(D_L40_001FE1A0 + v->slot2 * 128))->owner != m || e->state == 0) {
            v->slot2 = moby_play_sound_mp(2, 4, m);
        }
        if (m->anim_flags & 2) {
            moby_anim_cut_us(m, 1, 0);
        }
        if (v->slot != -1 && (e = (struct SoundSlot *)(D_L40_001FE1A0 + v->slot * 128))->owner == m && e->state != 0) {
            sound_stop_mp(v->slot);
        }
        v->slot = -1;
        v->unk_38 = v->team;
        gatling_aim_step_us(m);
        gatling_turret_take_hit(m);
        break;
    case 2:
        if (moby_state_entered(m)) {
            m->anim_speed = 1.0f;
            if (m->cur_seq != 2) {
                moby_anim_blend_us(m, 2, 0, 10);
            }
            if (v->slot == -1 || (e = (struct SoundSlot *)(D_L40_001FE1A0 + v->slot * 128))->owner != m || e->state == 0) {
                v->slot = moby_play_sound_mp(0, 4, m);
            }
            m->mode_flags |= 0x1000;
        }
        if (m->anim_flags & 2) {
            moby_anim_cut_us(m, 3, 0);
        }
        gatling_aim_step_us(m);
        gatling_turret_take_hit(m);
        v->angle += v->unk_248;
        if (v->angle > v->angle3) {
            v->angle = v->angle3;
        }
        if (v->angle < 0.0f) {
            v->angle = 0.0f;
        }
        if (v->angle >= v->angle3) {
            v->angle = v->angle3;
            moby_set_state(m, 3, -1);
        }
        {
            f32 t = angle_add_us(v->angle2, v->angle);
            v->angle2 = t;
            v->unk_1E4 = t;
        }
        joint_layer_drive(m, v->layer, 2, 0.03f, 0.3f);
        if (v->slot2 != -1 && (e = (struct SoundSlot *)(D_L40_001FE1A0 + v->slot2 * 128))->owner == m && e->state != 0) {
            sound_stop_mp(v->slot2);
        }
        v->slot2 = -1;
        break;
    case 4:
        if (moby_state_entered(m)) {
            if (m->cur_seq != 2) {
                moby_anim_blend_us(m, 2, 0, 10);
            }
            m->anim_speed = -1.0f;
            if (v->slot2 == -1 || (e = (struct SoundSlot *)(D_L40_001FE1A0 + v->slot2 * 128))->owner != m || e->state == 0) {
                v->slot2 = moby_play_sound_mp(2, 4, m);
            }
            m->mode_flags &= ~0x1000;
        }
        if (m->anim_flags & 2) {
            moby_anim_cut_us(m, 1, 0);
        }
        gatling_aim_step_us(m);
        gatling_turret_take_hit(m);
        v->angle -= v->unk_248;
        if (v->angle > v->angle3) {
            v->angle = v->angle3;
        }
        if (v->angle < 0.0f) {
            v->angle = 0.0f;
        }
        if (v->angle <= 0.0f) {
            v->angle = 0.0f;
            moby_set_state(m, 1, -1);
        }
        {
            f32 t = angle_add_us(v->angle2, v->angle);
            v->angle2 = t;
            v->unk_1E4 = t;
        }
        joint_layer_drive(m, v->layer, 2, 0.03f, 0.3f);
        if (v->slot != -1 && (e = (struct SoundSlot *)(D_L40_001FE1A0 + v->slot * 128))->owner == m && e->state != 0) {
            sound_stop_mp(v->slot);
        }
        v->slot = -1;
        break;
    case 3:
        if (moby_state_entered(m)) {
            m->mode_flags |= 0x1000;
        }
        if (m->anim_flags & 2) {
            moby_anim_cut_us(m, 3, 0);
        }
        if (v->slot2 != -1 && (e = (struct SoundSlot *)(D_L40_001FE1A0 + v->slot2 * 128))->owner == m && e->state != 0) {
            sound_stop_mp(v->slot2);
        }
        v->slot2 = -1;
        gatling_aim_step_us(m);
        gatling_turret_take_hit(m);
        {
            f32 t = angle_add_us(v->angle2, v->angle);
            v->angle2 = t;
            v->unk_1E4 = t;
        }
        joint_layer_drive(m, v->layer, 2, 0.03f, 0.3f);
        m->state_time++;
        if (v->unk_270 > 0) {
            draw_callback_add(gatling_turret_muzzle_step, m);
        }
        moby_point_position_us(m, 3, &pos);
        for (i = 0; i < shock_bolt_bend_depth; i++) {
            ray.start.q = 0;
            ray.start.f[0] = rand_range_mp_us(D_L40_0024792C, shock_bolt_muzzle_offset);
            ray.start.f[1] = rand_range_mp_us(D_L40_0024792C, shock_bolt_muzzle_offset);
            ray.start.f[2] = rand_range_mp_us(D_L40_00247934, D_L40_00247938);
            ray.dir = ray.start;
            vec_set_length_us(&ray.dir, &ray.dir, shock_bolt_lifetime * NTSC_FRAME_TIME);
            particle_spawn_drifting_smoke_us(&pos, &ray.dir,
                              (D_L40_00247910 << 24) | (D_L40_0024790C << 16) | (D_L40_00247908 << 8) | D_L40_00247904,
                              (D_L40_0024790C << 16) | (D_L40_00247908 << 8) | D_L40_00247904,
                              D_L40_00247914, D_L40_00247918, D_L40_0024791C, D_L40_00247928);
        }
        if (D_L40_002478D0 < m->state_time) {
            v->unk_270 = 5;
            m->state_time = 0;
            moby_joint_matrix_us(m, 3, &info);
            ray.dir = info.dir;
            ray.start = info.pos;
            vec_set_length_us(&ray.dir, &ray.dir, D_L40_0024793C * NTSC_FRAME_TIME);
            tmp = info.pos;
            at = info.pos;
            vec_add_ab(&ray.end, &tmp, &ray.dir);
            laser_bolt_spawn_us(&tmp, &ray, m, 4, v->colors, -1, 0xFFFFFFFF, D_L40_00247940_004252F8,
                              v->unk_25C + siege_match_state_us.unk_1F8[v->team] * 2.5f);
            particle_spawn_sparkle(&at, 9, D_L40_00247944_004252F8 * 7.0f, 0.1f, 0xBF204080, 2, 1, ranger_debris_pieces_us, 0.0f, 1);
            particle_spawn_sparkle(&at, 9, D_L40_00247944_004252F8 * 5.0f, 0.1f, 0xBF2040A0, 2, -1, ranger_debris_pieces_us, 0.0f, 1);
            particle_spawn_sparkle(&at, 9, D_L40_00247944_004252F8 * 3.5f, 0.1f, 0xC0FFFFFF, 2, 1, ranger_debris_pieces_us, 0.0f, 1);
            particle_spawn_sparkle(&at, 9, D_L40_00247944_004252F8 * 2.5f, 0.1f, 0xB0FFFFFF, 2, -1, ranger_debris_pieces_us, 0.0f, 1);
            particle_spawn_burst(&at, 7, 1.08000004f, 0.840000033f, 0x46787878, 2, 2, ranger_debris_pieces_us, 0, 2, 6, 1);
            particle_spawn_burst(&at, 10, 2.0400002f, 0.840000033f, 0x46787878, 2, -1, ranger_debris_pieces_us, 1, 2, 6, 1);
            particle_spawn_burst(&at, 10, 2.4000001f, 1.80000007f, 0x2D787878, 2, 1, ranger_debris_pieces_us, 1, 2, 6, 1);
        }
        if ((frame_counter_l40_us & 0xF) == (((s32)m >> 8) & 0xF)) {
            f32 r = D_L40_00247948_004252F8 * D_L40_00247948_004252F8;
            if (vec_distance_squared(&pos, v->unk_230 + 0x10) < r) {
                ball_damage_pushed(m, v->unk_230 + 0x10, 0x10001, 1, 1, 0, 0.5f,
                                  v->unk_25C + siege_match_state_us.unk_1F8[v->team] * 2.5f, 1.0f);
            }
        }
        break;
    case 5:
        if (v->slot != -1 && (e = (struct SoundSlot *)(D_L40_001FE1A0 + v->slot * 128))->owner == m && e->state != 0) {
            sound_stop_mp(v->slot);
        }
        v->slot = -1;
        if (v->slot2 != -1 && (e = (struct SoundSlot *)(D_L40_001FE1A0 + v->slot2 * 128))->owner == m && e->state != 0) {
            sound_stop_mp(v->slot2);
        }
        v->slot2 = -1;
        if (moby_state_entered(m)) {
            m->collision = 0;
            m->mode_flags = (m->mode_flags | 0x41) & ~0x1000;
            moby_sounds_stop_mp(m, 1);
        }
        break;
    }

    if (v->unk_238 >= 0) {
        if (gatling_link_is_base_light(moby_array_base_us + v->unk_238)) {
            s32 *state = (s32 *)(moby_array_base_us + v->unk_238)->pvar;
            int *q = team_code_table_us[0] + state[7];
            s32 c = q[0x22];
            if (c >= 0) {
                s32 o = c * 3;
                m->glow_color = 0x80000000 | (D_L40_0024644A.unk_00[o] << 16) | (D_L40_00246449.unk_00[o] << 8) | team_colour_red_table_us.unk_00[o];
            } else {
                m->glow_color = 0x80FFFFFF;
            }
        }
    }
}
/* localdecomp:end func_L40_004252F8 */
