#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_12.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_12.h"
#include "names/levels/shared.h"

typedef struct { u8 pad[0x60]; u8 x60; } V_3D6A28;
typedef struct { u8 pad[0x68]; V_3D6A28 *x68; } M_3D6A28;
typedef struct { u8 pad[0x70]; u8 x70[0x100]; s32 x170; u8 pad174[0x18C - 0x174]; M_3D6A28 *x18C; } B_3D6A28;
typedef struct { u8 pad[0xA8]; u8 xA8; } O_3D6A28;

typedef struct { s32 x0; f32 x4; s32 x8; f32 xC; u8 pad10[0x20 - 0x10]; s32 x20; s32 x24; u8 pad28[0x3C - 0x28]; s32 x3C; u8 pad40[0x54 - 0x40]; s32 x54; } Src_003D9000;
typedef struct { u8 pad[0x68]; Src_003D9000 *x68; } Req_003D9000;
typedef struct { u8 pad[0x160]; f32 x160; s32 x164; f32 x168; s32 x16C; s32 x170; s32 x174; u8 pad178[0x180 - 0x178]; s32 x180; s32 x184; } Dst_003D9000;
typedef struct { u8 pad[0x68]; Dst_003D9000 *x68; } Obj_003D9000;

/* localdecomp:start func_L12_003D7BE8 */
#include "vu0.h"

