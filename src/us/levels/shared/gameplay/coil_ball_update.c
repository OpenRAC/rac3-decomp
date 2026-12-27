#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x20];
    vu0_q flame_pos[2];
    u8 pad40[0x4F0 - 0x40];
    f32 u_speed[4];
    f32 u[4];
    f32 strength;
    s32 active;
    s32 phase;
    f32 rate;
    s32 hold;
    u8 pad524[0x530 - 0x524];
} CoilBallUpdateLavaPool;
extern void vec_copy_unless_flag(void *out, void *pos);
extern s32 fe_func_0038CAD0(void *timer);
typedef struct {
    f32 m[4][4];
    s32 unk_40, unk_44, unk_48, unk_4C;
    s32 unk_50, unk_54, unk_58;
    f32 unk_5C, unk_60;
    s32 unk_64;
    f32 unk_68, unk_6C;
    long unk_70, unk_78, unk_80, unk_88;
    f32 r[4][4];
    f32 rot[4];
} CoilBallUpdateFxQuadPacket;
extern void fe_func_0038CE20(f32 *, f32 *, f32);
#include "vu0.h"
typedef struct {
    f32 unk_00[3];
    f32 unk_0C[3];
    f32 unk_18[3];
    f32 unk_24[3];
    f32 unk_30[3];
    f32 unk_3C[3];
    u8 pad48[0x50 - 0x48];
    vu0_q unk_50;
    vu0_q unk_60;
    u8 pad70[0x80 - 0x70];
} CoilBallUpdateStormArcWobble;
typedef struct {
    u8 pad0[0x50];
    f32 unk_50;
    u8 pad54[0xF0 - 0x54];
} PlasmaGunWeaponRow;
extern u8 plasma_coil_weapon_row_us __attribute__((section(".data")));
extern struct Hero D_L01_001E1700_003071C8 __attribute__((section(".sdata")));
extern s32 moby_play_sound_us(s32, s32, void *);
extern vu0_v4 D_L01_001E1710 __attribute__((section(".sdata")));
void func_L01_003083E8(s32 a0, f32 *e, s32 n);
void func_L01_00308508(s32 owner, vu0_v4 *start, vu0_v4 *end, u8 *controls);
void func_L01_003086D0(u8 *object, vu0_v4 *origin, vu0_v4 *out, f32 radius);
void func_L01_00308848(s32 unused, s32 target, u32 color, s32 n, f32 scale);
void func_L01_00308DE0(u8 *obj, s32 idx, f32 *out, f32 *off);
void func_L01_00308E88(vu0_v4 *position, s32 count, f32 scale);
#include "vu0.h"
#include "vu0.h"
extern s32 fe_func_00382498(s32, s32);
#include "vu0.h"
extern f32 D_L01_001DC614,lava_point_smoke_count,lava_stream_smoke_count,D_L01_001DC620,D_L01_001DC624,storm_gun_spark_size_max;
#include "vu0.h"
extern vu0_q coll_hit_point_us_l01[];
typedef struct {
    /* 0x00 */ s32 a,b,c;
} CoilBallUpdateStormTargetFilter;
typedef struct {
    /* 0x00 */ u8 pad0[0x6C];
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ u8 pad70[0xF0-0x70];
} StormBallWeaponRow;
typedef struct {
    /* 0x00 */ vu0_v4 other;
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ vu0_v4 normal;
} CoilBallUpdateStormCollisionContact;
typedef struct {
    /* 0x00 */ f32 r, g, b;
    /* 0x0C */ s32 flags;
    /* 0x10 */ vu0_v4 position;
} CoilBallUpdateStormBallLight;
typedef struct {
    u8 pad0[140];
    s32 a;
    u8 pad1[16];
} StormArcOwnerView;
extern int fe_func_00382498(int, int);
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 pad[0x70];
    /* 0x70 */ f32 damage;
    /* 0x74 */ u8 tail[0x7C];
} StormArcWeaponRow;
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
typedef struct {
    vu0_v4 a, b, start, end, rotation;
    f32 phase0[3], step0[3], size0[3];
    f32 phase1[3], step1[3], size1[3];
    s32 timer, pad9c;
    u8 *owner;
    u8 pada4[12];
} CoilBallUpdateStormBolt;
#include "vu0.h"
#include "structs/shared_gameplay_records.h"
#include "structs/sound.h"
#include "structs/gameplay_types.h"


