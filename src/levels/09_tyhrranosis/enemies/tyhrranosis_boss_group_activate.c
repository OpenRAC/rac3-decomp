#include "common.h"
#include "names/levels/data_09.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"

typedef struct {
    u8 pad[4];
    s32 (*f4)(void *);
    s32 (*f8)(void *);
} ClassKind5Interface;


/* localdecomp:start func_L09_003CD998 */
void moby_set_state(s32, s32, s32);
/* Command to a moby: if it is in state 1, or force is non-zero, clears its phase and puts it in
   state 2 (force 0) or state 3 (force set). Returns 1 if it did. */
s32 tyhrranosis_boss_linked_moby_trigger(void *moby, s32 force) {
    s32 accepted;

    if (((*(u8 *)((u8 *)moby + 0x20)) == 1) || (accepted = 0, (force != 0))) {
        *(s8 *)((u8 *)moby + 0xBC) = 0;
        if (force == 0) {
            moby_set_state((s32) moby, 2, -1);
        } else {
            moby_set_state((s32) moby, 3, -1);
        }
        accepted = 1;
    }
    return accepted;
}
/* localdecomp:end func_L09_003CD998 */

/* localdecomp:start func_L09_003CD9F0 */
void moby_set_state(s32, s32, s32);
/* Command to a moby in state 3: clears its phase, puts it in state 4 and returns 1; otherwise
   returns 0. */
s32 tyhrranosis_boss_linked_moby_finish(u8 *moby) {
    if (moby[0x20] == 3) {
        moby[0xBC] = 0;
        moby_set_state((s32)moby, 4, -1);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L09_003CD9F0 */

/* localdecomp:start func_L09_003CDA30 */
extern u16 *moby_groups[];
extern u8 *moby_array;
__asm__(".extern D_L09_001E009C, 16");
extern s32 D_L09_001E00D8_sda;
extern ClassKind5Interface *class_vtable_get(s32, s32, s32);

/* Walks the moby group named by the word at pvars+0x10 (list entries end at one with bit 15
   set). For each member whose class has a kind 5 interface, calls its first method if the second
   returns 0. */
void tyhrranosis_boss_group_activate(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u16 *member_id;
    u8 *member;
    ClassKind5Interface *interface;
    for (member_id = moby_groups[*(s32 *)(pvars + 0x10)];
         (*(s32 *)(pvars + 0x10) & 0xFF) != 0xFF && *(s32 *)(pvars + 0x10) <= D_L09_001E00D8_sda && member_id != 0 &&
         ((s16)member_id[-1] >= 0 || member_id == moby_groups[*(s32 *)(pvars + 0x10)]);
         member_id++) {
        member = moby_array + ((*member_id & 0x7FFF) << 8);
        if (member == 0) {
            break;
        }
        interface = class_vtable_get(*(s16 *)(member + 0xAA), 5, 0xC);
        if (interface != 0) {
            if (interface->f8(member) == 0) {
                interface->f4(member);
            }
        }
    }
}
/* localdecomp:end func_L09_003CDA30 */