typedef int u128_003D7BE8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003D7BE8;
typedef struct { V4_003D7BE8 r[4]; } TurretJointMatrix;
typedef struct {
    u8 pad0[0x130];
    V4_003D7BE8 x130;
    u8 pad140[0x14C - 0x140];
    s16 x14C;
    u8 pad14E[0x174 - 0x14E];
    s32 x174;
    u8 pad178[0x17C - 0x178];
    s32 x17C;
    u8 pad180[0x190 - 0x180];
    f32 x190;
    f32 x194;
    s32 x198;
    f32 x19C;
    u8 pad1A0[0x220 - 0x1A0];
    u8 x220[0x284 - 0x220];
    f32 x284;
} Vars_003D7BE8;
typedef struct {
    u8 pad0[0x20];
    u8 x20;
    u8 pad21[0x43 - 0x21];
    u8 x43;
    u8 pad44[0x60 - 0x44];
    u8 x60;
    u8 pad61[0x68 - 0x61];
    Vars_003D7BE8 *x68;
    u8 pad6C[0x96 - 0x6C];
    u16 x96;
} MachineGunTurretMoby;
typedef struct {
    u8 pad0[0xD0];
    u8 xD0;
    u8 padD1[0xDC - 0xD1];
    void *xDC;
} TurretSoundSlot;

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
void machine_gun_turret_update(MachineGunTurretMoby *moby) {
    Vars_003D7BE8 *pvars = moby->x68;
    TurretSoundSlot *slot;
    s32 slot_index;
    f32 radius_squared;
    s32 i;
    V4_003D7BE8 muzzle_pos;
    V4_003D7BE8 velocity;
    V4_003D7BE8 random_offset;
    TurretJointMatrix joint_matrix;
    V4_003D7BE8 aim_point;
    V4_003D7BE8 shot_start;
    V4_003D7BE8 flash_pos;

    if (moby->x20 == 0 && turret_l12_init(moby, pvars) == 0) {
        return;
    }
    if (turret_take_hits((O_3D6A28 *)moby, (B_3D6A28 *)pvars) == 0) {
        turret_remove(moby, 1);
        return;
    }
    switch (moby->x20) {
    /* State 1: idle. 2: found a target. 3: spinning up. 4: spinning down. 5: firing. */
    case 1:
        if (moby_state_entered(moby)) {
            moby_anim_blend(moby, 1, 0, 12);
        }
        slot_index = pvars->x17C;
        if (slot_index != -1) {
            slot = (TurretSoundSlot *)(sound_slots_base + slot_index * 0x80);
            if (slot->xDC == moby && slot->xD0 != 0) {
                sound_stop(slot_index);
            }
        }
        pvars->x17C = -1;
        turret_find_target(moby, pvars, 0);
        machine_gun_turret_aim(moby);
        if (pvars->x14C != 0) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby)) {
            moby_anim_blend(moby, 2, 0, 4);
        }
        turret_find_target(moby, pvars, 1);
        if (moby->x60 & 2) {
            moby_anim_blend(moby, 3, 0, 4);
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(moby)) {
            if (pvars->x17C == -1 || ((TurretSoundSlot *)(sound_slots_base + pvars->x17C * 0x80))->xDC != moby
                || ((TurretSoundSlot *)(sound_slots_base + pvars->x17C * 0x80))->xD0 == 0) {
                pvars->x17C = moby_play_sound(0, 4, moby);
            }
        }
        if (moby->x43 != 3) {
            moby_anim_blend(moby, 3, 0, 10);
        }
        turret_find_target(moby, pvars, 1);
        machine_gun_turret_aim(moby);
        pvars->x190 += machine_gun_turret_spin_up_step;
        if (machine_gun_turret_max_spin <= pvars->x190) {
            pvars->x190 = machine_gun_turret_max_spin;
            moby_set_state(moby, 5, -1);
        }
        pvars->x284 = pvars->x194 = angle_add(pvars->x194, pvars->x190);
        joint_layer_drive(moby, pvars->x220, 2, 0.043200001f, 0.43200004f);
        if (pvars->x14C == 0) {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby)) {
            moby_anim_blend(moby, 1, 0, 12);
        }
        turret_find_target(moby, pvars, 1);
        machine_gun_turret_aim(moby);
        pvars->x190 -= machine_gun_turret_spin_down_step;
        if (pvars->x190 <= 0.0f) {
            pvars->x190 = 0.0f;
            moby_set_state(moby, 1, -1);
        }
        pvars->x284 = pvars->x194 = angle_add(pvars->x194, pvars->x190);
        joint_layer_drive(moby, pvars->x220, 2, 0.043200001f, 0.43200004f);
        slot_index = pvars->x17C;
        if (slot_index != -1) {
            slot = (TurretSoundSlot *)(sound_slots_base + slot_index * 0x80);
            if (slot->xDC == moby && slot->xD0 != 0) {
                sound_stop(slot_index);
            }
        }
        pvars->x17C = -1;
        if (pvars->x14C != 0) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 5:
        moby->x96++;
        if (moby->x43 != 3) {
            moby_anim_blend(moby, 3, 0, 10);
        }
        turret_find_target(moby, pvars, 1);
        machine_gun_turret_aim(moby);
        pvars->x284 = pvars->x194 = angle_add(pvars->x194, pvars->x190);
        joint_layer_drive(moby, pvars->x220, 2, 0.043200001f, 0.43200004f);
        if (pvars->x198 != 0) {
            draw_callback_add(turret_muzzle_flash_draw, moby);
        }
        if (pvars->x14C == 0) {
            moby_set_state(moby, 4, -1);
        } else {
            moby_point_position(moby, 3, &muzzle_pos);
            for (i = 0; i < machine_gun_turret_smoke_count; i++) {
                *(u128_003D7BE8 *)&random_offset = 0;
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
            if (moby->x96 >= 9) {
                pvars->x198 = 4;
                moby->x96 = 0;
                moby_joint_matrix(moby, 3, &joint_matrix);
                velocity = joint_matrix.r[1];
                random_offset = joint_matrix.r[3];
                vec_set_length(&velocity, &velocity, machine_gun_turret_bolt_speed * 0.020000001f);
                shot_start = joint_matrix.r[3];
                flash_pos = joint_matrix.r[3];
                vec_add_ab(&aim_point, &shot_start, &velocity);
                laser_bolt_spawn(&shot_start, &velocity, moby, 0, 0, -1, 0xFFFFFFFF, machine_gun_turret_bolt_max_step, pvars->x19C);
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
                if (vec_distance_squared(&muzzle_pos, &pvars->x130) < radius_squared) {
                    ball_damage_pushed((u8 *)moby, (u8 *)&pvars->x130, 0x10001, 1, 1, 0, 0.5f, pvars->x19C * 3.0f, 1.0f);
                }
            }
        }
        break;
    }
    if (pvars->x14C == 0 || pvars->x174 != 0) {
        moby_set_triggered(moby, 1);
    } else {
        moby_set_triggered(moby, 0);
    }
}
/* localdecomp:end func_L12_003D7BE8 */

