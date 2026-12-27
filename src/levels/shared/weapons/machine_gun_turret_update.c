#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_12.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_12.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/sound.h"
#include "structs/weapons_types.h"
#include "structs/cuboid.h"

typedef struct {
    /* 0x00 */ u8 pad[0x60];
    /* 0x60 */ u8 unk_60;
} V_3D6A28;
typedef struct {
    /* 0x00 */ u8 pad[0x68];
    /* 0x68 */ V_3D6A28 *unk_68;
} M_3D6A28;
typedef struct {
    /* 0x000 */ u8 pad[0x70];
    /* 0x070 */ u8 unk_70[0x100];
    /* 0x170 */ s32 unk_170;
    /* 0x174 */ u8 pad174[0x18C - 0x174];
    /* 0x18C */ M_3D6A28 *unk_18C;
} B_3D6A28;
typedef struct {
    /* 0x00 */ u8 pad[0xA8];
    /* 0xA8 */ u8 unk_A8;
} O_3D6A28;


/* localdecomp:start func_L12_003D7BE8 */
#include "vu0.h"


extern u8 sound_slots_base[];
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern f32 machine_gun_turret_max_spin;
extern f32 machine_gun_turret_spin_up_step;
extern f32 machine_gun_turret_spin_down_step;
extern s32 machine_gun_turret_smoke_red;
extern s32 machine_gun_turret_smoke_green;
extern s32 machine_gun_turret_smoke_blue;
extern s32 machine_gun_turret_smoke_alpha;
extern s32 machine_gun_turret_smoke_life;
extern s32 machine_gun_turret_smoke_size;
extern s32 machine_gun_turret_smoke_growth;
extern f32 machine_gun_turret_smoke_speed;
extern s32 machine_gun_turret_smoke_count;
extern s32 machine_gun_turret_smoke_additive;
extern f32 machine_gun_turret_smoke_spread_min;
extern f32 machine_gun_turret_smoke_spread_max;
extern f32 machine_gun_turret_smoke_rise_min;
extern f32 machine_gun_turret_smoke_rise_max;
extern f32 machine_gun_turret_bolt_speed;
extern f32 machine_gun_turret_bolt_max_step;
extern f32 machine_gun_turret_flash_scale;
extern f32 machine_gun_turret_muzzle_damage_radius;
extern s32 level_frame_counter_rilgar;
__asm__(".extern D_L12_001DF018, 4");
__asm__(".extern D_L12_001DF01C, 4");
__asm__(".extern D_L12_001DF020, 4");
__asm__(".extern D_L12_001DF094, 4");
__asm__(".extern D_L12_001DF098, 4");
__asm__(".extern D_L12_001DF09C, 4");
__asm__(".extern D_L12_001DF0A0, 4");
__asm__(".extern D_L12_001DF0A4, 4");
__asm__(".extern D_L12_001DF0A8, 4");
__asm__(".extern D_L12_001DF0AC, 4");
__asm__(".extern D_L12_001DF0B0, 4");
__asm__(".extern D_L12_001DF0B4, 4");
__asm__(".extern D_L12_001DF0B8, 4");
__asm__(".extern D_L12_001DF0BC, 4");
__asm__(".extern D_L12_001DF0C0, 4");
__asm__(".extern D_L12_001DF0C4, 4");
__asm__(".extern D_L12_001DF0C8, 4");
__asm__(".extern D_L12_001DF0CC, 4");
__asm__(".extern D_L12_001DF0D0, 4");
__asm__(".extern D_L12_001DF0D4, 4");
__asm__(".extern D_L12_001DF0D8, 4");

