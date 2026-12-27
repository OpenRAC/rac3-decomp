#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/enemies/mecha_tyhrranoid_die.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/enemies_types.h"

typedef void (*fn_3A2780)(u8 *);

/* localdecomp:start func_L01_003A3EC8 */

extern fn_3A2780 *class_vtable_get_kind0(s32, s32);
extern void mecha_tyhrranoid_hide(struct Moby *);
extern void moby_remove(struct Moby *);

/* Ends a Mecha-Tyhrranoid's life: hands it to class 0x19E1's interface when pvars +0x240 is set
   (calling the second entry too when run_second is set), puts it back into hiding when pvars
   +0x41C is set, and otherwise removes it. */
void mecha_tyhrranoid_remove(struct Moby *moby, s32 run_second) {
    struct MechaTyhrranoid3Vars *pvars = moby->pvar;
    fn_3A2780 *vtable;
    if (pvars->unk_240 != 0) {
        vtable = class_vtable_get_kind0(6625, 108);
        vtable[0](moby);
        if (run_second != 0) {
            vtable[1](moby);
        }
    } else if (pvars->unk_41C != 0) {
        mecha_tyhrranoid_hide(moby);
    } else {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L01_003A3EC8 */

/* localdecomp:start func_L01_003A3F68 */
extern s32 level_current;
extern s32 skill_point_kill_count;
extern s32 skill_point_15_kill_count;
extern s32 skill_point_21_kill_count;
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern u8 D_00142758[];
extern void skill_point_award(s32);
extern void moby_break_apart(void *, f32, f32, s32, f32, void *, s32, s32, f32, f32, s32, f32, f32, s32, s32);
extern void moby_killed(void *, s32, s32);
extern s32 objectives_refresh_all(void);
extern void moby_play_sound(s32, s32, struct Moby *);

/* Death of a Mecha-Tyhrranoid: counts certain kinds of kill toward the skill points of levels 4,
   12 and 18, plays its sound and explosion unless pvars +0x5E is set, and reports the kill. */
void mecha_tyhrranoid_die(struct Moby *moby) {
    struct MechaTyhrranoid2Vars *pvars = moby->pvar;
    s16 saved_class;
    if (level_current == 4 && &pvars->attacker->bsphere != 0 &&
        (pvars->attacker->oclass == 0x185E || pvars->attacker->oclass == 0x11C1)) {
        D_00142758[0] = 1;
        objectives_refresh_all();
        if (++skill_point_kill_count >= 25) skill_point_award(6);
    } else if (level_current == 12 && &pvars->attacker->bsphere != 0 && pvars->weapon == 9) {
        if (++skill_point_15_kill_count >= 20) skill_point_award(15);
    } else if (level_current == 18 && &pvars->attacker->bsphere != 0 &&
               (pvars->attacker->oclass == 0x185E || pvars->attacker->oclass == 0x11C1)) {
        if (++skill_point_21_kill_count >= 20) skill_point_award(21);
    }
    if (pvars->swallowed == 0) {
        moby_play_sound(11, 0, moby);
        saved_class = moby->oclass;
        if (level_current == 1 && pvars->unk_42C != 0 && pvars->unk_3C0 != 0) {
            moby->oclass = 0x1F02;
        }
        moby_break_apart(moby, 0.75f, 3.0f, 0x7FFF, 6.0f, zero_vector, 1, 20, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0);
        if (level_current == 1 && pvars->unk_42C != 0 && pvars->unk_3C0 != 0) {
            moby->oclass = saved_class;
        }
    }
    moby_killed(moby, 0, 3);
}
/* localdecomp:end func_L01_003A3F68 */

/* localdecomp:start func_L01_003A4180 */
extern void moby_point_position(void *, s32, void *);
extern void moby_update_bounds(void *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern s32 timer_tick(void *);
extern s32 timer_tick_short(void *);
extern void joint_layer_target_scale_by_flag(void *, void *, s32, s32, f32);


/* Per-frame upkeep of a Mecha-Tyhrranoid: keeps its two beams at joints 2 and 3 (forgetting
   beams that are gone), updates its attached mobys, joint layers and timers. */
void mecha_tyhrranoid_upkeep(struct Moby *moby)
{
    struct MechaTyhrranoidVars *pvars = moby->pvar;
    u8 **slot;
    struct Moby *beam;
    s32 i;
    s32 j;
    vu0_q point;

    slot = (u8 **)pvars->slot;
    for (i = 0; i < 2; i++, slot++) {
        beam = *slot;
        if (beam != 0 && beam->oclass == 0x1939 && beam->parent == moby && beam->state != 0xFE && beam->state != 0xFD) {
            struct MechaTyhrranoidUpkeepVars *beam_pvars = beam->pvar;
            if (i != 0) {
                moby_point_position(moby, 3, &point);
            } else {
                moby_point_position(moby, 2, &point);
            }
            *(vu0_q *)&beam_pvars->unk_20 = point;
        } else {
            *slot = 0;
        }
    }
    slot = &pvars->unk_3D4[28];
    for (j = 0; j < 8; j++) {
        if (slot[j] != 0) {
            ((MechaTyhrranoidDieSlot *)slot[j])->unk_98 = 0;
            moby_update_bounds(slot[j]);
        }
    }
    joint_layer_drive(moby, &pvars->layer, 4, 0.0432f, 0.43200004f);
    timer_tick(pvars->unk_2E0);
    timer_tick_short(pvars->unk_2E4);
    if (moby->state_time < 0xFFFF) {
        moby->state_time += 1;
    }
    joint_layer_target_scale_by_flag(moby, pvars->layer2, 5, 1, 2.5f);
}
/* localdecomp:end func_L01_003A4180 */

/* localdecomp:start func_L01_003A4320 */
extern u16 *moby_groups_003A4320[];
extern u8 *moby_array_003A4320;
__asm__(".extern D_L01_001E001C_003A4320, 16");
extern s32 moby_group_total_003A4320;
extern void alert_group_e81e0(s32 a0, s32 a1);

typedef struct {
    /* 0x000 */ u8 pad_00[0x2E8];
    /* 0x2E8 */ s32 unk_2E8;
} MechaTyhrranoidAlertGroupVars;


/* Alerts the moby's group: sets pvars +0x2E8 on every member of the same class. Does nothing
   when the moby has no group (+0x21 is 0xFF). */
void mecha_tyhrranoid_alert_group(struct Moby *moby) {
    u16 *member;
    struct Moby *other;
    if (moby->group == 0xFF) return;
    alert_group_e81e0(moby->group, 0);
    member = moby_groups_003A4320[moby->group];
    while (moby->group != 0xFF && moby->group <= moby_group_total_003A4320 && member != 0 &&
           ((s16)member[-1] >= 0 || member == moby_groups_003A4320[moby->group])) {
        other = moby_array_003A4320 + ((*member & 0x7FFF) << 8);
        if (other == 0) break;
        member++;
        if (other->oclass == moby->oclass) {
            ((MechaTyhrranoidAlertGroupVars *)other->pvar)->unk_2E8 = 1;
        }
    }
}
/* localdecomp:end func_L01_003A4320 */


/* localdecomp:start func_L01_003A43F8 */
extern s16 *moby_groups_003A43F8[];
extern u8 *moby_array_003A43F8;
__asm__(".extern D_L01_001E001C_003A43F8, 16");
extern s32 moby_group_total_003A43F8;
/* Returns the first member of a moby group that is a Mecha-Tyhrranoid (class 0x18A2) in state
   0x10 (hidden), or 0 when there is none. */
struct Moby *mecha_tyhrranoid_find_hidden(s32 group) {
    s16 *member = moby_groups_003A43F8[group];
    if ((group & 0xFF) != 0xFF && group <= moby_group_total_003A43F8 && member != 0) {
        do {
            struct Moby *moby = (struct Moby *)(moby_array_003A43F8 + ((*(u16 *)member & 0x7FFF) << 8));
            if (moby == 0) break;
            if (moby->oclass == 0x18A2 && moby->state == 0x10) return moby;
            member++;
            if (!((group & 0xFF) != 0xFF && group <= moby_group_total_003A43F8 && member != 0)) break;
        } while (member[-1] >= 0 || member == moby_groups_003A43F8[group]);
    }
    return 0;
}
/* localdecomp:end func_L01_003A43F8 */
