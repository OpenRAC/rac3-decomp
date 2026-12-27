#include "common.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/variants/levels/02_florana/gameplay/swamp_monster_init.h"
#include "pvars/florana.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L02_00351208 */
extern s32 level_frame_count_sda;
__asm__(".extern D_001DE4C0_sda, 4");
extern s32 level_frame_count;
__asm__(".extern D_L02_001DE4C0, 16");
extern s32 swamp_monster_init(struct Moby *);
extern void moby_killed_default(s32);
extern void moby_group_alert_class(struct Moby *);
extern f32 raycast_down_height_front(void *, s32, void *, f32);
extern void particle_spawn_ripple(void *, s32, s32, f32, f32);
extern s32 enemy_take_hit(void *, void *, s32, s32, s32);
extern void moby_hit_flash_start_front(void *, void *);
extern void enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Per-frame upkeep of the Swamp Monster: initializes it, handles death and hits, sometimes
   spawns a ripple on the water, and every eighth frame looks for a target. Returns 1 when the
   moby should be removed. */
s32 swamp_monster_upkeep(struct Moby *moby) {
    struct SwampMonsterVars *pvars = moby->pvar;
    u8 *hit_block;
    f32 health_before;
    if (moby->state == 0) {
        if (swamp_monster_init(moby) != 0) return 1;
    }
    if (pvars->damage.life_state == 2) {
        moby_killed_default((s32)moby);
        return 1;
    }
    if ((level_frame_count_sda & 3) == (((s32)moby >> 8) & 3)) {
        vu0_v4 ripple_pos;
        f32 ground_z = raycast_down_height_front(&moby->position, 0, moby, 2.0f);
        ripple_pos = *(vu0_v4 *)&moby->position;
        ripple_pos.z = ground_z + 0.2f;
        particle_spawn_ripple(&ripple_pos, 0, -1, 4.0f, 21000.0f);
    }
    hit_block = &pvars->unk_A4[188];
    health_before = pvars->damage.health;
    if (enemy_take_hit(moby, hit_block, 0, 0, 0) != 0) {
        pvars->unk_167 = 0xFF;
        moby_hit_flash_start_front(moby, hit_block);
        moby_group_alert_class(moby);
    }
    if (pvars->damage.health < health_before) {
        pvars->unk_167 = 0xFF;
        moby_hit_flash_start_front(moby, hit_block);
    }
    enemy_infection_update(moby, &pvars->damage, 0);
    if (((s16)moby->uid + 8) % 8 == level_frame_count % 8) {
        if (pvars->damage.infected != 0) {
            enemy_roster_add(moby, 5);
            if (moby->behavior == 0) {
                enemy_find_target(moby, pvars->zone_2C0, 0, 0, 0, 0, 3, 0, 0, 0, pvars->scale_2C4, 10.0f, 1.0f);
            } else {
                enemy_find_target(moby, pvars->zone_2C8, 0, 0, 0, 0, 3, 0, 0, 0, pvars->scale_2CC, 10.0f, 1.0f);
            }
        } else {
            enemy_roster_add(moby, 3);
            if (moby->behavior == 0) {
                enemy_find_target(moby, pvars->zone_2C0, 0, 0, 0, 0, 1, 0, 0, 0, pvars->scale_2C4, 10.0f, 1.0f);
            } else {
                enemy_find_target(moby, pvars->zone_2C8, 0, 0, 0, 0, 1, 0, 0, 0, pvars->scale_2CC, 10.0f, 1.0f);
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
s32 swamp_monster_init(struct Moby *moby)
{
    struct SwampMonsterVars *pvars;
    f32 zero = 0.0f;

    moby->position.z = moby->position.z - zero;
    moby->collision = 0;
    moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
    pvars = moby->pvar;
    moby_sounds_stop(moby, 1);
    pvars->probe_range = 0.5f;
    pvars->behavior = 3;
    pvars->state = 0xB;
    pvars->probe_offset = 0.5f;
    pvars->light_hit_key = 1;
    pvars->heavy_hit_key = 1;
    pvars->light_hit_sequence = 3;
    pvars->repel = 0.15f;
    pvars->finish_frame = 0x1C;
    pvars->death_key = 0;
    pvars->death_sequence = 0x10;
    pvars->walker_radius = 0.7f;
    pvars->clearance = 3.0f;
    pvars->gravity = zero;
    pvars->step_up = 1.0f;
    pvars->step_down = 1.0f;
    pvars->max_slope = 1.5707964f;
    pvars->turn_limit = 0.34906584f;
    pvars->heavy_hit_sequence = 3;
    walker_set_params(moby, 0.0024f, 0.040000003f, 0.0025132743f, 0.041887905f);
    pvars->damage.look_distance = 0x14;
    pvars->damage.look_height = 0xE;
    if (pvars->damage.max_health == 0) {
        pvars->damage.max_health = 5;
        pvars->damage.health = 5.0f;
    }
    pvars->damage.hit_sound = 1;
    pvars->damage.aim_height = 2.0f;
    pvars->damage.suckable = 0;
    moby->scale = moby->pclass->scale * 1.5f;
    pvars->damage.life_state = 1;
    moby_set_state(moby, 1, 0);
    if (moby->cur_seq != 0xE) {
        moby_anim_blend(moby, 0xE, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L02_003514D0 */
