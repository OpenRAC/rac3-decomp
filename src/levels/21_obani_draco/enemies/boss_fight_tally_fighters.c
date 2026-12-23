#include "common.h"
#include "names/levels/data_21.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"
#include "names/variants/levels/21_obani_draco/enemies/boss_fight_tally_fighters.h"

/* localdecomp:start func_L21_00337BF0 */
extern s32 class_vtable_get(s32, s32, s32);
extern s32 obani_boss_is_defeated(void *arg0);
extern void hud_l01_gauge_show(s32 a0, s32 idx, u8 flag, f32 f);
extern u8 *level_moby_array_base_00337BF0;
typedef struct {
    u8 pad[0x144];
    u8 *unk144;
    s32 unk148;
} S_00337BF0;
extern S_00337BF0 camera_position;
extern u16 *level_moby_groups[];
extern s32 moby_group_last_index;

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 idx;
    u8 pad2C[0x60 - 0x2C];
    u8 *slots[6];
    u8 pad78[2];
    u8 n7A;
    u8 n7B;
    u8 n7C;
    u8 pad7D;
    u8 n7E;
} BossFightTallyVars;

typedef s32 (*Fn1_00337BF0)(u8 *);
typedef void (*Fn2_00337BF0)(u8 *, s32);

/* from rac2-decomp's func_00325DA0 (the list walk) */
void boss_fight_tally_fighters(void *moby) {
    BossFightTallyVars *pvars;
    u8 *boss;
    u8 *boss_pvars;
    u8 *boss_funcs;
    u8 *helper_funcs;
    u8 *helper;
    u16 *member_ref;
    s32 status;
    s32 status_b;
    s32 hide_bar;

    pvars = *(BossFightTallyVars **)((u8 *)moby + 0x68);
    boss = level_moby_array_base_00337BF0 + (pvars->unk24 << 8);
    boss_pvars = *(u8 **)(boss + 0x68);
    boss_funcs = (u8 *)class_vtable_get(0x1BC5, 0, 0x44);
    helper_funcs = (u8 *)class_vtable_get(0x1C18, 0, 0x44);
    pvars->n7C = 0;
    pvars->n7E = 0;
    pvars->n7A = 0;
    pvars->n7B = 0;
    if (((Fn1_00337BF0)(*(void **)(boss_funcs + 0x1C)))(boss) == 2) {
        pvars->n7A++;
    } else if (((Fn1_00337BF0)(*(void **)(boss_funcs + 0x2C)))(boss) != -1) {
        if (pvars->slots[((Fn1_00337BF0)(*(void **)(boss_funcs + 0x2C)))(boss)] == boss) {
            pvars->slots[((Fn1_00337BF0)(*(void **)(boss_funcs + 0x2C)))(boss)] = 0;
        }
    }
    hide_bar = 0;
    if (((Fn1_00337BF0)(*(void **)(boss_funcs + 0x30)))(boss) == 0 && obani_boss_is_defeated(boss) == 0) {
        if (camera_position.unk144 == 0) {
            camera_position.unk144 = boss;
            camera_position.unk148 = 0;
        }
    } else {
        if (camera_position.unk144 == boss) {
            camera_position.unk144 = 0;
        }
        hide_bar = 1;
    }
    hud_l01_gauge_show(1, 0, hide_bar, *(f32 *)(boss_pvars + 0x30) / (f32)*(s16 *)(boss_pvars + 0x34));
    for (member_ref = level_moby_groups[pvars->idx];
         (pvars->idx & 0xFF) != 0xFF && pvars->idx <= moby_group_last_index && member_ref != 0 &&
         ((member_ref != 0 && (s16)member_ref[-1] >= 0) || member_ref == level_moby_groups[pvars->idx]);
         member_ref++) {
        helper = level_moby_array_base_00337BF0 + ((*member_ref & 0x7FFF) << 8);
        if (helper == 0) {
            return;
        }
        status = ((Fn1_00337BF0)(*(void **)(helper_funcs + 0x1C)))(helper);
        status_b = ((Fn1_00337BF0)(*(void **)(helper_funcs + 0x24)))(helper);
        if (((Fn1_00337BF0)(*(void **)(helper_funcs + 0x30)))(helper) != 0 ? status == 1 : (status_b == 1 || status == 1)) {
            pvars->n7E++;
        } else if (status == 2) {
            pvars->n7A++;
        } else if (status == 3) {
            pvars->n7B++;
        } else if (status == 0) {
            pvars->n7C++;
        }
        if (status != 2 && ((Fn1_00337BF0)(*(void **)(helper_funcs + 0x2C)))(helper) != -1) {
            pvars->slots[((Fn1_00337BF0)(*(void **)(helper_funcs + 0x2C)))(helper)] = 0;
            ((Fn2_00337BF0)(*(void **)(helper_funcs + 0x28)))(helper, -1);
        }
    }
}
/* localdecomp:end func_L21_00337BF0 */

/* localdecomp:start func_L21_00337F08 */
#include "vu0.h"
extern s32 class_vtable_get(s32, s32, s32);
extern f32 fast_atan2(f32, f32);
extern void boss_fight_tally_fighters(void *arg0);
extern u8 *level_moby_array_base_00337F08;
extern u16 *level_moby_groups[];
extern vu0_v4 obani_zero_vector __attribute__((section(".sdata")));
extern f32 obani_arena_center;
__asm__(".extern D_L21_001DCF40, 4");
extern f32 obani_arena_center_y;

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 idx;
    u8 pad2C[4];
    s32 list;
    u8 pad34[0x60 - 0x34];
    u8 *slots[6];
} BossFightSpotVars;


/* Sends the boss to fight position idx, facing the arena center, if that position is free. A
   nonzero flag teleports it there instead of asking its own move routine. */
s32 boss_fight_boss_send_to_spot(void *moby, s32 slot, s32 teleport) {
    BossFightSpotVars *pvars;
    u8 *boss;
    u8 *boss_funcs;
    u8 *spot;
    u16 *spot_ref;
    vu0_v4 facing;

    pvars = *(BossFightSpotVars **)((u8 *)moby + 0x68);
    boss = level_moby_array_base_00337F08 + (pvars->unk24 << 8);
    boss_funcs = (u8 *)class_vtable_get(0x1BC5, 0, 0x44);
    if (pvars->slots[slot] != 0) {
        return;
    }
    pvars->slots[slot] = boss;
    spot_ref = level_moby_groups[pvars->list] + slot;
    spot = level_moby_array_base_00337F08 + ((*spot_ref & 0x7FFF) << 8);
    facing = obani_zero_vector;
    facing.z = fast_atan2(obani_arena_center - *(f32 *)(spot + 0x10), obani_arena_center_y - *(f32 *)(spot + 0x14));
    if (teleport != 0) {
        *(vu0_v4 *)(boss + 0x10) = *(vu0_v4 *)(spot + 0x10);
        *(vu0_v4 *)(boss + 0xF0) = facing;
    } else {
        ((void (*)(u8 *, s32, void *, void *))(*(void **)(boss_funcs + 0xC)))(boss, 2, spot + 0x10, &facing);
    }
    ((void (*)(u8 *, s32))(*(void **)(boss_funcs + 0x18)))(boss, 2);
    ((void (*)(u8 *, s32))(*(void **)(boss_funcs + 0x28)))(boss, slot);
    ((void (*)(u8 *, s32))(*(void **)(boss_funcs + 0x10)))(boss, 0);
    *(f32 *)(boss + 0x2C) *= 1.2f;
    boss_fight_tally_fighters(moby);
}
/* localdecomp:end func_L21_00337F08 */
