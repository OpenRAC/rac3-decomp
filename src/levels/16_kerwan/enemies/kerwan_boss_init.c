#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"
#include "pvars/kerwan.h"
#include "structs/moby.h"

/* declared by functions of L16_003C9768.c, which this file was cut from */
extern void kerwan_boss_timers_update(u8 *a0);

/* localdecomp:start func_L16_003CBA28 */
extern s32 kerwan_boss_attempt_count;
extern s8 kerwan_boss_attempt_counted;
extern f32 D_001DE918;
extern f32 kerwan_boss_scale;
extern void moby_set_triggered(void *, s32);
extern s32 moby_get_colour_packed(void *);
extern void moby_set_state(void *, s32, s32);

typedef struct {
    u8 pad0[0x40];
    f32 health;
    s16 max_health;
    u8 pad46[2];
    u8 team;
    u8 hit_sound;
    u8 pad4A[4];
    u8 life_state;
    u8 suckable;
    f32 aim_height;
    u8 pad54[0x14];
    u8 look_distance;
    u8 pad69;
    u8 look_height;
    u8 pad6B[3];
    u8 swallowed;
    u8 infected;
    u8 pad70[3];
    u8 unk_73;
    u8 riftable;
    u8 pad75[0xB];
    f32 walker_radius;
    f32 clearance;
    u8 pad88[0x108];
    s32 unk_190;
    u8 pad194[0x14];
    s32 unk_1A8;
    s32 unk_1AC;
    s32 unk_1B0;
    s32 unk_1B4;
    s32 unk_1B8;
    s32 unk_1BC;
    s32 unk_1C0;
    s32 unk_1C4;
    s32 unk_1C8;
    s32 unk_1CC;
    s32 unk_1D0;
    s32 unk_1D4;
    s32 unk_1D8;
    u8 pad1DC[4];
    s32 unk_1E0;
    s32 unk_1E4;
    s32 unk_1E8;
    u8 pad1EC[0x1C];
    s32 unk_208;
    s32 unk_20C;
    s16 unk_210;
    s16 unk_212;
    s16 unk_214;
    s16 unk_216;
    s16 unk_218;
    s16 unk_21A;
    u8 pad21C[8];
    s32 unk_224;
} KerwanBossVars;

/* Sets up the Kerwan boss's private data on its first frame: health (lowered after four or more
   attempts at the fight), timers, node indices, color and initial state. */
void kerwan_boss_init(struct Moby *moby)
{
    struct KerwanBossVars *pvars = moby->pvar;
    s32 attempts;

    pvars->look_distance = 0x14;
    pvars->look_height = 0x28;
    if (pvars->max_health == 0) {
        pvars->max_health = 1000;
    }
    attempts = kerwan_boss_attempt_count;
    kerwan_boss_attempt_counted = 0;
    if (attempts >= 7) {
        pvars->max_health = pvars->max_health / 2;
    } else if (attempts == 6) {
        pvars->max_health = pvars->max_health * 65 / 100;
    } else if (attempts == 5) {
        pvars->max_health = pvars->max_health * 80 / 100;
    } else if (attempts == 4) {
        pvars->max_health = pvars->max_health * 90 / 100;
    }
    pvars->health = pvars->max_health;
    pvars->life_state = pvars->team = 3;
    pvars->hit_sound = 0;
    pvars->swallowed = 0;
    pvars->infected = 0;
    pvars->suckable = 0;
    pvars->unk_73 = 0;
    pvars->riftable = 0;
    pvars->aim_height = 3.0f;
    pvars->walker.clearance = pvars->walker.radius = D_001DE918;
    pvars->unk_1B4 = -1;
    pvars->best_group = -1;
    pvars->best_index = -1;
    pvars->unk_212 = -1;
    pvars->unk_210 = -1;
    pvars->unk_214 = -1;
    pvars->unk_216 = -1;
    pvars->unk_1BC = 0;
    pvars->unk_190 = 0;
    pvars->unk_1B8 = 0;
    pvars->unk_1D4 = 0;
    pvars->unk_1D8 = 0;
    pvars->unk_1AC = 0;
    pvars->unk_1A8 = 0;
    pvars->timer2 = 0;
    pvars->unk_1E4 = 0;
    pvars->unk_1E8 = 0;
    pvars->unk_1B0 = 0;
    pvars->unk_224 = 0;
    pvars->throw_four = 0;
    pvars->sound_slot = -1;
    pvars->unk_1C0 = 0;
    pvars->unk_1C4 = 0;
    pvars->unk_1C8 = 0;
    pvars->unk_1CC = 0;
    moby->scale = moby->scale * kerwan_boss_scale;
    moby_set_triggered(moby, 0);
    pvars->colour = moby_get_colour_packed(moby);
    moby_set_state(moby, 2, 0);
}
/* localdecomp:end func_L16_003CBA28 */

/* localdecomp:start func_L16_003CBBF0 */
extern s32 timer_tick(void *);
extern void joint_layer_drive(void *, void *, f32, f32, s32);
extern f32 kerwan_boss_joint_gain;
__asm__(".extern D_001DE964, 4");
extern f32 kerwan_boss_joint_damping;
__asm__(".extern D_001DE968, 4");

/*
 * Per-frame upkeep of the Kerwan boss: advances a saturating frame counter, runs down its timers
 * and drives the two joint layers in its private data.
 */
void kerwan_boss_timers_update(u8 *self_moby)
{
    struct Moby *moby = self_moby;
    struct KerwanBossTimersVars *pvars = moby->pvar;

    if (moby->state_time <= 0xFFFE) {
        moby->state_time = moby->state_time + 1;
    }
    timer_tick(pvars->unk_1D4);
    timer_tick(pvars->unk_1D8);
    pvars->counter += 1;
    timer_tick(pvars->unk_1E4);
    joint_layer_drive(moby, &pvars->layer_270, kerwan_boss_joint_gain, kerwan_boss_joint_damping, 6);
    joint_layer_drive(moby, &pvars->layer_2F0, kerwan_boss_joint_gain, kerwan_boss_joint_damping, 7);
}
/* localdecomp:end func_L16_003CBBF0 */
