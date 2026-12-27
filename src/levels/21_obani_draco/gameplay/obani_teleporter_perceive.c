#include "common.h"
#include "names/levels/data_21.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"
#include "pvars/obani_draco.h"
#include "structs/moby.h"
#include "structs/obani_draco_records.h"
#include "vu0.h"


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
extern s32 enemy_take_hit(void *, void *, s32, s32, s32);
extern void obani_teleporter_reset(void *);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void joint_layer_target_scale_by_flag(struct Moby *, void *, s32, s32, f32);

/* Per-frame senses and damage of the enemy: probes the ground when near the camera or hero,
   updates infection and damage, joins the enemy roster while alive (team 5 when infected, else
   3) and in state 4 looks for a target every eighth frame. */
void obani_teleporter_perceive(struct Moby *moby)
{
    struct ObaniTeleporterVars *pvars = moby->pvar;

    if (moby->in_view != 0) {
        if (vec_distance_squared(camera_position, &moby->position) < 1024.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 0x1E;
        }
    }
    enemy_infection_update(moby, &pvars->damage, 0);
    enemy_take_hit(moby, pvars->hit_block, 0, 0, 0);
    if (pvars->damage.life_state == 2) {
        obani_teleporter_reset(moby);
    }
    if ((*(unsigned long *)&moby->update_dist & ((unsigned long)0x8208 << 29)) != ((unsigned long)0x8200 << 23) || moby->collision != 0) {
        if (0.0f < pvars->damage.health) {
            if (pvars->damage.infected != 0) {
                enemy_roster_add(moby, 5);
            } else {
                enemy_roster_add(moby, 3);
            }
        }
    }
    if (moby->state == 4 && ((s16)moby->uid + 8) % 8 == level_frame_counter_obani_draco % 8) {
        if (pvars->damage.infected != 0) {
            enemy_find_target(moby, -1, (s32)&obani_arena_center, 0, 0, 0, 3, 0, 0, 0, D_L21_001DCF50, 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, -1, (s32)&obani_arena_center, 0, 0, 0, 2, 0, 0, 0, D_L21_001DCF50, 10.0f, 1.0f);
        }
    }
    joint_layer_target_scale_by_flag(moby, pvars->layer, 2, 1, 2.5f);
}
/* localdecomp:end func_L21_003AF988 */

/* localdecomp:start func_L21_003AFBA8 */
extern struct ObaniTeleporterResetDamageRecord *moby_damage_record(void *);
extern struct ObaniTeleporterResetTargetRecord *moby_reaction_vars(struct Moby *);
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
    struct Moby *moby = moby_ptr;
    struct ObaniTeleporterResetDamageRecord *damage_record;
    struct ObaniTeleporterResetTargetRecord *target_record;
    s32 i;
    moby->unk_7F = 0;
    damage_record = moby_damage_record(moby);
    damage_record->unk_00 = (f32)damage_record->unk_04;
    target_record = moby_reaction_vars(moby);
    target_record->unk_38 = 0;
    target_record->unk_07 = 0;
    target_record->unk_09 = 0;
    target_record->unk_08 = 0;
    damage_record->unk_0E = 1;
    damage_record->unk_2F = 0;
    ((s32 (*)(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32))enemy_find_target)(moby, -1, 0, 0, 0, 0, 3, 0, 0, 0, 0.0f, 0.0f, 1.0f);
    moby->collision = 0;
    moby->hit = 0xFF;
    moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
    moby_sounds_stop(moby, 1);
    for (i = 0; i < 0x34; i++) {
        if (sound_slot_active_for_moby(moby, i) != 0) {
            sound_stop(i);
        }
    }
    obani_teleporter_set_status(moby, 0);
    obani_teleporter_set_wanted_status(moby, -1);
    if (moby->state != 0) {
        moby_killed(moby, 0, 3);
        moby->unk_7F = 0;
    }
    moby_set_state(moby, 1, 4);
}
/* localdecomp:end func_L21_003AFBA8 */
