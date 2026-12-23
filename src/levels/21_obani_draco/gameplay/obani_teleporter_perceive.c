#include "common.h"
#include "names/levels/data_21.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L21_003AF988 */
extern u8 camera_position[];
extern s32 level_frame_counter_obani_draco;
extern u8 obani_arena_center;
extern f32 D_L21_001DCF50;
__asm__(".extern D_L21_001DE8C0, 4");
__asm__(".extern D_L21_001DCF50, 4");
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern s32 enemy_infection_update(void *, void *, s32);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern void obani_teleporter_reset(void *);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void joint_layer_target_scale_by_flag(u8 *, void *, s32, s32, f32);

/* Per-frame senses and damage of the enemy: probes the ground when near the camera or hero,
   updates infection and damage, joins the enemy roster while alive (team 5 when infected, else
   3) and in state 4 looks for a target every eighth frame. */
void obani_teleporter_perceive(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);

    if (moby[0x31] != 0) {
        if (vec_distance_squared(camera_position, moby + 0x10) < 1024.0f) {
            moby_ground_probe(moby);
            moby[0x6F] = 0x1E;
        }
    }
    enemy_infection_update(moby, pvars + 0x30, 0);
    func_L01_00452FB0(moby, pvars + 0xD0, 0, 0, 0);
    if (pvars[0x3E] == 2) {
        obani_teleporter_reset(moby);
    }
    if ((*(unsigned long *)(moby + 0x30) & ((unsigned long)0x8208 << 29)) != ((unsigned long)0x8200 << 23) || *(s32 *)(moby + 0x98) != 0) {
        if (0.0f < *(f32 *)(pvars + 0x30)) {
            if (pvars[0x5F] != 0) {
                enemy_roster_add(moby, 5);
            } else {
                enemy_roster_add(moby, 3);
            }
        }
    }
    if (moby[0x20] == 4 && (*(s16 *)(moby + 0xB2) + 8) % 8 == level_frame_counter_obani_draco % 8) {
        if (pvars[0x5F] != 0) {
            enemy_find_target(moby, -1, (s32)&obani_arena_center, 0, 0, 0, 3, 0, 0, 0, D_L21_001DCF50, 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, -1, (s32)&obani_arena_center, 0, 0, 0, 2, 0, 0, 0, D_L21_001DCF50, 10.0f, 1.0f);
        }
    }
    joint_layer_target_scale_by_flag(moby, pvars + 0x280, 2, 1, 2.5f);
}
/* localdecomp:end func_L21_003AF988 */

/* localdecomp:start func_L21_003AFBA8 */
extern u8 *moby_damage_record(void *);
extern u8 *moby_reaction_vars(u8 *);
extern void moby_sounds_stop(void *, s32);
extern s32 sound_slot_active_for_moby(void *, s32);
extern void sound_stop(s32);
extern void moby_killed(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void obani_teleporter_set_status(void *, s8);
extern void obani_teleporter_set_wanted_status(void *, s8);
/* Resets the enemy: restores full health, clears its targeting, hides it without collision,
   stops its sounds, then puts it in state 1, substate 4. */
void obani_teleporter_reset(void *moby_ptr) {
    u8 *moby = moby_ptr;
    u8 *damage_record;
    u8 *target_record;
    s32 i;
    moby[0x7F] = 0;
    damage_record = moby_damage_record(moby);
    *(f32 *)(damage_record + 0) = (f32)*(s16 *)(damage_record + 4);
    target_record = moby_reaction_vars(moby);
    *(s16 *)(target_record + 0x38) = 0;
    target_record[0x7] = 0;
    target_record[0x9] = 0;
    target_record[0x8] = 0;
    damage_record[0xE] = 1;
    damage_record[0x2F] = 0;
    ((s32 (*)(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32))enemy_find_target)(moby, -1, 0, 0, 0, 0, 3, 0, 0, 0, 0.0f, 0.0f, 1.0f);
    *(s32 *)(moby + 0x98) = 0;
    moby[0xA8] = 0xFF;
    *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
    moby_sounds_stop(moby, 1);
    for (i = 0; i < 0x34; i++) {
        if (sound_slot_active_for_moby(moby, i) != 0) {
            sound_stop(i);
        }
    }
    obani_teleporter_set_status(moby, 0);
    obani_teleporter_set_wanted_status(moby, -1);
    if (moby[0x20] != 0) {
        moby_killed(moby, 0, 3);
        moby[0x7F] = 0;
    }
    moby_set_state(moby, 1, 4);
}
/* localdecomp:end func_L21_003AFBA8 */
