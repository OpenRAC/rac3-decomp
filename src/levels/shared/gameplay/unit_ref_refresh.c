#include "common.h"
#include "names/levels/data_41.h"
#include "names/levels/shared.h"
#include "structs/enemy.h"
#include "structs/moby.h"

/* localdecomp:start func_L41_00414900 */
typedef struct {
    s32 unk_00;
    u8 pad[0x2D];
    u8 unk_31;
} UnitTableEntry;

extern UnitTableEntry *guber_find_unit(s32);

/*
 * Keeps a cached pointer to a unit-table entry valid: clears it when the entry no longer has the
 * UID, or is not active (+0x31 = 0, then the UID is cleared too); when the pointer is empty and
 * the UID is set it looks the entry up again (guber_find_unit).
 * @param p the cached entry pointer.
 * @param id the UID.
 */
void unit_ref_refresh(UnitTableEntry **entry_ref, s32 *uid) {
    if (*entry_ref != 0) {
        if ((*entry_ref)->unk_00 != *uid) {
            *entry_ref = 0;
        }
        if (*entry_ref != 0 && (*entry_ref)->unk_31 == 0) {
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
    /* 0x000 */ u8  pad0[0x2C];
    /* 0x02C */ s32  unk_2C;
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ u8 unk_70[0x30];
    /* 0x0A0 */ s32  unk_A0;
    /* 0x0A4 */ u8  padA4[0xB8 - 0xA4];
    /* 0x0B8 */ s32  link_index;
} S_00414980_I;


typedef struct {
    u8 pad0[0xA8];
    s32 unk_A8[1];
} S_00414980_T;

extern struct Moby *moby_array;
extern S_00414980_T *team_code_table __attribute__((section(".data")));

/*
 * Compares a unit's team slot against the one its linked unit holds: 1 when either link is unset
 * (-1), else whether the table `team_code_table` entry for the linked moby's slot equals the
 * unit's value (pVar +0xA0).
 * @param a the unit moby (pVar +0xB8 the linked moby index).
 */
s32 unit_matches_team_slot(struct Moby *moby) {
    S_00414980_I *pvar = moby->pvar;
    s32 link_index = pvar->link_index;
    s32 value;
    struct Moby *linked;

    if (link_index == -1) {
        return 1;
    }
    value = pvar->unk_A0;
    if (value == -1) {
        return 1;
    }
    linked = &moby_array[link_index];
    return team_code_table->unk_A8[((S_00414980_I *)linked->pvar)->unk_2C] == value;
}
/* localdecomp:end func_L41_00414980 */

/* localdecomp:start func_L41_004149E0 */
/*
 * Tells whether the five slots of a record (the squad bots a spawner placed) are all 0.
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
