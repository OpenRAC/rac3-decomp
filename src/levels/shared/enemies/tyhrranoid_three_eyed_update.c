#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l04_001dfd9c.h"
#include "names/variants/levels/shared/enemies/tyhrranoid_three_eyed_update.h"
#include "pvars/shared_enemies.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/cuboid.h"

/* localdecomp:start func_L04_00360D80 */
typedef struct {
    char pad0[0x10];
    s32 unk_10;
    char pad14[0x24 - 0x14];
    f32 unk_24;
    char pad28[0x44 - 0x28];
    u16 unk_44;
} TyhrranoidMobyClass;

typedef struct TyhrranoidThreeEyedMoby {
    char pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 group;
    char pad22[2];
    TyhrranoidMobyClass *cls;
    char pad28[0x2C - 0x28];
    f32 unk_2C;
    u8 update_dist;
    u8 in_view;
    u16 unk_32;
    u16 flags;
    char pad36[0x43 - 0x36];
    u8 cur_seq;
    char pad44[0x68 - 0x44];
    struct TyhrranoidThreeEyedVarsLocal *pvars;
    char pad6C[0x6F - 0x6C];
    u8 shadow_range;
    char pad70[0x95 - 0x70];
    u8 behavior;
    char pad96[2];
    s32 unk_98;
    char pad9C[0xAA - 0x9C];
    s16 unk_AA;
    char padAC[0xB2 - 0xAC];
    s16 uid;
    char padB4[0xD0 - 0xB4];
    vu0_v4 unk_D0;
    vu0_v4 unk_E0;
    char padF0[0xF8 - 0xF0];
    f32 unk_F8;
    char padFC[0x100 - 0xFC];
} TyhrranoidThreeEyedMoby;

typedef struct TyhrranoidThreeEyedVarsLocal {
    char pad0[0x30];
    f32 health;
    s16 max_health;
    char pad36[0x38 - 0x36];
    u8 team;
    u8 unk_39;
    char pad3A[0x3E - 0x3A];
    u8 life_state;
    u8 unk_3F;
    f32 aim_height;
    u8 shot_damage;
    u8 damage2;
    u8 unk_46;
    char pad47[0x58 - 0x47];
    u8 look_distance;
    char pad59;
    u8 look_height;
    char pad5B[0x5E - 0x5B];
    u8 swallowed;
    u8 infected;
    char pad60;
    u8 unk_61;
    char pad62[0x70 - 0x62];
    f32 walker_radius;
    f32 clearance;
    f32 step_up;
    f32 step_down;
    f32 max_slope;
    char pad84[0x9C - 0x84];
    f32 gravity;
    f32 turn_limit;
    char padA4[0xA8 - 0xA4];
    s32 walker_flags;
    char padAC[0xBC - 0xAC];
    void *basis;
    char padC0[0x160 - 0xC0];
    u8 unk_160[0x10];
    u8 state;
    u8 light_hit_sequence;
    u8 heavy_hit_sequence;
    char pad173[0x176 - 0x173];
    u8 death_sequence;
    char pad177[0x17C - 0x177];
    f32 hit_speed;
    f32 hit_up_speed;
    f32 hit_acceleration;
    f32 hit_fall_acceleration;
    f32 damping;
    f32 probe_range;
    f32 probe_offset;
    char pad198[0x19C - 0x198];
    f32 repel;
    f32 minimum_height;
    char pad1A4[0x1A8 - 0x1A4];
    u8 behavior;
    u8 checks_ground;
    s16 lethal_materials;
    char pad1AC[0x1CC - 0x1AC];
    u8 unk_1CC;
    u8 unk_1CD;
    u8 unk_1CE;
    u8 unk_1CF;
    char pad1D0[0x1D7 - 0x1D0];
    u8 no_flinch;
    u8 light_hit_key;
    u8 heavy_hit_key;
    u8 death_key;
    u8 finish_frame;
    s32 collision_id;
    char pad1E0[0x210 - 0x1E0];
    f32 ground_snap;
    char pad214[0x220 - 0x214];
    vu0_v4 target_position;
    void *target_moby;
    s16 target_valid;
    char pad236[0x240 - 0x236];
    struct TyhrranoidThreeEyedMoby *unk_240;
    char pad244[0x250 - 0x244];
    s32 unk_250;
    char pad254[0x25E - 0x254];
    u8 unk_25E;
    u8 unk_25F;
    char pad260[0x2E0 - 0x260];
    s32 unk_2E0;
    f32 unk_2E4;
    s32 unk_2E8;
    f32 unk_2EC;
    s32 timer;
    s16 unk_2F4;
    char pad2F6[2];
    s32 unk_2F8;
    struct TyhrranoidThreeEyedMoby *gun;
    s32 path_index;
    s32 unk_304;
    char pad308[0x30C - 0x308];
    s32 unk_30C;
    long unk_310;
    s32 unk_318;
    char pad31C[0x320 - 0x31C];
    vu0_v4 start_position;
    vu0_v4 unk_330;
    char pad340[0x360 - 0x340];
    s32 unk_360;
    s32 unk_364;
    char pad368[0x36C - 0x368];
    f32 rotation_z;
    char pad370[0x374 - 0x370];
    s32 unk_374;
    char pad378[0x380 - 0x378];
    s32 unk_380;
    char pad384[0x390 - 0x384];
    u8 unk_390[0x490 - 0x390];
    vu0_v4 unk_490;
    s32 unk_4A0;
    s32 unk_4A4;
    char pad4A8[0x4B0 - 0x4A8];
    struct TyhrranoidThreeEyedMoby *attached[8];
    s32 area_index3;
    s32 area_index;
    s32 unk_4D8;
    s32 unk_4DC;
    s32 unk_4E0;
    s32 unk_4E4;
    char pad4E8[0x4EC - 0x4E8];
    s32 area_index2;
    s32 unk_4F0;
    char pad4F4[0x4FC - 0x4F4];
    s32 unk_4FC;
    s32 unk_500;
    char pad504[0x50C - 0x504];
    s32 unk_50C;
    s32 unk_510;
    s32 unk_514;
    s32 unk_518;
} TyhrranoidThreeEyedVars;