/* localdecomp:start func_L12_003D84A0 */
typedef int u128_003D84A0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003D84A0;

typedef struct {
    u8 pad0[0x10]; u128_003D84A0 x10; u8 pad20[0x38 - 0x20]; unsigned long x38; u8 pad40[0x100 - 0x40];
} Moby_003D84A0;

typedef struct {
    u8 pad0[0x10]; u128_003D84A0 x10; u8 x20; u8 pad21[0x30 - 0x21];
    u8 x30; u8 x31; s16 x32; u16 x34; u8 pad36[0x38 - 0x36]; unsigned long x38;
    u8 pad40[0xC0 - 0x40]; u8 xC0[0x30]; V4_003D84A0 xF0;
} TurretPartMoby;

typedef struct {
    u8 pad0[0x40]; f32 x40; f32 x44; f32 x48; u8 pad4C[0x50 - 0x4C];
    s32 x50; s32 x54; s32 x58; u8 pad5C[0x61 - 0x5C]; u8 x61; u8 x62;
} TurretShieldVars;

typedef struct TurretShieldMoby {
    u8 pad0[0x10]; u128_003D84A0 x10; u8 pad20[0x30 - 0x20]; u8 x30; u8 pad31; s16 x32;
    u8 pad34[0x64 - 0x34]; void (*x64)(struct TurretShieldMoby *); TurretShieldVars *x68;
} TurretShieldMoby;

typedef struct {
    u8 pad0[0x30]; u128_003D84A0 x30; u8 pad40[0x70 - 0x40]; V4_003D84A0 x70;
} TurretCuboid;

typedef struct { u8 pad0[0x70]; f32 x70; u8 pad74[0x80 - 0x74]; } Blk_003D84A0;

typedef struct {
    u8 pad0[0x30]; f32 x30; s16 x34; u8 pad36[2]; u8 x38; u8 x39; u8 x3A; u8 pad3B[3];
    u8 x3E; u8 x3F; s32 x40; u8 x44; u8 pad45[0x58 - 0x45]; u8 x58; u8 x59;
    u8 pad5A[0x64 - 0x5A]; u8 x64; u8 pad65[0x81 - 0x65]; u8 x81; u8 pad82[0xB8 - 0x82];
    u8 xB8; u8 padB9[0xE7 - 0xB9]; u8 xE7; u8 padE8[0x150 - 0xE8];
    s32 x150; u8 pad154[0x15E - 0x154]; u8 x15E; u8 pad15F[0x17C - 0x15F];
    s32 x17C; s32 x180; s32 x184; s32 x188; TurretShieldMoby *x18C; s32 x190; s32 x194; s32 x198;
    f32 x19C; Blk_003D84A0 x1A0; Blk_003D84A0 x220;
} MachineGunTurretVars;

typedef void (*Fn_003D84A0)(Moby_003D84A0 *);

