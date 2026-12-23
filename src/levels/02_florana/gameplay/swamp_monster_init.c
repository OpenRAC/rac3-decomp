#include "common.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/variants/levels/02_florana/gameplay/swamp_monster_init.h"

/* localdecomp:start func_L02_00351208 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_351208;
extern s32 level_frame_count_sda;
__asm__(".extern D_001DE4C0_sda, 4");
extern s32 level_frame_count;
__asm__(".extern D_L02_001DE4C0, 16");
extern s32 swamp_monster_init(u8 *);
extern void moby_killed_default(s32);
extern void moby_group_alert_class(u8 *);
extern f32 raycast_down_height_front(void *, s32, void *, f32);
extern void particle_spawn_ripple(void *, s32, s32, f32, f32);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern void moby_hit_flash_start_front(void *, void *);
extern void enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Per-frame upkeep of the Swamp Monster: initializes it, handles death and hits, sometimes
   spawns a ripple on the water, and every eighth frame looks for a target. Returns 1 when the
   moby should be removed. */
s32 swamp_monster_upkeep(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hit_block;
    f32 health_before;
    if (moby[0x20] == 0) {
        if (swamp_monster_init(moby) != 0) return 1;
    }
    if (pvars[0x3E] == 2) {
        moby_killed_default((s32)moby);
        return 1;
    }
    if ((level_frame_count_sda & 3) == (((s32)moby >> 8) & 3)) {
        V4_351208 ripple_pos;
        f32 ground_z = raycast_down_height_front(moby + 0x10, 0, moby, 2.0f);
        ripple_pos = *(V4_351208 *)(moby + 0x10);
        ripple_pos.z = ground_z + 0.2f;
        particle_spawn_ripple(&ripple_pos, 0, -1, 4.0f, 21000.0f);
    }
    hit_block = pvars + 0x160;
    health_before = *(f32 *)(pvars + 0x30);
    if (func_L01_00452FB0(moby, hit_block, 0, 0, 0) != 0) {
        pvars[0x167] = 0xFF;
        moby_hit_flash_start_front(moby, hit_block);
        moby_group_alert_class(moby);
    }
    if (*(f32 *)(pvars + 0x30) < health_before) {
        pvars[0x167] = 0xFF;
        moby_hit_flash_start_front(moby, hit_block);
    }
    enemy_infection_update(moby, pvars + 0x30, 0);
    if ((*(s16 *)(moby + 0xB2) + 8) % 8 == level_frame_count % 8) {
        if (pvars[0x5F] != 0) {
            enemy_roster_add(moby, 5);
            if (moby[0x95] == 0) {
                enemy_find_target(moby, *(s32 *)(pvars + 0x2C0), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x2C4), 10.0f, 1.0f);
            } else {
                enemy_find_target(moby, *(s32 *)(pvars + 0x2C8), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x2CC), 10.0f, 1.0f);
            }
        } else {
            enemy_roster_add(moby, 3);
            if (moby[0x95] == 0) {
                enemy_find_target(moby, *(s32 *)(pvars + 0x2C0), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x2C4), 10.0f, 1.0f);
            } else {
                enemy_find_target(moby, *(s32 *)(pvars + 0x2C8), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x2CC), 10.0f, 1.0f);
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L02_00351208 */

/* localdecomp:start func_L02_003514D0 */
extern void moby_sounds_stop(void *, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);

/* Sets up a Swamp Monster: hidden with no collision, hit reaction and walker limits, 5 health
   unless the level gave some, and state 1. Returns 0. */
s32 swamp_monster_init(u8 *moby)
{
    u8 *pvars;
    f32 zero = 0.0f;

    *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) - zero;
    *(u32 *)(moby + 0x98) = 0;
    *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
    pvars = *(u8 **)(moby + 0x68);
    moby_sounds_stop(moby, 1);
    *(f32 *)(pvars + 0x190) = 0.5f;
    pvars[0x1A8] = 3;
    pvars[0x170] = 0xB;
    *(f32 *)(pvars + 0x194) = 0.5f;
    pvars[0x1D8] = 1;
    pvars[0x1D9] = 1;
    pvars[0x171] = 3;
    *(f32 *)(pvars + 0x19C) = 0.15f;
    pvars[0x1DB] = 0x1C;
    pvars[0x1DA] = 0;
    pvars[0x176] = 0x10;
    *(f32 *)(pvars + 0x70) = 0.7f;
    *(f32 *)(pvars + 0x74) = 3.0f;
    *(f32 *)(pvars + 0x9C) = zero;
    *(f32 *)(pvars + 0x78) = 1.0f;
    *(f32 *)(pvars + 0x7C) = 1.0f;
    *(f32 *)(pvars + 0x80) = 1.5707964f;
    *(f32 *)(pvars + 0xA0) = 0.34906584f;
    pvars[0x172] = 3;
    walker_set_params(moby, 0.0024f, 0.040000003f, 0.0025132743f, 0.041887905f);
    pvars[0x58] = 0x14;
    pvars[0x5A] = 0xE;
    if (*(s16 *)(pvars + 0x34) == 0) {
        *(s16 *)(pvars + 0x34) = 5;
        *(f32 *)(pvars + 0x30) = 5.0f;
    }
    pvars[0x39] = 1;
    *(f32 *)(pvars + 0x40) = 2.0f;
    pvars[0x3F] = 0;
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 1.5f;
    pvars[0x3E] = 1;
    moby_set_state(moby, 1, 0);
    if (moby[0x43] != 0xE) {
        moby_anim_blend(moby, 0xE, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L02_003514D0 */
