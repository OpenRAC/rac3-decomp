#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/save/slot_machine_pick_prize.h"
#include "pvars/shared_save.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"

/* declared by functions of L13_003C5430.c, which this file was cut from */
extern f32 slot_machine_base_prize_weights;
extern f32 rand_range(f32, f32);

/* localdecomp:start func_L13_003C54F8 */
__asm__(".extern D_L13_001DEB58, 4");
extern s32 slot_machine_jackpot_pending;
extern f32 slot_machine_prize_weights[] __attribute__((section(".sdata")));
extern u8 story_flags[];
extern u8 skill_point_flags[] __attribute__((section(".sdata")));
extern void copy_memory_aligned(void *, void *, s32);
extern f32 lerp(f32, f32, f32);

/* Picks the prize (0 to 4) for this spin by weighted random choice, then moves the working
   weights so the prize just drawn becomes less likely and the others drift back to their base
   values. Prize 2, the jackpot, cannot come up in the first 74 plays; after that, until the
   skill point for it is earned, it is heavily favoured until first drawn. */
void slot_machine_pick_prize(struct Moby *moby)
{
    f32 weights[5];
    struct SlotMachineVars *pvars = moby->pvar;
    f32 total_weight;
    f32 roll;
    s32 i;
    struct StoryFlag *save_data;

    copy_memory_aligned(weights, slot_machine_prize_weights, sizeof(weights));
    if (pvars->unk_254 != 0) {
        weights[4] = 0.0f;
    }
    save_data = story_flags;
    /* Byte 0x81 counts plays: no jackpot before the 75th. */
    if (save_data->counter < 125) {
        save_data->counter++;
    }
    if (save_data->counter < 75) {
        weights[2] = 0.0f;
    } else if (slot_machine_jackpot_pending == 0 && skill_point_flags[16] == 0) {
        weights[2] = 100.0f;
    }
    total_weight = 0.0f;
    for (i = 0; i < 5; i++) {
        total_weight += weights[i];
    }
    roll = rand_range(0.0f, total_weight);
    for (i = 0; i < 4; i++) {
        roll -= weights[i];
        if (roll < 0.0f) {
            break;
        }
    }
    pvars->prize = i;
    if (i == 2) {
        slot_machine_jackpot_pending = 1;
    }
    for (i = 0; i < 5; i++) {
        if (i == pvars->prize) {
            slot_machine_prize_weights[i] = lerp(slot_machine_prize_weights[i], 0.0f, 0.5f);
        } else {
            slot_machine_prize_weights[i] = lerp(slot_machine_prize_weights[i], (&slot_machine_base_prize_weights)[i], 0.5f);
        }
    }
}
/* localdecomp:end func_L13_003C54F8 */