extern s32 turret_l12_init(void *, void *);
extern void turret_remove(void *, s32);
extern void turret_find_target(void *, void *, s32);
extern void machine_gun_turret_aim(void *);
extern void turret_muzzle_flash_draw(void *);
extern s32 moby_state_entered(void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void sound_stop(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_set_state(void *, s32, s32);
extern f32 angle_add(f32, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern void draw_callback_add(void *, void *);
extern void moby_point_position(void *, s32, void *);
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern u8 *particle_spawn_smoke_puff(void *, void *, s32, s32, s32, s32, s32, s32);
extern void moby_joint_matrix(void *, s32, void *);
extern void laser_bolt_spawn(void *, void *, void *, s32, void *, s32, u32, f32, f32);
extern void particle_spawn_sparkle(void *, f32, s32, f32, s32, s32, s32, void *, f32, s32);
extern void particle_spawn_burst(void *, s32, f32, f32, s32, s32, s32, void *, s32, s32, s32, s32);
extern f32 vec_distance_squared(void *, void *);
extern void ball_damage_pushed(u8 *, u8 *, s32, s32, s32, s32, f32, f32, f32);
extern void moby_set_triggered(void *, s32);

/* Update of what is probably a gun turret. It tracks a target, spins up, then fires from joint 3
   every ninth frame with a muzzle flash and particles, and spins down once the target is lost. */
void machine_gun_turret_update(struct Moby *moby) {
    MachineGunTurretUpdateVars *pvars = moby->pvar;
    struct SoundSlot *slot;
    s32 slot_index;
    f32 radius_squared;
    s32 i;
    vu0_v4 muzzle_pos;
    vu0_v4 velocity;
    vu0_v4 random_offset;
    TurretJointMatrix joint_matrix;
    vu0_v4 aim_point;
    vu0_v4 shot_start;
    vu0_v4 flash_pos;

    if (moby->state == 0 && turret_l12_init(moby, pvars) == 0) {
        return;
    }
    if (turret_take_hits(moby, pvars) == 0) {
        turret_remove(moby, 1);
        return;
    }
    switch (moby->state) {
    /* State 1: idle. 2: found a target. 3: spinning up. 4: spinning down. 5: firing. */
    case 1:
        if (moby_state_entered(moby)) {
            moby_anim_blend(moby, 1, 0, 12);
        }
        slot_index = pvars->unk_17C;
        if (slot_index != -1) {
            slot = (struct SoundSlot *)(sound_slots_base + slot_index * 0x80);
            if (slot->owner == moby && slot->state != 0) {
                sound_stop(slot_index);
            }
        }
        pvars->unk_17C = -1;
        turret_find_target(moby, pvars, 0);
        machine_gun_turret_aim(moby);
        if (pvars->unk_14C != 0) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby)) {
            moby_anim_blend(moby, 2, 0, 4);
        }
        turret_find_target(moby, pvars, 1);
        if (moby->anim_flags & 2) {
            moby_anim_blend(moby, 3, 0, 4);
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(moby)) {
            if (pvars->unk_17C == -1 || ((struct SoundSlot *)(sound_slots_base + pvars->unk_17C * 0x80))->owner != moby
                || ((struct SoundSlot *)(sound_slots_base + pvars->unk_17C * 0x80))->state == 0) {
                pvars->unk_17C = moby_play_sound(0, 4, moby);
            }
        }
        if (moby->cur_seq != 3) {
            moby_anim_blend(moby, 3, 0, 10);
        }
        turret_find_target(moby, pvars, 1);
        machine_gun_turret_aim(moby);
        pvars->angle += machine_gun_turret_spin_up_step;
        if (machine_gun_turret_max_spin <= pvars->angle) {
            pvars->angle = machine_gun_turret_max_spin;
            moby_set_state(moby, 5, -1);
        }
        pvars->unk_284 = pvars->angle2 = angle_add(pvars->angle2, pvars->angle);
        joint_layer_drive(moby, pvars->layer, 2, 0.043200001f, 0.43200004f);
        if (pvars->unk_14C == 0) {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby)) {
            moby_anim_blend(moby, 1, 0, 12);
        }
        turret_find_target(moby, pvars, 1);
        machine_gun_turret_aim(moby);
        pvars->angle -= machine_gun_turret_spin_down_step;
        if (pvars->angle <= 0.0f) {
            pvars->angle = 0.0f;
            moby_set_state(moby, 1, -1);
        }
        pvars->unk_284 = pvars->angle2 = angle_add(pvars->angle2, pvars->angle);
        joint_layer_drive(moby, pvars->layer, 2, 0.043200001f, 0.43200004f);
        slot_index = pvars->unk_17C;
        if (slot_index != -1) {
            slot = (struct SoundSlot *)(sound_slots_base + slot_index * 0x80);
            if (slot->owner == moby && slot->state != 0) {
                sound_stop(slot_index);
            }
        }
        pvars->unk_17C = -1;
        if (pvars->unk_14C != 0) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 5:
        moby->state_time++;
        if (moby->cur_seq != 3) {
            moby_anim_blend(moby, 3, 0, 10);
        }
        turret_find_target(moby, pvars, 1);
        machine_gun_turret_aim(moby);
        pvars->unk_284 = pvars->angle2 = angle_add(pvars->angle2, pvars->angle);
        joint_layer_drive(moby, pvars->layer, 2, 0.043200001f, 0.43200004f);
        if (pvars->unk_198 != 0) {
            draw_callback_add(turret_muzzle_flash_draw, moby);
        }
        if (pvars->unk_14C == 0) {
            moby_set_state(moby, 4, -1);
        } else {
            moby_point_position(moby, 3, &muzzle_pos);
            for (i = 0; i < machine_gun_turret_smoke_count; i++) {
                *(vu0_q *)&random_offset = 0;
                random_offset.x = rand_range(machine_gun_turret_smoke_spread_min, machine_gun_turret_smoke_spread_max);
                random_offset.y = rand_range(machine_gun_turret_smoke_spread_min, machine_gun_turret_smoke_spread_max);
                random_offset.z = rand_range(machine_gun_turret_smoke_rise_min, machine_gun_turret_smoke_rise_max);
                velocity = random_offset;
                vec_set_length(&velocity, &velocity, machine_gun_turret_smoke_speed * 0.020000001f);
                particle_spawn_smoke_puff(&muzzle_pos, &velocity,
                                  (machine_gun_turret_smoke_alpha << 24) | (machine_gun_turret_smoke_blue << 16) | (machine_gun_turret_smoke_green << 8) | machine_gun_turret_smoke_red,
                                  (machine_gun_turret_smoke_blue << 16) | (machine_gun_turret_smoke_green << 8) | machine_gun_turret_smoke_red,
                                  machine_gun_turret_smoke_life, machine_gun_turret_smoke_size, machine_gun_turret_smoke_growth, machine_gun_turret_smoke_additive);
            }
            if (moby->state_time >= 9) {
                pvars->unk_198 = 4;
                moby->state_time = 0;
                moby_joint_matrix(moby, 3, &joint_matrix);
                velocity = joint_matrix.r[1];
                random_offset = joint_matrix.r[3];
                vec_set_length(&velocity, &velocity, machine_gun_turret_bolt_speed * 0.020000001f);
                shot_start = joint_matrix.r[3];
                flash_pos = joint_matrix.r[3];
                vec_add_ab(&aim_point, &shot_start, &velocity);
                laser_bolt_spawn(&shot_start, &velocity, moby, 0, 0, -1, 0xFFFFFFFF, machine_gun_turret_bolt_max_step, pvars->damage);
                particle_spawn_sparkle(&flash_pos, machine_gun_turret_flash_scale * 7.0f, 7, 0.1f, 0xBF204080, 2, 1, zero_vector, 0.0f, 1);
                particle_spawn_sparkle(&flash_pos, machine_gun_turret_flash_scale * 5.0f, 7, 0.1f, 0xBF2040A0, 2, -1, zero_vector, 0.0f, 1);
                particle_spawn_sparkle(&flash_pos, machine_gun_turret_flash_scale * 3.5f, 7, 0.1f, 0xC0FFFFFF, 2, 1, zero_vector, 0.0f, 1);
                particle_spawn_sparkle(&flash_pos, machine_gun_turret_flash_scale * 2.5f, 7, 0.1f, 0xB0FFFFFF, 2, -1, zero_vector, 0.0f, 1);
                particle_spawn_burst(&flash_pos, 6, 1.08f, 0.84000003f, 0x46787878, 2, 2, zero_vector, 0, 2, 6, 1);
                particle_spawn_burst(&flash_pos, 8, 2.0400002f, 0.84000003f, 0x46787878, 2, -1, zero_vector, 1, 2, 6, 1);
                particle_spawn_burst(&flash_pos, 8, 2.4f, 1.8000001f, 0x2D787878, 2, 1, zero_vector, 1, 2, 6, 1);
            }
            /* Each moby runs this damage test only on some frames, chosen by its address. */
            if ((level_frame_counter_rilgar & 0xC) == (((s32)moby >> 8) & 0xC)) {
                radius_squared = machine_gun_turret_muzzle_damage_radius * machine_gun_turret_muzzle_damage_radius;
                if (vec_distance_squared(&muzzle_pos, &pvars->radius) < radius_squared) {
                    ball_damage_pushed((u8 *)moby, (u8 *)&pvars->radius, 0x10001, 1, 1, 0, 0.5f, pvars->damage * 3.0f, 1.0f);
                }
            }
        }
        break;
    }
    if (pvars->unk_14C == 0 || pvars->unk_174 != 0) {
        moby_set_triggered(moby, 1);
    } else {
        moby_set_triggered(moby, 0);
    }
}
/* localdecomp:end func_L12_003D7BE8 */

