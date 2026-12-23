#include "common.h"
#include "names/levels/data_41.h"
#include "names/levels/level_41.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L41_00414900 */
typedef struct {
    s32 x0;
    u8 pad[0x2D];
    u8 x31;
} UnitTableEntry;

extern UnitTableEntry *guber_find_unit(s32);

/* unit_ref_refresh: Keeps a cached pointer to a unit-table entry valid: clears it when the entry no longer has the UID, or is not active (+0x31 = 0, then the UID is cleared too); when the pointer is empty and the UID is set it looks the entry up again (guber_find_unit).
 * @param p the cached entry pointer.
 * @param id the UID.
 */
void unit_ref_refresh(UnitTableEntry **entry_ref, s32 *uid) {
    if (*entry_ref != 0) {
        if ((*entry_ref)->x0 != *uid) {
            *entry_ref = 0;
        }
        if (*entry_ref != 0 && (*entry_ref)->x31 == 0) {
            *entry_ref = 0;
            *uid = 0;
        }
    }
    if (*entry_ref == 0 && *uid != 0) {
        *entry_ref = guber_find_unit(*uid);
    }
}
/* localdecomp:end func_L41_00414900 */

/* localdecomp:start func_L41_00414980 */
typedef struct {
    u8 pad0[0x2C];
    s32 x2C;
    u8 pad30[0xA0 - 0x30];
    s32 xA0;
    u8 padA4[0xB8 - 0xA4];
    s32 xB8;
} S_00414980_I;

typedef struct {
    u8 pad0[0x68];
    S_00414980_I *x68;
    u8 pad6C[0x100 - 0x6C];
} S_00414980_O;

typedef struct {
    u8 pad0[0xA8];
    s32 xA8[1];
} S_00414980_T;

extern S_00414980_O *moby_array;
extern S_00414980_T *team_code_table __attribute__((section(".data")));

/* unit_matches_team_slot: Compares a unit's team slot against the one its linked unit holds: 1 when either link is unset (-1), else whether the table `team_code_table` (+0xA8) entry for the linked moby's slot equals the unit's value (pVar +0xA0).
 * @param a the unit moby (pVar +0xB8 the linked moby index).
 */
s32 unit_matches_team_slot(S_00414980_O *moby) {
    S_00414980_I *pvar = moby->x68;
    s32 link_index = pvar->xB8;
    s32 value;
    S_00414980_O *linked;

    if (link_index == -1) {
        return 1;
    }
    value = pvar->xA0;
    if (value == -1) {
        return 1;
    }
    linked = &moby_array[link_index];
    return team_code_table->xA8[linked->x68->x2C] == value;
}
/* localdecomp:end func_L41_00414980 */

/* localdecomp:start func_L41_004149E0 */
/* squad_slots_all_empty: Tells whether the five slots at +0x70 of a record (the squad bots a spawner placed) are all 0.
 * @param a the record.
 * @return 1 when all are empty.
 */
int squad_slots_all_empty(char *rec) {
    int i;
    for (i = 0; i < 5; i++) {
        if (((int *)(rec + 112))[i] != 0) {
            return 0;
        }
    }
    return 1;
}
/* localdecomp:end func_L41_004149E0 */
