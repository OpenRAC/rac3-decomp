#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_35.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_35.h"
#include "names/levels/shared.h"

/* declared by functions of L35_003A29A8.c, which this file was cut from */
extern u8 hero[];
extern s32 timer_tick(void *);
extern void moby_colour_pulse_update(void *, void *);
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_hit_flash_start_front(void *, void *);
extern s32 rand_int(s32, s32);
extern void moby_point_position(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void vidcomic_rocket_shooter_init_attacks(u8 *);
extern void vidcomic_rocket_shooter_pick_attack(u8 *);
extern void vidcomic_shooter_set_state(u8 *, s32);
extern void vidcomic_rocket_shooter_upkeep(u8 *);

/* localdecomp:start func_L35_003A3D10 */
#include "vu0.h"

extern s32 rand_int(s32, s32);
extern void moby_point_position(void *, s32, void *);

extern f32 vec_angle_xz(void *);
extern u8 *cuboid_table;

typedef struct {
    s32 cuboid_from;
    s32 cuboid_to;
    f32 angle_from;
    f32 angle_to;
    u8 pad10[8];
    s32 delay;
    s32 kind;
} VidcomicRocketAttackChoice;

/* Chooses the enemy's next attack (random or in turn), works out the angles from its point 2 to
   the attack's two target cuboids and sets the delay before it. */
void vidcomic_rocket_shooter_pick_attack(u8 *moby) {
    u8 *pvars;
    VidcomicRocketAttackChoice *attack;
    vu0_v4 to_target;

    pvars = *(u8 **)(moby + 0x68);
    if (*(s32 *)(pvars + 0x184) != 0) {
        *(s32 *)(pvars + 0x180) = rand_int(0, *(s32 *)(pvars + 0x188) - 1);
    } else {
        *(s32 *)(pvars + 0x180) = (*(s32 *)(pvars + 0x180) + 1) % *(s32 *)(pvars + 0x188);
    }
    attack = (VidcomicRocketAttackChoice *)(pvars + 0x100) + *(s32 *)(pvars + 0x180);
    if (attack->kind != 2) {
        moby_point_position(moby, 2, &to_target);
        vec_sub_ba(&to_target, cuboid_table + attack->cuboid_from * 128 + 0x30, &to_target);
        attack->angle_from = vec_angle_xz(&to_target);
        moby_point_position(moby, 2, &to_target);
        vec_sub_ba(&to_target, cuboid_table + attack->cuboid_to * 128 + 0x30, &to_target);
        attack->angle_to = vec_angle_xz(&to_target);
    }
    *(s32 *)(pvars + 0x19C) = (attack->delay * 5 + 2) / 6;
}
/* localdecomp:end func_L35_003A3D10 */

/* localdecomp:start func_L35_003A3E40 */
#include "vu0.h"

extern f32 hero_position_y[];
extern void vidcomic_push_hero_out(void *, f32, f32);
extern f32 vidcomic_rocket_shooter_death_knockback;
__asm__(".extern D_L35_001DEA04, 4");
extern f32 vidcomic_rocket_shooter_hit_knockback;
__asm__(".extern D_L35_001DEA2C, 4");
extern f32 vidcomic_rocket_shooter_hero_block_size;
__asm__(".extern D_L35_001DEA54, 4");

/* Common upkeep of the enemy: flashes and takes damage (dying in state 0x42, else flinching with
   a push), dies if it falls below its home height, stays in the hero's y plane and keeps the
   hero from overlapping it. */
void vidcomic_rocket_shooter_upkeep(u8 *moby) {
    u8 *pvars;
    u8 *hit;
    f32 damage;
    f32 push[4] __attribute__((aligned(16)));

    pvars = *(u8 **)(moby + 0x68);
    timer_tick(pvars + 0xF4);
    moby_colour_pulse_update(moby, pvars + 0x40);
    hit = (u8 *)damage_queue_get(moby, 0x10000, 0);
    if (hit != 0) {
        moby[0xA8] = 0xFF;
        damage = *(f32 *)(hit + 0x2C);
        if (0.0f < damage) {
            if (moby[0x20] != 0x42 && *(s32 *)(pvars + 0xF4) == 0) {
                *(s32 *)(pvars + 0xF4) = 0xC;
                *(f32 *)pvars = *(f32 *)pvars - damage;
                moby_hit_flash_start_front(moby, pvars + 0x40);
                if (*(f32 *)pvars <= 0.0f) {
                    vidcomic_shooter_set_state(moby, 0x42);
                    vec_set_length(pvars + 0xE0, hit + 0x10, vidcomic_rocket_shooter_death_knockback);
                } else {
                    vidcomic_shooter_set_state(moby, 1);
                    vec_set_length(push, hit + 0x10, vidcomic_rocket_shooter_hit_knockback);
                    vec_add_ab(pvars + 0xE0, pvars + 0xE0, push);
                }
            }
        }
    }
    if (*(f32 *)(moby + 0x18) < *(f32 *)(pvars + 0xD8) - 2.0f) {
        if (moby[0x20] != 0x42) {
            vidcomic_shooter_set_state(moby, 0x42);
        }
    }
    *(f32 *)(moby + 0x14) = hero_position_y[0];
    if (moby[0x20] != 0x42) {
        vidcomic_push_hero_out(moby + 0x10, vidcomic_rocket_shooter_hero_block_size, vidcomic_rocket_shooter_hero_block_size);
    }
}
/* localdecomp:end func_L35_003A3E40 */

/* localdecomp:start func_L35_003A3FC8 */
#include "vu0.h"

typedef struct VidcomicRocketVector {
    f32 x, y, z, w;
} __attribute__((aligned(16))) VidcomicRocketVector;

typedef struct VidcomicRocketAttack {
    s32 cuboid_from;
    s32 cuboid_to;
    f32 angle_from;
    f32 angle_to;
    s32 pad[3];
    s32 kind;
} VidcomicRocketAttack;

typedef struct VidcomicRocketShooterVars {
    u8 pad0[0xD0];
    u8 d0[0x30];
    VidcomicRocketAttack e[4];
    s32 attack;
    s32 x184;
    s32 attack_count;
    s32 x18C;
    s32 x190;
    s32 x194;
    s32 x198;
    s32 x19C;
} VidcomicRocketShooterVars;

extern u8 *cuboid_table;
extern s32 vidcomic_rocket_shooter_gravity_ready;
__asm__(".extern D_L35_001DEA38, 4");
extern f32 vidcomic_rocket_shooter_gravity_z;
__asm__(".extern D_L35_001DEA1C, 4");
extern VidcomicRocketVector vidcomic_rocket_shooter_gravity __attribute__((section(".sdata")));
extern void vidcomic_motion_reset(void *, void *);
extern void moby_point_position(void *, s32, void *);
extern f32 vec_angle_xz(void *);

/* Sets up the enemy's attacks: counts the usable entries and records the angles from its point 2
   to each one's two target cuboids. */
void vidcomic_rocket_shooter_init_attacks(u8 *moby) {
    VidcomicRocketShooterVars *pvars = *(VidcomicRocketShooterVars **)(moby + 0x68);
    VidcomicRocketVector to_target;
    s32 i;

    vidcomic_motion_reset(moby, pvars->d0);
    pvars->x194 = 0;
    pvars->attack = -1;
    pvars->x198 = 0;
    pvars->x19C = 0;
    pvars->attack_count = 0;
    for (i = 0; i < 4; i++) {
        if (pvars->e[i].cuboid_from != -1 && pvars->e[i].cuboid_to != -1) {
            pvars->attack_count = i + 1;
            moby_point_position(moby, 2, &to_target);
            vec_sub_ba(&to_target, cuboid_table + pvars->e[i].cuboid_from * 128 + 0x30, &to_target);
            pvars->e[i].angle_from = vec_angle_xz(&to_target);
            moby_point_position(moby, 2, &to_target);
            vec_sub_ba(&to_target, cuboid_table + pvars->e[i].cuboid_to * 128 + 0x30, &to_target);
            pvars->e[i].angle_to = vec_angle_xz(&to_target);
        } else if (pvars->e[i].kind == 2) {
            pvars->attack_count = i + 1;
        }
    }
    if (vidcomic_rocket_shooter_gravity_ready == 0) {
        qzero(&vidcomic_rocket_shooter_gravity);
        vidcomic_rocket_shooter_gravity_ready = 1;
        vidcomic_rocket_shooter_gravity.z += vidcomic_rocket_shooter_gravity_z;
    }
}
/* localdecomp:end func_L35_003A3FC8 */
