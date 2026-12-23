#include "common.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L07_003CA7D8 */
void moby_set_state(void *, s32, s32);
s32 moby_state_entered(void *);
s32 group_gate_is_met(void *);
void group_gate_disable(void *);
void group_gate_enable(void *);

/* Update of a controller that enables its group of mobys until both of its two linked mobys pass
   func_L07_003B28B8, then disables the group, and switches back if that stops holding. */
void group_gate_update(void *moby) {
    u8 state;

    if ((*(u8 *)((u8 *)moby + 0x20)) == 0) {
        *(u8 *)((u8 *)moby + 0x20) = 1U;
    }
    state = *(u8 *)((u8 *)moby + 0x20);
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
s32 func_L07_003B28B8(void *);

/* Returns 1 if both linked mobys are set and each passes func_L07_003B28B8. */
s32 group_gate_is_met(void *moby) {
    s32 i;
    s32 *links = *(s32 **)((char *)moby + 0x68);
    for (i = 0; i < 2; i++, links++) {
        if (*links == -1) {
            return 0;
        }
        if (func_L07_003B28B8(annihilation_moby_base + (*links << 8)) == 0) {
            return 0;
        }
    }
    return 1;
}
/* localdecomp:end func_L07_003CA8A0 */

/* localdecomp:start func_L07_003CA918 */
extern u16 *annihilation_group_members[];
extern u8 *annihilation_moby_base;
__asm__(".extern D_L07_001DF41C, 16");
extern u8 *level_moby_base;
extern s32 annihilation_last_group_id;
extern s32 arena_enemy_is_done(u8 *);

/* Disables the controller's single moby and every member of its moby group for which
   `arena_enemy_is_done` returns 0: flags them, clears byte 0x31 and drops their collision. */
void group_gate_disable(void *moby_ptr) {
    u8 *moby = moby_ptr;
    u8 *vars = *(u8 **)(moby + 0x68);
    u16 *member;
    u8 *other;

    if (*(s32 *)(vars + 8) != -1) {
        other = level_moby_base + (*(s32 *)(vars + 8) << 8);
        if (arena_enemy_is_done(other) == 0) {
            *(s32 *)(other + 0x98) = 0;
            other[0x31] = 0;
            *(u16 *)(other + 0x34) |= 3;
        }
    }
    if (*(s32 *)(vars + 0xC) == -1) return;
    member = annihilation_group_members[*(s32 *)(vars + 0xC)];
    while ((*(s32 *)(vars + 0xC) & 0xFF) != 0xFF && *(s32 *)(vars + 0xC) <= annihilation_last_group_id && member != 0 &&
           ((s16)member[-1] >= 0 || member == annihilation_group_members[*(s32 *)(vars + 0xC)])) {
        other = annihilation_moby_base + ((*member & 0x7FFF) << 8);
        if (other == 0) break;
        if (arena_enemy_is_done(other) == 0) {
            *(s32 *)(other + 0x98) = 0;
            other[0x31] = 0;
            *(u16 *)(other + 0x34) |= 3;
        }
        member++;
    }
}
/* localdecomp:end func_L07_003CA918 */

/* localdecomp:start func_L07_003CAA48 */
extern u16 *annihilation_group_members[];
extern u8 *annihilation_moby_base;
__asm__(".extern D_L07_001DF41C, 16");
extern u8 *level_moby_base;
extern s32 annihilation_last_group_id;
extern s32 arena_enemy_is_done(u8 *);

/* Enables the controller's single moby and every member of its moby group for which
   `arena_enemy_is_done` returns 0: clears the hidden flags and restores collision. */
void group_gate_enable(void *moby_ptr) {
    u8 *moby = moby_ptr;
    u8 *vars = *(u8 **)(moby + 0x68);
    u16 *member;
    u8 *other;

    if (*(s32 *)(vars + 8) != -1) {
        other = level_moby_base + (*(s32 *)(vars + 8) << 8);
        if (arena_enemy_is_done(other) == 0) {
            other[0x31] = 1;
            *(u16 *)(other + 0x34) &= 0xFFFC;
            *(s32 *)(other + 0x98) = *(s32 *)(*(u8 **)(other + 0x24) + 0x10);
        }
    }
    if (*(s32 *)(vars + 0xC) == -1) return;
    member = annihilation_group_members[*(s32 *)(vars + 0xC)];
    while ((*(s32 *)(vars + 0xC) & 0xFF) != 0xFF && *(s32 *)(vars + 0xC) <= annihilation_last_group_id && member != 0 &&
           ((s16)member[-1] >= 0 || member == annihilation_group_members[*(s32 *)(vars + 0xC)])) {
        other = annihilation_moby_base + ((*member & 0x7FFF) << 8);
        if (other == 0) break;
        if (arena_enemy_is_done(other) == 0) {
            other[0x31] = 1;
            *(u16 *)(other + 0x34) &= 0xFFFC;
            *(s32 *)(other + 0x98) = *(s32 *)(*(u8 **)(other + 0x24) + 0x10);
        }
        member++;
    }
}
/* localdecomp:end func_L07_003CAA48 */
