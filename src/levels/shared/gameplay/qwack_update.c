#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_001e29e0.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/variants/levels/shared/gameplay/qwack_update.h"

typedef struct {
    u8 pad0[8];
    s32 w8;
} GsBufferAddresses;
typedef struct {
    u8 pad0[0x150];
    s16 h150;
    s16 h152;
} ScreenSizeRecord;

/* localdecomp:start func_L01_0037EFC8 */
#include "vu0.h"
#include "structs/weapon.h"
typedef int Q_0037EFC8 __attribute__((mode(TI)));
typedef vu0_v4 V_0037EFC8;
typedef struct {
    V_0037EFC8 pos;            /* 0x00 */
    struct { u8 pad[0x20]; u8 state; } *target; /* 0x10 */
    f32 max;                   /* 0x14 */
    f32 left;                  /* 0x18 */
    s16 h1C;                   /* 0x1C */
    s16 h1E;                   /* 0x1E */
    u8 pad_20[0x44 - 0x20];
    s32 timer;                 /* 0x44 */
    f32 yaw;                   /* 0x48 */
    f32 pitch;                 /* 0x4C */
    u8 f50[4];                 /* 0x50 */
    f32 spin;                  /* 0x54 */
} Vars_0037EFC8;
typedef struct {
    u8 pad_0[0x10];
    V_0037EFC8 pos;            /* 0x10 */
    u8 state;                  /* 0x20 */
    u8 pad_21[0x68 - 0x21];
    Vars_0037EFC8 *vars;       /* 0x68 */
    u8 pad_6C[0x7C - 0x6C];
    s16 h7C;                   /* 0x7C */
    u8 pad_7E[0xC0 - 0x7E];
    V_0037EFC8 vC0;            /* 0xC0 */
    V_0037EFC8 dir;            /* 0xD0 */
} QwackMoby;
typedef struct {
    u8 pad_0[0x6C0];
    V_0037EFC8 v6C0;
    u8 pad_6D0[0x1210 - 0x6D0];
    u32 buttons;               /* 0x1210 */
    u8 pad_1214[0x1224 - 0x1214];
    s32 w1224;                 /* 0x1224 */
    u8 pad_1228[0x16B0 - 0x1228];
    s32 mode;                  /* 0x16B0 */
    u8 pad_16B4[0x25C0 - 0x16B4];
    struct { u8 pad[0x34]; u16 flags; } *camera; /* 0x25C0 */
    s32 state;                 /* 0x25C4 */
    u8 pad_25C8[4];
    u32 w25CC;                 /* 0x25CC */
    u8 pad_25D0[0x25E9 - 0x25D0];
    u8 b25E9;                  /* 0x25E9 */
    u8 pad_25EA[0x2874 - 0x25EA];
    s16 h2874;                 /* 0x2874 */
    u8 pad_2876[0x28BC - 0x2876];
    s32 wait;                  /* 0x28BC */
} Hero_0037EFC8;
typedef struct {
    f32 f0, f4, f8, fC;
    V_0037EFC8 pos;
} QwackBeamLight;
typedef struct {
    u8 pad_0[0xD0];
    u8 bD0;
    u8 pad_D1[0xDC - 0xD1];
    QwackMoby *owner;
} Snd_0037EFC8;
extern Hero_0037EFC8 hero_0037EFC8;
extern struct WeaponRow weapon_table_l01[];
extern u8 item_weapon_rows[];
extern u8 game_camera[];
extern V_0037EFC8 camera_position_0037EFC8;
extern QwackBeamLight light_slots[];
extern u8 sound_slots_base_0037EFC8[];
extern V_0037EFC8 qwack_muzzle_offset __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DDBA0, 8");
__asm__(".extern D_L01_001DDB88, 4");
__asm__(".extern D_L01_001DDBBC, 4");
__asm__(".extern D_L01_001DDB90, 4");
__asm__(".extern D_L01_001DDB8C, 4");
__asm__(".extern D_L01_001DDB98, 4");
__asm__(".extern D_L01_001DDBB0, 4");
extern s32 qwack_beam_needs_reset, qwack_beam_light_slot, qwack_beam_light_fade_frames, qwack_beam_sound_slot;
extern f32 qwack_beam_damage_rate, qwack_lock_pulse_rate_min_health, qwack_lock_pulse_rate_full_health, qwack_target_health_fraction;
extern s32 qwack_duck_v4_count, qwack_lock_pulse_color_a, qwack_lock_pulse_color_b, blitzer_duck_available;
extern struct { u8 pad[0x1A0]; u32 mask; } *D_001D52FC_sda;

/* a held beam weapon's update (level-dependent tint, aim from the camera or the hero, lock-on via
   `qwack_beam_target`, the drain on the locked target and its kill, the beam light slot in `light_slots`) */