/* localdecomp:start func_L12_003D84A0 */


typedef struct {
    u8 pad0[0x10]; vu0_q position; u8 state; u8 pad21[0x30 - 0x21];
    u8 update_dist; u8 in_view; s16 draw_dist; u16 mode_flags; u8 pad36[0x38 - 0x36]; unsigned long light;
    u8 pad40[0xC0 - 0x40]; u8 matrix[0x30]; vu0_v4 rotation;
} TurretPartMoby;

typedef struct {
    /* 0x00 */ u8 pad0[0x40];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ u8 pad4C[0x50 - 0x4C];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 moby_index;
    /* 0x58 */ s32 moby_index2;
    /* 0x5C */ u8 pad5C[0x61 - 0x5C];
    /* 0x61 */ u8 unk_61;
    /* 0x62 */ u8 unk_62;
} TurretShieldVars;

typedef struct TurretShieldMoby {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_q position;
    /* 0x20 */ u8 pad20[0x30 - 0x20];
    /* 0x30 */ u8 update_dist;
    /* 0x31 */ u8 pad31;
    /* 0x32 */ s16 draw_dist;
    /* 0x34 */ u8 pad34[0x64 - 0x34];
    /* 0x64 */ void (*update)(struct TurretShieldMoby *);
    /* 0x68 */ TurretShieldVars *shield_pvars;
} TurretShieldMoby;


