#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "structs/shared_enemies_records.h"
#include "vu0.h"

/* localdecomp:start func_L07_00351148 */
/* follows `tyhrranoid_three_eyed_go_dormant` (src/levels/shared/enemies/tyhrranoid_three_eyed_reinstate.c) */
extern u8 *moby_damage_record(void *);
extern s32 moby_reaction_vars(struct Moby *);
extern s32 enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void moby_sounds_stop(void *, s32);
extern void moby_set_state(void *, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s16 unk_04;
} EnemyResetToStartDamageRecord;


/* Resets the enemy to its saved start position and angles: full health, hit and target data
   cleared, sounds stopped, then state 7. */
void enemy_reset_to_start(struct Moby *moby) {
    struct EnemyResetVars *vars;
    EnemyResetToStartDamageRecord *damage_record;
    struct EnemyResetHitData *hit_data;

    vars = moby->pvar;
    moby->unk_7F = 0;
    damage_record = moby_damage_record(moby);
    *(f32 *)damage_record = damage_record->unk_04;
    hit_data = moby_reaction_vars(moby);
    hit_data->unk_38 = 0;
    hit_data->unk_07 = 0;
    hit_data->unk_09 = 0;
    hit_data->unk_08 = 0;
    enemy_find_target(moby, -1, 0, 0, 0, 0, 3, 0, 0, 0, 0.0f, 0.0f, 1.0f);
    moby->collision = 0;
    moby->hit = 0xFF;
    moby->mode_flags = (moby->mode_flags | 0x43) & ~0x1000;
    moby_sounds_stop(moby, 1);
    moby->position = vars->position;
    moby->rotation = vars->rotation;
    moby_set_state(moby, 7, 4);
}
/* localdecomp:end func_L07_00351148 */