extern s32 tyhrranoid_three_eyed_init(struct Moby *);
extern void moby_sounds_stop(TyhrranoidThreeEyedMoby *, s32);
extern void moby_update_bounds(TyhrranoidThreeEyedMoby *);
extern void damage_queue_add(TyhrranoidThreeEyedMoby *, TyhrranoidThreeEyedMoby *, s32, void *, void *, f32);
extern s32 point_in_shape_group(void *, s32);
extern s32 moby_class_change(TyhrranoidThreeEyedMoby *, s32, s32);
extern s32 challenge_mode_active(void);
extern s32 tyhrranoid_three_eyed_perceive(TyhrranoidThreeEyedMoby *);
extern void tyhrranoid_three_eyed_remove_00360D80(TyhrranoidThreeEyedMoby *, s32);
extern s32 moby_state_table_run(TyhrranoidThreeEyedMoby *, void *);
extern void tyhrranoid_three_eyed_end_frame(TyhrranoidThreeEyedMoby *);
extern s32 game_mode_current;
extern vu0_v4 zero_vector __attribute__((section(".sdata")));
extern vu0_v4 camera_position;
extern u8 tyhrranoid_three_eyed_state_table[] __attribute__((section(".sdata")));
extern s32 D_L04_001DD7A4;
__asm__(".extern D_L04_001DD7A4, 4");
extern f32 challenge_health_scale_alt;
__asm__(".extern D_L04_001DA8B0, 4");
extern f32 challenge_damage_scale_alt;
__asm__(".extern D_L04_001DA8B8, 4");
extern f32 challenge_health_scales[];
extern f32 challenge_damage_scales[];
extern s32 level_current;
extern u8 D_0014275C[];
extern u8 annihilation_alt_scale_flag[];

/* Update of the Three-Eyed Tyhrranoid: runs the setup, hides it and its gun while the mode word
   `game_mode_current` is 2 or (level 13) the point at `camera_position` is outside its shape group,
   swaps in a stronger or alternate model on some levels, then runs perception and the state
   table. */
