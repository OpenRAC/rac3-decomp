#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "vu0.h"

/*
 * NTSC-U version of `nitro_blast_spawn`. Constants changed from PAL to NTSC-U: 83 -> 100; 17 ->
 * 20.
 */
/* localdecomp:start func_L01_0035E5D8 */
#include "structs/moby.h"
#include "structs/weapon.h"
/* The Nitro blast's pvars (class 0x1858; open-rac-engine docs/research/weapons.md, "The blast":
   12 frames of flash, then 20 of a ball growing from 2 to 6 u, pushing at 1.5). The Eruptor's blast
   (`eruptor_blast_spawn`) starts the same fields 0x10 later; unk_ fields are ones not read yet. */
typedef struct {
    vu0_q velocity;          /* 0x00 */
    s32 unk_10;                    /* 0x10: 0 */
    s32 unk_14;                    /* 0x14: 100 */
    f32 push;                      /* 0x18: 1.5 */
    s32 unk_1C;                    /* 0x1C: 20 */
    s32 unk_20;                    /* 0x20: 60 */
    f32 unk_24;                    /* 0x24: 1.0 */
    struct Moby *owner;            /* 0x28 */
    u8 pad_2C[0x34 - 0x2C];
    s32 unk_34;                    /* 0x34: 0 */
    s32 unk_38;                    /* 0x38: the spawner's last argument */
} NitroBlastVars;
__asm__(".extern D_L01_001DD748_0035E5D8, 4");
__asm__(".extern D_L01_001DD74C, 4");
__asm__(".extern D_L01_001DD744_0035E5D8, 4");
__asm__(".extern D_L01_001DD750, 4");
extern s32 D_L01_001DD748_0035E5D8, nitro_blast_band_radius_us;
extern f32 D_L01_001DD744_0035E5D8, nitro_blast_fire_ring_shrink_us;
extern f32 nitro_blast_band_angle_0_us, nitro_blast_band_angle_1_us, nitro_blast_band_angle_2_us, nitro_blast_band_angle_3_us, nitro_blast_band_angle_4_us, nitro_blast_band_angle_5_us;
extern u8 item_flags_us[];
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
/*
 * Spawns the Nitro blast (class 0x1858) and sets the Nitro's acid mod (item_flags bit 3) from V2
 * (its weapon row's level above 0). Arguments 3 to 9 are not read.
 */
struct Moby *nitro_blast_spawn_us(struct Moby *owner, vu0_q *position, vu0_q *velocity, s32 unused_3, s32 unused_4, s32 unused_5, s32 unused_6, s32 unused_7, s32 unused_8, s32 unused_9, s32 unk_38)
{
    extern struct Moby *func_003BCFB0_0035E638(s32, s32);
    extern f32 rand_angle_us(void);
    struct Moby *blast = func_003BCFB0_0035E638(0x1858, 0x80);
    struct NitroBlastVars *vars;
    if (blast != 0) {
        *(vu0_q *)&blast->position = *position;
        vars = blast->pvar;
        blast->update_dist = 255;
        blast->draw_dist = 255;
        blast->state = 0;
        vars->frames_left = 100;
        vars->push = 1.5f;
        vars->blast_frames = 20;
        vars->unk_10 = 0;
        D_L01_001DD748_0035E5D8 = 0;
        nitro_blast_band_radius_us = 0;
        vars->dome_alpha = 60;
        vars->radius = 1.0f;
        D_L01_001DD744_0035E5D8 = 1.0f;
        vars->owner = owner;
        *(vu0_q *)&vars->velocity = *velocity;
        nitro_blast_fire_ring_shrink_us = 1.0f;
        vars->unk_38 = unk_38;
        vars->implosion_progress = 0;
        nitro_blast_band_angle_0_us = rand_angle_us();
        nitro_blast_band_angle_1_us = rand_angle_us();
        nitro_blast_band_angle_2_us = rand_angle_us();
        nitro_blast_band_angle_3_us = rand_angle_us();
        nitro_blast_band_angle_4_us = rand_angle_us();
        nitro_blast_band_angle_5_us = rand_angle_us();
        if (weapon_table_l01_us[item_weapon_rows_us[0x77]].level != 0) item_flags_us[0x77] |= 8;
    }
    return blast;
}
/* localdecomp:end func_L01_0035E5D8 */
