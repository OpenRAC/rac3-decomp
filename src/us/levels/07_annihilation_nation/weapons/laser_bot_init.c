#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/annihilation_nation_records.h"
#include "vu0.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L07_003C64C8 */


/* Initializes the laser robot: sets its class, scales health and damage by the arena mode, fills
   in the movement and walker tuning and resets it. */
void laser_bot_init_us(void *object) {
    extern void moby_set_class(void *, s32);
    extern s32 arena_get_mode(void);
    extern f32 annihilation_mode_scale(s32);
    extern void moby_class_change(void *, s32, s32);
    extern void walker_set_params(void *, f32, f32, f32, f32);
    extern void laser_bot_deactivate(char *);
    struct LaserBotRecord2 *obj = object;
    struct LaserBotRecord *state = obj->pvar;
    struct LaserBotStats *stats;
    LaserBotMoveTuning *move;
    LaserBotWalkerTuning *tune;
    s32 kind;
    f32 scale;
    f32 half;
    moby_set_class(obj, 0x19BD);
    stats = &state->health;
    kind = arena_get_mode();
    scale = annihilation_mode_scale(kind);
    stats->health = (s32)(state->max_health * scale);
    state->health = stats->health;
    stats->unk_14 = (s32)(state->unk_44 * scale);
    stats->unk_15 = (s32)(state->damage * scale);
    stats->unk_16 = (s32)(state->unk_46 * scale);
    if (kind == 1 || kind == 3) {
        moby_class_change(obj, 0x1D8A, 0x19BD);
    }
    stats->unk_28 = 20;
    stats->unk_2A = 14;
    stats->unk_10 = 1.0f;
    stats->unk_0F = 0;
    stats->unk_09 = 0;
    move = (LaserBotMoveTuning *)&state->unk_47[41];
    move->unk_3C = 0.15f;
    move->unk_30 = 1.0f;
    move->unk_B0 = 1.0f;
    half = 0.5f;
    move->unk_58 = 0.35f;
    move->unk_48 = 255;
    move->unk_10 = 8;
    move->unk_34 = half;
    move->unk_5C = half;
    move->unk_77 = 1;
    tune = (LaserBotWalkerTuning *)&state->unk_47[265];
    tune->unk_00 = 0.6f;
    tune->unk_04 = 0.3f;
    tune->unk_EC = 0;
    tune->unk_0C = tune->unk_08 = half;
    tune->unk_10 = DEG_TO_RAD(90.0f);
    tune->unk_30 = DEG_TO_RAD(14.0f);
    tune->unk_2C = 0.163333341f;
    tune->unk_34 = 0.2f;
    state->start_position = obj->unk_10;
    state->unk_450 = obj->rotation;
    walker_set_params(obj, 0.00166666671f, 0.100000009f, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
    laser_bot_deactivate((char *)obj);
}
/* localdecomp:end func_L07_003C64C8 */