void tyhrranoid_three_eyed_update(struct Moby *moby) {
    TyhrranoidThreeEyedVars *pvars = moby->pvar;

    if (moby->state == 0 && tyhrranoid_three_eyed_init(moby) == 0) {
        return;
    }
    if (game_mode_current == 2) {
        if (((u8)moby->mode_flags ^ 1) & 1) {
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            pvars->gun->flags |= 0x41;
            pvars->gun->flags &= 0xEFFF;
            pvars->gun->unk_98 = 0;
            moby_sounds_stop(pvars->gun, 1);
            pvars->unk_514 = 1;
        }
        return;
    }
    if (pvars->unk_514 != 0) {
        moby->mode_flags &= 0xFFBE;
        moby->mode_flags |= moby->pclass->mode_flags & 0x1000;
        moby->collision = moby->pclass->collision;
        pvars->gun->flags &= 0xFFBE;
        pvars->gun->flags |= pvars->gun->cls->unk_44 & 0x1000;
        pvars->gun->unk_98 = pvars->gun->cls->unk_10;
        pvars->unk_514 = 0;
    }
    if (moby->behavior != 5 && pvars->health <= 0.0f) {
        vu0_v4 push;

        moby->collision = moby->pclass->collision;
        moby_update_bounds(moby);
        push = zero_vector;
        damage_queue_add(moby, moby, 0x10000, &moby->position, &zero_vector, 100.0f);
    }
    if (pvars->area_index2 != -1 && moby->behavior != 7 && moby->state != 0 && level_current == 0xD) {
        if (point_in_shape_group(&camera_position, pvars->area_index2) == 0) {
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            return;
        }
        moby->mode_flags &= 0xFFBE;
        moby->mode_flags |= moby->pclass->mode_flags & 0x1000;
        moby->collision = moby->pclass->collision;
    }
    if (moby->mode_flags & 1) {
        if (pvars->gun != 0) {
            pvars->gun->flags |= 1;
        }
    } else {
        if (pvars->gun != 0) {
            pvars->gun->flags &= 0xFFFE;
        }
    }
    if ((D_L04_001DD7A4 != 0 || D_0014275C[0] != 0 || level_current == 0x16) && pvars->unk_4FC == 0) {
        if (level_current != 0x16) {
            moby_class_change(moby, 0x1BA2, 0x16E5);
            if (level_current == 0x10 || level_current == 4 || level_current == 9) {
                pvars->max_health = 0x2D;
                pvars->shot_damage = 0x23;
                if (challenge_mode_active() != 0) {
                    pvars->max_health = pvars->max_health * ((level_current == 7 && annihilation_alt_scale_flag[0] != 0) ? challenge_health_scale_alt : challenge_health_scales[level_current]);
                    pvars->shot_damage = pvars->shot_damage * ((level_current == 7 && annihilation_alt_scale_flag[0] != 0) ? challenge_damage_scale_alt : challenge_damage_scales[level_current]);
                }
                pvars->damage2 = pvars->shot_damage;
                pvars->unk_46 = pvars->shot_damage;
                pvars->health = pvars->max_health;
            }
        } else {
            moby_class_change(moby, 0x1F05, 0x16E5);
        }
        moby->oclass = 0x16E5;
        pvars->unk_4FC = 1;
    } else if (D_0014275C[0] == 0 && pvars->unk_518 == 0 && (level_current == 0xD || level_current == 0x10 || level_current == 0xC)) {
        pvars->unk_518 = 1;
        moby_class_change(moby, 0x1F04, 0x16E5);
        moby->oclass = 0x16E5;
    }
    if (tyhrranoid_three_eyed_perceive(moby) != 0) {
        tyhrranoid_three_eyed_remove_00360D80(moby, 1);
        return;
    }
    if (moby_state_table_run(moby, tyhrranoid_three_eyed_state_table) != 0) {
        tyhrranoid_three_eyed_end_frame(moby);
    }
}
/* localdecomp:end func_L04_00360D80 */

/* localdecomp:start func_L04_00361208 */
typedef struct {
    void (*fn0)(TyhrranoidThreeEyedMoby *);
} TyhrranoidHandoffInterface;