void qwack_update(QwackMoby *weapon) {
    extern void timer_tick_short(void *);
    extern s32 timer_tick(void *);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern void hero_change_state(s32, s32);
    extern void copy_matrix_rows3(void *, void *);
    extern void matrix_transpose_rotation(void *, void *);
    extern void vec4_transform(void *, void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern void vec_set_length(void *, void *, f32);
    extern f32 fast_atan2(f32, f32);
    extern f32 vec_length_xy(void *);
    extern f32 vec_distance(void *, void *);
    extern f32 angle_add(f32, f32);
    extern s32 qwack_beam_target(void *, void *, void *, void *);
    extern void target_mark_draw(void *, s32, s32);
    extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    extern void hero_fire_anim(s32);
    extern f32 *moby_damage_record(s32);
    extern f32 lerp(f32, f32, f32);
    extern s32 colour_pulse_step(void *, s32, s32, f32);
    extern void screen_gauge_show(s32, s32, s32, s32, f32);
    extern s32 moby_play_sound(s32, s32, void *);
    extern void blitzer_duck_spawn(void *, void *);
    extern void qwack_duck_v4_spawn(void *);
    extern void qwack_duck_spawn(void *);
    extern void qwack_beam_update(void *);
    extern s32 light_add(void *, u32, f32, f32);
    extern s32 sound_slot_active_for_moby(void *, s32);
    extern void sound_stop(s32);
    extern void hero_fire_stop(void);
    extern void light_remove(s32);
    V_0037EFC8 aim;
    V_0037EFC8 tmp[3];
    f32 mat[16] __attribute__((aligned(16)));
    Vars_0037EFC8 *vars;
    s32 holding;
    s32 can_fire;
    s32 target;
    u32 level;
    u32 kill_level;
    f32 dist, ang, fade, x, y, z;
    f32 *record;

    holding = 0;
    if (hero_0037EFC8.w1224 == 3) {
        holding = 1;
    }
    vars = weapon->vars;
    if (weapon->state == 0) {
        weapon->state = 1;
        qwack_beam_sound_slot = qwack_beam_light_slot = -1;
        qwack_beam_light_fade_frames = 0;
    }
    level = (weapon_table_l01 + item_weapon_rows[0x8F])->level;
    if (level == 3) {
        weapon->h7C = 7;
    }
    if (level == 2) {
        weapon->h7C = 3;
    } else if (level == 1) {
        weapon->h7C = 1;
    }
    timer_tick_short(&vars->h1C);
    can_fire = 1;
    if (hero_0037EFC8.state == 0x1D) {
        if (timer_tick(&hero_0037EFC8.wait) == 0) {
            can_fire = 0;
        }
    } else {
        hero_0037EFC8.wait = 0x21;
    }
    vec_rotate_by_matrix(vars, &qwack_muzzle_offset, &weapon->vC0);
    vec_add_ab(&vars->pos, &vars->pos, &weapon->pos);
    if (hero_0037EFC8.state == 1) {
        hero_change_state(0x1D, 1);
    }
    *(Q_0037EFC8 *)&aim = 0;
    if (hero_0037EFC8.state == 0x1D && (hero_0037EFC8.camera->flags & 1)) {
        copy_matrix_rows3(&tmp[0], game_camera);
        matrix_transpose_rotation(mat, &tmp[0]);
        aim.z = 1.0f;
        vec4_transform(&aim, &aim, mat);
    } else if (hero_0037EFC8.h2874 == 1) {
        vec_scale(&aim, &weapon->dir, -1.0f);
    } else {
        aim.x = 1.0f;
        vec_rotate_by_matrix(&aim, &aim, &hero_0037EFC8.v6C0);
    }
    vars->yaw = fast_atan2(aim.x, aim.y);
    vars->pitch = fast_atan2(vec_length_xy(&aim), aim.z);
    *(Q_0037EFC8 *)&tmp[0] = *(Q_0037EFC8 *)&vars->pos;
    target = qwack_beam_target(weapon, &tmp[0], &vars->yaw, &vars->pitch);
    if (target != 0) {
        target_mark_draw(&tmp[0], target, 0);
        if (hero_0037EFC8.state != 0x1D && hero_0037EFC8.mode == 0) {
            dist = vec_distance(&camera_position_0037EFC8, &tmp[0]) / 150.0f;
            ang = angle_add(vars->spin, 0.034906585f);
            dist *= 0.65f;
            vars->spin = ang;
            reticle_marker_add(0, weapon, 0xFF0FFF0F, &tmp[0], 0x26, -1, 4, fabs_asm(0.9f - dist), -ang, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        }
    }
    if (hero_0037EFC8.w25CC < 2 && (D_001D52FC_sda->mask & hero_0037EFC8.buttons) != 0 && can_fire != 0) {
        if (hero_0037EFC8.b25E9 == 0) {
            hero_fire_anim(-1);
        }
        if (vars->h1E == 0) {
            vars->h1E = 1;
        }
        if (vars->h1C == 0) {
            vars->h1C = 12;
        }
        timer_tick(&vars->timer);
        if (vars->target != 0) {
            if (vars->target->state == 0xFE) {
                vars->target = 0;
                vars->timer = 0;
            } else if (vars->target->state == 0xFD) {
                vars->target = 0;
                vars->timer = 0;
            }
        }
        if (target != 0 || vars->timer != 0) {
            if (target != 0) {
                record = moby_damage_record(target);
                if (target != (s32)vars->target && vars->timer == 0) {
                    vars->target = (void *)target;
                    vars->max = (f32)((s16 *)record)[2];
                    vars->left = record[0];
                    vars->timer = 25;
                    if (vars->max <= 1.0f) {
                        vars->left = 0.0f;
                    }
                }
            }
            qwack_beam_damage_rate = (weapon_table_l01 + item_weapon_rows[0x8F])->damage;
            vars->left = vars->left - qwack_beam_damage_rate * 0.020000001f;
            if (vars->left < 0.0f) {
                vars->left = 0.0f;
            }
            qwack_target_health_fraction = vars->left / vars->max;
        } else {
            qwack_target_health_fraction = 1.0f;
        }
        ang = lerp(qwack_lock_pulse_rate_min_health, qwack_lock_pulse_rate_full_health, qwack_target_health_fraction);
        screen_gauge_show(1, colour_pulse_step(vars->f50, qwack_lock_pulse_color_a, qwack_lock_pulse_color_b, ang * 0.017453292f * 0.020000001f), 0, 0, qwack_target_health_fraction);
        if (vars->target != 0 && vars->left <= 0.0f) {
            moby_play_sound(1, 0, weapon);
            kill_level = (weapon_table_l01 + item_weapon_rows[0x8F])->level;
            if (kill_level == 3) {
                qwack_duck_v4_spawn(vars->target);
            } else if (kill_level >= 4) {
                if (blitzer_duck_available != 0) {
                    blitzer_duck_spawn(vars->target, &weapon->pos);
                } else {
                    qwack_duck_v4_spawn(vars->target);
                }
            } else {
                qwack_duck_spawn(vars->target);
            }
            qwack_duck_v4_count++;
            vars->target = 0;
        }
        qwack_beam_update(weapon);
        if (qwack_beam_light_slot == -1) {
            qwack_beam_light_slot = light_add(&weapon->pos, (weapon_table_l01 + item_weapon_rows[0x8F])->level >= 4 ? 0x204080 : 0x804020, 7.5f, 0.0f);
        }
        if (qwack_beam_light_slot >= 0) {
            qwack_beam_light_fade_frames = 17;
            vec_set_length(&tmp[0], &weapon->dir, -0.5f);
            vec_add_ab(&tmp[1], &vars->pos, &tmp[0]);
            light_slots[qwack_beam_light_slot].pos.x = tmp[1].x;
            light_slots[qwack_beam_light_slot].pos.y = tmp[1].y;
            light_slots[qwack_beam_light_slot].pos.z = tmp[1].z;
            light_slots[qwack_beam_light_slot].pos.w = 7.5f;
        }
        if (sound_slot_active_for_moby(weapon, qwack_beam_sound_slot) == 0) {
            qwack_beam_sound_slot = moby_play_sound(0, 4, weapon);
        }
    } else {
        vars->target = 0;
        vars->h1E = 0;
        vars->timer = 0;
        qwack_beam_needs_reset = 1;
        if (qwack_beam_light_slot >= 0) {
            vec_set_length(&tmp[0], &weapon->dir, -0.5f);
            fade = (f32)qwack_beam_light_fade_frames * 0.05f;
            vec_add_ab(&tmp[1], &vars->pos, &tmp[0]);
            x = tmp[1].x;
            y = tmp[1].y;
            z = tmp[1].z;
            light_slots[qwack_beam_light_slot].f4 = fade;
            light_slots[qwack_beam_light_slot].pos.x = x;
            light_slots[qwack_beam_light_slot].pos.y = y;
            light_slots[qwack_beam_light_slot].pos.z = z;
            light_slots[qwack_beam_light_slot].pos.w = 7.5f;
            light_slots[qwack_beam_light_slot].f8 = fade * 0.25f;
            light_slots[qwack_beam_light_slot].f0 = fade;
            if (timer_tick(&qwack_beam_light_fade_frames) != 0) {
                light_remove(qwack_beam_light_slot);
                qwack_beam_light_slot = -1;
            }
            if (qwack_beam_light_slot >= 0 && qwack_beam_light_fade_frames == 0) {
                light_remove(qwack_beam_light_slot);
                qwack_beam_light_slot = -1;
            }
        }
        if (qwack_beam_sound_slot >= 0) {
            if (qwack_beam_sound_slot != -1 && ((Snd_0037EFC8 *)(sound_slots_base_0037EFC8 + qwack_beam_sound_slot * 128))->owner == weapon && ((Snd_0037EFC8 *)(sound_slots_base_0037EFC8 + qwack_beam_sound_slot * 128))->bD0 != 0) {
                sound_stop(qwack_beam_sound_slot);
            }
            qwack_beam_sound_slot = -1;
        }
        hero_fire_stop();
    }
    if (holding && qwack_beam_light_slot >= 0) {
        light_remove(qwack_beam_light_slot);
        qwack_beam_light_slot = -1;
    }
}
/* localdecomp:end func_L01_0037EFC8 */

/* localdecomp:start func_L01_0037F860 */
typedef int Q_0037F860 __attribute__((mode(TI)));
typedef struct {f32 x,y,z,w;} __attribute__((aligned(16))) V_0037F860;
extern s32 qwack_beam_needs_reset;
extern f32 qwack_beam_range;
extern f32 qwack_beam_segment_length;
extern Q_0037F860 qwack_beam_points[];
extern s32 qwack_beam_tex_length_scroll,qwack_beam_tex_around_scroll_a,qwack_beam_tex_around_scroll_b;
extern s32 qwack_beam_spiral_phase;
extern s32 qwack_pulse_spawn_timer;
extern u8 qwack_pulse_active[3] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1E80, 16");
extern Q_0037F860 qwack_pulse_directions[3] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1E10, 48");
__asm__(".extern D_L01_001DDB84, 4");
__asm__(".extern D_L01_001E1DD0, 4");
__asm__(".extern D_L01_001DDBE8, 4");
__asm__(".extern D_L01_001DDBF0, 4");
__asm__(".extern D_L01_001DDBF4, 4");
__asm__(".extern D_L01_001E1DC0, 16");
__asm__(".extern D_L01_001E1DD4, 16");
__asm__(".extern D_L01_001E1E84, 16");
/* Lays the Qwack-O-Ray beam out afresh, if `qwack_beam_needs_reset` asks for it: 12 points in a straight
   line from the muzzle, one twelfth of the range apart, with the texture scrolls and the three
   pulses cleared. */
void qwack_beam_reset(u8 *weapon) {
 extern void vec_scale(Q_0037F860 *,Q_0037F860 *,f32);
 V_0037F860 segment;
 Q_0037F860 *vars=*(Q_0037F860 **)(weapon+0x68);
 s32 i,j;
 Q_0037F860 *point;
 if(qwack_beam_needs_reset) {
  qwack_beam_needs_reset=0;
  qwack_beam_segment_length=qwack_beam_range/12.0f;
  vec_scale((Q_0037F860 *)&segment,(Q_0037F860 *)(weapon+0xC0),-qwack_beam_segment_length);
  qwack_beam_points[0]=vars[0];
  point=qwack_beam_points+1;
  i=10;
  do {
   __asm__ __volatile__("lqc2 vf2,%0\n\tlqc2 vf1,%1\n\tvadd.xyz vf2,vf2,vf1" : : "m"(point[-1]), "m"(segment) : "vf1","vf2");
   i--;
   __asm__ __volatile__("sqc2 vf2,%0" : "=m"(point[0]) : : "vf2");
   point++;
  } while(i>=0);
  qwack_beam_tex_length_scroll=0;qwack_beam_tex_around_scroll_a=0;qwack_beam_tex_around_scroll_b=0;
  qwack_beam_spiral_phase=0;qwack_pulse_spawn_timer=0;
  for(j=0;j<3;j++) {
   qwack_pulse_directions[j]=*(Q_0037F860 *)&segment;
   qwack_pulse_active[j]=0;
  }
 }
}
/* localdecomp:end func_L01_0037F860 */

/* localdecomp:start func_L01_0037F948 */
#include "vu0.h"
#include "structs/weapon.h"
typedef struct {
    Q_0037F860 pos;     /* 0x00 */
    u8 *target;         /* 0x10 */
    u8 pad_14[0x48 - 0x14];
    f32 yaw;            /* 0x48 */
    f32 pitch;          /* 0x4C */
} Vars_0037F948;
typedef struct {
    u8 pad_0[0x18];
    u8 *moby;           /* 0x18 */
    u8 pad_1C[4];
    Q_0037F860 pos;     /* 0x20 */
} Hit_0037F948;
typedef struct {
    u8 pad_0[0x25C0];
    u8 *moby;           /* 0x25C0 */
} Hero_0037F948;
extern f32 qwack_beam_range;
extern f32 qwack_beam_segment_length_0037F948;
__asm__(".extern D_L01_001E1DD0_0037F948, 16");
extern Q_0037F860 qwack_beam_points[];
extern s32 qwack_pulse_spawn_timer;
extern u8 qwack_pulse_active[3] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1E80, 16");
extern Q_0037F860 qwack_pulse_directions[3] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1E10, 48");
__asm__(".extern D_L01_001DDB84, 4");
__asm__(".extern D_L01_001E1E84, 16");
extern f32 qwack_pulse_sizes[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1E70, 12");
extern f32 qwack_pulse_alphas[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1E50, 12");
extern Q_0037F860 qwack_pulse_positions[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1DE0, 48");
extern s32 qwack_pulse_timers[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1E40, 12");
extern f32 qwack_pulse_distances[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1E60, 12");
extern f32 qwack_beam_spiral_phase_0037F948;
__asm__(".extern D_L01_001E1DD4_0037F948, 16");
extern s8 qwack_pulse_start_alpha;
__asm__(".extern D_L01_001DDC33, 16");
extern Q_0037F860 qwack_beam_spiral_path_a[];
extern Q_0037F860 qwack_beam_spiral_path_b[];
extern Q_0037F860 qwack_beam_tube_rings[][20];
extern Hit_0037F948 coll_result_0037F948;
extern Hero_0037F948 hero_0037F948;
extern struct WeaponRow weapon_table_l01[];
extern u8 item_weapon_rows[];
extern u8 hero_gravity_down[];
extern u8 *particle_type_textures[];
extern u8 zero_vector[8];
extern f32 qwack_beam_segment_fraction, qwack_beam_spiral_turn_speed, qwack_beam_spiral_twist, qwack_beam_tube_side_angle, qwack_beam_tube_start_radius, qwack_beam_tube_end_radius;
extern f32 qwack_beam_spiral_start_radius, qwack_beam_spiral_end_radius, qwack_spark_speed, qwack_spark_spread_angle, qwack_spark_start_offset, qwack_pulse_speed;
extern f32 qwack_pulse_end_size, qwack_pulse_start_size, qwack_pulse_alpha_fade;
extern s32 qwack_beam_bend_start_point, qwack_pulse_interval, qwack_pulse_lifetime, qwack_pulse_fade_time;
__asm__(".extern D_L01_001DDBC0, 4");
__asm__(".extern D_L01_001DDBC4, 4");
__asm__(".extern D_L01_001DDBC8, 4");
__asm__(".extern D_L01_001DDBCC, 4");
__asm__(".extern D_L01_001DDBD4, 4");
__asm__(".extern D_L01_001DDBD8, 4");
__asm__(".extern D_L01_001DDBDC, 4");
__asm__(".extern D_L01_001DDBFC, 4");
__asm__(".extern D_L01_001DDC00, 4");
__asm__(".extern D_L01_001DDC04, 4");
__asm__(".extern D_L01_001DDC0C, 4");
__asm__(".extern D_L01_001DDC10, 4");
__asm__(".extern D_L01_001DDC14, 4");
__asm__(".extern D_L01_001DDC18, 4");
__asm__(".extern D_L01_001DDC1C, 4");
__asm__(".extern D_L01_001DDC20, 4");
__asm__(".extern D_L01_001DDC28, 4");
__asm__(".extern D_L01_001DDC2C, 4");
__asm__(".extern D_L01_001DDC38, 4");


/* Stores a vector register to memory. */
static __inline__ void vst_0037F948(void *d, vu0_q r) {
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(r));
}
/* d = a + b on x, y and z, loading a first. */
static __inline__ void vadd_ab_0037F948(void *d, void *a, void *b) {
    vu0_q qa, qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    vst_0037F948(d, qr);
}
/* d = a + b on x, y and z, loading b first. */
static __inline__ void vadd_ba_0037F948(void *d, void *a, void *b) {
    vu0_q qa, qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    vst_0037F948(d, qr);
}
/* Stores qa - qb (x, y and z) to d. */
static __inline__ void vsubst_0037F948(void *d, vu0_q qa, vu0_q qb) {
    vu0_q qr;
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    vst_0037F948(d, qr);
}
/* d = a - b on x, y and z, loading a first. */
static __inline__ void vsub_ab_0037F948(void *d, void *a, void *b) {
    vu0_q qa, qb;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    vsubst_0037F948(d, qa, qb);
}
/* d = a - b on x, y and z, loading b first. */
static __inline__ void vsub_ba_0037F948(void *d, void *a, void *b) {
    vu0_q qa, qb;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    vsubst_0037F948(d, qa, qb);
}
/* Returns the current weapon table row of item 0x8F, the Qwack-O-Ray. */
static __inline__ u8 weapon_0037F948(void) {
    return item_weapon_rows[0x8F];
}
/* Returns the level of the Qwack-O-Ray's current row. */
static __inline__ u8 level_0037F948(void) {
    return (weapon_table_l01 + weapon_0037F948())->level;
}
/* Updates the Qwack-O-Ray beam for one frame: finds where it ends (the locked target, or the
   first thing in the way), bends its 12 points towards that end, builds the three spiral paths
   round them, spawns sparks and runs the pulses traveling along it. */
void qwack_beam_update(void *obj) {
    extern void qwack_beam_reset(u8 *);
    extern void qwack_beam_draw(u8 *);
    extern f32 angle_wrap(f32);
    extern void vec_set_length(void *, void *, f32);
    extern void vec_scale(void *, void *, f32);
    extern f32 *moby_damage_record(void *);
    extern void dir_from_angles(void *, f32, f32, f32);
    extern s32 coll_line(void *, void *, s32, void *, s32);
    extern f32 vec3_dot(void *, void *);
    extern f32 vec_length(void *);
    extern void vec_copy_unless_flag(void *, void *);
    extern void vec3_lerp(void *, void *, void *, f32);
    extern void vec3_cross(void *, void *, void *);
    extern void vec_rotate_axis(void *, void *, void *, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern void vec4_transform(void *, void *, void *);
    extern void draw_callback_add(void *, void *);
    extern f32 rand_range(f32, f32);
    extern s32 rand_below(s32);
    extern f32 rand_range_signed(f32, f32);
    extern u8 *particle_spawn_sparkle(void *, s32, f32, f32, u32, s32, s32, void *, f32, s32);
    extern u8 *particle_spawn_homing_spark(void *, s32, f32, f32, s32, s32, s32, void *, u8 *);
    extern s32 timer_tick(void *);
    V_0037F860 bend;
    V_0037F860 seg;
    V_0037F860 up;
    V_0037F860 end_point;
    V_0037F860 tmp;
    u8 *hits[128];
    V_0037F860 dir;
    V_0037F860 a;
    u8 *weapon = obj;
    Vars_0037F948 *vars = *(Vars_0037F948 **)(weapon + 0x68);
    f32 *record;
    f32 reach;
    f32 size;
    s32 pass_count;
    s32 tries;
    s32 i;
    s32 j;
    s32 k;
    s32 q;
    s32 spin_dir;
    s32 color_a;
    s32 color_b;
    u8 *particle;

    up.x = 0.0f;
    up.w = 1.0f;
    qwack_beam_reset(weapon);
    qwack_beam_spiral_phase_0037F948 = angle_wrap(qwack_beam_spiral_phase_0037F948 + qwack_beam_spiral_turn_speed);
    vec_set_length(&bend, weapon + 0xD0, -qwack_beam_segment_length_0037F948);
    if (vars->target != 0 && (record = moby_damage_record(vars->target)) != 0) {
        vec_scale(&tmp, vars->target + 0xE0, record[4]);
        vadd_ba_0037F948(&end_point, vars->target + 0x10, &tmp);
    } else {
        dir_from_angles(&end_point, qwack_beam_range, vars->yaw, vars->pitch);
        vadd_ab_0037F948(&end_point, &end_point, vars);
    }
    pass_count = 0;
    reach = qwack_beam_range;
    tries = 0;
    if (vars->target == 0) {
        *(Q_0037F860 *)&tmp = *(Q_0037F860 *)vars;
        /* Mobys of classes 0x1BC3 and 0x189B do not stop the beam: each has its word at +0x98
           cleared and the line is traced again; the words are restored afterwards. */
        while (coll_line(&tmp, &end_point, 20, hero_0037F948.moby, 0) != 0 && ++tries < 7) {
            u8 *hit_moby = coll_result_0037F948.moby;
            V_0037F860 b;
            f32 d;

            if (hit_moby != 0 && (*(s16 *)(hit_moby + 0xAA) == 0x1BC3 || *(s16 *)(hit_moby + 0xAA) == 0x189B)) {
                hits[pass_count++] = hit_moby;
                *(s32 *)(hit_moby + 0x98) = 0;
                if (pass_count < 128) {
                    *(Q_0037F860 *)&tmp = coll_result_0037F948.pos;
                    continue;
                }
            }
            vec_sub_ba(&dir, vars, &coll_result_0037F948.pos);
            d = vec3_dot(hero_0037F948.moby + 0xE0, &dir);
            vec_scale(&a, hero_0037F948.moby + 0xE0, d);
            vec_sub_ab(&b, &dir, &a);
            reach = vec_length(&b);
            break;
        }
        {
            s32 h;

            for (h = 0; h < pass_count; h++) {
                *(s32 *)(hits[h] + 0x98) = *(s32 *)(*(u8 **)(hits[h] + 0x24) + 0x10);
            }
        }
    } else {
        f32 d;

        vec_sub_ba(&tmp, vars, vars->target + 0x10);
        d = vec3_dot(hero_0037F948.moby + 0xE0, &tmp);
        vec_scale(&dir, hero_0037F948.moby + 0xE0, d);
        vec_sub_ab(&a, &tmp, &dir);
        reach = vec_length(&a);
    }
    qwack_beam_segment_length_0037F948 = reach * qwack_beam_segment_fraction;
    qwack_beam_points[0] = *(Q_0037F860 *)vars;
    qwack_beam_spiral_path_a[0] = *(Q_0037F860 *)vars;
    qwack_beam_spiral_path_b[0] = *(Q_0037F860 *)vars;
    for (i = 1; i < 12; i++) {
        {
        V_0037F860 b;
        V_0037F860 mat[4];
        f32 t;
        f32 s;
        f32 len;
        f32 r;
        f32 ang;

        vec_copy_unless_flag(&qwack_beam_points[i], &qwack_beam_points[i]);
        t = (f32)i * qwack_beam_segment_fraction;
        s = 0.9f + (0.4f - 0.9f) * t;
        vec_sub_ab(&seg, &qwack_beam_points[i], qwack_beam_points + i - 1);
        if (i > qwack_beam_bend_start_point && vars->target != 0) {
            vec_sub_ab(&tmp, vars->target + 0x10, &qwack_beam_points[i]);
            vec_set_length(&tmp, &tmp, qwack_beam_segment_length_0037F948);
            vec3_lerp(&bend, &bend, &tmp, 0.2f);
        }
        vec3_lerp(&tmp, &seg, &bend, s);
        len = vec_length(&tmp);
        if (len == 0.0f) {
            qwack_beam_points[i] = *(qwack_beam_points + i - 1);
        } else {
            vec_scale(&tmp, &tmp, qwack_beam_segment_length_0037F948 / len);
            vec_add_ba(&qwack_beam_points[i], qwack_beam_points + i - 1, &tmp);
        }
        vec_sub_ab(&dir, &qwack_beam_points[i], qwack_beam_points + i - 1);
        vec3_cross(&a, &dir, hero_gravity_down);
        vec_set_length(&a, &a, qwack_beam_tube_start_radius + (qwack_beam_tube_end_radius - qwack_beam_tube_start_radius) * t);
        for (j = 0; j < 20; j++) {
            vec_rotate_axis(&b, &a, &dir, (f32)j * qwack_beam_tube_side_angle);
            vec_add_ab(&qwack_beam_tube_rings[i][j], &b, &qwack_beam_points[i]);
        }
        *(Q_0037F860 *)&mat[3] = qwack_beam_points[i];
        vec_set_length(&mat[0], &dir, 1.0f);
        vec_set_length(&mat[1], &a, 1.0f);
        vec3_cross(&mat[2], &mat[1], &mat[0]);
        r = qwack_beam_spiral_start_radius + (qwack_beam_spiral_end_radius - qwack_beam_spiral_start_radius) * t;
        ang = angle_wrap(qwack_beam_spiral_phase_0037F948 + qwack_beam_spiral_twist * (f32)i);
        up.y = r * fast_sin(ang);
        up.z = r * fast_cos(ang);
        vec4_transform(&qwack_beam_spiral_path_a[i], &up, mat);
        up.z = -up.z;
        vec4_transform(&qwack_beam_spiral_path_b[i], &up, mat);
        }
    }
    draw_callback_add(qwack_beam_draw, weapon);
    size = rand_range(0.1f, 1.7f);
    color_a = 0x7F7F1010;
    color_b = 0x7FFF4F10;
    spin_dir = rand_below(2);
    if (spin_dir == 0) {
        spin_dir--;
    }
    if (level_0037F948() >= 4) {
        color_a = 0x7F10107F;
        color_b = 0x7F104FFF;
    }
    if (rand_below(2) == 0) {
        *(Q_0037F860 *)&tmp = *(qwack_beam_spiral_path_a + 11);
        particle = particle_spawn_sparkle(&tmp, 25, size * 0.1f, size, color_a, 0, spin_dir, zero_vector, 0.003f, 1);
        if (particle != 0) {
            particle[2] = particle_type_textures[97][7];
        }
        spin_dir = -spin_dir;
        particle = particle_spawn_sparkle(&tmp, 25, size * 0.07f, size * 0.7f, 0x7F7F7F7F, 1, spin_dir, zero_vector, 0.003f, 1);
        if (particle != 0) {
            particle[2] = particle_type_textures[97][7];
        }
    }
    if (rand_below(2) == 0) {
        *(Q_0037F860 *)&tmp = *(qwack_beam_spiral_path_b + 11);
        particle = particle_spawn_sparkle(&tmp, 25, size * 0.1f, size, color_b, 0, spin_dir, zero_vector, 0.003f, 1);
        if (particle != 0) {
            particle[2] = particle_type_textures[97][7];
        }
        spin_dir = -spin_dir;
        particle = particle_spawn_sparkle(&tmp, 25, size * 0.07f, size * 0.7f, 0x7F7F7F7F, 1, spin_dir, zero_vector, 0.003f, 1);
        if (particle != 0) {
            particle[2] = particle_type_textures[97][7];
        }
    }
    vec_sub_ab(&dir, &qwack_beam_points[1], &qwack_beam_points[0]);
    vec_set_length(&dir, &dir, qwack_spark_speed * 1.2f);
    if (rand_below(2) == 0) {
        s32 k0;
        s32 k1;
        s32 k2;
        s32 k3;
        s32 k4;
        s32 sel;
        s32 cnt;
        f32 r1;

        vec_set_length(&a, weapon + 0xD0, qwack_spark_start_offset);
        vec_add_ab(&tmp, &qwack_beam_points[0], &a);
        k0 = 0x7FFF7F30;
        k1 = 0x7FFF6400;
        k2 = 0x7FFF2020;
        k3 = 0x7FFF7F00;
        k4 = 0x7FFF2020;
        if (level_0037F948() >= 4) {
            k0 = 0x7F307FFF;
            k1 = 0x7F0064FF;
            k2 = 0x7F2020FF;
            k3 = 0x7F4080FF;
            k4 = 0x7F204080;
        }
        {
            s32 cols[5] = {k0, k1, k2, k3, k4};
            V_0037F860 d;
            V_0037F860 e;

            sel = cols[rand_below(5)];
            r1 = rand_range_signed(0.0f, qwack_spark_spread_angle);
            vec_rotate_axis(&d, &dir, hero_gravity_down, rand_range_signed(0.0f, qwack_spark_spread_angle));
            vec3_cross(&e, &dir, hero_gravity_down);
            vec_rotate_axis(&d, &d, &e, r1);
            cnt = (s32)(reach * 1.2f / (qwack_spark_speed * 1.2f));
            if (vars->target != 0) {
                cnt *= 3;
            }
            particle = particle_spawn_homing_spark(&tmp, cnt, size * 0.1f, size, sel, 0, spin_dir, &d, vars->target);
            if (particle != 0) {
                particle[2] = particle_type_textures[97][6];
            }
            particle = particle_spawn_homing_spark(&tmp, cnt, size * 0.07f, size * 0.7f, 0x7F7F7F7F, 1, -spin_dir, &d, vars->target);
            if (particle != 0) {
                particle[2] = particle_type_textures[97][6];
            }
        }
    }
    if (timer_tick(&qwack_pulse_spawn_timer) != 0) {
        qwack_pulse_spawn_timer = (qwack_pulse_interval * 5 + 2) / 6;
        for (k = 0; k < 3; k++) {
            if (qwack_pulse_active[k] == 0) {
                qwack_pulse_active[k] = 1;
                qwack_pulse_timers[k] = (qwack_pulse_lifetime * 5 + 2) / 6;
                qwack_pulse_distances[k] = 0.0f;
                qwack_pulse_sizes[k] = qwack_pulse_start_size;
                qwack_pulse_alphas[k] = (f32)qwack_pulse_start_alpha;
                qwack_pulse_positions[k] = *(Q_0037F860 *)vars;
                vec_sub_ba(&a, &qwack_beam_points[1], &qwack_beam_points[0]);
                vec_set_length(&qwack_pulse_directions[k], &a, 1.0f);
                break;
            }
        }
    }
    for (q = 0; q < 3; q++) {
        if (qwack_pulse_active[q] != 0) {
            if (timer_tick(&qwack_pulse_timers[q]) != 0) {
                qwack_pulse_active[q] = 0;
            } else {
                V_0037F860 b;
                f32 step;
                f32 frac;
                f32 rem;
                f32 len;
                s32 at;

                if (qwack_pulse_timers[q] < qwack_pulse_fade_time) {
                    qwack_pulse_alphas[q] -= qwack_pulse_alpha_fade;
                }
                step = qwack_pulse_speed * 0.020000001f;
                qwack_pulse_distances[q] += step;
                frac = qwack_pulse_distances[q] / qwack_beam_range;
                if (frac > 1.0f) {
                    frac = 1.0f;
                }
                qwack_pulse_sizes[q] = qwack_pulse_start_size + (qwack_pulse_end_size - qwack_pulse_start_size) * frac;
                if (qwack_pulse_distances[q] >= qwack_beam_range) {
                    vec_scale(&a, &qwack_pulse_directions[q], step);
                    vec_add_ab(&qwack_pulse_positions[q], &qwack_pulse_positions[q], &a);
                } else {
                    at = (s32)(qwack_pulse_distances[q] / qwack_beam_segment_length_0037F948);
                    rem = qwack_pulse_distances[q] - (f32)at * qwack_beam_segment_length_0037F948;
                    qwack_pulse_positions[q] = qwack_beam_points[at];
                    if (at == 11) {
                        vsub_ab_0037F948(&a, &qwack_beam_points[11], &qwack_beam_points[10]);
                    } else {
                        vsub_ba_0037F948(&a, qwack_beam_points + at + 1, &qwack_beam_points[at]);
                    }
                    len = vec_length(&a);
                    if (len != 0.0f) {
                        len = 1.0f / len;
                        vec_scale(&b, &a, rem * len);
                        vec_add_ba(&qwack_pulse_positions[q], &qwack_pulse_positions[q], &b);
                        vec_set_length(&b, &a, len);
                        vec3_lerp(&qwack_pulse_directions[q], &qwack_pulse_directions[q], &b, 0.1f);
                        vec_set_length(&qwack_pulse_directions[q], &qwack_pulse_directions[q], 1.0f);
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L01_0037F948 */

/* localdecomp:start func_L01_00380880 */
/* the level copy of `morph_beam_draw` (src/levels/shared/L39_00524E00.c), with its constants in $gp globals */
#include "vu0.h"
typedef struct {
    vu0_v4 pos[4];
    u32 col[4];
    f32 uv[4][2];
    long a;
    long tex;
    long c;
    long d;
} QwackTubeQuad;
typedef struct QwackWeaponRow {
    u8 pad0;
    u8 b1;
    u8 pad2[0xF0 - 2];
} QwackWeaponRow;
typedef struct I_00380880 {
    u8 pad0[0x8F];
    u8 b8F;
} I_00380880;
extern I_00380880 item_weapon_rows_00380880;
extern QwackWeaponRow weapon_table_l01_00380880[];
extern vu0_v4 qwack_beam_spiral_path_a_00380880[];
extern vu0_v4 qwack_beam_spiral_path_b_00380880[];
extern vu0_v4 D_L01_0028F6A0_00380880[][20];
extern vu0_v4 camera_position_00380880;
extern void qwack_beam_spiral_draw(vu0_v4 *, s32, s32, s32, s32, f32, f32, f32);
extern void qwack_beam_pulses_draw(u8 *);
extern void qwack_muzzle_glow_draw(u8 *);
extern long fx_tex0(s32);
extern void vec3_cross(void *, void *, void *);
extern f32 vec3_dot(void *, void *);
extern void fx_quad_draw(void *, s32, s32);
__asm__(".extern D_L01_001DDC58, 4");
__asm__(".extern D_L01_001DDC54, 4");
__asm__(".extern D_L01_001DDC3C, 4");
__asm__(".extern D_L01_001DDC40, 4");
__asm__(".extern D_L01_001DDC44, 4");
__asm__(".extern D_L01_001DDC48, 4");
__asm__(".extern D_L01_001DDC4C, 4");
__asm__(".extern D_L01_001DDC5C, 4");
__asm__(".extern D_L01_001DDC60, 4");
__asm__(".extern D_L01_001DDC64, 4");
__asm__(".extern D_L01_001DDBE0, 4");
__asm__(".extern D_L01_001DDBE4, 4");
__asm__(".extern D_L01_001DDBE8, 4");
__asm__(".extern D_L01_001DDBEC, 4");
__asm__(".extern D_L01_001DDBF0, 4");
__asm__(".extern D_L01_001DDBF4, 4");
__asm__(".extern D_L01_001DDBF8, 4");
extern f32 qwack_spiral_tex_speed;
extern f32 qwack_spiral_tex_scroll;
extern s32 qwack_spiral_ribbon_alpha;
extern s32 qwack_spiral_core_alpha;
extern f32 qwack_spiral_ribbon_half_width;
extern f32 qwack_spiral_core_half_width;
extern f32 qwack_spiral_core_end_stretch;
extern s32 qwack_tube_color;
extern s32 qwack_tube_color_upgraded;
extern s32 qwack_tube_texture;
extern f32 qwack_beam_tex_length_step;
extern f32 qwack_beam_tex_side_step;
extern f32 qwack_beam_tex_length_scroll_00380880;
extern f32 qwack_beam_tex_length_speed;
extern f32 qwack_beam_tex_around_scroll_a_00380880;
extern f32 qwack_beam_tex_around_scroll_b_00380880;
extern f32 qwack_beam_tex_around_speed;
__asm__(".extern D_L01_001DDBE8_00380880, 4");
__asm__(".extern D_L01_001DDBF0_00380880, 4");
__asm__(".extern D_L01_001DDBF4_00380880, 4");

/* Copies one quadword vector. */
static __inline__ void qcopy_00380880(vu0_v4 *d, vu0_v4 *s) { *d = *s; }

/* Draw callback for the Qwack-O-Ray beam: draws the two spiral ribbons, the pulses and the
   muzzle glow, then the textured tube of 20 sides round the beam, skipping faces turned away
   from the camera and scrolling the texture in two layers. */
void qwack_beam_draw(u8 *weapon) {
    QwackTubeQuad quad;
    vu0_v4 edge_a;
    vu0_v4 edge_b;
    vu0_v4 normal;
    vu0_v4 from_camera;
    u32 color;
    s32 color_a;
    s32 color_b;
    s32 i, j, k;
    f32 tex_along, tex_around_a, tex_around_b;

    qwack_spiral_tex_scroll -= qwack_spiral_tex_speed * 1.2f;
    if (qwack_spiral_tex_scroll <= -8.0f) qwack_spiral_tex_scroll += 8.0f;
    color_a = 0xFF3F10;
    color_b = 0x7F1010;
    if ((weapon_table_l01_00380880 + item_weapon_rows_00380880.b8F)->b1 >= 4) {
        color_a = 0x103FFF;
        color_b = 0x4080FF;
    }
    qwack_beam_spiral_draw(qwack_beam_spiral_path_a_00380880, qwack_spiral_ribbon_alpha, qwack_spiral_core_alpha, 0xC, color_a, qwack_spiral_ribbon_half_width, qwack_spiral_core_half_width, qwack_spiral_core_end_stretch);
    qwack_beam_spiral_draw(qwack_beam_spiral_path_b_00380880, qwack_spiral_ribbon_alpha, qwack_spiral_core_alpha, 0xC, color_b, qwack_spiral_ribbon_half_width, qwack_spiral_core_half_width, qwack_spiral_core_end_stretch);
    qwack_beam_pulses_draw(weapon);
    qwack_muzzle_glow_draw(weapon);
    color = (weapon_table_l01_00380880 + item_weapon_rows_00380880.b8F)->b1 >= 4 ? qwack_tube_color_upgraded : qwack_tube_color;
    quad.tex = fx_tex0(qwack_tube_texture);
    quad.c = 0xFF9000000260;
    quad.d = 0x8000000048;
    quad.a = 0;
    quad.col[3] = color;
    quad.col[2] = color;
    quad.col[1] = color;
    quad.col[0] = color;

    tex_along = qwack_beam_tex_length_scroll_00380880;
    qwack_beam_tex_length_scroll_00380880 = tex_along - qwack_beam_tex_length_speed * 1.2f;
    if (qwack_beam_tex_length_scroll_00380880 <= -8.0f) qwack_beam_tex_length_scroll_00380880 += 8.0f;
    qwack_beam_tex_around_scroll_a_00380880 -= qwack_beam_tex_around_speed * 1.2f;
    if (qwack_beam_tex_around_scroll_a_00380880 <= -7.0f) qwack_beam_tex_around_scroll_a_00380880 += 7.0f;
    qwack_beam_tex_around_scroll_b_00380880 += qwack_beam_tex_around_speed * 1.2f;
    if (qwack_beam_tex_around_scroll_b_00380880 >= 5.0f) qwack_beam_tex_around_scroll_b_00380880 -= 5.0f;

    for (i = 2; i < 12; i++) {
        tex_around_a = qwack_beam_tex_around_scroll_a_00380880;
        tex_around_b = qwack_beam_tex_around_scroll_b_00380880;
        for (j = 0; j < 20; j++) {
            k = (j + 1) % 20;
            qcopy_00380880(&quad.pos[0], D_L01_0028F6A0_00380880[i + 1] + j);
            qcopy_00380880(&quad.pos[1], D_L01_0028F6A0_00380880[i + 1] + k);
            qcopy_00380880(&quad.pos[2], D_L01_0028F6A0_00380880[i] + j);
            qcopy_00380880(&quad.pos[3], D_L01_0028F6A0_00380880[i] + k);
            vec_sub_ba(&edge_a, &quad.pos[0], &quad.pos[1]);
            vec_sub_ab(&edge_b, &quad.pos[2], &quad.pos[1]);
            vec3_cross(&normal, &edge_b, &edge_a);
            vec_sub_ab(&from_camera, &quad.pos[1], &camera_position_00380880);
            if (vec3_dot(&normal, &from_camera) >= 0.0f) {
                tex_around_a += qwack_beam_tex_side_step;
                tex_around_b += qwack_beam_tex_side_step;
            } else {
                f32 x;
                if (i == 11) {
                    quad.col[0] = quad.col[1] = qwack_tube_color & 0xFFFFFF;
                }
                quad.uv[0][0] = tex_along;
                quad.uv[0][1] = tex_around_a;
                quad.uv[1][0] = tex_along;
                quad.uv[1][1] = tex_around_a + qwack_beam_tex_side_step;
                quad.uv[2][0] = tex_along - qwack_beam_tex_length_step;
                quad.uv[2][1] = tex_around_a;
                quad.uv[3][0] = tex_along - qwack_beam_tex_length_step;
                quad.uv[3][1] = tex_around_a + qwack_beam_tex_side_step;
                tex_around_a += qwack_beam_tex_side_step;
                fx_quad_draw(&quad, 0, 0);
                quad.uv[0][0] = tex_along;
                quad.uv[0][1] = tex_around_b;
                quad.uv[1][0] = tex_along;
                quad.uv[1][1] = tex_around_b + qwack_beam_tex_side_step;
                quad.uv[2][0] = tex_along - qwack_beam_tex_length_step;
                quad.uv[2][1] = tex_around_b;
                quad.uv[3][0] = tex_along - qwack_beam_tex_length_step;
                quad.uv[3][1] = tex_around_b + qwack_beam_tex_side_step;
                tex_around_b += qwack_beam_tex_side_step;
                fx_quad_draw(&quad, 0, 0);
            }
        }
        tex_along += qwack_beam_tex_length_step;
    }
}
/* localdecomp:end func_L01_00380880 */

/* localdecomp:start func_L01_00380CE0 */
#include "vu0.h"
typedef struct {
    vu0_v4 pos[4];
    u32 col[4];
    f32 uv[4][2];
    long a;
    long tex;
    long c;
    long d;
} QwackSpiralQuad;
__asm__(".extern D_L01_001DDC6C, 4");
__asm__(".extern D_L01_001DDC70, 4");
__asm__(".extern D_L01_001DDC50, 4");
__asm__(".extern D_L01_001DDC54, 4");
__asm__(".extern D_L01_001DDC44, 4");
extern s32 qwack_spiral_ribbon_texture;
extern s32 qwack_spiral_core_texture;
extern u32 qwack_spiral_ribbon_color;
extern vu0_v4 camera_position_00380CE0;

/* Draws one spiral path of the beam as camera-facing ribbons: a continuous ribbon with alpha a1
   through the points, then over each segment a second textured quad of the given color and alpha
   a2, stretched past both ends by width. */
void qwack_beam_spiral_draw(vu0_v4 *points, s32 ribbon_alpha, s32 core_alpha, s32 count, s32 color, f32 unused, f32 height, f32 width) {
    extern long fx_tex0(s32);
    extern void vec3_cross(void *, void *, void *);
    extern f32 vec_length(void *);
    extern void vec_scale(Q_0037F860 *, Q_0037F860 *, f32);
    extern void fx_quad_draw(void *, s32, s32);
    extern void packet_set_gs_register(s32 reg, long value);
    QwackSpiralQuad ribbon_quad;
    QwackSpiralQuad core_quad;
    vu0_v4 side;
    vu0_v4 h;
    vu0_v4 d0;
    vu0_v4 d1;
    vu0_v4 e;
    vu0_v4 f;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 d2;
    vu0_v4 g;
    vu0_v4 *p;
    s32 c1;
    s32 c2;
    s32 i;
    f32 len;
    f32 l0;
    f32 l1;
    f32 la;
    f32 lb;

    ribbon_quad.tex = fx_tex0(qwack_spiral_ribbon_texture);
    c1 = qwack_spiral_ribbon_color | (ribbon_alpha << 24);
    ribbon_quad.d = 0x8000000048L;
    ribbon_quad.c = 0xFF9000000260L;
    ribbon_quad.a = 0;
    ribbon_quad.col[0] = ribbon_quad.col[1] = ribbon_quad.col[2] = ribbon_quad.col[3] = c1;
    core_quad.tex = fx_tex0(qwack_spiral_core_texture);
    core_quad.d = ribbon_quad.d;
    core_quad.c = ribbon_quad.c;
    core_quad.a = ribbon_quad.a;
    c2 = color | (core_alpha << 24);
    core_quad.col[0] = core_quad.col[1] = core_quad.col[2] = core_quad.col[3] = c2;
    core_quad.uv[0][0] = 0.0f;
    core_quad.uv[0][1] = 0.0f;
    core_quad.uv[1][0] = 0.0f;
    core_quad.uv[1][1] = 1.0f;
    core_quad.uv[2][0] = 1.0f;
    core_quad.uv[2][1] = 0.0f;
    core_quad.uv[3][0] = 1.0f;
    core_quad.uv[3][1] = 1.0f;
    ribbon_quad.uv[0][0] = qwack_spiral_tex_scroll + core_quad.uv[0][0];
    ribbon_quad.uv[0][1] = core_quad.uv[0][1];
    ribbon_quad.uv[1][0] = qwack_spiral_tex_scroll + core_quad.uv[1][0];
    ribbon_quad.uv[1][1] = core_quad.uv[1][1];
    ribbon_quad.uv[2][0] = qwack_spiral_tex_scroll + core_quad.uv[2][0];
    ribbon_quad.uv[2][1] = core_quad.uv[2][1];
    ribbon_quad.uv[3][0] = qwack_spiral_tex_scroll + core_quad.uv[3][0];
    ribbon_quad.uv[3][1] = core_quad.uv[3][1];

    vec_sub_ab(&d0, &points[0], &camera_position_00380CE0);
    vec_sub_ab(&d1, &points[1], &points[0]);
    vec3_cross(&side, &d1, &d0);
    l0 = vec_length(&side);
    if (l0 != 0.0f) {
        l0 = 1.0f / l0;
    }
    vec_scale((Q_0037F860 *)&side, (Q_0037F860 *)&side, qwack_spiral_ribbon_half_width * l0);
    vec_add_ba(&ribbon_quad.pos[0], &points[0], &side);
    vec_sub_ab(&ribbon_quad.pos[1], &points[0], &side);

    for (i = 1; i < count - 1; i++) {
        p = &points[i];
        vec_sub_ab(&d0, p, &camera_position_00380CE0);
        vec_sub_ab(&d1, p + 1, p);
        vec3_cross(&side, &d1, &d0);
        l1 = vec_length(&side);
        if (l1 != 0.0f) {
            l1 = 1.0f / l1;
        }
        vec_scale((Q_0037F860 *)&side, (Q_0037F860 *)&side, qwack_spiral_ribbon_half_width * l1);
        vec_add_ba(&ribbon_quad.pos[2], p, &side);
        vec_sub_ab(&ribbon_quad.pos[3], p, &side);
        if (i == 1) {
            ribbon_quad.col[0] = ribbon_quad.col[1] = qwack_spiral_ribbon_color;
        } else if (i == count - 2) {
            ribbon_quad.col[2] = ribbon_quad.col[3] = qwack_spiral_ribbon_color;
        } else if (i == 2) {
            ribbon_quad.col[0] = ribbon_quad.col[1] = c1;
        }
        fx_quad_draw(&ribbon_quad, 0, 0);
        ribbon_quad.pos[0] = ribbon_quad.pos[2];
        ribbon_quad.pos[1] = ribbon_quad.pos[3];
    }

    for (i = 0; i < count - 1; i++) {
        p = &points[i];
        vec_sub_ab(&a, p, &camera_position_00380CE0);
        vec_sub_ab(&b, p + 1, &camera_position_00380CE0);
        la = vec_length(&a);
        lb = vec_length(&b);
        if (lb < la) {
            if (lb == 0.0f) {
                b = a;
            } else {
                vec_scale((Q_0037F860 *)&b, (Q_0037F860 *)&b, la / lb);
            }
        } else {
            if (la == 0.0f) {
                a = b;
            } else {
                vec_scale((Q_0037F860 *)&a, (Q_0037F860 *)&a, lb / la);
            }
        }
        vec_add_ba(&e, &camera_position_00380CE0, &a);
        vec_add_ab(&f, &camera_position_00380CE0, &b);
        vec_sub_ba(&d1, &f, &e);
        vec_scale((Q_0037F860 *)&g, (Q_0037F860 *)&d1, width);
        vec_sub_ab(&e, &e, &g);
        vec_add_ab(&f, &f, &g);
        vec_sub_ba(&d2, &camera_position_00380CE0, &e);
        vec3_cross(&side, &d2, &d1);
        len = vec_length(&side);
        if (len != 0.0f) {
            len = 1.0f / len;
        }
        /* the group's loop notes make flow count height at loop depth 3 (4 refs), so global
           alloc gives height $f22 before width, as retail; rac2 precedent for the same effect:
           src/game/0034CEA0-menu-g8.c (do { } while (0) so a register's refs count deeper) */
        do {
            vec_scale((Q_0037F860 *)&h, (Q_0037F860 *)&side, height * len);
        } while (0);
        vec_add_ba(&core_quad.pos[0], &e, &h);
        vec_sub_ab(&core_quad.pos[1], &e, &h);
        vec_add_ba(&core_quad.pos[2], &f, &h);
        vec_sub_ab(&core_quad.pos[3], &f, &h);
        if (i == 0) {
            core_quad.col[0] = core_quad.col[1] = color;
        } else if (i == count - 2) {
            core_quad.col[2] = core_quad.col[3] = color;
        } else if (i == 1) {
            core_quad.col[0] = core_quad.col[1] = c2;
        }
        fx_quad_draw(&core_quad, 0, 0);
    }
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L01_00380CE0 */

/* localdecomp:start func_L01_003812B0 */
#include "structs/weapon.h"
typedef struct {
    Q_0037F860 v[4];
    s32 c[4];
    f32 uv[8];
    long t70, tex0, t80, t88;
} QwackPulseQuad;
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_l01[];
__asm__(".extern D_L01_001DDC30, 4");
__asm__(".extern D_L01_001DDC34, 4");
extern s32 qwack_pulse_color;
extern s32 qwack_pulse_color_upgraded;
extern Q_0037F860 qwack_quad_corners[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DDC80, 4");
extern f32 qwack_pulse_sizes[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1E70, 12");
extern f32 qwack_pulse_alphas[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1E50, 12");
extern Q_0037F860 qwack_pulse_positions[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1DE0, 48");
extern Q_0037F860 hero_gravity_down_3812B0;
/* Draws the beam's pulses that are active (up to three), each a textured square turned along its
   direction of travel, with its own size and alpha. */
void qwack_beam_pulses_draw(u8 *moby) {
    extern long fx_tex0(s32);
    extern void vec_scale(Q_0037F860 *, Q_0037F860 *, f32);
    extern void vec_set_length(void *, void *, f32);
    extern void vec3_cross(void *, void *, void *);
    extern void vec4_transform(void *, void *, void *);
    extern void fx_quad_draw(void *, s32, s32);
    QwackPulseQuad quad;
    Q_0037F860 matrix[4];
    Q_0037F860 scaled;
    s32 base_color;
    s32 i;
    s32 corner;
    s32 alpha;

    quad.tex0 = fx_tex0(8);
    quad.t88 = 0x8000000048L;
    quad.t80 = 0xFF9000000260L;
    quad.t70 = 0;
    quad.uv[0] = 0.0f;
    quad.uv[1] = 0.0f;
    quad.uv[2] = 0.0f;
    quad.uv[3] = 1.0f;
    quad.uv[4] = 1.0f;
    quad.uv[5] = 0.0f;
    quad.uv[6] = 1.0f;
    quad.uv[7] = 1.0f;
    base_color = ((weapon_table_l01 + item_weapon_rows[0x8F])->level >= 4 ? qwack_pulse_color_upgraded : qwack_pulse_color);
    for (i = 0; i < 3; i++) {
        if (qwack_pulse_active[i] == 0) continue;
        alpha = (s32)qwack_pulse_alphas[i];
        quad.c[0] = quad.c[1] = quad.c[2] = quad.c[3] = (base_color & 0xFFFFFF) | (alpha << 24);
        matrix[3] = qwack_pulse_positions[i];
        matrix[0] = qwack_pulse_directions[i];
        vec_scale(&matrix[2], &hero_gravity_down_3812B0, -1.0f);
        vec3_cross(&matrix[1], &matrix[0], &matrix[2]);
        vec_set_length(&matrix[1], &matrix[1], 1.0f);
        vec3_cross(&matrix[2], &matrix[1], &matrix[0]);
        for (corner = 0; corner < 4; corner++) {
            vec_scale(&scaled, &qwack_quad_corners[corner], qwack_pulse_sizes[i]);
            vec4_transform(&quad.v[corner], &scaled, matrix);
        }
        fx_quad_draw(&quad, 0, 0);
    }
}
/* localdecomp:end func_L01_003812B0 */

/* localdecomp:start func_L01_00381500 */
#include "vu0.h"
typedef int Q_00381500 __attribute__((mode(TI)));
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_00381500;
typedef struct { Q_00381500 pos[4]; s32 color[4]; f32 uv[8]; long zero, texture, tex1, alpha; } QwackGlowQuad;
extern Q_00381500 qwack_quad_corners[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DDC80, 4");
extern f32 qwack_muzzle_glow_size;
extern f32 qwack_muzzle_glow_white_size;
extern f32 qwack_muzzle_glow_offset;
extern s32 qwack_muzzle_glow_color;
__asm__(".extern D_L01_001DDCC0, 4");
__asm__(".extern D_L01_001DDCC4, 4");
__asm__(".extern D_L01_001DDCC8, 4");
__asm__(".extern D_L01_001DDCCC, 4");
extern V_00381500 qwack_beam_points_00381500;
extern V_00381500 camera_position_00381500;
extern Q_00381500 hero_gravity_down_00381500;
/* Draws the Qwack-O-Ray's muzzle glow: two textured squares of different sizes facing the
   camera, just off the beam's first point, the first tinted and the second white. */
void qwack_muzzle_glow_draw(u8 *moby) {
    extern long fx_tex0(s32);
    extern void vec_scale_00381500(Q_00381500 *, Q_00381500 *, f32);
    extern void vec_set_length(void *, void *, f32);
    extern void vec3_cross(void *, void *, void *);
    extern void vec4_transform(void *, void *, void *);
    extern void fx_quad_draw(void *, s32, s32);
    QwackGlowQuad quad;
    Q_00381500 matrix[4];
    struct { Q_00381500 temp, dir; } v;
    s32 i;
    quad.texture = fx_tex0(11);
    quad.alpha = 0x8000000048L;
    quad.tex1 = 0xFF9000000260L;

    quad.zero = 0;
    quad.uv[0] = 0.0f; quad.uv[1] = 0.0f;
    quad.uv[2] = 0.0f; quad.uv[3] = 1.0f;
    quad.uv[4] = 1.0f; quad.uv[5] = 0.0f;
    quad.uv[6] = 1.0f; quad.uv[7] = 1.0f;
    quad.color[0] = quad.color[1] = quad.color[2] = quad.color[3] = qwack_muzzle_glow_color;
    vec_set_length(&v.dir, moby + 0xD0, qwack_muzzle_glow_offset);
    vec_add_ba(&(matrix[3]), &qwack_beam_points_00381500, &(v.dir));
    vec_sub_ab(&(v.dir), &camera_position_00381500, &(matrix[3]));
    vec_set_length(&matrix[0], &v.dir, 1.0f);
    vec3_cross(&matrix[1], &matrix[0], &hero_gravity_down_00381500);
    vec_set_length(&matrix[1], &matrix[1], -1.0f);
    vec3_cross(&matrix[2], &matrix[1], &matrix[0]);
    for (i = 0; i < 4; i++) {
        vec_scale_00381500(&v.temp, &qwack_quad_corners[i], qwack_muzzle_glow_size);
        vec4_transform(&quad.pos[i], &v.temp, matrix);
    }
    fx_quad_draw(&quad, 0, 0);
    quad.color[0] = quad.color[1] = quad.color[2] = quad.color[3] = -1;
    for (i = 0; i < 4; i++) {
        vec_scale_00381500(&v.temp, &qwack_quad_corners[i], qwack_muzzle_glow_white_size);
        vec4_transform(&quad.pos[i], &v.temp, matrix);
    }
    fx_quad_draw(&quad, 0, 0);
}
/* localdecomp:end func_L01_00381500 */

/* localdecomp:start func_L01_00381720 */
#include "vu0.h"
#include "structs/weapon.h"
typedef int Q_00381720 __attribute__((mode(TI)));
typedef struct {
    f32 rate;                  /* 0x00 */
    u8 pad_04[0x10 - 0x04];
    u8 *target;                /* 0x10 */
    u8 pad_14[0x1C - 0x14];
    s16 light;                 /* 0x1C */
    s16 glow;                  /* 0x1E */
    s32 w20;                   /* 0x20 */
    s32 sound;                 /* 0x24 */
    f32 spin;                  /* 0x28 */
} RynoVars;
typedef struct {
    f32 f0, f4, f8, fC;
    vu0_v4 pos;
} Slot_00381720;
typedef struct {
    u8 pad_0[0x80];
    vu0_v4 v80;                /* 0x80 */
    u8 pad_90[0xE0 - 0x90];
    vu0_v4 vE0;                /* 0xE0 */
    u8 pad_F0[0x6F0 - 0xF0];
    vu0_v4 v6F0;               /* 0x6F0 */
    u8 pad_700[0xBD8 - 0x700];
    u8 *wBD8;                  /* 0xBD8 */
    u8 pad_BDC[0x1210 - 0xBDC];
    u32 buttons;               /* 0x1210 */
    u8 pad_1214[0x1220 - 0x1214];
    s32 w1220;                 /* 0x1220 */
    u8 pad_1224[0x1430 - 0x1224];
    u8 *w1430;                 /* 0x1430 */
    u8 pad_1434[0x16B0 - 0x1434];
    s32 mode;                  /* 0x16B0 */
    u8 pad_16B4[0x25C0 - 0x16B4];
    u8 *moby;                  /* 0x25C0 */
    s32 state;                 /* 0x25C4 */
    u8 pad_25C8[0x25E9 - 0x25C8];
    u8 b25E9;                  /* 0x25E9 */
    u8 pad_25EA[0x25ED - 0x25EA];
    u8 b25ED;                  /* 0x25ED */
    u8 pad_25EE[0x2874 - 0x25EE];
    s16 h2874;                 /* 0x2874 */
    u8 pad_2876[0x28BC - 0x2876];
    s32 wait;                  /* 0x28BC */
} Hero_00381720;
extern Hero_00381720 hero_00381720;
extern struct WeaponRow weapon_table_l01[];
extern u8 item_weapon_rows[];
extern vu0_v4 camera_forward;
extern vu0_v4 camera_position_00381720;
extern u8 *ball_touched_mobys_00381720[];
extern u8 ryno_fire_rumble_pattern[];
/* Small data as retail addresses them (docs/build/globals.md), as the sibling declares `qwack_muzzle_offset`:
   without .sdata on `zero_vector` 321 diff, on `ryno_muzzle_offset` 203, without the size hint 201. */
extern vu0_v4 zero_vector_00381720 __attribute__((section(".sdata")));
extern Slot_00381720 light_slots_00381720[];
extern u8 ryno_muzzle_offset_00381720[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DDCE0_00381720, 8");
extern s32 level_custom_gravity;
extern s32 game_mode_current;
extern s32 ryno_volley_fired;
extern s32 ryno_warp_timer;
extern struct { u8 pad[0x18]; u8 *moby; } D_L01_001EAA00_00381720;
/* The pad block behind $gp slot `hero_pad` (the file's D_001D52FC_sda names only the 0x1A0 mask):
   one alias for all three reads, as src/levels/03_starship_phoenix/L03_00397698.c does. */
extern struct { u8 pad[0x1A0]; u32 mask; u32 w1A4; } *D_001D52FC_sda_00381720;

/* Returns the current weapon table row of item 0x97, the RY3NO. */
static __inline__ struct WeaponRow *row_00381720(void)
{
    return weapon_table_l01 + item_weapon_rows[0x97];
}

/* Update for the RY3NO: marks the targets in front of the hero, fires a volley of 8 or 16
   missiles (by weapon level) when the fire button allows it, and handles the muzzle flash light,
   rumble and firing sounds. */
void ryno_update(u8 *weapon) {
    extern s32 timer_tick_seconds(void *);
    extern void hero_change_state(s32, s32);
    extern s32 timer_tick(void *);
    extern void timer_tick_short(void *);
    extern void moby_anim_blend_flags(void *, s32, s32, s32, s32);
    extern void vec_scale(void *, void *, f32);
    extern void zero_qwords(void *, s32);
    extern void ReleaseDeadOrExpiredSlots(void *);
    /* The prototype of the sibling callers L01_0031E788.c, L01_0032C6B8.c, L01_002F7800.c, L01_003BE598.c:
       the 4th and 5th float arguments after the four int ones, so expand_call loads $f15 after $t1, where
       sched2 keeps retail's mov.s $f15, $f13. */
    extern u8 *gun_aim_target(void *, void *, f32, f32, f32, void *, s32, s32, s32, f32, f32, s32, void *, s32, s32, s32);
    extern f32 vec_distance(void *, void *);
    extern void target_mark_draw(void *, void *, s32);
    extern f32 angle_add(f32, f32);
    extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    extern s32 ammo_get(s32);
    extern void hero_fire_anim(s32);
    extern s32 ball_damage(void *centre, f32 radius, s32 kinds, void *skip, s32 extra);
    extern f32 *moby_damage_record(void *);
    extern s32 moby_is_class_500_to_540(void *);
    extern void ryno_muzzle_smoke(void *);
    extern void moby_anim_blend(void *, s32, s32, s32);
    extern s32 rumble_start(void *, s32);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern void gravity_up(void *, void *);
    extern s32 moby_play_sound(s32, s32, void *);
    extern s32 class_sound_play(s32, s32, void *, s32);
    extern u8 *target_next_unclaimed(void *, void *, s32, s32 *, s32);
    extern void target_claim(void *, void *, s32);
    extern u8 *ryno_missile_spawn_00381720(void *, void *, void *, void *, f32, f32, f32, f32);
    extern u8 *ryno_missile_v2_spawn(void *, void *, f32, f32, f32, f32, void *, void *, void *, s32);
    extern s32 ammo_use(s32, s32);
    extern void rumble_stop(s32, s32);
    extern void hero_fire_stop(void);
    extern s32 light_add_floats(void *, f32, f32, f32, f32, f32);
    extern void light_remove(s32);
    extern void draw_callback_add(void *, void *);
    extern void ryno_warp(u8 *a0);
    vu0_v4 aim;
    vu0_v4 from;
    vu0_v4 marker_pos;
    u8 *targets[32];
    s32 target_count;
    s32 best;
    s32 claimed;
    s32 missile_count;
    RynoVars *vars;
    u8 *target;
    u8 *other;
    u8 *missile;
    f32 *rec;
    f32 *damage_record;
    Slot_00381720 *light_slot;
    s32 can_fire;
    s32 max_targets;
    s32 near_count;
    s32 i;
    s32 j;
    s32 k;
    s32 first;
    u32 level;
    f32 range;
    f32 distance;
    f32 aim_height;
    f32 c0, c1, c2;

    vars = *(RynoVars **)(weapon + 0x68);
    if (weapon[0x20] == 0) {
        vars->glow = 0;
        vars->light = -1;
        vars->target = 0;
        vars->w20 = 0;
        weapon[0x20] = 1;
        vars->sound = -1;
    }
    timer_tick_seconds(vars);
    if (hero_00381720.state == 1) {
        hero_change_state(0x1D, 1);
    }
    can_fire = 1;
    if (hero_00381720.state == 0x1D) {
        if (timer_tick(&hero_00381720.wait) == 0) {
            can_fire = 0;
        }
    } else {
        hero_00381720.wait = 0x21;
    }
    if (hero_00381720.w1430 != 0) {
        hero_00381720.wBD8 = hero_00381720.w1430;
    }
    level = row_00381720()->level;
    if (level == 3) {
        *(s16 *)(weapon + 0x7C) = 7;
    }
    if (level == 2) {
        *(s16 *)(weapon + 0x7C) = 6;
    } else if (level == 1) {
        *(s16 *)(weapon + 0x7C) = 4;
    }
    if (weapon[0x42] == weapon[0x43] && (weapon[0x60] & 2)) {
        moby_anim_blend_flags(weapon, 1, 0, 2, 0);
    }
    vars->w20 = 0;
    if (hero_00381720.h2874 != 0) {
        vec_scale(&aim, weapon + 0xD0, -1.0f);
    } else if (hero_00381720.mode == 1) {
        *(Q_00381720 *)&aim = *(Q_00381720 *)&camera_forward;
    } else {
        *(Q_00381720 *)&aim = *(Q_00381720 *)&hero_00381720.v6F0;
    }
    vec_scale(&from, hero_00381720.moby + 0xE0, 0.75f);
    vec_add_ba(&from, &hero_00381720.v80, &from);
    target_count = 0;
    zero_qwords(targets, 0x80);
    ReleaseDeadOrExpiredSlots(weapon);
    best = -1;
    range = 48.0f;
    level = row_00381720()->level;
    if (level >= 4) {
        range = 60.0f;
    }
    if (level_custom_gravity != 0) {
        range = 20.0f;
    }
    max_targets = 8;
    if (level != 0) {
        max_targets = 0x10;
    }
    if (level >= 4) {
        gun_aim_target(weapon + 0x10, &aim, 4.712389f, 1.3962634f, range, &target_count, (s32)targets, max_targets, 0, 1.3962634f, 1.2217305f, 1, &best, 1, -1, 0);
        if (max_targets < target_count) {
            target_count = max_targets;
        }
    } else {
        gun_aim_target(weapon + 0x10, &aim, 0.43633232f, 0.43633232f, range, &target_count, (s32)targets, max_targets, 0, 0.78539819f, 0.78539819f, 1, &best, 1, -1, 0);
        if (max_targets < target_count) {
            target_count = max_targets;
        }
        i = 0;
        if (target_count > 0) {
            /* The mark loop as the rac2 twin writes it (UpdateLockOnWeapon, func_L00_003C8A90 in rac2's
               src/levels/shared/L00_003C6298-charge-g8.c). With no copied entry test, combine has
               nothing to merge `i = 0` into, so its REG_EQUAL note reaches local-alloc, whose
               update_equiv_regs doubles i's live length (docs/contributing/LESSONS.md, "Doubled live
               lengths"); global then allocates the list pointer giv before i: $s1 and $s3 as retail. */
            do {
                if (hero_00381720.w1430 == 0) {
                    distance = vec_distance(&camera_position_00381720, targets[i] + 0x10) / 150.0f;
                    target_mark_draw(&marker_pos, targets[i], 0);
                    if (i == 0) {
                        vars->spin = angle_add(vars->spin, 0.034906585f);
                    }
                    reticle_marker_add(0, weapon, 0xFF0FFF0F, &marker_pos, 0x26, -1, 4, fabs_asm(0.9f - distance * 0.65f), -vars->spin, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
                }
                i++;
            } while (i < target_count);
        }
    }
    target = 0;
    if (game_mode_current == 0) {
        if (vars->rate != 0.0f && ammo_get(-1) != 0) {
            goto tail;
        }
        if (hero_00381720.b25ED != 0) {
            goto tail;
        }
        if (weapon[0x42] >= 2) {
            goto tail;
        }
        if ((D_001D52FC_sda_00381720->mask & hero_00381720.buttons) == 0) {
            goto tail;
        }
        if (hero_00381720.w1220 < 0x13) {
            goto tail;
        }
        if (can_fire == 0) {
            goto tail;
        }
        if (hero_00381720.w1430 != 0) {
            hero_00381720.wBD8 = hero_00381720.w1430;
        }
        if (ammo_get(-1) != 0) {
            vu0_v4 pos, dir, muzzle, off, side;

            hero_fire_anim(-1);
            vec_scale(&pos, weapon + 0xD0, -1.0f);
            vec_add_ab(&pos, &pos, weapon + 0x10);
            vec_scale(&dir, weapon + 0xC0, 0.275f);
            vec_add_ab(&pos, &pos, &dir);
            near_count = ball_damage(&pos, 1.0f, 1, hero_00381720.moby, 0);
            if (near_count != 0) {
                for (j = 0; j < near_count; j++) {
                    other = ball_touched_mobys_00381720[j];
                    rec = moby_damage_record(other);
                    if (other[0x31] == 0 || *(s16 *)(other + 0x32) <= 0 || other == 0 || other[0x20] == 0xFE || other[0x20] == 0xFD || rec == 0) {
                        continue;
                    }
                    if (!(0.0f < rec[0]) && moby_is_class_500_to_540(other) == 0) {
                        continue;
                    }
                    if (*(u8 **)(other + 0x24) == 0 || (*(u8 **)(other + 0x24))[0x46] != 5) {
                        target = D_L01_001EAA00_00381720.moby;
                        vars->target = target;
                        break;
                    }
                }
            }
            vars->glow = 12;
            ryno_muzzle_smoke(weapon);
            aim_height = 0.0f;
            moby_anim_blend(weapon, 2, 0, 0);
            vars->sound = rumble_start(ryno_fire_rumble_pattern, 0);
            missile_count = 8;
            vec_rotate_by_matrix(&muzzle, ryno_muzzle_offset_00381720, weapon + 0xC0);
            vec_add_ba(&muzzle, weapon + 0x10, &muzzle);
            if (row_00381720()->level != 0) {
                missile_count = 0x10;
            }
            *(Q_00381720 *)&off = *(Q_00381720 *)&zero_vector_00381720;
            if (row_00381720()->level >= 4) {
                vec_scale(&off, hero_00381720.moby + 0xC0, 10.0f);
                gravity_up(&hero_00381720.v80, &side);
                vec_scale(&side, &side, 3.0f);
                vec_add_ba(&off, &hero_00381720.vE0, &off);
                vec_add_ab(&off, &off, &side);
            }
            if (row_00381720()->level != 0) {
                moby_play_sound(3, 0, weapon);
                if (row_00381720()->level >= 4) {
                    class_sound_play(1, 0, hero_00381720.moby, 500);
                }
            } else {
                moby_play_sound(1, 0, weapon);
            }
            for (k = 0; k < missile_count; k++) {
                first = row_00381720()->level >= 4 && k == 0;
                if (target == 0) {
                    claimed = 0;
                    target = target_next_unclaimed(weapon, targets, target_count, &claimed, -1);
                    if (target != 0) {
                        if (claimed != 0) {
                            target_claim(weapon, target, 0x11);
                        }
                    } else {
                        target = targets[0];
                    }
                }
                if (target != 0) {
                    damage_record = moby_damage_record(target);
                    if (damage_record != 0) {
                        aim_height = damage_record[4];
                    }
                }
                if (row_00381720()->level >= 4) {
                    hero_00381720.wBD8 = 0;
                    target = 0;
                }
                if (hero_00381720.wBD8 != 0) {
                    if (row_00381720()->level != 0) {
                        missile = ryno_missile_v2_spawn(weapon, &muzzle, aim_height, 2.0f, 5.0f, 0.6f, hero_00381720.wBD8, &zero_vector_00381720, &off, first);
                    } else {
                        missile = ryno_missile_spawn_00381720(weapon, &muzzle, hero_00381720.wBD8, &zero_vector_00381720, aim_height, 2.0f, 5.0f, 0.6f);
                    }
                } else if (row_00381720()->level != 0) {
                    missile = ryno_missile_v2_spawn(weapon, &muzzle, aim_height, 2.0f, 5.0f, 0.6f, target, &zero_vector_00381720, &off, first);
                } else {
                    missile = ryno_missile_spawn_00381720(weapon, &muzzle, target, &zero_vector_00381720, aim_height, 2.0f, 5.0f, 0.6f);
                }
                if (missile != 0) {
                    *(u8 **)(missile + 0xB8) = weapon;
                }
                target = 0;
            }
            /* Identical arms: retail reads the weapon level here and never uses it, the dead load jump2's
               cross-jump leaves (docs/wiki/Matching-Patterns.md, "A dead test whose arms do the same
               thing": case 22 of func_003B4218 in src/boot_elf/text/3B4218.c, NTSC-U func_003AE8A8; rac2
               src/pal/levels/shared/L00_002B2230-own.c). Only the store is in the arms: the call and the
               flag follow unconditionally, as in the rac2 twin (weapon_spend_ammo(-1, 1); fire_held = 1),
               so sched2 schedules them in the join block, after the store as retail. */
            if (row_00381720()->level != 0) {
                ryno_warp_timer = 8;
            } else {
                ryno_warp_timer = 8;
            }
            ammo_use(-1, 1);
            ryno_volley_fired = 1;
        } else if ((D_001D52FC_sda_00381720->w1A4 & hero_00381720.buttons) != 0 || ryno_volley_fired == 1) {
            moby_play_sound(2, 0, weapon);
            ryno_volley_fired = 0;
        }
        if (((D_001D52FC_sda_00381720->mask & hero_00381720.buttons) == 0 || hero_00381720.b25E9 == 0) && vars->sound >= 0) {
            rumble_stop(vars->sound, 0);
            vars->sound = -1;
            hero_fire_stop();
        }
        if (row_00381720()->level == 0) {
            vars->rate = 1.0f / row_00381720()->shots_per_second;
        } else {
            vars->rate = 1.0f / row_00381720()->shots_per_second * 1.3f;
        }
    }
tail:
    if (weapon[0x42] == weapon[0x43] && (weapon[0x60] & 2)) {
        moby_anim_blend_flags(weapon, 1, 0, 2, 0);
    }
    if (weapon[0x42] != 2 && vars->glow > 0) {
        vu0_v4 spot, flash, ofs;

        if (vars->glow > 10) {
            f32 x = (f32)(12 - vars->glow);
            c0 = x * 0.5f;
            c2 = x * 0.8f * 0.5f;
            c1 = x * 0.5f * 0.5f;
        } else {
            f32 x = (f32)vars->glow;
            c2 = x * 0.8f * 0.1f;
            c0 = x * 0.1f;
            c1 = x * 0.5f * 0.1f;
        }
        /* The muzzle point in each arm, as the rac2 twin writes it (UpdateLockOnWeapon, rac2's
           src/levels/shared/L00_003C6298-charge-g8.c): jump2 cross-jumps the three tails after sched2,
           so retail calls `vec_rotate_by_matrix` once here; written once after the if/else it gives 111 diff. */
        if (hero_00381720.h2874 != 0) {
            vec_scale(&flash, weapon + 0xD0, -1.0f);
            vec_rotate_by_matrix(&spot, ryno_muzzle_offset_00381720, weapon + 0xC0);
            vec_add_ba(&spot, weapon + 0x10, &spot);
        } else if (hero_00381720.mode == 1) {
            *(Q_00381720 *)&flash = *(Q_00381720 *)&camera_forward;
            vec_rotate_by_matrix(&spot, ryno_muzzle_offset_00381720, weapon + 0xC0);
            vec_add_ba(&spot, weapon + 0x10, &spot);
        } else {
            *(Q_00381720 *)&flash = *(Q_00381720 *)&hero_00381720.v6F0;
            vec_rotate_by_matrix(&spot, ryno_muzzle_offset_00381720, weapon + 0xC0);
            vec_add_ba(&spot, weapon + 0x10, &spot);
        }
        vec_add_ab(&spot, &spot, &flash);
        vec_scale(&ofs, hero_00381720.moby + 0xE0, 0.3f);
        vec_add_ab(&spot, &spot, &ofs);
        if (vars->light == -1) {
            vars->light = light_add_floats(&spot, 8.0f, 0.0f, c0, c2, c1);
        } else {
            light_slot = &light_slots_00381720[vars->light];
            *(Q_00381720 *)&light_slot->pos = *(Q_00381720 *)&spot;
            light_slot->pos.w = 8.0f;
            light_slot->f0 = c0;
            light_slot->f4 = c2;
            light_slot->f8 = c1;
        }
        timer_tick_short(&vars->glow);
    } else if (vars->light != -1) {
        light_remove(vars->light);
        vars->light = -1;
        vars->glow = 0;
    }
    if (timer_tick(&ryno_warp_timer) == 0) {
        draw_callback_add(ryno_warp, weapon);
    }
}
/* localdecomp:end func_L01_00381720 */

/* localdecomp:start func_L01_00382500 */
#include "vu0.h"
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void ryno_warp_draw(s32 a0, s32 a1, s32 alpha);
extern u8 ryno_muzzle_offset[8];
__asm__(".extern D_L01_001DDCE0, 8");
extern s32 ryno_warp_timer;

/* Draw callback that puts the RY3NO's warp effect at the muzzle, fading out as the firing timer
   `ryno_warp_timer` runs down. */
void ryno_warp(u8 *weapon) {
    vu0_v4 muzzle;

    vec_rotate_by_matrix(&muzzle, ryno_muzzle_offset, weapon + 0xC0);
    vec_add_ab(&muzzle, weapon + 0x10, &muzzle);
    ((void (*)(void *, s32, s32, f32, f32, f32, f32))ryno_warp_draw)(&muzzle, 0x78, ryno_warp_timer * 5, 1.0f, 0.0f, 0.0f, 0.9f);
}
/* localdecomp:end func_L01_00382500 */

/* localdecomp:start func_L01_00382578 */


__asm__(".extern D_L01_001DDCF0, 4");
__asm__(".extern D_L01_001DDCF8, 4");
__asm__(".extern D_L01_001DDCFC, 4");
__asm__(".extern D_L01_001DDD00, 4");
__asm__(".extern D_L01_001DDD04, 4");
__asm__(".extern D_L01_001DDD08, 4");
__asm__(".extern D_L01_001DDD0C, 4");
__asm__(".extern D_L01_001DDD10, 4");
__asm__(".extern D_L01_001DDD14, 4");
__asm__(".extern D_L01_001DDD18, 4");
__asm__(".extern D_L01_001DDD1C, 4");
__asm__(".extern D_L01_001DDD20, 4");
__asm__(".extern D_L01_001DDD24, 4");
__asm__(".extern D_L01_001DDD28, 4");
extern GsBufferAddresses gs_buffer_addresses[];
extern ScreenSizeRecord screen_state[];
extern s32 ryno_warp_texture;
extern s32 ryno_warp_screen_color;
extern s32 ryno_warp_quad_blend_a;
extern s32 ryno_warp_quad_blend_b;
extern s32 ryno_warp_quad_blend_c;
extern s32 ryno_warp_quad_blend_d;
extern s32 ryno_warp_screen_blend_a;
extern s32 ryno_warp_screen_blend_b;
extern s32 ryno_warp_screen_blend_c;
extern s32 ryno_warp_screen_blend_d;
extern s32 ryno_warp_screen_u0;
extern s32 ryno_warp_screen_v0;
extern s32 ryno_warp_screen_u1;
extern s32 ryno_warp_screen_v1;

extern void gs_alpha_blend_state_add(void);
extern void packet_set_gs_register(s32 reg, long value);
extern void append_fullscreen_setup_strips(void);
extern long fx_tex0(s32);
extern void fx_screen_rect_textured(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3, long c, long d);

/* Draws the RY3NO's full-screen warp: four mirrored quads of one texture with the given alpha,
   then a full-screen pass textured from `fx_tex0`(-7), with depth writes off meanwhile. The
   first two arguments are not used. */
void ryno_warp_draw(s32 a0, s32 a1, s32 alpha) {
    GsBufferAddresses *depth_info;
    ScreenSizeRecord *screen;
    s32 color;
    long texture;

    gs_alpha_blend_state_add();
    depth_info = gs_buffer_addresses;
    packet_set_gs_register(0x4E, (long)(depth_info->w8 >> 13) | 0x1000000 | 0x100000000L);
    packet_set_gs_register(0x42, (long)ryno_warp_quad_blend_a | ((long)ryno_warp_quad_blend_b << 2) | ((long)ryno_warp_quad_blend_c << 4)
                  | ((long)ryno_warp_quad_blend_d << 6) | (0x80L << 32));
    append_fullscreen_setup_strips();
    texture = fx_tex0(ryno_warp_texture);
    screen = screen_state;
    color = (alpha << 24) | 0x7F7F7F;
    fx_screen_rect_textured(0, 0, (s32)(screen->h150 * 0.5f), (s32)(screen->h152 * 0.5f), 0, 0, 255, 255, color, texture);
    fx_screen_rect_textured(screen->h150, 0, -(s32)(screen->h150 * 0.5f), (s32)(screen->h152 * 0.5f), 0, 0, 255, 255, color, texture);
    fx_screen_rect_textured(0, screen->h152, (s32)(screen->h150 * 0.5f), -(s32)(screen->h152 * 0.5f), 0, 0, 255, 255, color, texture);
    fx_screen_rect_textured(screen->h150, screen->h152, -(s32)(screen->h150 * 0.5f), -(s32)(screen->h152 * 0.5f), 0, 0, 255, 255, color, texture);
    packet_set_gs_register(0x42, (long)ryno_warp_quad_blend_a | ((long)ryno_warp_quad_blend_b << 2) | ((long)ryno_warp_quad_blend_c << 4)
                  | ((long)ryno_warp_quad_blend_d << 6) | (0x80L << 32));
    packet_set_gs_register(0x42, (long)ryno_warp_screen_blend_a | ((long)ryno_warp_screen_blend_b << 2) | ((long)ryno_warp_screen_blend_c << 4)
                  | ((long)ryno_warp_screen_blend_d << 6) | (0x80L << 32));
    fx_screen_rect_textured(0, 0, screen->h150, screen->h152, ryno_warp_screen_u0, ryno_warp_screen_v0, ryno_warp_screen_u1, ryno_warp_screen_v1, ryno_warp_screen_color, fx_tex0(-7));
    packet_set_gs_register(0x4E, 0x1000000 | (long)(depth_info->w8 >> 13));
}
/* localdecomp:end func_L01_00382578 */

LINKER_REMNANT("asm/levels", func_L01_00382888);

/* localdecomp:start func_L01_00382890 */

extern f32 ryno_smoke_fan_angle;
__asm__(".extern D_L01_001DDD4C, 4");
extern f32 ryno_smoke_position_jitter;
__asm__(".extern D_L01_001DDD50, 4");
extern s32 ryno_smoke_alpha;
__asm__(".extern D_L01_001DDD54, 4");
extern u8 ryno_muzzle_offset[8];
__asm__(".extern D_L01_001DDCE0, 8");
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_l01[];
extern f32 ryno_smoke_velocity_keep;
__asm__(".extern D_L01_001DDD60, 4");
extern f32 ryno_smoke_speed_min;
__asm__(".extern D_L01_001DDD64, 4");
extern f32 ryno_smoke_speed_max;
__asm__(".extern D_L01_001DDD68, 4");
extern f32 ryno_smoke_size_min;
__asm__(".extern D_L01_001DDD6C, 4");
extern f32 ryno_smoke_size_max;
__asm__(".extern D_L01_001DDD70, 4");
extern f32 ryno_smoke_growth;
__asm__(".extern D_L01_001DDD74, 4");

extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
typedef int u128_00382890 __attribute__((mode(TI)));
typedef struct { u8 p0[0x110]; u8 v110[0x250]; s32 f360; u8 p364[0x6C0 - 0x364]; u8 v6C0[0x10]; u8 v6D0[0x10]; } H_00382890;
extern H_00382890 hero_00382890;
extern u8 *particle_type_textures[];

/* Spawns the RY3NO's firing effects at the muzzle: ten fire streaks fanned around the hero's
   aim, then ten smoke embers that also carry some of the hero's velocity. */
void ryno_muzzle_smoke(u8 *weapon) {
    extern void vec_rotate_axis(void *, void *, void *, f32);
    extern f32 angle_add(f32, f32);
    extern void vec_scale(u128_00382890 *, u128_00382890 *, f32);
    extern u8 *func_L01_004660F8(void *, void *);
    extern void quaternion_from_axis_angle(void *, void *, f32);
    extern void quat_rotate_vec(void *, void *, void *);
    extern u8 *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    vu0_v4 rotation;
    vu0_v4 dir;
    vu0_v4 base_dir;
    vu0_v4 muzzle;
    vu0_v4 velocity;
    vu0_v4 spawn_pos;
    vu0_v4 carry_velocity;
    u8 *streak;
    u8 *ember;
    s32 i;
    f32 spread;
    s32 life;
    s32 spin;
    f32 size;
    vu0_v4 *c;
    s32 j;

    *(vu0_q *)&base_dir = 0;
    base_dir.x = 0.3f;
    base_dir.y = -1.0f;
    base_dir.w = 1.0f;
    j = 0x307F7F7F;
    vec_rotate_by_matrix(&muzzle, ryno_muzzle_offset, weapon + 0xC0);
    spread = 0.0f;
    vec_add_ab(&muzzle, weapon + 0x10, &muzzle);
    weapon[0xBC] = 5;
    vec_rotate_axis(&base_dir, hero_00382890.v6C0, hero_00382890.v6D0, 0.34906584f);
    dir = base_dir;
    for (i = 0; i < 10; i++) {
        spread = angle_add(spread, rand_range(0.0f, 0.62831855f));
        vec_scale((u128_00382890 *)&velocity, (u128_00382890 *)&dir, rand_range(0.120000005f, 0.36f));
        streak = func_L01_004660F8(&muzzle, &velocity);
        if (streak != 0) {
            c = (vu0_v4 *)(streak + 0x30);
            vec_scale((u128_00382890 *)&velocity, (u128_00382890 *)&dir, 0.75f);
            vec_add_ab(streak + 0x10, &muzzle, &velocity);
            *(vu0_v4 *)(streak + 0x20) = muzzle;
            c->w = 2.0f;
            *(f32 *)(streak + 0x1C) = 0.05f;
            *(f32 *)(streak + 0x2C) = 0.5f;
            *(s32 *)(streak + 0x4) = j;
            *(s32 *)(streak + 0xC) = j;
        }
        if (fabs_asm(spread) > 1e-5f) {
            quaternion_from_axis_angle(&rotation, hero_00382890.v6C0, spread);
            quat_rotate_vec(&dir, &base_dir, &rotation);
        }
    }
    vec_rotate_axis(&base_dir, hero_00382890.v6C0, hero_00382890.v6D0, ryno_smoke_fan_angle * 0.017453292f);
    spread = 0.0f;
    dir = base_dir;
    qzero(&carry_velocity);
    if (hero_00382890.f360 != 0) {
        vec_scale((u128_00382890 *)&carry_velocity, (u128_00382890 *)hero_00382890.v110, 1.7f);
    }
    for (j = 0; j < 10; j++) {
        spread = angle_add(spread, rand_range(0.0f, 0.62831855f));
        vec_scale((u128_00382890 *)&velocity, (u128_00382890 *)&dir, rand_range(ryno_smoke_speed_min * 0.020000001f, ryno_smoke_speed_max * 0.020000001f));
        vec_add_ab(&velocity, &velocity, &carry_velocity);
        spin = rand_range_signed(1.0f, 2.0f);
        spawn_pos.x = muzzle.x + rand_range_signed(0.0f, ryno_smoke_position_jitter);
        spawn_pos.y = muzzle.y + rand_range_signed(0.0f, ryno_smoke_position_jitter);
        spawn_pos.z = muzzle.z + rand_range_signed(0.0f, ryno_smoke_position_jitter);
        size = rand_range(ryno_smoke_size_min, ryno_smoke_size_max);
        vec_sub_ab(&spawn_pos, &spawn_pos, &velocity);
        ember = particle_spawn_ember(&spawn_pos, &velocity, 10, ryno_smoke_alpha, 0x505070, spin,
                          size * 210000.0f, ryno_smoke_growth, ryno_smoke_velocity_keep, 0.0f, 0.0f);
        if (ember != 0) {
            { s32 none = (weapon_table_l01 + item_weapon_rows[0x97])->level == 0; ember[2] = none ? particle_type_textures[0x5B][1] : particle_type_textures[0x5B][0]; }
        }
        if (fabs_asm(spread) > 1e-5f) {
            quaternion_from_axis_angle(&rotation, hero_00382890.v6C0, spread);
            quat_rotate_vec(&dir, &base_dir, &rotation);
        }
    }
}
/* localdecomp:end func_L01_00382890 */

/* localdecomp:start func_L01_00382CF8 */
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/moby.h"
typedef int Q_00382CF8 __attribute__((mode(TI)));
typedef vu0_v4 V_00382CF8;
typedef struct {
    V_00382CF8 vel;         /* 0x00 */
    s32 owner;              /* 0x10 */
    f32 damage;             /* 0x14 */
    u8 pad_18[0x24 - 0x18];
    s32 age;                /* 0x24 */
    s32 unk_28;
    s32 flags;              /* 0x2C */
    u8 pad_30[4];
    void *homing;           /* 0x34 */
    s32 shadow;             /* 0x38 */
    s32 kind;               /* 0x3C */
} SuckShotVars;
typedef struct SuckShotMoby {
    u8 pad_0[0x10];
    V_00382CF8 pos;
    u8 state;
    u8 pad_21[3];
    struct MobyClass *pclass;
    u8 pad_28[4];
    f32 scale;
    u8 pad_30[0x68 - 0x30];
    SuckShotVars *pvar;
    u8 pad_6C[0xAA - 0x6C];
    s16 oclass;
} SuckShotMoby;
typedef struct {
    V_00382CF8 v;
    s32 moby;
    u8 pad_14[4];
    u8 b18;
    u8 b19;
    s16 oclass;
    u8 pad_1C[0x30 - 0x1C];
} SuckShotDamage;
typedef struct {
    u8 pad_0[0x18];
    SuckShotMoby *moby;
    u8 pad_1C[4];
    V_00382CF8 pos;
    u8 pad_30[0x10];
    V_00382CF8 normal;
} Hit_00382CF8;
extern Hit_00382CF8 coll_result;
extern V_00382CF8 coll_hit_point_l01;
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_l01[];
extern void ball_damage_pushed(void *, void *, s32, s32, s32, s32, f32, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void moby_rotate_about_point(void *, void *, f32, f32, f32);
extern void projectile_curve_update(s32, void *, s32);
extern void target_mark_draw(void *, void *, s32);
extern void vec_set_length(void *, void *, f32);
extern f32 vec_length(void *);
extern void vec_copy_unless_flag(void *, void *);
extern void suck_shot_trail(void *, void *, void *);
extern void damage_info_fill(void *, s32, s32, f32, void *);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void suck_shot_ricochet(f32 *);
extern void vec_reflect(void *, void *, void *);
extern s32 rand_below(s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern s32 ammo_crate_pick(void *, s32 *);
extern void ammo_pickup_spawn(void *, s32, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void blast_pieces_spawn(void *, void *, s32, f32, f32, s32, s32, s32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern void vec_jitter(void *, f32);
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 colour_lerp(s32, s32, f32);
extern s32 particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern void projectile_curve_release(s32);
extern void moby_remove(void *);

/* Copies one quadword. */
static __inline__ void qcopy_00382CF8(void *d, void *s) {
    *(Q_00382CF8 *)d = *(Q_00382CF8 *)s;
}

/* Returns the current weapon table row of item 0x87, the Suck Cannon. */
static __inline__ struct WeaponRow *row_00382CF8(void) {
    return weapon_table_l01 + item_weapon_rows[0x87];
}

/* Update for the Suck Cannon's shot: grows it to full size, flies it (bending towards its homing
   target) and damages what it hits, ricocheting off walls in some cases. Once in state 1 it
   bursts according to the class it carries and removes itself. */
void func_L01_00382CF8(SuckShotMoby *shot) {
    extern s32 ball_damage(void *, s32, void *, void *, f32);
    extern void vec_scale(void *, void *, f32);
    V_00382CF8 a, b, c;
    union {
        struct {
            V_00382CF8 dir, step, aim;
        } h;
        SuckShotDamage dmg;
    } u;
    V_00382CF8 v;
    SuckShotDamage d2;
    SuckShotVars *vars;
    s32 crate_class;
    s32 crate_count;
    s32 i;
    s32 j;
    s32 c1, c2;
    f32 angle, out_speed, h, z, width, duration;

    vars = shot->pvar;
    /* A shot that has flown for 151 frames gives up. */
    if (++vars->age >= 0x97) {
        ball_damage_pushed(shot, &shot->pos, vars->flags, 0, 1, 0, 0.6f, vars->damage, 0.0f);
        moby_set_state(shot, 1, -1);
    }
    shot->scale += shot->pclass->scale * 0.025f;
    if (shot->pclass->scale < shot->scale) {
        shot->scale = shot->pclass->scale;
    }
    switch (shot->state) {
    case 0: {
        a.x = 0.0f;
        a.y = 0.0f;
        a.z = 0.5f;
        moby_rotate_about_point(shot, &a, 0.17453294f, 0.20943952f, 0.25132743f);
        qcopy_00382CF8(&b, &shot->pos);
        projectile_curve_update(vars->shadow, vars, 0);
        vec_add_ab(&c, &shot->pos, &vars->vel);
        if (vars->homing != 0) {
            target_mark_draw(&u.h.aim, vars->homing, 0);
            vec_sub_ab(&u.h.dir, &u.h.aim, &c);
            vec_set_length(&u.h.step, &u.h.dir, 0.3f);
            vec_add_ab(&c, &c, &u.h.step);
            vec_set_length(vars, vars, vec_length(vars));
        }
        vec_copy_unless_flag(&shot->pos, &shot->pos);
        suck_shot_trail(shot, &c, &b);
        {
            u.dmg.moby = vars->owner;
            damage_info_fill(&u.dmg, vars->owner, vars->flags, vars->damage, vars);
            u.dmg.oclass = 0x1872;
            if (coll_line(&shot->pos, &c, 0, shot, &u.dmg) != 0 || coll_sphere_push(&shot->pos, 0, shot, 0.2f) != 0) {
                Hit_00382CF8 *h = &coll_result;
                SuckShotMoby *hit = h->moby;
                if (hit != 0) {
                    if ((s32)hit != vars->owner && hit->oclass != 0) {
                        qcopy_00382CF8(&v, &vars->vel);
                        vec_scale(&v, &v, 2.0f);
                        v.w = 5627.925f;
                        d2.moby = vars->owner;
                        damage_info_fill(&d2, vars->owner, vars->flags, vars->damage, &v);
                        d2.b19 = 1;
                        d2.oclass = 0x1872;
                        d2.b18 = 0;
                        ball_damage(&h->pos, 0, shot, &d2, 1.0f);
                        moby_set_state(shot, 1, -1);
                        return;
                    }
                } else if (row_00382CF8()->level == 0 || vars->kind == 500 || vars->kind == 0x1FF) {
                    qcopy_00382CF8(&v, &vars->vel);
                    vec_scale(&v, &v, 3.0f);
                    v.w = 5627.925f;
                    d2.moby = vars->owner;
                    damage_info_fill(&d2, vars->owner, vars->flags, vars->damage, &v);
                    d2.b19 = 1;
                    d2.oclass = 0x1872;
                    d2.b18 = 0;
                    ball_damage(&coll_hit_point_l01, 0, shot, &d2, 1.0f);
                    moby_set_state(shot, 1, -1);
                    return;
                } else {
                    suck_shot_ricochet((f32 *)&shot->pos);
                    vec_reflect(vars, vars, &h->normal);
                }
            }
        }
        qcopy_00382CF8(&shot->pos, &c);
        break;
    }
    case 1:
        if (vars->kind == 500 || vars->kind == 0x1872) {
            vec_set_length(&a, vars, -0.20000002f);
            func_L01_00451E78(shot, rand_below(3), 0.0f);
            func_L01_00451FE0(shot, 0x25, &a, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            vec_set_length(&a, vars, 0.20000002f);
            func_L01_00451FE0(shot, 0x25, &a, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            moby_play_sound(0, 0, shot);
        } else if (vars->kind == 0x1FF) {
            vec_set_length(&a, vars, -0.20000002f);
            ammo_crate_pick(shot, &crate_class);
            crate_count = ammo_crate_pick(shot, &crate_class);
            for (i = 0; i < crate_count; i++) {
                ammo_pickup_spawn(&shot->pos, crate_class, -1, 0);
            }
            func_L01_00451FE0(shot, 0x25, &a, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            vec_set_length(&a, vars, 0.20000002f);
            func_L01_00451FE0(shot, 0x25, &a, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            moby_play_sound(0, 0, shot);
        } else {
            if (row_00382CF8()->level >= 2) {
                explosion_spawn(&shot->pos, 0, 10, 10, 10, 10, 10, 1, 0.7f, 0.0f, 0.0f, 0.0f, 1, 1, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            } else if (rand_below(2)) {
                blast_pieces_spawn(shot, vars, 0, 0.0f, 0.0f, 4, 0, 0, 2.0f, 1.0f, 9.0f, 1.0f, 0.0f, -1, 0, 0, -1, 1, 0x1010001);
                for (i = 0; i < 20; i++) {
                    qcopy_00382CF8(&a, &shot->pos);
                    vec_jitter(&a, 0.25f);
                    a.z += 0.25f;
                    angle = rand_angle();
                    out_speed = rand_range(1.0f, 8.0f);
                    h = rand_range(2.0f, 6.0f);
                    vec_scale(&b, vars, rand_range(0.0f, 0.0f) * 0.020000001f);
                    b.x += fast_cos(angle) * (out_speed * 0.020000001f);
                    b.y += fast_sin(angle) * (out_speed * 0.020000001f);
                    b.z += h * 0.020000001f;
                    qcopy_00382CF8(&c, &b);
                    c.z -= 0.2f;
                    for (j = 9; j >= 0; j--) {
                        width = rand_range(0.5f, 1.5f);
                        b.w = width * 0.125f;
                        c.w = width * 0.065f;
                        vec_jitter(&a, 0.125f);
                        vec_jitter(&c, 0.010000001f);
                        c1 = colour_lerp(0x8000EEEE, 0x8000FF90, rand_range(0.0f, 1.0f));
                        c2 = colour_lerp(0xFFEE, 0xFFEE, rand_range(0.0f, 1.0f));
                        duration = rand_range(5.0f, 25.0f) * 5.0f + 2.0f;
                        particle_spawn_three_phase(&a, &b, &c, c1, c2, 8, 0x19, (s32)(duration / 6.0f), -1);
                    }
                }
            } else {
                explosion_spawn(&shot->pos, 0, 10, 10, 10, 10, 10, 1, 0.7f, 0.0f, 0.0f, 0.0f, 1, 1, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0xFF6340, 0xFF7F40, 0xFF2040, 0xFF8F40, 0x7F6440, 0x7FFFA060, 0x28FF0000, 0xFF6430, 0);
            }
        }
        projectile_curve_release(vars->shadow);
        moby_remove(shot);
        break;
    }
}
/* localdecomp:end func_L01_00382CF8 */

/* localdecomp:start func_L01_003837A8 */
/* Puts a Suck Cannon shot into state 1, so that it bursts on its next update. */
void suck_shot_burst(u8 *shot) {
    shot[0x20] = 1;
}
/* localdecomp:end func_L01_003837A8 */

/* localdecomp:start func_L01_003837B8 */
#include "vu0.h"
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) Vec_003837B8;
extern Vec_003837B8 camera_position_003837B8;
/* Throws twenty grey sparks from the point where a Suck Cannon shot ricochets, sprayed to the
   side facing the camera. */
void suck_shot_ricochet(f32 *position) {
    extern f32 fast_atan2(f32,f32);
    extern f32 rand_range(f32,f32);
    extern f32 rand_range_signed(f32,f32);
    extern f32 angle_add(f32,f32);
    extern void dir_from_angles_003837B8(void *,f32,f32,f32);
    extern void particle_spawn_ember_003837B8(void *,void *,s32,s32,s32,s32,f32,f32,f32,f32,f32);
    Vec_003837B8 to_camera,velocity,spawn;
    f32 view_yaw;
    s32 i;
    vec_sub_ab(&to_camera, &camera_position_003837B8, (Vec_003837B8 *)position);
    view_yaw=fast_atan2(to_camera.x,to_camera.y);
    for(i=19;i>=0;i--) {
        f32 speed=rand_range(0.5f,1.0f);
        s32 kind=(s32)rand_range_signed(1.0f,2.0f);
        f32 pitch, yaw;
        f32 scale=210000.0f;
        rand_range(0.1f,0.3f);
        pitch=rand_range(0.0f,1.3962634f);
        yaw=rand_range_signed(0.0f,1.3962634f);
        yaw=angle_add(view_yaw,yaw);
        dir_from_angles_003837B8(&velocity,speed*0.020000001f,yaw,pitch);
        spawn.x=position[0]+rand_range_signed(0.0f,0.2f);
        spawn.y=position[1]+rand_range_signed(0.0f,0.2f);
        spawn.z=position[2]+rand_range_signed(0.0f,0.2f);
        particle_spawn_ember_003837B8(&spawn,&velocity,25,127,0x7f7f7f,kind,rand_range(0.05f,0.2f)*scale,500.0f,1.0f,0.0f,1.0f);
    }
}
/* localdecomp:end func_L01_003837B8 */

/* localdecomp:start func_L01_003839C8 */
#include "structs/weapon.h"
#include "structs/moby.h"

typedef int u128_3839C8 __attribute__((mode(TI)));
typedef struct {
    u128_3839C8 start;      /* 0x00 */
    void *owner;            /* 0x10 */
    f32 speed;              /* 0x14 */
    u8 pad_18[8];
    f32 drag;               /* 0x20 */
    s32 unk_24;
    s32 unk_28;
    s32 flags;              /* 0x2C */
    u8 pad_30[4];
    s32 kind;               /* 0x34 */
    s32 shadow;             /* 0x38 */
    s32 target;             /* 0x3C */
} SuckShot_3839C8;
typedef struct {
    u8 pad_0[0x10];
    u128_3839C8 position;
    u8 state;
    u8 pad_21[3];
    struct MobyClass *pclass;
    u8 pad_28[4];
    f32 scale;
    u8 b30;
    u8 b31;
    s16 draw_dist;
    long d38;
    u8 pad_40[0x68 - 0x40];
    SuckShot_3839C8 *pvar;
    u8 pad_6C[0x98 - 0x6C];
    void *coll_record;
    u8 pad_9C[0xAA - 0x9C];
    s16 oclass;
    u8 pad_AC[0xF0 - 0xAC];
    u128_3839C8 rotation;
} MobyQ_3839C8;
typedef struct {
    u8 pad_0[0x25C0];
    MobyQ_3839C8 *body_moby;
} H_3839C8;

typedef struct {
    s32 w[0x2900 / 4];
} Hw_3839C8;
extern Hw_3839C8 hero;
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_l01[];
extern MobyQ_3839C8 *moby_spawn(s32 oclass, s32 a1);
extern s32 moby_set_class(void *moby, s32 target);
extern f32 vec_length(void *pvar);
extern void aim_bend_to_point(void *out, void *from, f32 speed, f32 range, f32 max_angle);
extern s32 projectile_curve_acquire(void *moby, s32 a1, f32 x, f32 y, f32 z);
extern void moby_update_bounds(void *moby);

/* suck_shot_spawn: spawns the Suck Cannon's shot, class 0x1872 given the model of what it took in at 0.7 of its class's scale */
MobyQ_3839C8 *suck_shot_spawn(f32 speed, void *owner, u128_3839C8 *start, u128_3839C8 *position, u128_3839C8 *rotation, s32 target, s32 kind) {
    MobyQ_3839C8 *m;
    SuckShot_3839C8 *shot;

    m = moby_spawn(0x1872, 0x80);
    if (m != 0) {
        m->b30 = 0xFF;
        m->draw_dist = 0xFF;
        m->b31 = 1;
        m->state = 0;
        shot = m->pvar;
        m->d38 = ((MobyQ_3839C8 *)hero.w[0x25C0 / 4])->d38;
        m->position = *position;
        m->rotation = *rotation;
        moby_set_class(m, target);
        shot->target = target;
        m->oclass = 0x1872;
        m->scale = m->pclass->scale * 0.7f;
        shot->start = *start;
        shot->owner = owner;
        shot->speed = speed;
        shot->drag = 0.15f;
        shot->kind = kind;
        if ((weapon_table_l01 + item_weapon_rows[0x87])->level >= 2) {
            shot->flags = 0x110000;
        } else {
            shot->flags = 0x10000;
        }
        if (hero.w[0x16B0 / 4] != 0) {
            aim_bend_to_point(shot, position, vec_length(shot), 30.0f, 0.34906584f);
        }
        shot->shadow = projectile_curve_acquire(m, 0, 1.0f, 1.0f, 1.0f);
        shot->unk_24 = 0;
        moby_update_bounds(m);
    }
    m->coll_record = 0;
    return m;
}
/* localdecomp:end func_L01_003839C8 */

/* localdecomp:start func_L01_00383BA0 */
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_l01[];
extern u8 hero_gravity_down[];
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern u8 *particle_type_textures[];
extern u8 *sparkle_textures[];
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(vu0_q *, vu0_q *, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern s32 func_0013D3E0(void);
extern void vec_jitter(void *, f32);
extern u8 *particle_spawn_ember_00383BA0(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern u8 *particle_spawn_fire_puff(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);

/* Leaves the Suck Cannon shot's trail between its old and new positions: a line of puffs (fewer
   and smaller from V2) and now and then a fiery one. */
void suck_shot_trail(void *shot, void *new_pos, void *old_pos) {
    vu0_v4 head, tail, velocity, point, step, smoke;
    u8 *vars;
    u8 *particle;
    u8 *fire_puff;
    s32 tint, count, i, level, life, spin, color, alpha;
    f32 size, distance, speed;

    *(vu0_q *)&head = *(vu0_q *)new_pos;
    *(vu0_q *)&tail = *(vu0_q *)old_pos;
    vars = *(u8 **)((u8 *)shot + 0x68);
    size = rand_range(0.75f, 1.0f) * 210000.0f;
    distance = vec_length(vars);
    count = (s32)(distance / 0.1f);
    *(vu0_q *)&point = *(vu0_q *)&tail;
    vec_sub_ab(&step, &head, &tail);
    vec_set_length(&step, &step, distance / (f32)count);
    level = weapon_table_l01[item_weapon_rows[0x87]].level;
    if (level >= 2) {
        count -= 5;
        size = rand_range(0.2f, 0.4f) * 210000.0f;
        if (count < 0) {
            count = 0;
        }
    }
    for (i = 0; i < count; i++) {
        spin = (s32)rand_range_signed(1.0f, 3.0f);
        speed = rand_range(0.1f, 0.2f) * 0.020000001f;
        vec_scale((vu0_q *)&velocity, (vu0_q *)hero_gravity_down, -speed);
        life = rand_int(12, 15);
        if (func_0013D3E0() & 2) {
            alpha = 95;
            color = 0x404040;
        } else {
            alpha = 79;
            color = 0x404050;
        }
        point.x += rand_range(0.35f, -0.35f);
        point.y += rand_range(0.35f, -0.35f);
        point.z += rand_range(0.35f, -0.35f);
        particle = particle_spawn_ember_00383BA0(&point, zero_vector, (life * 5 + 2) / 6, alpha, color, spin, size, 10000.0f, 1.0f, 0.0f, 0.0f);
        vec_add_ab(&point, &point, &step);
        if (particle) {
            particle[2] = level >= 2 ? *particle_type_textures[0x5B] : *particle_type_textures[0x17];
            if (alpha == 0x40) {
                particle[3] = 0x48;
            }
        }
    }
    if (*(s32 *)(vars + 0x30) < 50 && rand_below(2)) {
        vec_scale((vu0_q *)&smoke, (vu0_q *)vars, -0.04000000283122063f);
        vec_jitter(&smoke, 0.12000000476837158f);
        smoke.z += 0.06000000238418579f;
        tint = 0x7F80DFFF;
        if (rand_below(2)) {
            tint = 0x7F407FFF;
        }
        fire_puff = particle_spawn_fire_puff((u8 *)shot + 0x10, &smoke, tint, 255, rand_int(8, 17), 0, -1, -1, 0, 94500.0f);
        if (fire_puff) {
            *(f32 *)(fire_puff + 0x2C) = 0.0024f;
            fire_puff[2] = *sparkle_textures[0];
        }
    }
}
/* localdecomp:end func_L01_00383BA0 */

/* localdecomp:start func_L01_00383FB8 */
typedef struct {
    u8 pad0[0x6E0];
    vu0_v4 v6E0;
    vu0_v4 v6F0;
    u8 pad700[0x16B0 - 0x700];
    s32 w16B0;
    u8 pad16B4[0x25C0 - 0x16B4];
    u8 *body;
    s32 state;
    u8 pad25C8[0x2874 - 0x25C8];
    s16 h2874;
} Hero_00383FB8;
typedef struct {
    vu0_v4 pos;
    vu0_v4 v10;
    vu0_v4 right;
    vu0_v4 up;
    vu0_v4 fwd;
} RynoCameraAxes;
extern Hero_00383FB8 hero_00383FB8;
extern RynoCameraAxes camera_position_00383FB8;
extern vu0_v4 coll_hit_point_l01;
extern s16 projectile_moby_list[] __attribute__((section(".sdata")));
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_l01[];

/* Spawns a RY3NO missile (class 0x1873) at position, oriented from the camera, the weapon or the
   line to its target, and fills in its flight data. Returns the missile, or 0 if none could be
   spawned. */
u8 *ryno_missile_spawn(u8 *weapon, vu0_q *position, u8 *target, vu0_q *data) {
    extern void target_mark_draw(void *, void *, s32);
    extern void vec_scale(vu0_q *, vu0_q *, f32);
    extern void vec_set_length(void *, void *, f32);
    extern s32 coll_line(void *, void *, s32, void *, void *);
    extern void vec3_cross(void *, void *, void *);
    extern f32 rand_range(f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 rand_angle(void);
    extern void moby_update_bounds(void *);
    extern void func_L01_0044BE50(void *, short *, short);
    extern s32 projectile_curve_acquire(void *, s32, f32, f32, f32);
    vu0_v4 target_point, start, off1, off2, aim_point, to_aim;
    u8 *missile;
    u8 *vars;
    f32 *target_pos;
    u8 *axis_x, *axis_y, *axis_z;

    missile = (u8 *)moby_spawn(0x1873, 0x80);
    if (missile) {
        *(vu0_q *)(missile + 0x10) = *position;
        vars = *(u8 **)(missile + 0x68);
        missile[0x30] = 0xFF;
        *(u16 *)(missile + 0x32) = 0xFF;
        missile[0x31] = 1;
        *(u16 *)(missile + 0x34) |= 0x100;
        missile[0x20] = 0;
        *(s32 *)(vars + 0x50) = -1;
        if (target) {
            target_mark_draw(&target_point, target, 0);
            *(u8 **)(vars + 0x10) = target;
        } else {
            qzero(&target_point);
        }
        if (hero_00383FB8.state == 0x1D) {
            axis_x = missile + 0xC0;
            axis_y = missile + 0xD0;
            axis_z = missile + 0xE0;
            *(vu0_q *)axis_x = *(vu0_q *)&camera_position_00383FB8.right;
            *(vu0_q *)axis_y = *(vu0_q *)&camera_position_00383FB8.up;
            *(vu0_q *)axis_z = *(vu0_q *)&camera_position_00383FB8.fwd;
            *(vu0_q *)(missile + 0x10) = *(vu0_q *)&camera_position_00383FB8.pos;
            vec_scale((vu0_q *)&start, (vu0_q *)&camera_position_00383FB8.fwd, -0.2f);
            vec_add_ba(missile + 0x10, missile + 0x10, &start);
            vec_scale((vu0_q *)&off1, (vu0_q *)&camera_position_00383FB8.up, -0.25f);
            vec_add_ba(missile + 0x10, missile + 0x10, &off1);
            vec_scale((vu0_q *)&off2, (vu0_q *)&camera_position_00383FB8.right, 0.0f);
            vec_add_ab(missile + 0x10, missile + 0x10, &off2);
            if (target) {
                vec_sub_ab(axis_x, &target_point, missile + 0x10);
                vec_set_length(axis_x, axis_x, 1.0f);
                vec3_cross(axis_y, axis_x, hero_00383FB8.body + 0xE0);
                vec_set_length(axis_y, axis_y, 1.0f);
                vec3_cross(axis_z, axis_y, axis_x);
            } else {
                vec_scale((vu0_q *)&aim_point, (vu0_q *)&camera_position_00383FB8.right, 30.0f);
                vec_add_ab(&aim_point, &camera_position_00383FB8.pos, &aim_point);
                if (coll_line(&camera_position_00383FB8.pos, &aim_point, 0, hero_00383FB8.body, 0)) {
                    aim_point = coll_hit_point_l01;
                }
                vec_sub_ab(&to_aim, &aim_point, missile + 0x10);
                vec_set_length(axis_x, &to_aim, 1.0f);
                vec3_cross(axis_y, axis_x, hero_00383FB8.body + 0xE0);
                vec_set_length(axis_y, axis_y, 1.0f);
                vec3_cross(axis_z, axis_y, axis_x);
            }
        } else if (hero_00383FB8.h2874 == 1) {
            vec_set_length(missile + 0xC0, weapon + 0xD0, -1.0f);
            vec_scale((vu0_q *)(missile + 0xD0), (vu0_q *)(weapon + 0xC0), -1.0f);
            *(vu0_q *)(missile + 0xE0) = *(vu0_q *)(weapon + 0xE0);
        } else if (hero_00383FB8.w16B0 == 1 && !target) {
            *(vu0_q *)(missile + 0xC0) = *(vu0_q *)&camera_position_00383FB8.right;
            *(vu0_q *)(missile + 0xD0) = *(vu0_q *)&camera_position_00383FB8.up;
            *(vu0_q *)(missile + 0xE0) = *(vu0_q *)&camera_position_00383FB8.fwd;
        } else if (target) {
            vec_sub_ab(missile + 0xC0, &target_point, missile + 0x10);
            vec_set_length(missile + 0xC0, missile + 0xC0, 1.0f);
            vec3_cross(missile + 0xD0, missile + 0xC0, hero_00383FB8.body + 0xE0);
            vec_set_length(missile + 0xD0, missile + 0xD0, 1.0f);
            vec3_cross(missile + 0xE0, missile + 0xD0, missile + 0xC0);
        } else {
            *(vu0_q *)(missile + 0xC0) = *(vu0_q *)&hero_00383FB8.v6F0;
            vec3_cross(missile + 0xD0, missile + 0xC0, &hero_00383FB8.v6E0);
            vec_set_length(missile + 0xD0, missile + 0xD0, 1.0f);
            vec3_cross(missile + 0xE0, missile + 0xD0, missile + 0xC0);
        }
        *(f32 *)(missile + 0xCC) = *(f32 *)(missile + 0xDC) = *(f32 *)(missile + 0xEC) = 0.0f;
        *(u8 **)(vars + 0xC) = weapon;
        *(f32 *)(vars + 0x1C) = rand_range(4.0f, 10.0f);
        *(f32 *)(vars + 0x20) = rand_range_signed(6.0f, 10.0f);
        *(f32 *)(vars + 0x18) = (weapon_table_l01 + item_weapon_rows[0x97])->shot_speed * 0.020000001f;
        *(f32 *)(vars + 0x28) = rand_angle();
        vars[0x27] = 1;
        vars[0x26] = 1;
        *(vu0_q *)(vars + 0x30) = *(vu0_q *)(missile + 0xC0);
        *(vu0_q *)(vars + 0x40) = *data;
        *(s16 *)(vars + 0x24) = 250;
        if (target) {
            target_pos = (f32 *)(target + 0x10);
            *(f32 *)vars = target_pos[0];
            *(f32 *)(vars + 4) = target_pos[1];
            *(f32 *)(vars + 8) = target_pos[2];
        }
        *(vu0_q *)&start = *(vu0_q *)(weapon + 0x10);
        start.z = ((f32 *)position)[2];
        if (coll_line(&start, position, 0, hero_00383FB8.body, 0)) {
            missile[0xBC] = 1;
            *(vu0_v4 *)(missile + 0x10) = coll_hit_point_l01;
        }
        moby_update_bounds(missile);
        func_L01_0044BE50(missile, projectile_moby_list, 31);
        *(s32 *)(vars + 0x54) = projectile_curve_acquire(missile, 0, 0.6f, 1.0f, 1.0f);
        *(f32 *)(missile + 0x2C) *= 2.5f;
    }
    return missile;
}
/* localdecomp:end func_L01_00383FB8 */

LINKER_REMNANT("asm/levels", func_L01_00384510);

/* localdecomp:start func_L01_00384518 */
#include "vu0.h"
#include "structs/weapon.h"
typedef vu0_v4 V_00384518;
typedef int Q_00384518 __attribute__((mode(TI)));
typedef struct RynoMissileTarget {
    u8 pad_0[0x10];
    V_00384518 pos;
    u8 state;
    u8 pad_21[0x31 - 0x21];
    u8 b31;
    u8 pad_32[0x34 - 0x32];
    u16 flags;
} RynoMissileTarget;
typedef struct {
    f32 aim_x, aim_y, aim_z;
    void *owner;             /* 0x0C */
    RynoMissileTarget *target;     /* 0x10 */
    u8 pad_14[4];
    f32 speed;               /* 0x18 */
    f32 turn;                /* 0x1C */
    f32 spin_rate;           /* 0x20 */
    s16 timer;               /* 0x24 */
    u8 pad_26;
    u8 trail;                /* 0x27 */
    f32 spin;                /* 0x28 */
    u8 pad_2C[4];
    Q_00384518 dir;         /* 0x30 */
    u8 pad_40[0x50 - 0x40];
    s32 sound;               /* 0x50 */
    s32 shadow;              /* 0x54 */
} RynoMissileVars;
typedef struct {
    u8 pad_0[0x10];
    Q_00384518 pos;
    u8 pad_20[0x34 - 0x20];
    u16 flags;
    u8 pad_36[0x68 - 0x36];
    RynoMissileVars *pvar;
    u8 pad_6C[0xAA - 0x6C];
    s16 oclass;
    u8 pad_AC[0xBC - 0xAC];
    u8 hit;
    u8 pad_BD[0xC0 - 0xBD];
    V_00384518 right;        /* 0xC0 */
    V_00384518 fwd;          /* 0xD0 */
    V_00384518 up;           /* 0xE0 */
    u8 pad_F0[8];
    f32 yaw;                 /* 0xF8 */
} RynoMissileMoby;
typedef struct {
    V_00384518 v;
    s32 moby;
    s32 flags;
    u8 b18;
    u8 b19;
    s16 oclass;
    f32 damage;
    s32 w20;
    u8 pad_24[0xC];
} RynoMissileDamage;
typedef struct {
    u8 pad_0[0x18];
    void *moby;
    s32 w1C;
    Q_00384518 pos;
    u8 pad_30[0x10];
    V_00384518 normal;
} Hit_00384518;
typedef struct {
    u8 pad_0[0x25C0];
    void *body;
} Hero_00384518;
extern Hit_00384518 coll_result_00384518;
extern V_00384518 coll_hit_point_l01_00384518;
extern V_00384518 camera_position_00384518;
extern Hero_00384518 hero_00384518;
extern u8 hero_position_00384518[];
typedef struct {
    u8 pad_0[0x20];
    u8 active;
    u8 pad_21[0x2C - 0x21];
    void *owner;
    u8 pad_30[0x80 - 0x30];
} Snd_00384518;
typedef struct {
    u8 pad_0[0xB0];
    Snd_00384518 snd[1];
} Sound_00384518;
extern Sound_00384518 sound_slots_base;
typedef struct { u8 b[0x80]; } Snd80_00384518;
extern Snd80_00384518 sound_slots_base_00384518[];
extern s16 projectile_moby_list[] __attribute__((section(".sdata")));
extern s32 carry_platform;

/* Copies one quadword. */
static __inline__ void qcopy_00384518(void *d, void *s) {
    *(Q_00384518 *)d = *(Q_00384518 *)s;
}

/* Update for a RY3NO missile: turns it towards its target, flies it, leaves its trail and checks
   for hits. It explodes on impact and is removed when it leaves the level, times out or gets too
   far away. */
void ryno_missile_update(RynoMissileMoby *missile) {
    extern void gravity_direction(void *, void *, s32);
    extern void vec_scale(Q_00384518 *, Q_00384518 *, f32);
    extern void ryno_missile_blast();
    extern void ryno_missile_v1_puffs();
    extern void ryno_missile_tail_point();
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(void *, void *);
    extern f32 *moby_damage_record(void *);
    extern void projectile_curve_update(s32, void *, s32);
    extern void vec3_cross(void *, void *, void *);
    extern void vec_set_length(void *, void *, f32);
    extern void quaternion_from_axis_angle(void *, void *, f32);
    extern void quat_rotate_vec(void *, void *, void *);
    extern f32 angle_add(f32, f32);
    extern f32 vec_distance(void *, void *);
    extern void target_mark_draw(void *, void *, s32);
    extern void RemoveMobyFromIndexList(void *, s16 *);
    extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
        s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
    extern void draw_callback_add(void *, void *);
    extern void ryno_missile_glow_draw(s32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern f32 vec3_dot(void *, void *);
    extern f32 raycast_down_height_front(void *, s32, s32, f32);
    extern s32 moby_play_sound(s32, s32, void *);
    extern void projectile_curve_release(s32);
    extern void moby_remove(void *);
    extern s32 timer_tick_short(s16 *);
    extern f32 vec_distance_xy(void *, void *);
    extern void sound_stop(s32);
    V_00384518 previous_pos;
    V_00384518 out[2];
    V_00384518 q;
    V_00384518 d;
    V_00384518 e;
    V_00384518 f;
    RynoMissileDamage damage_info;
    V_00384518 knock;
    V_00384518 level_up;
    V_00384518 impact_dir;
    void *direct_hit;
    RynoMissileVars *vars;
    RynoMissileTarget *target;
    f32 *record;
    s32 scorch;
    Snd_00384518 *sn;

    vars = missile->pvar;
    target = vars->target;
    *(Q_00384518 *)&previous_pos = missile->pos;
    direct_hit = 0;
    gravity_direction(&missile->pos, out, 1);
    if (hero_ground_carry_check() != 0) {
        vec_copy_unless_flag(&missile->pos, &missile->pos);
    }
    if (target != 0) {
        record = moby_damage_record(target);
        if (target->state == 0xFE || (target->state == 0xFD || (record != 0 && *record <= 0.0f) || (target->flags & 2) || target->b31 == 0)) {
            vars->target = 0;
            target = 0;
        }
    }
    projectile_curve_update(vars->shadow, &vars->dir, 0);
    *(Q_00384518 *)&missile->right = vars->dir;
    vec3_cross(&missile->fwd, &missile->right, out);
    vec_set_length(&missile->fwd, &missile->fwd, 1.0f);
    vec3_cross(&missile->up, &missile->fwd, &missile->right);
    if (target != 0) {
        vars->aim_x = out[1].x;
        vars->aim_y = out[1].y;
        vars->aim_z = out[1].z;
    }
    if (fabs_asm(vars->turn) > 0.0031f) {
        *(Q_00384518 *)&q = *(Q_00384518 *)&missile->right;
        quaternion_from_axis_angle(&d, &missile->fwd, vars->turn * 0.017453292f);
        quat_rotate_vec(&missile->right, &missile->right, &d);
        quat_rotate_vec(&missile->up, &missile->up, &d);
        quaternion_from_axis_angle(&d, &q, vars->spin);
        quat_rotate_vec(&missile->right, &missile->right, &d);
        quat_rotate_vec(&missile->fwd, &missile->fwd, &d);
        quat_rotate_vec(&missile->up, &missile->up, &d);
        quaternion_from_axis_angle(&d, &missile->right, vars->spin);
        quat_rotate_vec(&missile->fwd, &missile->fwd, &d);
        quat_rotate_vec(&missile->up, &missile->up, &d);
        vars->spin = angle_add(vars->spin, vars->spin_rate * 0.017453292f);
    }
    missile->right.w = missile->fwd.w = missile->up.w = 0.0f;
    if (target != 0) {
        vec_scale((Q_00384518 *)&q, (Q_00384518 *)&missile->right, vars->speed);
        vec_add_ab(&missile->pos, &missile->pos, &q);
        if (vec_distance(&target->pos, &missile->pos) < 5.0f) {
            target_mark_draw(&e, target, 0);
            vec_sub_ab(&d, &e, &missile->pos);
            vec_set_length(&q, &d, vars->speed);
            vec_add_ab(&missile->pos, &missile->pos, &q);
            vec_copy_unless_flag(&missile->pos, &missile->pos);
        }
    } else {
        vec_scale((Q_00384518 *)&q, (Q_00384518 *)&missile->right, vars->speed);
        vec_add_ab(&missile->pos, &missile->pos, &q);
    }
    if (((f32 *)&missile->pos)[0] < 2.0f || ((f32 *)&missile->pos)[0] > 1021.0f || ((f32 *)&missile->pos)[1] < 2.0f
        || ((f32 *)&missile->pos)[1] > 1021.0f || ((f32 *)&missile->pos)[2] < 2.0f || ((f32 *)&missile->pos)[2] > 1021.0f) {
        RemoveMobyFromIndexList(missile, projectile_moby_list);
        explosion_spawn(&missile->pos, 0, 7, 0, 0, 3, 3, 0, 0.2f, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0, carry_platform, 0xF78E38, 0xF76300, 0xFF7F40, 0xFF2000, 0xFF8F00,
                          0xFF6430, 0x7FFFA060, 0x28FF0000, 0xFF6430, 0);
        moby_remove(missile);
        return;
    }
    ryno_missile_tail_point((s32)missile, &d);
    if (++vars->trail >= 4) {
        draw_callback_add(ryno_missile_glow_draw, missile);
    }
    ryno_missile_v1_puffs((u8 *)missile, (Q_00384518 *)&previous_pos);
    *(Q_00384518 *)&e = missile->pos;
    vec_scale((Q_00384518 *)&f, (Q_00384518 *)out, -0.3f);
    vec_add_ab(&f, &missile->pos, &f);
    if (coll_line(&e, &f, 2, 0, 0) != 0) {
        vec_scale((Q_00384518 *)&e, (Q_00384518 *)out, 0.3f);
        vec_add_ab(&missile->pos, &coll_result_00384518.pos, &e);
    }
    damage_info.moby = (s32)missile;
    damage_info.flags = 0x1030000;
    damage_info.w20 = 1;
    damage_info.damage = (weapon_table_l01 + item_weapon_rows[0x97])->damage;
    if (missile->flags & 0x100) {
        *(Q_00384518 *)&knock = *(Q_00384518 *)&q;
    } else {
        knock.x = fast_cos(missile->yaw);
        knock.y = fast_sin(missile->yaw);
        knock.z = 0.0f;
    }
    knock.w = 5627.925f;
    knock.z = 1.5f;
    *(Q_00384518 *)&damage_info.v = *(Q_00384518 *)&knock;
    vec_set_length(&damage_info.v, &damage_info.v, 1.0f);
    damage_info.v.w = 5627.925f;
    damage_info.b18 = 3;
    damage_info.oclass = missile->oclass;
    damage_info.b19 = 1;
    if (coll_line(&previous_pos, &missile->pos, 0, hero_00384518.body, &damage_info) != 0) {
        if (coll_result_00384518.moby != 0) {
            if (coll_result_00384518.moby != hero_00384518.body && coll_result_00384518.moby != vars->owner) {
                direct_hit = missile;
                missile->hit = 2;
                missile->pos = coll_result_00384518.pos;
            }
        } else if (coll_result_00384518.w1C > 0) {
            missile->hit = 1;
            missile->pos = coll_result_00384518.pos;
        }
    }
    if (missile->hit != 0) {
        scorch = 1;
        qcopy_00384518(&missile->pos, &coll_result_00384518.pos);
        gravity_direction(&missile->pos, &level_up, 1);
        if (coll_result_00384518.moby != 0 && coll_result_00384518.w1C <= 0) {
            vec_sub_ab(&impact_dir, &camera_position_00384518, &missile->pos);
            vec_set_length(&impact_dir, &impact_dir, 1.0f);
        } else {
            vec_set_length(&impact_dir, &coll_result_00384518.normal, 1.0f);
            if (fabs_asm(vec3_dot(&impact_dir, &level_up)) >= 0.1f) {
                scorch = 0;
            }
        }
        if (scorch) {
            raycast_down_height_front(&missile->pos, 0, 0, 0.5f);
        }
        explosion_spawn(&missile->pos, 0, 7, 0, 0, 3, 3, 0, 0.2f, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0, carry_platform, 0xF78E38, 0xF76300, 0xFF7F40, 0xFF2000, 0xFF8F00,
                          0xFF6430, 0x7FFFA060, 0x28FF0000, 0xFF6430, 0);
        moby_play_sound(0, 0, missile);
        ryno_missile_blast((void *)missile, (Q_00384518 *)&level_up, direct_hit);
        RemoveMobyFromIndexList(missile, projectile_moby_list);
        projectile_curve_release(vars->shadow);
        moby_remove(missile);
        return;
    }
    if (timer_tick_short(&vars->timer) == 0 && !(vec_distance_xy(&missile->pos, hero_position_00384518) > 60.0f)) {
        return;
    }
    if (vars->sound != -1) {
        Snd80_00384518 *e = &sound_slots_base_00384518[vars->sound];
        if (*(void **)&e->b[0xDC] == missile && e->b[0xD0] != 0) {
            sound_stop(vars->sound);
        }
    }
    vars->sound = -1;
    RemoveMobyFromIndexList(missile, projectile_moby_list);
    projectile_curve_release(vars->shadow);
    moby_remove(missile);
}
/* localdecomp:end func_L01_00384518 */

/* localdecomp:start func_L01_00384E68 */
#include "structs/weapon.h"

typedef int u128_384E68 __attribute__((mode(TI)));
typedef struct {
    u8 pad_0[0x10];
    u128_384E68 position;
} Moby_384E68;

extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_l01[];
extern u8 ball_touched_mobys[];
extern void vec_scale(u128_384E68 *out, u128_384E68 *in, f32 scale);
extern s32 ball_damage(void *centre, f32 radius, s32 kinds, void *skip, s32 extra);
extern void blast_damage_apply(void *source, void *centre, void *mobys, s32 count, void *skip,
                              s32 flags, s32 a6, s32 a7, s32 a8, f32 damage, f32 push_out, f32 push_up);

/* ryno_missile_blast: the RY3NO V1 missile's blast: every moby within 4 u but the one it hit
   takes the row's splash damage (+0x70), pushed 4 out and 6 up */
void ryno_missile_blast(Moby_384E68 *missile, u128_384E68 *dir, void *hit) {
    u128_384E68 back;
    u128_384E68 centre;
    f32 splash;
    s32 count;

    vec_scale(&back, dir, -3.0f);
    /* item 0x97's current row: the RY3NO's */
    splash = (weapon_table_l01 + item_weapon_rows[0x97])->damage_more[0];
    count = ball_damage(&missile->position, 4.0f, 0x10, missile, 0);
    centre = missile->position;
    blast_damage_apply(missile, &centre, ball_touched_mobys, count, hit, 0x1010000, 3, 1, -1, splash, 4.0f, 6.0f);
}
/* localdecomp:end func_L01_00384E68 */

LINKER_REMNANT("asm/levels", func_L01_00384F40);

/* localdecomp:start func_L01_00384F48 */
#include "vu0.h"
extern u8 *particle_type_textures[];
extern u8 hero_gravity_down[];
extern s32 ryno_missile_puff_texture_type;
extern s32 ryno_missile_puff_texture_frame;
__asm__(".extern D_L01_001DDD80, 4");
__asm__(".extern D_L01_001DDD84, 4");
extern void vec_set_length(void *, void *, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern s32 func_0013D3E0(void);
extern u8 *particle_spawn_ember_00384F48(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* Spawns the RY3NO missile's smoke puffs, spaced evenly from its previous position to its
   present one. */
void ryno_missile_v1_puffs(u8 *missile, u128_384E68 *previous_pos) {
    u128_384E68 v[4];
    f32 flight_speed;
    s32 count, i, spin, life, color, alpha;
    f32 size, speed;
    u8 *particle;

    v[0] = *previous_pos;
    flight_speed = *(f32 *)(*(u8 **)(missile + 0x68) + 0x18);
    v[2] = v[0];
    count = (s32)(flight_speed / 0.1f) / 4;
    vec_sub_ab(&v[3], missile + 0x10, &v[0]);
    vec_set_length(&v[3], &v[3], flight_speed / count);
    for (i = 0; i < count; i++) {
        spin = rand_range_signed(1.0f, 3.0f);
        speed = rand_range(0.2f, 1.0f) * 0.020000001f;
        vec_scale(&v[1], (u128_384E68 *)hero_gravity_down, -speed);
        life = rand_int(30, 50);
        size = rand_range(200.0f, 1000.0f);
        if (func_0013D3E0() & 2) {
            alpha = 0x50;
            color = 0x404040;
        } else {
            alpha = 0x50;
            color = 0x7F7F7F;
        }
        particle = particle_spawn_ember_00384F48(&v[2], &v[1], (life * 5 + 2) / 6, alpha, color, spin, 21000.0f, size, 1.0f, 0.0f, 1.0f);
        vec_add_ab(&v[2], &v[2], &v[3]);
        if (particle) {
            particle[2] = particle_type_textures[ryno_missile_puff_texture_type][ryno_missile_puff_texture_frame];
            particle[3] = alpha == 0x40 ? 0x48 : 0x44;
        }
    }
}
/* localdecomp:end func_L01_00384F48 */

/* localdecomp:start func_L01_00385188 */
#include "vu0.h"
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 ryno_missile_tail_offset;
__asm__(".extern D_L01_001DDD88, 4");

/* Writes to a1 the point at local offset `ryno_missile_tail_offset` along the moby's x axis: where the RY3NO
   missile's exhaust glow goes. */
void ryno_missile_tail_point(s32 moby, void *out) {
    vu0_v4 offset;
    vu0_v4 local;

    *(vu0_q *)&local = 0;
    local.x = ryno_missile_tail_offset;
    local.w = 1.0f;
    *(vu0_q *)&offset = *(vu0_q *)&local;
    vec_rotate_by_matrix(&offset, &offset, (u8 *)moby + 0xC0);
    vec_add_ba(out, &offset, (u8 *)moby + 0x10);
}
/* localdecomp:end func_L01_00385188 */

/* localdecomp:start func_L01_003851F8 */
__asm__(".extern D_L01_001DDD8C, 4");
extern s32 ryno_missile_glow_color;
extern void ryno_missile_tail_point(s32, void *);
extern void fx_glow_random_roll(void *, s32, s32);

/* Draw callback that puts a glow at the RY3NO missile's tail. */
void ryno_missile_glow_draw(s32 moby) {
    s32 tail[4];
    ryno_missile_tail_point(moby, tail);
    fx_glow_random_roll(tail, ryno_missile_glow_color, 0);
}
/* localdecomp:end func_L01_003851F8 */

/* localdecomp:start func_L01_00385228 */
#include "vu0.h"
#include "structs/weapon.h"
typedef int Q_00385228 __attribute__((mode(TI)));
typedef struct {
    s32 index;          /* 0x00 */
    u8 pad_4[0xC];
    s32 unk_10;
    s32 a14;
    s32 a18;
    void *target;       /* 0x1C */
    f32 vel[3];         /* 0x20 */
    f32 speed;          /* 0x2C */
    s32 shadow;         /* 0x30 */
    s32 ticks;          /* 0x34 */
    f32 inv_ticks;      /* 0x38 */
    s32 unk_3C;
    f32 unk_40;
} Vars_00385228;
typedef struct {
    u8 pad_0[0x10];
    Q_00385228 position;
    u8 state;
    u8 pad_21[3];
    u8 *pclass;
    u8 pad_28[4];
    f32 scale;
    u8 b30;
    u8 b31;
    s16 draw_dist;
    u16 h34;
    u8 pad_36[0x68 - 0x36];
    u8 *pvar;
    u8 pad_6C[0xAA - 0x6C];
    s16 oclass;
    u8 pad_AC[0xB8 - 0xAC];
    void *owner;
    u8 pad_BC[0xD0 - 0xBC];
    Q_00385228 d0;
} Moby_00385228;
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_l01[];
extern Q_00385228 hero_position;
extern f32 n90_bullet_scale;
extern s32 n90_tail_next_slot, n90_tail_tex_scroll_00385228;
__asm__(".extern D_L01_001DDD90, 4");
__asm__(".extern D_L01_001DDD94_00385228, 4");
__asm__(".extern D_L01_001DDD98, 4");
extern void vec_set_length(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void target_mark_draw(void *, void *, s32);
extern void aim_bend_to_point(void *, void *, f32, f32, f32);
extern u8 *moby_damage_record_00385228(void *);
extern s32 entity_slot_is_held(s32, s32);
extern void moby_remove(void *);
extern s32 projectile_curve_acquire_00385228(void *, f32, f32, f32, s32);
extern void n90_bullet_tail_record_00385228(void *);
extern void draw_callback_add(void *, void *);
extern void moby_update_bounds(void *);
/* Spawns an N90 bullet (class 0x1881) from position, aimed along the owner, at the target or
   along the hero's aim, and gives it a slot for its tail. Returns the bullet, or 0 if none could
   be spawned or the owner's entity slot is not held. */
Moby_00385228 *n90_bullet_spawn(Q_00385228 *position, Moby_00385228 *owner, Moby_00385228 *target)
{
    Q_00385228 point;
    Moby_00385228 *bullet = (Moby_00385228 *)moby_spawn(0x1881, 0x80);
    Vars_00385228 *vars;
    f32 speed;
    s32 ticks;
    Hw_3839C8 *ratchet;
    u8 *record;
    if (bullet) {
        vars = (Vars_00385228 *)bullet->pvar;
        bullet->b30 = 255;
        bullet->h34 = 0x100;
        bullet->draw_dist = 255;
        bullet->b31 = 1;
        bullet->owner = owner;
        bullet->state = 0;
        vars->unk_3C = 0;
        ratchet = &hero;
        speed = (weapon_table_l01 + item_weapon_rows[0x2F])->shot_speed * 0.020000001f;
        if (((s16 *)ratchet->w)[0x2874 / 2] == 1) {
            vec_set_length(vars->vel, &owner->d0, -speed);
            bullet->position = *position;
        } else if (target) {
            target_mark_draw(&point, target, 0);
            vec_sub_ab(vars->vel, &point, position);
            vec_set_length(vars->vel, vars->vel, speed);
            bullet->position = *position;
        } else {
            if (ratchet->w[0x16B0 / 4]) {
                aim_bend_to_point(vars->vel, position, speed, 35.0f, 1.3962634f);
            } else {
                vec_set_length(vars->vel, &ratchet->w[0x6F0 / 4], speed);
            }
            bullet->position = *position;
        }
        ticks = (s32)(30.0f / speed) + 30;
        vars->speed = speed;
        vars->ticks = ticks;
        vars->inv_ticks = 1.0f / ticks;
        bullet->scale = *(f32 *)(bullet->pclass + 0x24) * n90_bullet_scale;
        bullet->state = 0;
        vars->target = target;
        if (target) {
            record = moby_damage_record_00385228(target);
            if (record) *(u16 *)(record + 0x1E) |= 0x80;
        }
        vars->unk_40 = 1.0f;
        vars->a14 = *(s16 *)(owner->pvar + 0x5A);
        vars->a18 = owner->oclass;
        if (!entity_slot_is_held(vars->a18, vars->a14)) {
            moby_remove(bullet);
            return 0;
        }
        vars->unk_10 = 0;
        n90_tail_tex_scroll_00385228 = 0;
        if ((u32)n90_tail_next_slot >= 16) n90_tail_next_slot = 0;
        vars->index = n90_tail_next_slot;
        n90_tail_next_slot = n90_tail_next_slot + 1;
        if (n90_tail_next_slot >= 16) n90_tail_next_slot = 0;
        point = bullet->position;
        bullet->position = hero_position;
        vars->shadow = projectile_curve_acquire_00385228(bullet, 1.0f, 1.0f, 1.0f, 0);
        bullet->position = point;
        draw_callback_add(n90_bullet_tail_record_00385228, bullet);
        moby_update_bounds(bullet);
    }
    return bullet;
}
/* localdecomp:end func_L01_00385228 */

/* localdecomp:start func_L01_003854F8 */
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/moby.h"
typedef struct {
    s32 index;
    u8 pad4[0xC];
    s32 unk10;
    s32 a14;
    s32 a18;
    u8 *target;
    vu0_v4 vel;
    s32 shadow;
    s32 ticks;
    f32 inv_ticks;
    s32 hits;
    f32 unk40;
} N90BulletVars;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 position;
    u8 state;
    u8 pad21[3];
    u8 *pclass;
    u8 pad28[0x34 - 0x28];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    N90BulletVars *pvar;
    u8 pad6C[0xAA - 0x6C];
    s16 oclass;
    u8 padAC[0xB8 - 0xAC];
    void *owner;
} N90BulletMoby;
typedef struct {
    vu0_q dir;
    void *owner;
    s32 flags;
    u8 b18;
    u8 b19;
    u16 oclass;
    f32 damage;
    s32 w20;
} N90BulletDamage;
typedef struct {
    u8 pad0[0x18];
    N90BulletMoby *moby;
    u8 pad1C[4];
    vu0_v4 position;
    vu0_v4 v30;
    vu0_v4 normal;
} Hit_003854F8;
typedef struct {
    u8 pad0[0x25C0];
    void *moby;
} Hero_003854F8;
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_l01[];
extern Hit_003854F8 coll_result_003854F8;
extern vu0_v4 camera_position_003854F8;
extern Hero_003854F8 hero_003854F8;
extern u8 zero_vector_003854F8[8];
__asm__(".extern D_L01_001D66B0_003854F8, 16");
extern u8 *sparkle_textures[];
extern u8 *particle_type_textures[];

/* Update for an N90 bullet: homes on its target, damages what it hits and bounces off otherwise,
   and draws its glow and sparks. It is removed after 8 bounces or on leaving the level, and ends
   early on some mobys or when its timer runs out. */
void n90_bullet_update(N90BulletMoby *bullet) {
    extern s32 entity_slot_is_held(s32, s32);
    extern void moby_remove(void *);
    extern void projectile_curve_release(s32);
    extern void projectile_curve_update(s32, void *, s32);
    extern void vec_copy_unless_flag(void *, void *);
    extern void gravity_direction(void *, void *, s32);
    extern s32 moby_is_dead(s32);
    extern f32 *moby_damage_record(s32);
    extern void moby_point_position(void *, s32, void *);
    extern f32 vec_length(void *);
    extern void vec_scale(vu0_q *, vu0_q *, f32);
    extern void vec_set_length(void *, void *, f32);
    extern s32 coll_line(void *, void *, s32, void *, void *);
    extern void vec_reflect(void *, void *, void *);
    extern void n90_bullet_impact(void *, void *, s32, s32);
    extern void func_L01_0034C9F0(void *, s32, void *);
    extern s32 ball_damage(void *, f32, s32, void *, s32);
    extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32,
                                 s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
    extern f32 rand_range(f32, f32);
    extern s32 rand_int(s32, s32);
    extern s32 rand_below(s32);
    extern void particle_spawn_glare(void *, void *, s32, f32);
    extern s32 timer_tick(void *);
    extern void n90_bullet_fizzle();
    extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern f32 rand_range_signed(f32, f32);
    extern void draw_callback_add(void *, void *);
    extern void n90_bullet_remove(char *);
    extern void n90_bullet_tail_record(struct Moby *);
    vu0_v4 previous_pos;
    vu0_v4 normal;
    N90BulletVars *vars = bullet->pvar;
    vu0_v4 *pos;
    f32 len;
    f32 speed;

    if (!entity_slot_is_held(vars->a18, vars->a14)) {
        moby_remove(bullet);
        projectile_curve_release(vars->shadow);
        return;
    }
    vec_copy_unless_flag(&bullet->position, &bullet->position);
    *(vu0_q *)&previous_pos = *(vu0_q *)&bullet->position;
    gravity_direction(&bullet->position, &normal, 1);
    if (vars->target != 0) {
        if (vars->target[0x20] == 0xFE) {
            vars->target = 0;
        } else if (vars->target[0x20] == 0xFD) {
            vars->target = 0;
        } else if (moby_is_dead((s32)vars->target)) {
            vars->target = 0;
        } else {
            vu0_v4 dir;
            vu0_v4 centre_offset;
            vu0_v4 point;
            f32 *record;

            vec_sub_ba(&dir, vars->target + 0x10, &bullet->position);
            record = moby_damage_record((s32)vars->target);
            if (record != 0) {
                vec_scale((vu0_q *)&centre_offset, (vu0_q *)(vars->target + 0xE0), record[4]);
                if (*(s16 *)(vars->target + 0xAA) == 0x1AB8) {
                    moby_point_position(vars->target, 4, &point);
                    vec_sub_ab(&centre_offset, &point, vars->target + 0x10);
                }
                vec_add_ab(&dir, &dir, &centre_offset);
                len = vec_length(&dir);
            } else {
                len = vec_length(&dir);
            }
            if (len != 0.0f) {
                speed = *(f32 *)((u8 *)vars + 0x2C);
                vec_scale((vu0_q *)&vars->vel, (vu0_q *)&dir, speed / len);
                *(f32 *)((u8 *)vars + 0x2C) = speed;
            } else {
                vars->target = 0;
            }
        }
    }
    pos = &bullet->position;
    switch (bullet->state) {
    case 0: {
        N90BulletDamage damage_query;
        vu0_v4 spark_dir;
        vu0_v4 trail_point;
        vu0_v4 spawn;
        Hero_003854F8 *ratchet;
        u8 *flame;
        s32 n;
        s32 i;
        s32 j;
        s32 spin;
        f32 size;

        projectile_curve_update(vars->shadow, &vars->vel, 0);
        vec_add_ba(&bullet->position, &bullet->position, &vars->vel);
        damage_query.owner = bullet->owner;
        damage_query.flags = 0x10000;
        damage_query.w20 = 1;
        damage_query.damage = (weapon_table_l01 + item_weapon_rows[0x2F])->damage;
        damage_query.dir = *(vu0_q *)&vars->vel;
        vec_set_length(&damage_query, &damage_query, 1.0f);
        ((f32 *)&damage_query.dir)[3] = 5627.9248046875f;
        damage_query.oclass = bullet->oclass;
        damage_query.b18 = 1;
        damage_query.b19 = 1;
        if (coll_line(&previous_pos, pos, 0, hero_003854F8.moby, &damage_query)) {
            if (coll_result_003854F8.moby == 0) {
                vars->hits++;
                vec_reflect(&vars->vel, &vars->vel, &coll_result_003854F8.normal);
                n90_bullet_impact(bullet, &coll_result_003854F8.position, 0xF, 0);
            } else if (coll_result_003854F8.moby->oclass == 0x1F6) {
                bullet->state = 1;
                vars->target = 0;
                bullet->h34 |= 0x41;
                vars->ticks = 5;
                n90_bullet_impact(bullet, &coll_result_003854F8.position, 0xA, 1);
                func_L01_0034C9F0(coll_result_003854F8.moby, 0x30, bullet->owner);
                ball_damage(&coll_result_003854F8.position, 1.0f, 0, bullet, (s32)&damage_query);
            } else if (coll_result_003854F8.moby->pclass != 0 && coll_result_003854F8.moby->pclass[0x46] == 5) {
                bullet->state = 1;
                vars->target = 0;
                bullet->h34 |= 0x41;
                vars->ticks = 5;
                n90_bullet_impact(bullet, &coll_result_003854F8.position, 0xA, 1);
                func_L01_0034C9F0(coll_result_003854F8.moby, 0x30, bullet->owner);
                ball_damage(&coll_result_003854F8.position, 1.0f, 0, bullet, (s32)&damage_query);
            } else {
                vars->hits++;
                vec_reflect(&vars->vel, &vars->vel, &coll_result_003854F8.normal);
                n90_bullet_impact(bullet, &coll_result_003854F8.position, 0xF, 0);
                ball_damage(&coll_result_003854F8.position, 1.0f, 0, bullet, (s32)&damage_query);
            }
            if (vars->hits < 2) {
                explosion_spawn(&coll_result_003854F8.position, 0, 1, 1, 1, 1, 1, 0, 0.17f, 0.0f, 0.0f, 0.0f,
                                  0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x2040FF, 0x63FF, 0x307FFF, 0x20FF, 0x8FFF,
                                  0x2064FF, 0x7F3030FF, 0x280000FF, 0x1010FF, 0);
            }
            if (coll_result_003854F8.moby != hero_003854F8.moby) {
                vec_sub_ba(&spark_dir, &camera_position_003854F8, &coll_result_003854F8.position);
                vec_set_length(&spark_dir, &spark_dir, rand_range(0.1f, 0.2f));
                n = (vars->hits <= 1) ? 10 : 2;
                for (i = 0; i < n; i++) {
                    spark_dir.x += rand_range(-0.05f, 0.05f);
                    spark_dir.y += rand_range(-0.05f, 0.05f);
                    spark_dir.z += rand_range(-0.05f, 0.05f);
                    spin = rand_int(0x19, 0x28);
                    particle_spawn_glare(&coll_result_003854F8.position, &spark_dir, (spin * 5 + 2) / 6, 0.00584f);
                }
            }
        } else if (timer_tick(&vars->ticks)) {
            n90_bullet_fizzle(bullet, pos);
            bullet->state = 1;
            vars->target = 0;
            bullet->h34 |= 0x41;
            vars->ticks = 5;
        }
        size = 210000.0f;
        spin = rand_below(0xFF);
        flame = particle_spawn_flame(pos, zero_vector_003854F8, 2, 0x1020FF, spin, 0x40, 0x10, size, size, 0.0f, 1);
        if (flame != 0) {
            flame[2] = *sparkle_textures[0];
        }
        spin = (spin + 0x80) % 255;
        flame = particle_spawn_flame(pos, zero_vector_003854F8, 2, 0x1020FF, spin, 0x40, 0x10, size, size, 0.0f, 1);
        if (flame != 0) {
            flame[2] = *sparkle_textures[0];
        }
        spin = (spin + 0x40) % 255;
        flame = particle_spawn_flame(pos, zero_vector_003854F8, 2, 0x4F4FFF, spin, 0x30, 0x10, 126000.0078125f, 126000.0078125f, 0.0f, 1);
        if (flame != 0) {
            flame[2] = *sparkle_textures[0];
        }
        vec_sub_ba(&spark_dir, &bullet->position, &previous_pos);
        vec_scale((vu0_q *)&spark_dir, (vu0_q *)&spark_dir, 0.4f);
        *(vu0_q *)&trail_point = *(vu0_q *)&previous_pos;
        for (j = 0; j < 2; j++) {
            u8 *trail_flame;
            spin = rand_below(0xFF);
            size = rand_range(0.2f, 0.6f);
            spawn.x = trail_point.x + rand_range_signed(0.0f, 0.05f);
            spawn.y = trail_point.y + rand_range_signed(0.0f, 0.05f);
            spawn.z = trail_point.z + rand_range_signed(0.0f, 0.05f);
            trail_flame = particle_spawn_flame(&spawn, zero_vector_003854F8, 0xC, 0x4080FF, spin, 0x20, 0, size * 210000.0f,
                                  size * 0.2f * 210000.0f, 0.0f, 1);
            vec_add_ab(&trail_point, &trail_point, &spark_dir);
            if (trail_flame != 0) {
                trail_flame[2] = particle_type_textures[91][0];
            }
        }
        draw_callback_add(n90_bullet_tail_record, bullet);
        break;
    }
    case 1:
        if (timer_tick(&vars->ticks)) {
            n90_bullet_remove((char *)bullet);
        }
        draw_callback_add(n90_bullet_tail_record, bullet);
        break;
    }
    if (bullet->position.x < 2.0f || bullet->position.x > 1021.0f || bullet->position.y < 2.0f || bullet->position.y > 1021.0f ||
        bullet->position.z < 2.0f || bullet->position.z > 1021.0f || vars->hits >= 8) {
        n90_bullet_remove((char *)bullet);
    }
}
/* localdecomp:end func_L01_003854F8 */

/* localdecomp:start func_L01_00385EA0 */
extern void projectile_curve_release(int);
extern void moby_remove(void *);
/* Removes an N90 bullet, releasing its projectile curve first. */
void n90_bullet_remove(char *bullet)
{
    char *vars = *(char **)(bullet + 104);
    if (vars != 0) {
        projectile_curve_release(*(int *)(vars + 48));
    }
    moby_remove(bullet);
}
/* localdecomp:end func_L01_00385EA0 */

/* localdecomp:start func_L01_00385EE0 */
#include "structs/moby.h"

typedef int u128_385EE0 __attribute__((mode(TI)));
/* an N90 bullet's pvars: what its tail keeps */
typedef struct {
    s32 slot;                      /* 0x00: the bullet's row in the tail table */
    u8 pad_04[0x10 - 0x4];
    s32 points;                    /* 0x10: points kept, up to 40 */
    s32 key_b;                     /* 0x14 */
    s32 key_a;                     /* 0x18 */
    u8 pad_1C[0x30 - 0x1C];
    s32 glow;                      /* 0x30 */
    s32 fade;                      /* 0x34: frames left of the fade once the bullet ends */
} N90BulletTailVars;

__asm__(".extern D_L01_001DDD94, 4");
extern f32 n90_tail_tex_scroll;
extern u128_385EE0 **entity_slot_data(s32 a, s32 b);
extern void projectile_curve_release(s32);
extern void moby_remove(void *);
extern void vec_copy_unless_flag(void *, void *);
extern void n90_bullet_tail_draw(void *points, s32 a1, s32 a2, s32 count, s32 colour_end, s32 colour_start, f32 f0, f32 f1, f32 scroll);

/* n90_bullet_tail_record: keeps where the N90 bullet was over its last 20 frames, for its tail */
void n90_bullet_tail_record(struct Moby *bullet) {
    N90BulletTailVars *vars;
    u128_385EE0 **table;
    u128_385EE0 *row;
    s32 slot;
    s32 i;
    s32 j;
    s32 drawn;
    s32 tail_alpha;
    s32 head_alpha;
    s32 point_count;
    f32 scroll;
    f32 fade;

    vars = bullet->pvar;
    if (bullet == 0) return;
    if ((u8)bullet->state == 0xFE) return;
    if ((u8)bullet->state == 0xFD) return;
    if (vars == 0) return;
    slot = vars->slot;
    table = entity_slot_data(vars->key_a, vars->key_b);
    if (table == 0) {
        projectile_curve_release(vars->glow);
        moby_remove(bullet);
        return;
    }
    for (i = 0; i < vars->points; i++) {
        vec_copy_unless_flag(table[slot] + i, table[slot] + i);
    }
    if ((u8)bullet->state == 0) {
        vars->points++;
        if (vars->points >= 40) vars->points = 40;
        for (j = vars->points - 1; j > 0; j--) {
            table[slot][j] = table[slot][j - 1];
        }
        table[slot][0] = *(u128_385EE0 *)&bullet->position;
        ((f32 *)table[slot])[3] = 0.05f;
    }
    scroll = n90_tail_tex_scroll - 0.1f;
    n90_tail_tex_scroll = scroll;
    if (scroll <= -7.0f) {
        n90_tail_tex_scroll = scroll + 7.0f;
    }
    point_count = vars->points;
    if (point_count < 2) return;
    drawn = 20;
    if (point_count <= drawn - 1) {
        drawn = point_count;
    }
    tail_alpha = 0x40;
    head_alpha = 0xFF;
    if ((u8)bullet->state == 1) {
        fade = (f32)vars->fade / 5.0f;
        head_alpha = (s32)(head_alpha * fade);
        tail_alpha = (s32)(tail_alpha * fade);
    }
    n90_bullet_tail_draw(table[slot], 0x17, 0xE, drawn, (head_alpha << 24) | 0xFFFFFF, (tail_alpha << 24) | 0x707070, 0.0f, 4.0f, n90_tail_tex_scroll);
}
/* localdecomp:end func_L01_00385EE0 */

/* localdecomp:start func_L01_00386148 */
/* Fading ribbon: the second strip of rac2's DrawFadingDualRibbon. The loop keeps
 * 1.0f and the 0x2F2FAF mask inside it only because loop.c's pass-2 insn count
 * reaches its move threshold (66 here); the colour packing below is written the
 * way that count requires. */
typedef struct {
    vu0_q pos[4];
    s32 color[4];
    f32 uv[4][2];
    u8 data[32];
} N90TailQuad;
extern vu0_v4 camera_position_00386148;
/* Draws the N90 bullet's tail: a camera-facing ribbon through the points, each point's w its
   half width, fading in alpha and shifting from color towards 0x2020FF along its length. The
   texture, color2 and unused arguments are not read. */
void n90_bullet_tail_draw(void *history, s32 texture, s32 texture2, s32 count, s32 color2, s32 color,
    f32 unused, f32 scale, f32 scroll) {
    extern void fx_quad_setup(void *, s32, s32, s32);
    vu0_v4 *points = history;
    N90TailQuad quad;
    vu0_v4 side, offset, from_camera, direction;
    f32 start, end, fade, len;
    s32 i, alpha, faded_alpha;
    s32 vertex_color;
    fx_quad_setup(&quad, texture2, 1, 128);
    alpha = (u32)color >> 24;
    *(s32 *)&quad.uv[0][0] = 0;
    quad.color[3] = color;
    quad.color[2] = color;
    quad.color[1] = color;
    quad.color[0] = color;
    *(s32 *)&quad.uv[0][1] = 0;
    quad.uv[1][1] = 1.0f;
    *(s32 *)&quad.uv[2][1] = 0;
    quad.uv[3][1] = 1.0f;
    end = scroll + 1.0f;
    start = scroll + quad.uv[0][0];
    quad.uv[1][0] = start;
    quad.uv[3][0] = end;
    quad.uv[2][0] = end;
    quad.uv[0][0] = start;
    vec_sub_ab(&from_camera, &points[0], &camera_position_00386148);
    vec_sub_ab(&direction, &points[1], &points[0]);
    vec3_cross(&side, &direction, &from_camera);
    vec_set_length(&offset, &side, points[0].w);
    vec_scale((u128_384E68 *)&offset, (u128_384E68 *)&offset, scale);
    vec_add_ba(&quad.pos[0], &points[0], &offset);
    vec_sub_ab(&quad.pos[1], &points[0], &offset);
    for (i = 1; i < count; i++) {
        vec_sub_ab(&from_camera, &points[i], &camera_position_00386148);
        vec_sub_ab(&direction, &points[i], &points[i - 1]);
        vec3_cross(&side, &direction, &from_camera);
        len = points[i].w;
        vec_set_length(&offset, &side, len);
        vec_scale((u128_384E68 *)&offset, (u128_384E68 *)&offset, scale);
        fade = 1.0f;
        fade -= (f32)i / (f32)count;
        faded_alpha = (s32)((f32)(alpha & 0xFF) * fade);
        vec_add_ba(&quad.pos[2], &points[i], &offset);
        vec_sub_ab(&quad.pos[3], &points[i], &offset);
        vertex_color = color & 0x2F2FAF;
        vertex_color = colour_lerp(0x2020FF, vertex_color, fade) | ((faded_alpha << 24) & 0xFF000000);
        quad.color[3] = vertex_color;
        quad.color[2] = vertex_color;
        fx_quad_draw(&quad, 0, 0);
        quad.pos[0] = quad.pos[2];
        quad.pos[1] = quad.pos[3];
        quad.color[0] = quad.color[2];
        quad.color[1] = quad.color[3];
    }
}
/* localdecomp:end func_L01_00386148 */

/* localdecomp:start func_L01_00386410 */
extern vu0_v4 camera_position_00386410;
extern u8 *glow_particle_textures[];
extern u8 zero_vector[8];
/* Effects where an N90 bullet strikes: layered flashes, plus a glow and dark puffs while the
   bullet has bounced fewer than twice. small gives the glow a shorter life. */
void n90_bullet_impact(u8 *bullet, vu0_v4 *position, void *unused, s32 small) {
    extern f32 rand_range(f32, f32);
    extern f32 rand_angle(void);
    extern void dir_from_angles(void *, f32, f32, f32);
    extern void vec_set_length(void *, void *, f32);
    extern f32 rand_range_signed(f32, f32);
    extern s32 rand_int(s32, s32);
    extern u8 *particle_spawn_glow(void *, void *, s32, s32, f32, s32, s32, f32, s32, s32, s32);
    extern u8 *particle_spawn_burst(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 a3, s32 spin,
                                 void *velocity, s32 t2, s32 t3, s16 arg8, s32 arg9);
    vu0_v4 velocity, to_camera, spawn;
    u8 *vars = *(u8 **)(bullet + 0x68);
    u8 *glow;
    u8 *smoke;
    f32 angle, random, size, speed;
    s32 life;
    if (*(s32 *)(vars + 0x3C) < 2) {
        angle = rand_range(-0.9599310755729675f, -1.3962633609771729f);
        random = rand_angle();
        speed = rand_range(0.0f, 0.5f) * 0.020000001415610313f;
        dir_from_angles(&velocity, speed, random, angle);
        vec_sub_ba(&to_camera, &camera_position_00386410, position);
        vec_set_length(&to_camera, &to_camera, 0.15f);
        vec_add_ba(position, position, &to_camera);
        size = rand_range(50000.0f, 80000.0f);
        spawn.x = position->x + rand_range_signed(0.0f, 0.175f);
        spawn.y = position->y + rand_range_signed(0.0f, 0.175f);
        spawn.z = position->z + rand_range_signed(0.0f, 0.175f);
        if (small) {
            glow = particle_spawn_glow(&spawn, &velocity, 0x4F5050FF, 0x102434EE, size, rand_int(8, 17), 1, 0.5f, -1, -1, 1);
        } else {
            glow = particle_spawn_glow(&spawn, &velocity, 0x4F5050FF, 0x102434EE, size, rand_int(21, 50), 1, 0.5f, -1, -1, 1);
        }
        if (glow) glow[2] = *glow_particle_textures[0];
    }
    particle_spawn_burst((u8 *)position, 33, 0.1f, 1.05f, 0x64FFFFFF, 2, 4, zero_vector, 0, 1, 6, 1);
    particle_spawn_burst((u8 *)position, 25, 0.4f, 2.05f, 0x3C3882F7, 2, 0, zero_vector, 0, 0, 6, 1);
    particle_spawn_burst((u8 *)position, 33, 0.15f, 1.65f, 0x323882F7, 0, 2, zero_vector, 0, 4, 6, 1);
    particle_spawn_burst((u8 *)position, 22, 0.5f, 2.35f, 0x3C0045F7, 2, 0, zero_vector, 3, 0, 6, 1);
    particle_spawn_burst((u8 *)position, 22, 0.3f, 1.75f, 0x1E0045F7, 1, -2, zero_vector, 3, 4, 6, 1);
    if (*(s32 *)(vars + 0x3C) < 2) {
        smoke = particle_spawn_burst((u8 *)position, 8, 0.9f, 0.7f, 0x80141414, 2, 2, zero_vector, 0, 2, 6, 1);
        if (smoke) smoke[3] = 0x44;
        smoke = particle_spawn_burst((u8 *)position, 8, 1.7f, 0.7f, 0x80141414, 2, -1, zero_vector, 1, 2, 6, 1);
        if (smoke) smoke[3] = 0x44;
        smoke = particle_spawn_burst((u8 *)position, 8, 2.0f, 1.5f, 0x64141414, 2, 1, zero_vector, 1, 2, 6, 1);
        if (smoke) smoke[3] = 0x44;
    }
}
/* localdecomp:end func_L01_00386410 */

/* localdecomp:start func_L01_003868A0 */
#include "vu0.h"
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) Vec_003868A0;
extern Vec_003868A0 camera_position;
/* Sprays embers towards the camera side where an N90 bullet fizzles out: five, or two once it
   has bounced twice or more. */
void n90_bullet_fizzle(u8 *bullet, Vec_003868A0 *pos) {
    extern f32 fast_atan2(f32, f32);
    extern f32 rand_range(f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 angle_add(f32, f32);
    extern void dir_from_angles(Vec_003868A0 *, f32, f32, f32);
    extern void particle_spawn_ember(Vec_003868A0 *, Vec_003868A0 *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    Vec_003868A0 to_camera, velocity, origin;
    u8 *vars;
    f32 view_yaw;
    s32 count;
    s32 i;
    vars = *(u8 **)(bullet + 0x68);
    vec_sub_ab(&to_camera, &camera_position, pos);
    view_yaw = fast_atan2(to_camera.x, to_camera.y);
    count = 2;
    if (*(s32 *)(vars + 0x3C) <= 1) count = 5;
    for (i = 0; i < count; i++) {
        f32 speed = rand_range(0.5f, 1.0f);
        s32 type = (s32)rand_range_signed(1.0f, 2.0f);
        f32 spread;
        f32 yaw;
        f32 duration;
        duration = rand_range(0.05f, 0.2f) * 210000.0f;
        spread = rand_range(0.0f, 1.39626336f);
        yaw = rand_range_signed(0.0f, 1.39626336f);
        yaw = angle_add(view_yaw, yaw);
        dir_from_angles(&velocity, speed * 0.0200000014f, yaw, spread);
        origin.x = pos->x + rand_range_signed(0.0f, 0.1f);
        origin.y = pos->y + rand_range_signed(0.0f, 0.1f);
        origin.z = pos->z + rand_range_signed(0.0f, 0.1f);
        duration = rand_range(0.05f, 0.2f) * 210000.0f;
        particle_spawn_ember(&origin, &velocity, 25, 127, 0x7F7F7F, type, duration, 500.0f, 1.0f, 0.0f, 1.0f);
    }
}
/* localdecomp:end func_L01_003868A0 */

/* localdecomp:start func_L01_00386AD8 */
extern s32 moby_is_class_500_to_540(s32);
extern f32 *moby_damage_record(s32);

/* Returns 1 if the moby has a damage record with no health left and `moby_is_class_500_to_540` does not
   report otherwise for it; else 0. */
s32 moby_is_dead(s32 moby) {
    f32 *record;

    if (moby_is_class_500_to_540(moby)) return 0;
    record = moby_damage_record(moby);
    if (record == 0) return 0;
    if (*record > 0.0f) return 0;
    return 1;
}
/* localdecomp:end func_L01_00386AD8 */