extern Fn_003D84A0 *class_vtable_get_kind0(s32, s32);
extern void fill_words(void *, s32, s32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern TurretPartMoby *moby_spawn(s32, s32);
extern s32 moby_group_create(TurretPartMoby *);
extern void moby_group_add(s32, TurretPartMoby *);
extern void mat3_from_euler_vu0(void *, void *);
extern void moby_update_bounds(TurretPartMoby *);
extern void moby_anim_cut(Moby_003D84A0 *, s32, s32);
extern void moby_set_state(void *, s32, s32);

extern TurretCuboid *cuboids;
extern Moby_003D84A0 *moby_array;
extern s32 machine_gun_turret_part_classes[] __attribute__((section(".sdata"))); __asm__(".extern D_L12_001DF030, 4");
extern f32 D_L12_001DF03C; __asm__(".extern D_L12_001DF03C, 4");
extern f32 D_L12_001DF040; __asm__(".extern D_L12_001DF040, 4");
extern f32 D_L12_001DF044; __asm__(".extern D_L12_001DF044, 4");

/* Sets up the turret on its first update: health, collision and joint layers, three extra mobys
   on its cuboid and a class 0x1E6F shield around it. Returns 0 if class 0x19E1's routine takes
   the moby over instead, else 1. */
s32 turret_l12_init(void *moby_arg, void *pvars_arg) {
    Moby_003D84A0 *moby = moby_arg;
    MachineGunTurretVars *pvars = pvars_arg;
    TurretCuboid *cuboid;
    V4_003D84A0 rotation;
    TurretPartMoby *part;
    TurretShieldMoby *shield;
    TurretShieldVars *shield_pvars;
    s32 i;
    s32 moby_index;

    if (pvars->x150 > 0) {
        Fn_003D84A0 *f = class_vtable_get_kind0(0x19E1, 0x6C);
        pvars->x150 = -1;
        pvars->x15E = 6;
        (*f)(moby);
        return 0;
    }
    pvars->xB8 = 0xFF;
    pvars->xE7 = 1;
    pvars->x81 = 0xFF;
    pvars->x38 = 2;
    pvars->x3A = 0x20;
    pvars->x58 = 8;
    pvars->x59 = 1;
    pvars->x3E = 3;
    pvars->x40 = 0;
    pvars->x39 = 0;
    pvars->x3F = 0;
    pvars->x64 = 0;
    if (pvars->x34 == 0) {
        pvars->x34 = 500;
    }
    pvars->x17C = -1;
    pvars->x190 = 0;
    pvars->x194 = 0;
    pvars->x30 = pvars->x34;
    pvars->x198 = 0;
    if (pvars->x44 != 0) {
        pvars->x19C = pvars->x44;
    } else {
        pvars->x19C = 1.0f;
    }
    fill_words(&pvars->x1A0, 0, 0x80);
    fill_words(&pvars->x220, 0, 0x80);
    pvars->x1A0.x70 = 1.0f;
    pvars->x220.x70 = 1.0f;
    cuboid = &cuboids[pvars->x180];
    rotation = cuboid->x70;
    if (pvars->x184 != 0) {
        rotation.z = angle_add(rotation.z, 1.5707964f);
    } else {
        rotation.z = angle_sub(rotation.z, 1.5707964f);
    }
    if (pvars->x180 != -1) {
        pvars->x188 = -1;
        for (i = 0; i < 3; i++) {
            part = moby_spawn(machine_gun_turret_part_classes[i], 0);
            if (i == 0) {
                pvars->x188 = moby_group_create(part);
            } else {
                moby_group_add(pvars->x188, part);
            }
            part->x10 = cuboid->x30;
            part->xF0 = rotation;
            mat3_from_euler_vu0(part->xC0, &part->xF0);
            if (pvars->x184 != 0) {
                part->x34 |= 0x8000;
            }
            part->x20 = 1;
            part->x30 = 0xFF;
            part->x34 &= ~1;
            part->x32 = 0xFF;
            part->x31 = 1;
            part->x38 = moby->x38;
            moby_update_bounds(part);
            part->x34 |= 0x146;
        }
    }
    shield = (TurretShieldMoby *)moby_spawn(0x1E6F, 0xA0);
    pvars->x18C = shield;
    if (shield != 0) {
        shield->x10 = moby->x10;
        shield_pvars = shield->x68;
        pvars->x18C->x30 = 0xC0;
        pvars->x18C->x32 = 0x80;
        fill_words(shield_pvars, 0, 0xA0);
        shield_pvars->x40 = D_L12_001DF03C;
        shield_pvars->x44 = D_L12_001DF040;
        shield_pvars->x48 = D_L12_001DF044;
        shield_pvars->x50 = -10;
        moby_index = moby - moby_array;
        shield_pvars->x54 = moby_index;
        shield_pvars->x58 = moby_index;
        shield_pvars->x61 = 1;
        shield_pvars->x62 = 0;
        pvars->x18C->x64(pvars->x18C);
    }
    moby_anim_cut(moby, 1, 0);
    moby_set_state(moby, 1, -1);
    return 1;
}
/* localdecomp:end func_L12_003D84A0 */