extern s32 rand_below(s32);
extern void vec_set_length(void *, void *, f32);
extern void walker_set_params(TyhrranoidThreeEyedMoby *, f32, f32, f32, f32);
extern TyhrranoidThreeEyedMoby *moby_spawn(s32, s32);
extern void moby_follow_parent(TyhrranoidThreeEyedMoby *, TyhrranoidThreeEyedMoby *);
extern TyhrranoidHandoffInterface *class_vtable_get_kind0_00361208(s32, s32);
extern void moby_anim_blend(TyhrranoidThreeEyedMoby *, s32, s32, s32);
extern void moby_remove(void *);
extern void moby_set_state(TyhrranoidThreeEyedMoby *, s32, s32);
extern void tyhrranoid_three_eyed_go_dormant_00361208(TyhrranoidThreeEyedMoby *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 skill_point_13_kill_count_marcadia;
__asm__(".extern D_L04_001DD6C8, 4");
extern struct Moby *moby_array;
extern struct Moby *moby_array_end;
extern Cuboid *cuboid_table;
extern vu0_v4 coll_hit_position;

/* Sets up a Three-Eyed Tyhrranoid: collects the class 0x1BAF mobys as attachments, sets its
   tunables, spawns its gun and picks the starting state. Returns 0 when it instead hands the
   moby to the class 0x19E1 routine, so the update must stop. */
s32 tyhrranoid_three_eyed_init(struct Moby *moby) {
    TyhrranoidThreeEyedVars *pvars = moby->pvar;
    TyhrranoidThreeEyedMoby **slots;
    void *bc;
    s32 part_count = 0;
    s32 i;
    TyhrranoidThreeEyedMoby *other;
    Cuboid *cuboid;
    TyhrranoidHandoffInterface *iface;
    vu0_v4 from;
    vu0_v4 to;

    skill_point_13_kill_count_marcadia = 0;
    pvars->unk_50C = 0;
    if (pvars->unk_4E4 != 0) {
        pvars->unk_4A4 = 1;
    }
    pvars->unk_4D8 = 0;
    slots = pvars->attached;
    pvars->unk_3F = 0;
    bc = pvars->unk_390;
    for (i = 7; i >= 0; i--) {
        pvars->attached[i] = 0;
    }
    if (moby->oclass == 0x1BA2) {
        pvars->unk_364 = moby->oclass;
        moby_class_change(moby, 0x1BA2, 0x16E5);
    } else {
        pvars->unk_364 = 0x16E5;
    }
    for (other = moby_array; other < moby_array_end; other++) {
        if (other->unk_AA == 0x1BAF) {
            slots[part_count] = other;
            other->unk_98 = 0;
            other->flags = (other->flags | 0x41) & 0xEFFF;
            moby_sounds_stop(other, 1);
            part_count++;
            if (part_count >= 8) {
                break;
            }
        }
    }
    if ((rand_below(2) != 0 || pvars->unk_4F0 != 0) && pvars->unk_4F0 != -1) {
        moby->mode_flags |= 0x8000;
    }
    moby->scale = moby->pclass->scale;
    pvars->unk_490 = moby->position;
    if (pvars->unk_304 != -1) {
        cuboid = &cuboid_table[pvars->unk_304];
        pvars->start_position = cuboid->position;
        vec_set_length(&pvars->unk_330, &cuboid->axes[1], 1.0f);
        pvars->rotation_z = cuboid->angles.z;
    } else {
        pvars->start_position = moby->position;
        pvars->unk_330 = moby->matrix[1];
        pvars->rotation_z = moby->rotation.z;
    }
    if (pvars->unk_30C != -1) {
        pvars->unk_318 = 1;
    }
    if (pvars->unk_4E4 != 0) {
        pvars->unk_318 = 1;
    }
    pvars->state = 0x19;
    pvars->behavior = 5;
    pvars->light_hit_sequence = 0xF;
    pvars->light_hit_key = 0;
    pvars->finish_frame = 0x14;
    pvars->heavy_hit_sequence = 0x11;
    pvars->unk_1CE = 6;
    pvars->unk_1CF = 0xC;
    pvars->death_sequence = 0x12;
    pvars->unk_1CC = 0;
    pvars->unk_1CD = 0;
    pvars->heavy_hit_key = 0;
    pvars->death_key = 0;
    pvars->no_flinch = 1;
    pvars->checks_ground = 1;
    pvars->hit_speed = 0.3f;
    pvars->hit_up_speed = 0.020000001f;
    pvars->hit_acceleration = 0.010000001f;
    pvars->hit_fall_acceleration = 0.014f;
    pvars->damping = 0.00080000004f;
    pvars->probe_range = 2.5f;
    pvars->probe_offset = 0.75f;
    pvars->repel = 0.35f;
    if (level_current == 0xC) {
        pvars->lethal_materials = 0x280B;
    }
    pvars->minimum_height = moby->position.z - 10.0f;
    if (pvars->unk_250 != 0) {
        pvars->ground_snap = 1.0f;
    }
    if (level_current == 0xC) {
        pvars->ground_snap = 0.5f;
    }
    pvars->collision_id = pvars->unk_4DC;
    if (level_current == 0xD) {
        pvars->minimum_height = moby->position.z - 30.0f;
    }
    pvars->basis = bc;
    pvars->walker_radius = 0.7f;
    pvars->clearance = 0.3f;
    pvars->step_up = 1.0f;
    pvars->step_down = 2.0f;
    pvars->max_slope = 1.4835298f;
    pvars->turn_limit = 0.34906584f;
    pvars->gravity = 0.008f;
    walker_set_params(moby, 0.0064000003f, 0.120000005f, 0.010053097f, 0.25132743f);
    pvars->look_distance = 0x14;
    pvars->look_height = 0xE;
    if (pvars->unk_4E4 != 0) {
        pvars->step_up = 0.7f;
        pvars->step_down = 0.7f;
        pvars->walker_flags |= 4;
        moby->mode_flags |= 0x100;
        pvars->max_slope = 12.566371f;
        pvars->unk_318 = 1;
        pvars->walker_flags |= 1;
    }
    if (pvars->max_health == 0) {
        pvars->max_health = 0x14;
        pvars->health = 20.0f;
    }
    pvars->aim_height = 1.2f;
    pvars->team = 1;
    pvars->unk_39 = 1;
    if (pvars->unk_4E0 == 0) {
        pvars->gun = moby_spawn(0x194E, 0x80);
        if (pvars->gun != 0) {
            moby_follow_parent(pvars->gun, moby);
            pvars->gun->unk_32 = moby->draw_dist;
            pvars->unk_240 = pvars->gun;
        }
    }
    pvars->life_state = 1;
    pvars->swallowed = 0;
    pvars->infected = 0;
    pvars->timer = 0;
    pvars->unk_2F4 = 0;
    pvars->unk_2F8 = 0;
    pvars->unk_360 = 0;
    if (pvars->unk_250 > 0) {
        iface = class_vtable_get_kind0_00361208(0x19E1, 0x6C);
        pvars->unk_250 = -1;
        if (moby->cur_seq != 0) {
            moby_anim_blend(moby, 0, 0, 0);
        }
        pvars->unk_25E = 0x1C;
        pvars->unk_25F = 9;
        iface->fn0(moby);
        if (pvars->gun != 0) {
            moby_remove(pvars->gun);
            pvars->gun = 0;
            pvars->unk_240 = 0;
        }
        return 0;
    }
    if (pvars->unk_374 != 0) {
        if (pvars->unk_380 != 0) {
            pvars->start_position = moby->position;
        }
        moby_set_state(moby, 0x1A, 7);
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        if (pvars->gun != 0) {
            pvars->gun->flags |= 0x41;
            pvars->gun->flags &= 0xEFFF;
            pvars->gun->unk_98 = 0;
            moby_sounds_stop(pvars->gun, 1);
        }
    } else if (pvars->unk_4E0 != 0) {
        tyhrranoid_three_eyed_go_dormant_00361208(moby);
    } else {
        moby_set_state(moby, 1, 1);
        if (moby->cur_seq != 0) {
            moby_anim_blend(moby, 0, 0, 0);
        }
        if (pvars->unk_4A0 != 0 && moby->cur_seq != 4) {
            moby_anim_blend(moby, 4, 0, 0);
        }
        if (pvars->unk_310 != -1) {
            moby_set_state(moby, 5, 6);
        }
        if (pvars->path_index != -1) {
            moby_set_state(moby, 2, -1);
        } else if (pvars->unk_318 == 0) {
            moby_set_state(moby, 4, -1);
        }
    }
    if (level_current == 0x10 && pvars->unk_4E4 != 0) {
        vec_set_length(&from, &moby->matrix[2], 2.0f);
        vec_set_length(&from, &moby->matrix[2], -1.0f);
        if (coll_line(&from, &to, 0, moby, 0) != 0) {
            moby->position = coll_hit_position;
        }
    }
    return 1;
}
/* localdecomp:end func_L04_00361208 */

/* localdecomp:start func_L04_00361948 */
extern void moby_joint_matrix(void *, s32, void *);
extern void moby_play_sound();
extern u8 *muzzle_flash_spawn(void *, void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern void vec3_lerp(void *, void *, void *, f32);
extern void moby_point_position(void *, s32, void *);
extern void bolt_projectile_spawn(void *, void *, void *, s32, f32);
extern f32 tyhrranoid_three_eyed_shot_speed;
__asm__(".extern D_L04_001DD6E4, 4");

/* Fires one shot of the volley: muzzle flash, then a projectile whose direction blends from the
   aim point towards the gun's forward by n / dd, if nothing blocks the barrel. Infected ones
   fire with the extra damage flag 0x10000. */
void tyhrranoid_three_eyed_volley_fire(struct Moby *moby, struct TyhrranoidThreeEyed2Vars *pvars, s32 shot, s32 shot_count) {
    vu0_v4 to_aim;
    vu0_v4 forward;
    vu0_v4 velocity;
    vu0_v4 muzzle[4];
    vu0_v4 a;
    vu0_v4 b;

    moby_joint_matrix(pvars->unk_2FC, 0, muzzle);
    moby_play_sound(0, 0, moby);
    a = muzzle[3];
    b = muzzle[0];
    muzzle_flash_spawn(moby, &a, &b, 0.649999976f);
    vec_sub_ba(&to_aim, &pvars->unk_220, &muzzle[3]);
    vec_set_length(&to_aim, &to_aim, tyhrranoid_three_eyed_shot_speed * 0.0200000014f);
    if (pvars->unk_4E4 == 0) {
        if (angle_between(moby->rotation.z, fast_atan2(pvars->unk_220.x - moby->position.x, pvars->unk_220.y - moby->position.y)) > 1.04719758f) {
            vec_set_length(&to_aim, &muzzle[0], tyhrranoid_three_eyed_shot_speed * 0.0200000014f);
        }
    }
    vec_set_length(&forward, &muzzle[0], tyhrranoid_three_eyed_shot_speed * 0.0200000014f);
    vec3_lerp(&velocity, &to_aim, &forward, (f32)shot / (f32)shot_count);
    if (level_current == 0xD) {
        if (velocity.z < -0.17453292f) {
            velocity.z = -0.17453292f;
        }
    }
    moby_point_position(pvars->unk_2FC, 0, &b);
    moby_point_position(moby, 0, &a);
    if (coll_line(&a, &b, 0x10, moby, 0) == 0) {
        if (pvars->unk_5F != 0) {
            bolt_projectile_spawn(moby, &velocity, &muzzle[3], 0x10001, pvars->damage);
        } else {
            bolt_projectile_spawn(moby, &velocity, &muzzle[3], 1, pvars->damage);
        }
    }
}
/* localdecomp:end func_L04_00361948 */

/* localdecomp:start func_L04_00361BD0 */
extern f32 vec3_dot(void *, void *);
extern f32 angle_sub(f32, f32);
extern f32 angle_add(f32, f32);
extern s32 walker_step_with_params(void *, void *, s32, f32, f32, f32, f32);
extern s32 walker_turn_towards(void *, f32);
extern f32 tyhrranoid_three_eyed_yaw_limit_degrees;
__asm__(".extern D_L04_001DD6E0, 4");
extern f32 tyhrranoid_three_eyed_post_step_distance;
__asm__(".extern D_L04_001DD6CC, 4");

/* Moves the Tyhrranoid towards the point t along its post direction and turns its yaw towards a
   heading swung from the post yaw by the angle to the aim point, clamped to `tyhrranoid_three_eyed_yaw_limit_degrees`
   degrees. */
void tyhrranoid_three_eyed_guard_move(struct Moby *moby, struct TyhrranoidThreeEyedVars *pvars, f32 distance) {
    vu0_v4 point;
    vu0_v4 to_aim;
    f32 swing;
    f32 max_swing;

    vec_set_length(&point, &pvars->unk_330, tyhrranoid_three_eyed_post_step_distance * distance);
    vec_add_ab(&point, &point, &pvars->start_position);
    vec_sub_ab(&to_aim, &pvars->target_info.position, &point);
    swing = DEG_TO_RAD(180.0f) - angle_between(pvars->yaw, fast_atan2(to_aim.x, to_aim.y));
    max_swing = tyhrranoid_three_eyed_yaw_limit_degrees * DEG_TO_RAD(1.0f);
    if (max_swing < swing) {
        swing = max_swing;
    }
    if (0.0f < vec3_dot(&pvars->unk_330, &to_aim)) {
        swing = angle_sub(pvars->yaw, swing);
    } else {
        swing = angle_add(pvars->yaw, swing);
    }
    walker_step_with_params(moby, &point, 0x10, fast_atan2(point.x - moby->position.x, point.y - moby->position.y), -1.0f, -1.0f, -1.0f);
    walker_turn_towards(moby, swing);
}
/* localdecomp:end func_L04_00361BD0 */

/* localdecomp:start func_L04_00361D20 */
__asm__(".extern D_L04_001DD6E0, 4");

/* Returns 1 when pvar +0x308 is set, the Tyhrranoid is not infected, and the aim point lies
   within `tyhrranoid_three_eyed_yaw_limit_degrees` degrees of directly behind the post yaw. */
s32 tyhrranoid_three_eyed_target_behind_post(struct Moby *moby, struct TyhrranoidThreeEyedVars *pvars) {
    vu0_v4 to_aim;
    if (pvars->unk_308 == 0) {
        return 0;
    }
    if (pvars->damage.infected != 0) {
        return 0;
    }
    vec_sub_ba(&to_aim, &pvars->target_info.position, &pvars->start_position);
    if (DEG_TO_RAD(180.0f) - angle_between(pvars->yaw, fast_atan2(to_aim.x, to_aim.y)) < tyhrranoid_three_eyed_yaw_limit_degrees * DEG_TO_RAD(1.0f)) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_00361D20 */

/* localdecomp:start func_L04_00361DB8 */
/* Always returns 0; it tests the state and animation but both paths give 0. */
s32 tyhrranoid_three_eyed_can_react_stub(struct Moby *moby) {
    u8 sequence;
    if ((u32)(moby->state - 0x12) >= 7) {
        sequence = moby->behavior;
        if (sequence != 5 && sequence != 8 && sequence != 7) {
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L04_00361DB8 */

/* localdecomp:start func_L04_00361DF8 */


extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(TyhrranoidThreeEyedMoby *);
extern s32 tyhrranoid_three_eyed_can_react_stub_00361DF8(TyhrranoidThreeEyedMoby *, TyhrranoidThreeEyedVars *);
extern f32 vec_distance_xy(void *, void *);
extern void moby_attach_to_joint(TyhrranoidThreeEyedMoby *, TyhrranoidThreeEyedMoby *, s32, s32);
extern s32 enemy_take_hit(TyhrranoidThreeEyedMoby *, void *, s32, s32, s32);
extern void moby_play_sound(s32, s32, TyhrranoidThreeEyedMoby *);
extern void alert_group_e81e0(s32, s32);
extern void tyhrranoid_l04_group_alert(TyhrranoidThreeEyedMoby *);
extern s32 enemy_infection_update(TyhrranoidThreeEyedMoby *, void *, s32);
extern void skill_point_award(s32);
extern void tyhrranoid_three_eyed_die(TyhrranoidThreeEyedMoby *);
extern void enemy_roster_add(TyhrranoidThreeEyedMoby *, s32);
extern void enemy_find_target(TyhrranoidThreeEyedMoby *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern vu0_v4 camera_transform_marcadia;
extern TyhrranoidThreeEyedMoby *D_L04_001E0E78;
extern struct WeaponRow weapon_table_marcadia[];
extern u8 nitro_weapon_row[];
extern s32 skill_point_23_kill_count_marcadia;
extern s32 frame_counter;
extern struct Hero hero;

/* Perception and damage for the Three-Eyed Tyhrranoid: handles hits, infection and death, keeps
   the gun on its joint and looks for targets every 8th frame. Returns 1 when it has died and
   must be removed. */
s32 tyhrranoid_three_eyed_perceive(TyhrranoidThreeEyedMoby *moby) {
    TyhrranoidThreeEyedVars *pvars = moby->pvars;
    s32 i;
    s32 old_health;
    s32 reaction;
    u8 t;

    if (0.0f < pvars->health) {
        for (i = 0; i < 8; i++) {
            if (pvars->attached[i] != 0) {
                pvars->attached[i]->unk_98 = pvars->attached[i]->cls->unk_10;
                moby_update_bounds(pvars->attached[i]);
            }
        }
    }
    if (moby->in_view != 0 && vec_distance_squared(&camera_transform_marcadia, &moby->pos) < 576.0f) {
        moby_ground_probe(moby);
        moby->shadow_range = 0x16;
    }
    if (pvars->life_state == 2) {
        tyhrranoid_three_eyed_die(moby);
        return 1;
    }
    if (pvars->unk_61 == 0x3F && tyhrranoid_three_eyed_can_react_stub_00361DF8(moby, pvars) != 0) {
        moby_set_state(moby, 0x1D, -1);
        if (moby->cur_seq != 0x14) {
            moby_anim_blend(moby, 0x14, 1, 2);
        }
    }
    if (D_L04_001E0E78 != 0 && tyhrranoid_three_eyed_can_react_stub_00361DF8(moby, pvars) != 0 &&
        vec_distance_xy(&moby->pos, &D_L04_001E0E78->pos) < 6.0f &&
        pvars->health <= (weapon_table_marcadia + nitro_weapon_row[0])->damage) {
        moby_set_state(moby, 0x1D, -1);
        if (moby->cur_seq != 0x14) {
            moby_anim_blend(moby, 0x14, 1, 2);
        }
    }
    if (pvars->gun != 0) {
        moby_attach_to_joint(moby, pvars->gun, 0, 0);
    }
    old_health = pvars->health;
    if (pvars->unk_4E4 != 0) {
        reaction = enemy_take_hit(moby, pvars->unk_160, 0, 0, 1);
        if (reaction != 0) {
            if (reaction >= 2) {
                moby_play_sound(5, 0, moby);
            }
            for (i = 0; i < 8; i++) {
                if (pvars->attached[i] != 0) {
                    pvars->attached[i]->unk_98 = 0;
                    moby_update_bounds(pvars->attached[i]);
                }
            }
            if (moby->group != 0xFF) {
                alert_group_e81e0(moby->group, 0);
            }
            tyhrranoid_l04_group_alert(moby);
        }
    } else if (enemy_take_hit(moby, pvars->unk_160, 0, 0, 0) != 0) {
        moby_play_sound(5, 0, moby);
        for (i = 0; i < 8; i++) {
            if (pvars->attached[i] != 0) {
                pvars->attached[i]->unk_98 = 0;
                moby_update_bounds(pvars->attached[i]);
            }
        }
        if (moby->group != 0xFF) {
            alert_group_e81e0(moby->group, 0);
        }
        tyhrranoid_l04_group_alert(moby);
    }
    if (pvars->health < (f32)old_health) {
        pvars->unk_2F8 = 1;
        tyhrranoid_l04_group_alert(moby);
    }
    enemy_infection_update(moby, &pvars->health, 0);
    if (pvars->infected != 0 && level_current == 0x16 && pvars->unk_50C == 0) {
        pvars->unk_50C = 1;
        if (++skill_point_23_kill_count_marcadia >= 15) {
            skill_point_award(0x17);
        }
    }
    if (pvars->swallowed != 0) {
        tyhrranoid_three_eyed_die(moby);
        return 1;
    }
    if (((*(unsigned long *)&moby->update_dist & 0x104100000000L) != 0x4100000000L || moby->unk_98 != 0) && 0.0f < pvars->health) {
        if (pvars->infected != 0) {
            enemy_roster_add(moby, 5);
        } else if (level_current != 9 || moby->uid == 0xCA || moby->behavior == 3 || moby->behavior == 5) {
            enemy_roster_add(moby, 3);
        }
    }
    if ((moby->uid + 8) % 8 == frame_counter % 8) {
        if (pvars->infected != 0) {
            if (moby->behavior == 1) {
                enemy_find_target(moby, pvars->unk_2E0, 0, 0, 0, 0, 3, 0, 0, 0, pvars->unk_2E4, 10.0f, 1.0f);
            } else {
                enemy_find_target(moby, pvars->unk_2E8, 0, 0, 0, 0, 3, 0, 0, 0, pvars->unk_2EC, 10.0f, 1.0f);
            }
        } else if (moby->behavior == 1 || moby->behavior == 8) {
            enemy_find_target(moby, pvars->unk_2E0, 0, 0, 0, 0, 1, pvars->unk_500 != 0, 0, pvars->unk_510 != 0, pvars->unk_2E4, 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, pvars->unk_2E8, 0, 0, 0, 0, 1, pvars->unk_500 != 0, 0, pvars->unk_510 != 0, pvars->unk_2EC, 10.0f, 1.0f);
        }
    }
    if (pvars->area_index3 != -1 && pvars->area_index != -1 && (pvars->target_valid != 1 || level_current == 0x1D)) {
        t = moby->behavior;
        if (t == 1 || t == 4 || t == 2 || (level_current == 0x1D && t == 3)) {
            if (point_in_shape_group(&hero.pos, pvars->area_index3) != 0) {
                pvars->unk_4D8 = 1;
                pvars->target_moby = hero.body_moby;
                pvars->target_position = hero.body_center;
            } else {
                pvars->unk_4D8 = 0;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L04_00361DF8 */

/* localdecomp:start func_L04_00362490 */
typedef struct {
    void (*fn0)(void *);
    void (*fn4)(void *);
} Iface;

typedef struct {
    char pad0[0x240];
    s32 unk_240;
    char pad244[0x250 - 0x244];
    s32 unk_250;
    char pad254[0x2FC - 0x254];
    void *moby;
    char pad300[0x4E0 - 0x300];
    s32 unk_4E0;
} Vars;

typedef struct {
    char pad0[0x68];
    Vars *vars;
} Moby;

extern Iface *class_vtable_get_kind0(s32, s32);
extern void tyhrranoid_three_eyed_go_dormant(Moby *);

/* Removes a dead Tyhrranoid and its gun. Depending on its pvars it instead goes through the
   class 0x19E1 routine (with a second call when arg1 is set) or through `tyhrranoid_three_eyed_go_dormant`. */
void tyhrranoid_three_eyed_remove(Moby *moby, s32 extra) {
    Vars *pvars = moby->vars;
    Iface *iface;

    if (pvars->moby != 0) {
        moby_remove(pvars->moby);
        pvars->moby = 0;
        pvars->unk_240 = 0;
    }
    if (pvars->unk_250 != 0) {
        iface = class_vtable_get_kind0(6625, 108);
        iface->fn0(moby);
        if (extra != 0) {
            iface->fn4(moby);
        }
    } else if (pvars->unk_4E0 != 0) {
        tyhrranoid_three_eyed_go_dormant(moby);
    } else {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L04_00362490 */
