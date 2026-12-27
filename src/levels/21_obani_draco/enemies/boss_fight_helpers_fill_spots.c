#include "common.h"
#include "names/levels/data_21.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"
#include "names/variants/levels/21_obani_draco/enemies/boss_fight_helpers_fill_spots.h"
#include "structs/moby.h"
#include "structs/obani_draco_records.h"

/* declared by functions of L21_00336EF0.c, which this file was cut from */
extern s32 class_vtable_get(s32, s32, s32);
extern s32 rand_below(s32);

/* localdecomp:start func_L21_003383A8 */
#include "vu0.h"
extern f32 fast_atan2(f32, f32);
extern void boss_fight_tally_fighters(void *arg0);
extern u8 *level_moby_array_base;
extern u16 *level_moby_groups[];
extern s32 moby_group_last_index;
extern vu0_v4 obani_zero_vector __attribute__((section(".sdata")));
extern f32 obani_arena_center;
__asm__(".extern D_L21_001DCF40, 4");
extern f32 obani_arena_center_y;

typedef struct {
    u8 pad0[0x24];
    s32 unk_24;
    s32 idx;
    u8 pad2C[4];
    s32 list;
    u8 pad34[0x60 - 0x34];
    u8 *slots[6];
    u8 pad78[5];
    u8 counter;
} BossFightPlaceVars;

typedef s32 (*Fn1_003383A8)(u8 *);

/* Places inactive helpers, one at a time, into random free fight positions until count of them
   have been placed or no helper or position is left. */
void boss_fight_helpers_fill_spots(struct Moby *moby, s32 wanted) {
    BossFightPlaceVars *pvars;
    struct BossFightHelpersFillSpotsHelperFuncs *helper_funcs;
    u8 *helper;
    struct BossFightHelpersFillSpotsHelperFuncs *spot;
    u16 *member_ref;
    u16 *spot_ref;
    s32 free_count;
    s32 i;
    s32 slot;
    s32 free_slots[6];
    vu0_v4 facing;

    pvars = moby->pvar;
    helper_funcs = class_vtable_get(0x1C18, 0, 0x44);
    if (helper_funcs == 0) {
        return;
    }
    for (;;) {
        if (wanted - pvars->counter <= 0) {
            return;
        }
        free_count = 0;
        for (i = 0; i < 6; i++) {
            if (pvars->slots[i] == 0) {
                free_slots[free_count++] = i;
            }
        }
        if (free_count <= 0) {
            return;
        }
        slot = free_slots[rand_below(free_count)];
        for (member_ref = level_moby_groups[pvars->idx];
             (pvars->idx & 0xFF) != 0xFF && pvars->idx <= moby_group_last_index && member_ref != 0 &&
             ((s16)member_ref[-1] >= 0 || member_ref == level_moby_groups[pvars->idx]);
             member_ref++) {
            helper = level_moby_array_base + ((*member_ref & 0x7FFF) << 8);
            if (helper == 0) {
                break;
            }
            if (((Fn1_003383A8)(helper_funcs->unk_1C))(helper) == 0) {
                do {
                    pvars->slots[slot] = helper;
                    spot_ref = level_moby_groups[pvars->list] + slot;
                    spot = level_moby_array_base + ((*spot_ref & 0x7FFF) << 8);
                    facing = obani_zero_vector;
                    facing.z = fast_atan2(obani_arena_center - *(f32 *)&spot->unk_10, obani_arena_center_y - spot->unk_14);
                    ((void (*)(u8 *, s32, void *, void *))(helper_funcs->unk_0C))(helper, 2, &spot->unk_10, &facing);
                    ((void (*)(u8 *, s32))(helper_funcs->unk_18))(helper, 2);
                    ((void (*)(u8 *, s32))(helper_funcs->unk_28))(helper, slot);
                    ((void (*)(u8 *, s32))(helper_funcs->unk_10))(helper, 0);
                    pvars->counter++;
                    boss_fight_tally_fighters(moby);
                } while (0);
                break;
            }
        }
    }
}
/* localdecomp:end func_L21_003383A8 */
