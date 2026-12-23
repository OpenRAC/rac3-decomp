#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/nitro_blast_spawn.h"

/* localdecomp:start func_L01_0035F340 */
#include "structs/moby.h"
#include "structs/weapon.h"
typedef int u128_35F340 __attribute__((mode(TI)));
/* The Nitro blast's pvars (class 0x1858; open-rac-engine docs/research/weapons.md, "The blast":
   12 frames of flash, then 20 of a ball growing from 2 to 6 u, pushing at 1.5). The Eruptor's blast
   (`eruptor_blast_spawn`) starts the same fields 0x10 later; unk_ fields are ones not read yet. */
typedef struct {
    u128_35F340 velocity;          /* 0x00 */
    s32 unk_10;                    /* 0x10: 0 */
    s32 frames_left;                    /* 0x14: 83 */
    f32 push;                      /* 0x18: 1.5 */
    s32 blast_frames;                    /* 0x1C: 17 */
    s32 dome_alpha;                    /* 0x20: 60 */
    f32 radius;                    /* 0x24: 1.0 */
    struct Moby *owner;            /* 0x28 */
    u8 pad_2C[0x34 - 0x2C];
    s32 implosion_progress;                    /* 0x34: 0 */
    s32 unk_38;                    /* 0x38: the spawner's last argument */
} NitroBlastVars;
__asm__(".extern D_L01_001DD708, 4");
__asm__(".extern D_L01_001DD70C, 4");
__asm__(".extern D_L01_001DD704, 4");
__asm__(".extern D_L01_001DD710, 4");
extern s32 D_L01_001DD708, nitro_blast_band_radius;
extern f32 nitro_blast_dome_mesh_scale, nitro_blast_fire_ring_shrink;
extern f32 nitro_blast_band_angle_0, nitro_blast_band_angle_1, nitro_blast_band_angle_2, nitro_blast_band_angle_3, nitro_blast_band_angle_4, nitro_blast_band_angle_5;
extern u8 item_flags[];
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_l01[];
/* nitro_blast_spawn: spawns the Nitro blast (class 0x1858) and sets the Nitro's acid mod
   (item_flags bit 3) from V2 (its weapon row's level above 0). Arguments 3 to 9 are not read. */
struct Moby *nitro_blast_spawn(struct Moby *owner, u128_35F340 *position, u128_35F340 *velocity, s32 unused_3, s32 unused_4, s32 unused_5, s32 unused_6, s32 unused_7, s32 unused_8, s32 unused_9, s32 unk_38)
{
    extern struct Moby *moby_spawn(s32, s32);
    extern f32 rand_angle(void);
    struct Moby *blast = moby_spawn(0x1858, 0x80);
    NitroBlastVars *vars;
    if (blast != 0) {
        *(u128_35F340 *)&blast->position = *position;
        vars = blast->pvar;
        ((u8 *)blast)[0x30] = 255;
        blast->draw_dist = 255;
        blast->state = 0;
        vars->frames_left = 83;
        vars->push = 1.5f;
        vars->blast_frames = 17;
        vars->unk_10 = 0;
        D_L01_001DD708 = 0;
        nitro_blast_band_radius = 0;
        vars->dome_alpha = 60;
        vars->radius = 1.0f;
        nitro_blast_dome_mesh_scale = 1.0f;
        vars->owner = owner;
        vars->velocity = *velocity;
        nitro_blast_fire_ring_shrink = 1.0f;
        vars->unk_38 = unk_38;
        vars->implosion_progress = 0;
        nitro_blast_band_angle_0 = rand_angle();
        nitro_blast_band_angle_1 = rand_angle();
        nitro_blast_band_angle_2 = rand_angle();
        nitro_blast_band_angle_3 = rand_angle();
        nitro_blast_band_angle_4 = rand_angle();
        nitro_blast_band_angle_5 = rand_angle();
        if (weapon_table_l01[item_weapon_rows[0x77]].level != 0) item_flags[0x77] |= 8;
    }
    return blast;
}
/* localdecomp:end func_L01_0035F340 */
