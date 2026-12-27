#include "common.h"
#include "names/levels/data_21.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"
#include "names/variants/levels/21_obani_draco/enemies/boss_fight_tally_fighters.h"
#include "structs/moby.h"
#include "structs/obani_draco_records.h"
#include "structs/globals_enemies.h"

/* localdecomp:start func_L21_00337BF0 */
extern s32 class_vtable_get(s32, s32, s32);
extern s32 obani_boss_is_defeated(void *arg0);
extern void hud_l01_gauge_show(s32 a0, s32 idx, u8 flag, f32 f);
extern u8 *level_moby_array_base_00337BF0;
extern struct CameraPosition camera_position;
extern u16 *level_moby_groups[];
extern s32 moby_group_last_index;

typedef struct {
    u8 pad0[0x24];
    s32 moby_index;
    s32 idx;
    u8 pad2C[0x60 - 0x2C];
    u8 *slots[6];
    u8 pad78[2];
    u8 unk_7A;
    u8 unk_7B;
    u8 unk_7C;
    u8 pad7D;
    u8 unk_7E;
} BossFightTallyVars;

typedef s32 (*Fn1_00337BF0)(u8 *);
typedef void (*Fn2_00337BF0)(u8 *, s32);

/* from rac2-decomp's func_00325DA0 (the list walk) */
void boss_fight_tally_fighters(struct Moby *moby) {
    BossFightTallyVars *pvars;
    struct Moby *boss;
    struct BossFightTallyFightersBossPvars *boss_pvars;
    struct BossFightTallyBossFuncs *boss_funcs;
    struct BossFightTallyHelperFuncs *helper_funcs;
    u8 *helper;
    u16 *member_ref;
    s32 status;
    s32 status_b;
    s32 hide_bar;

    pvars = moby->pvar;
    boss = level_moby_array_base_00337BF0 + (pvars->moby_index << 8);
    boss_pvars = boss->pvar;
    boss_funcs = (struct BossFightTallyBossFuncs *)class_vtable_get(0x1BC5, 0, 0x44);
    helper_funcs = (struct BossFightTallyHelperFuncs *)class_vtable_get(0x1C18, 0, 0x44);
    pvars->unk_7C = 0;
    pvars->unk_7E = 0;
    pvars->unk_7A = 0;
    pvars->unk_7B = 0;
    if (((Fn1_00337BF0)(boss_funcs->unk_1C))(boss) == 2) {
        pvars->unk_7A++;
    } else if (((Fn1_00337BF0)(boss_funcs->unk_2C))(boss) != -1) {
        if (pvars->slots[((Fn1_00337BF0)(boss_funcs->unk_2C))(boss)] == boss) {
            pvars->slots[((Fn1_00337BF0)(boss_funcs->unk_2C))(boss)] = 0;
        }
    }
    hide_bar = 0;
    if (((Fn1_00337BF0)(boss_funcs->unk_30))(boss) == 0 && obani_boss_is_defeated(boss) == 0) {
        if (camera_position.unk_144 == 0) {
            camera_position.unk_144 = boss;
            camera_position.unk_148 = 0;
        }
    } else {
        if (camera_position.unk_144 == boss) {
            camera_position.unk_144 = 0;
        }
        hide_bar = 1;
    }
    hud_l01_gauge_show(1, 0, hide_bar, boss_pvars->unk_30 / (f32)boss_pvars->unk_34);
    for (member_ref = level_moby_groups[pvars->idx];
         (pvars->idx & 0xFF) != 0xFF && pvars->idx <= moby_group_last_index && member_ref != 0 &&
         ((member_ref != 0 && (s16)member_ref[-1] >= 0) || member_ref == level_moby_groups[pvars->idx]);
         member_ref++) {
        helper = level_moby_array_base_00337BF0 + ((*member_ref & 0x7FFF) << 8);
        if (helper == 0) {
            return;
        }
        status = ((Fn1_00337BF0)(helper_funcs->unk_1C))(helper);
        status_b = ((Fn1_00337BF0)(helper_funcs->unk_24))(helper);
        if (((Fn1_00337BF0)(helper_funcs->unk_30))(helper) != 0 ? status == 1 : (status_b == 1 || status == 1)) {
            pvars->unk_7E++;
        } else if (status == 2) {
            pvars->unk_7A++;
        } else if (status == 3) {
            pvars->unk_7B++;
        } else if (status == 0) {
            pvars->unk_7C++;
        }
        if (status != 2 && ((Fn1_00337BF0)(helper_funcs->unk_2C))(helper) != -1) {
            pvars->slots[((Fn1_00337BF0)(helper_funcs->unk_2C))(helper)] = 0;
            ((Fn2_00337BF0)(helper_funcs->unk_28))(helper, -1);
        }
    }
}
/* localdecomp:end func_L21_00337BF0 */

/* localdecomp:start func_L21_00337F08 */
#include "vu0.h"
extern f32 fast_atan2(f32, f32);
extern void boss_fight_tally_fighters(struct Moby *arg0);
extern u8 *level_moby_array_base_00337F08;
extern vu0_v4 obani_zero_vector __attribute__((section(".sdata")));
extern f32 obani_arena_center;
__asm__(".extern D_L21_001DCF40, 4");
extern f32 obani_arena_center_y;

typedef struct {
    u8 pad0[0x24];
    s32 moby_index;
    s32 idx;
    u8 pad2C[4];
    s32 list;
    u8 pad34[0x60 - 0x34];
    u8 *slots[6];
} BossFightSpotVars;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
} BossFightTallyFightersSpot;


/* Sends the boss to fight position idx, facing the arena center, if that position is free. A
   nonzero flag teleports it there instead of asking its own move routine. */
s32 boss_fight_boss_send_to_spot(struct Moby *moby, s32 slot, s32 teleport) {
    BossFightSpotVars *pvars;
    struct BossFightBossRecord *boss;
    struct BossFightBossSendToSpotBossFuncs *boss_funcs;
    u8 *spot;
    u16 *spot_ref;
    vu0_v4 facing;

    pvars = moby->pvar;
    boss = level_moby_array_base_00337F08 + (pvars->moby_index << 8);
    boss_funcs = class_vtable_get(0x1BC5, 0, 0x44);
    if (pvars->slots[slot] != 0) {
        return;
    }
    pvars->slots[slot] = boss;
    spot_ref = level_moby_groups[pvars->list] + slot;
    spot = level_moby_array_base_00337F08 + ((*spot_ref & 0x7FFF) << 8);
    facing = obani_zero_vector;
    facing.z = fast_atan2(obani_arena_center - ((BossFightTallyFightersSpot *)spot)->unk_10.x, obani_arena_center_y - ((BossFightTallyFightersSpot *)spot)->unk_10.y);
    if (teleport != 0) {
        boss->unk_10 = ((BossFightTallyFightersSpot *)spot)->unk_10;
        boss->facing = facing;
    } else {
        ((void (*)(u8 *, s32, void *, void *))(boss_funcs->unk_0C))(boss, 2, spot + 0x10, &facing);
    }
    ((void (*)(u8 *, s32))(boss_funcs->unk_18))(boss, 2);
    ((void (*)(u8 *, s32))(boss_funcs->unk_28))(boss, slot);
    ((void (*)(u8 *, s32))(boss_funcs->unk_10))(boss, 0);
    boss->unk_2C *= 1.2f;
    boss_fight_tally_fighters(moby);
}
/* localdecomp:end func_L21_00337F08 */