typedef struct {
    /* 0x00 */ u8 pad0[0x70];
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ u8 pad74[0x80 - 0x74];
} Blk;

typedef struct {
    /* 0x000 */ u8 pad0[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 pad36[2];
    /* 0x038 */ u8 unk_38;
    /* 0x039 */ u8 unk_39;
    /* 0x03A */ u8 unk_3A;
    /* 0x03B */ u8 pad3B[3];
    /* 0x03E */ u8 unk_3E;
    /* 0x03F */ u8 unk_3F;
    /* 0x040 */ s32 unk_40;
    /* 0x044 */ u8 unk_44;
    /* 0x045 */ u8 pad45[0x58 - 0x45];
    /* 0x058 */ u8 unk_58;
    /* 0x059 */ u8 unk_59;
    /* 0x05A */ u8 pad5A[0x64 - 0x5A];
    /* 0x064 */ u8 unk_64;
    /* 0x065 */ u8 pad65[0x81 - 0x65];
    /* 0x081 */ u8 unk_81;
    /* 0x082 */ u8 pad82[0xB8 - 0x82];
    /* 0x0B8 */ u8 unk_B8;
    /* 0x0B9 */ u8 padB9[0xE7 - 0xB9];
    /* 0x0E7 */ u8 unk_E7;
    /* 0x0E8 */ u8 padE8[0x150 - 0xE8];
    /* 0x150 */ s32 unk_150;
    /* 0x154 */ u8 pad154[0x15E - 0x154];
    /* 0x15E */ u8 unk_15E;
    /* 0x15F */ u8 pad15F[0x17C - 0x15F];
    /* 0x17C */ s32 unk_17C;
    /* 0x180 */ s32 cuboid_index;
    /* 0x184 */ s32 unk_184;
    /* 0x188 */ s32 group;
    /* 0x18C */ TurretShieldMoby *shield;
    /* 0x190 */ s32 unk_190;
    /* 0x194 */ s32 unk_194;
    /* 0x198 */ s32 unk_198;
    /* 0x19C */ f32 unk_19C;
    /* 0x1A0 */ Blk unk_1A0;
    /* 0x220 */ Blk unk_220;
} MachineGunTurretVars;

typedef void (*Fn_003D84A0)(struct Moby *);

extern Fn_003D84A0 *class_vtable_get_kind0(s32, s32);
extern void fill_words(void *, s32, s32);
extern f32 angle_sub(f32, f32);
extern TurretPartMoby *moby_spawn(s32, s32);
extern s32 moby_group_create(TurretPartMoby *);
extern void moby_group_add(s32, TurretPartMoby *);
extern void mat3_from_euler_vu0(void *, void *);
extern void moby_update_bounds(TurretPartMoby *);
extern void moby_anim_cut(struct Moby *, s32, s32);

extern Cuboid *cuboids;
extern struct Moby *moby_array;
extern s32 machine_gun_turret_part_classes[] __attribute__((section(".sdata"))); __asm__(".extern D_L12_001DF030, 4");
extern f32 D_L12_001DF03C; __asm__(".extern D_L12_001DF03C, 4");
extern f32 D_L12_001DF040; __asm__(".extern D_L12_001DF040, 4");
extern f32 D_L12_001DF044; __asm__(".extern D_L12_001DF044, 4");

/* Sets up the turret on its first update: health, collision and joint layers, three extra mobys
   on its cuboid and a class 0x1E6F shield around it. Returns 0 if class 0x19E1's routine takes
   the moby over instead, else 1. */
s32 turret_l12_init(void *moby_arg, void *pvars_arg) {
    struct Moby *moby = moby_arg;
    MachineGunTurretVars *pvars = pvars_arg;
    Cuboid *cuboid;
    vu0_v4 rotation;
    TurretPartMoby *part;
    TurretShieldMoby *shield;
    TurretShieldVars *shield_pvars;
    s32 i;
    s32 moby_index;

    if (pvars->unk_150 > 0) {
        Fn_003D84A0 *f = class_vtable_get_kind0(0x19E1, 0x6C);
        pvars->unk_150 = -1;
        pvars->unk_15E = 6;
        (*f)(moby);
        return 0;
    }
    pvars->unk_B8 = 0xFF;
    pvars->unk_E7 = 1;
    pvars->unk_81 = 0xFF;
    pvars->unk_38 = 2;
    pvars->unk_3A = 0x20;
    pvars->unk_58 = 8;
    pvars->unk_59 = 1;
    pvars->unk_3E = 3;
    pvars->unk_40 = 0;
    pvars->unk_39 = 0;
    pvars->unk_3F = 0;
    pvars->unk_64 = 0;
    if (pvars->unk_34 == 0) {
        pvars->unk_34 = 500;
    }
    pvars->unk_17C = -1;
    pvars->unk_190 = 0;
    pvars->unk_194 = 0;
    pvars->unk_30 = pvars->unk_34;
    pvars->unk_198 = 0;
    if (pvars->unk_44 != 0) {
        pvars->unk_19C = pvars->unk_44;
    } else {
        pvars->unk_19C = 1.0f;
    }
    fill_words(&pvars->unk_1A0, 0, 0x80);
    fill_words(&pvars->unk_220, 0, 0x80);
    pvars->unk_1A0.unk_70 = 1.0f;
    pvars->unk_220.unk_70 = 1.0f;
    cuboid = &cuboids[pvars->cuboid_index];
    rotation = cuboid->angles;
    if (pvars->unk_184 != 0) {
        rotation.z = angle_add(rotation.z, 1.5707964f);
    } else {
        rotation.z = angle_sub(rotation.z, 1.5707964f);
    }
    if (pvars->cuboid_index != -1) {
        pvars->group = -1;
        for (i = 0; i < 3; i++) {
            part = moby_spawn(machine_gun_turret_part_classes[i], 0);
            if (i == 0) {
                pvars->group = moby_group_create(part);
            } else {
                moby_group_add(pvars->group, part);
            }
            part->position = *(vu0_q *)&cuboid->position;
            part->rotation = rotation;
            mat3_from_euler_vu0(part->matrix, &part->rotation);
            if (pvars->unk_184 != 0) {
                part->mode_flags |= 0x8000;
            }
            part->state = 1;
            part->update_dist = 0xFF;
            part->mode_flags &= ~1;
            part->draw_dist = 0xFF;
            part->in_view = 1;
            part->light = moby->light;
            moby_update_bounds(part);
            part->mode_flags |= 0x146;
        }
    }
    shield = (TurretShieldMoby *)moby_spawn(0x1E6F, 0xA0);
    pvars->shield = shield;
    if (shield != 0) {
        shield->position = *(vu0_q *)&moby->position;
        shield_pvars = shield->shield_pvars;
        pvars->shield->update_dist = 0xC0;
        pvars->shield->draw_dist = 0x80;
        fill_words(shield_pvars, 0, 0xA0);
        shield_pvars->unk_40 = D_L12_001DF03C;
        shield_pvars->unk_44 = D_L12_001DF040;
        shield_pvars->unk_48 = D_L12_001DF044;
        shield_pvars->unk_50 = -10;
        moby_index = moby - moby_array;
        shield_pvars->moby_index = moby_index;
        shield_pvars->moby_index2 = moby_index;
        shield_pvars->unk_61 = 1;
        shield_pvars->unk_62 = 0;
        pvars->shield->update(pvars->shield);
    }
    moby_anim_cut(moby, 1, 0);
    moby_set_state(moby, 1, -1);
    return 1;
}
/* localdecomp:end func_L12_003D84A0 */