/* localdecomp:start func_L01_0030BF18 */
typedef struct {
    /* 0x00 */ u8 pad[0x6C];
    /* 0x6C */ f32 damage;
    /* 0x70 */ u8 tail[0x80];
} CoilBallWeaponRow;
extern u8 sound_slots_base_us[];
extern struct Hero D_001A4BE0_0030C1B8;
extern CoilBallWeaponRow D_L01_002C5600_0030C1B8[];
extern u8 D_001425C0_0030C1B8[];
extern u8 *ball_touched_mobys_us[];
extern const CoilTargetFilter coil_ball_target_filter_us;
extern s32 coil_ball_burst_sound_played_us;
__asm__(".extern D_L01_001DC68C, 4");

/*
 * Update of the Plasma Coil's ball: flies it until it sticks to the first damageable moby it meets
 * (damaging it) or to a wall, 15 frames later sends five arcs to each of up to 3 targets within 10
 * units, and removes itself once the arcs are gone. Also runs its sound, rays and draw callback.
 */
void coil_ball_update_us(struct Moby *obj) {
    extern s32 hero_ground_carry_check(void);
    extern void projectile_curve_update(s32, void *, s32);
    extern void func_L01_004AB048_0030C1B8(s32, s32);
    extern s32 fe_func_003D4D00_0030C1B8(void *, s32, void *, void *, f32);
    extern u8 *moby_damage_record_us(void *);
    extern void moby_gravity_up(void *, void *, s32);
    extern void vec_set_length_us(void *, void *, f32);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern void damage_queue(void *, void *);
    extern void coil_ball_burst_us(void *, s32, s32);
    extern void weapon_acid_mod_us(void *, s32, s32);
    extern s32 coll_line_us(void *, void *, s32, void *, s32);
    extern s32 coll_sphere_push(void *, s32, void *, f32);
    extern s32 fe_func_0038CAD0(void *);
    extern u8 *gun_aim_target(void *, void *, f32, f32, f32, f32, void *, void *, s32, void *, f32, s32, void *, s32, s32, s32);
    extern void coil_ball_arcs_send_us(struct Moby *, u8 *, s32);
    extern s32 moby_play_sound_us(s32, s32, void *);
    extern void coil_ball_remove(struct Moby *);
    extern s32 sound_slot_active_for_moby(void *, s32);
    extern void sound_stop_us(s32);
    extern void coil_ball_arcs_update_us(struct Moby *);
    extern void coil_rays_update(struct Moby *);
    extern s32 entity_slot_is_held(s32, s32);
    extern void projectile_curve_release(s32);
    extern void moby_remove_us(void *);
    extern void draw_callback_add(void *, void *);
    extern void coil_ball_draw(u8 *);
    struct CoilBallVars *vars = obj->pvar;
    vu0_v4 start;
    vu0_v4 delta;
    struct Moby *cand;
    s32 i, n, t, hit_wall;

    if (hero_ground_carry_check() != 0) {
        vec_copy_unless_flag(&obj->position, &obj->position);
    }
    switch (obj->state) {
    case 0:
        obj->state = 1;
        vars->sound_slot = -1;
        vars->unk_24 = -1;
    case 1: {
        start = obj->position;
        projectile_curve_update(vars->shadow, vars, 0);
        vec_add_ab(&obj->position, &obj->position, vars);
        if (vars->sound_slot != -1) {
            struct SoundSlot *rec = (struct SoundSlot *)(sound_slots_base_us + (vars->sound_slot << 7));
            if (rec->owner == obj && rec->state != 0) {
                func_L01_004AB048_0030C1B8(vars->sound_slot, vars->unk_24 + fe_func_00382498(-200, 200));
            }
        }
        n = fe_func_003D4D00_0030C1B8(&obj->position, 0, obj, 0, 0.45f);
        for (i = 0; i < n; i++) {
            struct Moby *info;
            cand = ball_touched_mobys_us[i];
            info = moby_damage_record_us(cand);
            if (cand->oclass == 0xC4A) continue;
            if (cand == D_001A4BE0_0030C1B8.body_moby) continue;
            if (cand->mode_flags & 0x1000) {
                Query hit;
                if (info != 0) {
                    obj->position = cand->position;
                    moby_gravity_up(cand, &delta, 1);
                    fe_func_0038CE20((f32 *)&delta, (f32 *)&delta, info->position.x);
                    vec_add_ab(&obj->position, &obj->position, &delta);
                }
                vars->cand = cand;
                vars->life = 15;
                obj->state = 2;
                delta = vars->velocity;
                qzero(vars);
                vec_set_length_us(&delta, &delta, 0.0333333351f);
                damage_info_fill(&hit, obj, 0x410000, ((CoilBallWeaponRow *)(D_001425C0_0030C1B8[16] * sizeof(CoilBallWeaponRow) + (u32)D_L01_002C5600_0030C1B8))->damage,
                    &delta);
                hit.unk_18 = 1;
                hit.unk_19 = 3;
                hit.oclass = (u16)obj->oclass;
                damage_queue(cand, &hit);
                coil_ball_burst_us(&obj->position, 10, 1);
                weapon_acid_mod_us(cand, 0x10, (s32)obj->parent);
                break;
            }
        }
        if ((u8 *)&vars->cand->bsphere == 0) {
            if (coll_line_us(&start, &obj->position, 2, obj, 0) != 0) {
                hit_wall = 1;
            } else {
                hit_wall = coll_sphere_push(&obj->position, 2, obj, 0.1f) != 0;
            }
            if (hit_wall == 1) {
                *(vu0_q *)&obj->position = coll_hit_point_us_l01[0];
                fe_func_0038CE20((f32 *)&delta, (f32 *)&coll_hit_point_us_l01[2], 0.0009765625f);
                vec_set_length_us(&delta, &delta, 0.1f);
                vec_add_ba(&obj->position, &delta, &obj->position);
                vars->life = 15;
                obj->state = 2;
                coil_ball_burst_us(&obj->position, 15, 0);
            }
        }
        if (fe_func_0038CAD0(&vars->life) != 0) {
            obj->state = 4;
            vars->life = 0xA1;
        }
        break;
    }
    case 2:
        if ((u8 *)&vars->cand->bsphere != 0) {
            struct Moby *info = (struct Moby *)moby_damage_record_us(&vars->cand->bsphere);
            if (info != 0) {
                moby_gravity_up(&vars->cand->bsphere, &delta, 1);
                fe_func_0038CE20((f32 *)&delta, (f32 *)&delta, info->position.x);
                vec_add_ab(&obj->position, &delta, &vars->cand->position);
            }
        }
        if (fe_func_0038CAD0(&vars->life) != 0) {
            u8 *hits[4];
            obj->state = 4;
            *(CoilTargetFilter *)&delta = coil_ball_target_filter_us;
            {
                CoilExcludedTargets excl = { (s32)vars->cand, 0 };
                s32 count;
                s32 k;
                gun_aim_target(&obj->position, obj->matrix, 6.2831855f, 6.2831855f, 10.0f, 0.0f,
                                  &count, hits, 3, &excl, 0.0f, 0, (CoilTargetFilter *)&delta, 1, -1, 0);
                for (i = 0; i < count; i++) {
                    for (k = 4; k >= 0; k--) {
                        coil_ball_arcs_send_us(obj, hits[i], 10);
                    }
                    moby_play_sound_us(1, 0, obj);
                }
            }
        }
        break;
    case 3:
        break;
    case 4:
        if ((u8 *)&vars->cand->bsphere != 0) {
            struct Moby *info;
            if (coil_ball_burst_sound_played_us == 0) {
                coil_ball_burst_sound_played_us = 1;
                moby_play_sound_us(3, 0, obj);
            }
            info = (struct Moby *)moby_damage_record_us(&vars->cand->bsphere);
            if (info != 0) {
                moby_gravity_up(&vars->cand->bsphere, &delta, 1);
                fe_func_0038CE20((f32 *)&delta, (f32 *)&delta, info->position.x);
                vec_add_ab(&obj->position, &delta, &vars->cand->position);
            }
        }
        if (vars->timer == 0) {
            coil_ball_remove(obj);
            if ((u8 *)&vars->cand->bsphere == 0) {
                coil_ball_burst_us(&obj->position, 10, 1);
                moby_play_sound_us(2, 0, obj);
            }
        }
        break;
    }

    if (obj->state != 4) {
        if (sound_slot_active_for_moby(obj, vars->sound_slot) == 0) {
            vars->sound_slot = moby_play_sound_us(0, 4, obj);
        }
        if (vars->unk_24 == -1) {
            vars->unk_24 = ((CoilSoundSlotView *)((vars->sound_slot << 7) + (u32)sound_slots_base_us))->unk_D4;
        }
    } else {
        t = vars->sound_slot;
        if (t != -1) {
            struct SoundSlot *rec = (struct SoundSlot *)(sound_slots_base_us + (t << 7));
            if (rec->owner == obj && rec->state != 0) {
                sound_stop_us(t);
            }
            vars->sound_slot = -1;
        }
    }
    coil_ball_arcs_update_us(obj);
    coil_rays_update(obj);
    if (entity_slot_is_held(vars->gun_class, vars->level) == 0) {
        projectile_curve_release(vars->shadow);
        moby_remove_us(obj);
    } else {
        draw_callback_add(coil_ball_draw, obj);
    }
}
/* localdecomp:end func_L01_0030BF18 */
