#include "common.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003CA7D8 */
void moby_set_state(void *, s32, s32);
s32 moby_state_entered(void *);
s32 group_gate_is_met(struct Moby *);
void group_gate_disable(void *);
void group_gate_enable(void *);

/* Update of a controller that enables its group of mobys until both of its two linked mobys pass
   `turret_is_idle`, then disables the group, and switches back if that stops holding. */
void group_gate_update(struct Moby *moby) {
    u8 state;

    if ((moby->state) == 0) {
        moby->state = 1U;
    }
    state = moby->state;
    switch (state) {                              /* irregular */
    case 1:
        if (moby_state_entered(moby) != 0) {
            group_gate_enable(moby);
        }
        if (group_gate_is_met(moby) != 0) {
            moby_set_state(moby, 2, -1);
            return;
        }
        return;
    case 2:
        if (moby_state_entered(moby) != 0) {
            group_gate_disable(moby);
        }
        if (group_gate_is_met(moby) == 0) {
            moby_set_state(moby, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L07_003CA7D8 */

/* localdecomp:start func_L07_003CA8A0 */
extern u8 *annihilation_moby_base;
__asm__(".extern D_L07_001DF41C, 16");
s32 turret_is_idle(void *);

/* Returns 1 if both linked mobys are set and each passes `turret_is_idle`. */
s32 group_gate_is_met(struct Moby *moby) {
    s32 i;
    s32 *links = moby->pvar;
    for (i = 0; i < 2; i++, links++) {
        if (*links == -1) {
            return 0;
        }
        if (turret_is_idle(annihilation_moby_base + (*links << 8)) == 0) {
            return 0;
        }
    }
    return 1;
}
/* localdecomp:end func_L07_003CA8A0 */

/* localdecomp:start func_L07_003CA918 */
extern u16 *annihilation_group_members[];
__asm__(".extern D_L07_001DF41C, 16");
extern u8 *level_moby_base;
extern s32 annihilation_last_group_id;
extern s32 arena_enemy_is_done(struct Moby *);

/* Disables the controller's single moby and every member of its moby group for which
   `arena_enemy_is_done` returns 0: flags them, clears byte 0x31 and drops their collision. */
void group_gate_disable(void *moby_ptr) {
    struct Moby *moby = moby_ptr;
    struct GroupGateVars *vars = moby->pvar;
    u16 *member;
    struct Moby *other;

    if (vars->moby_index != -1) {
        other = level_moby_base + (vars->moby_index << 8);
        if (arena_enemy_is_done(other) == 0) {
            other->collision = 0;
            other->in_view = 0;
            other->mode_flags |= 3;
        }
    }
    if (vars->unk_0C == -1) return;
    member = annihilation_group_members[vars->unk_0C];
    while ((vars->unk_0C & 0xFF) != 0xFF && vars->unk_0C <= annihilation_last_group_id && member != 0 &&
           ((s16)member[-1] >= 0 || member == annihilation_group_members[vars->unk_0C])) {
        other = annihilation_moby_base + ((*member & 0x7FFF) << 8);
        if (other == 0) break;
        if (arena_enemy_is_done(other) == 0) {
            other->collision = 0;
            other->in_view = 0;
            other->mode_flags |= 3;
        }
        member++;
    }
}
/* localdecomp:end func_L07_003CA918 */

/* localdecomp:start func_L07_003CAA48 */
__asm__(".extern D_L07_001DF41C, 16");

/* Enables the controller's single moby and every member of its moby group for which
   `arena_enemy_is_done` returns 0: clears the hidden flags and restores collision. */
void group_gate_enable(void *moby_ptr) {
    struct Moby *moby = moby_ptr;
    struct GroupGateVars *vars = moby->pvar;
    u16 *member;
    struct Moby *other;

    if (vars->moby_index != -1) {
        other = level_moby_base + (vars->moby_index << 8);
        if (arena_enemy_is_done(other) == 0) {
            other->in_view = 1;
            other->mode_flags &= 0xFFFC;
            other->collision = other->pclass->collision;
        }
    }
    if (vars->unk_0C == -1) return;
    member = annihilation_group_members[vars->unk_0C];
    while ((vars->unk_0C & 0xFF) != 0xFF && vars->unk_0C <= annihilation_last_group_id && member != 0 &&
           ((s16)member[-1] >= 0 || member == annihilation_group_members[vars->unk_0C])) {
        other = annihilation_moby_base + ((*member & 0x7FFF) << 8);
        if (other == 0) break;
        if (arena_enemy_is_done(other) == 0) {
            other->in_view = 1;
            other->mode_flags &= 0xFFFC;
            other->collision = other->pclass->collision;
        }
        member++;
    }
}
/* localdecomp:end func_L07_003CAA48 */
