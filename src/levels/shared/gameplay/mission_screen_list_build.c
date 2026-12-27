#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00437AF8 */
extern u8 *level_objective_records[];

/* Returns the 48-byte record `index` of level `level` (below 96) in the table `level_objective_records`, or
   0. Probably a mission record. */
u8 *objective_record_get(u32 level, s32 index) {
    u8 *record = 0;
    if (level < 96) {
        record = level_objective_records[level] + index * 48;
    }
    return record;
}
/* localdecomp:end func_L01_00437AF8 */

/* localdecomp:start func_L01_00437B38 */
extern u8 *objective_record_get(u32 a0, s32 a1);

/* Looks up the record named by a byte pair (level plus one, index) through `objective_record_get`. */
void objective_record_get_by_pair(unsigned char *pair)
{
    ((void (*)(int, int))objective_record_get)(pair[0] - 1, pair[1]);
}
/* localdecomp:end func_L01_00437B38 */

LINKER_REMNANT("asm/levels", func_L01_00437B60);

/* localdecomp:start func_L01_00437B68 */
typedef struct {
    s32 unk_00;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
    u8 pad7;
    s32 text;
    s32 unk_0C;
    u8 unk_10;
    u8 pad11[3];
} MissionListEntry;

typedef struct {
    s16 unk_00;
    u8 pad2[6];
    s16 unk_08;
    u8 padA[0x18 - 0xA];
    u16 flags;
    s16 unk_1A;
    s16 unk_1C[8];
    s16 unk_2C;
    s16 unk_2E;
} ObjectiveRecord;

typedef struct {
    u8 *p[4];
} ObjectivePairLists;

extern ObjectivePairLists mission_objective_pair_lists;
extern s32 objective_slot_empty(u8 *);

/* Walks up to four lists of (level, index) byte pairs and fills `entries` with an entry for each
   visible record, optionally only those of one level. Returns 1 if it found between 1 and
   `max_count` entries. Probably builds the mission list. */
s32 mission_screen_list_build(MissionListEntry *entries, s32 *out_count, s32 max_count, s32 level_filter) {
    ObjectivePairLists lists = mission_objective_pair_lists;
    s32 i;
    s32 j;
    u8 *pair;
    s32 level_plus_one;
    s32 index;
    ObjectiveRecord *record;
    s32 excluded;
    s32 h;
    s32 text;
    MissionListEntry *p;

    *out_count = 0;
    for (i = 0; lists.p[i] != 0; i++) {
        for (j = 0; !objective_slot_empty(lists.p[i] + j * 2) && *out_count < max_count; j++) {
            pair = (u8 *)(j * 2 + (s32)lists.p[i]);
            level_plus_one = pair[0];
            index = pair[1];
            record = (ObjectiveRecord *)(level_objective_records[level_plus_one - 1] + index * 48);
            if (record->flags & 2) {
                continue;
            }
            if (record->unk_2C == 0) {
                continue;
            }
            if ((record->flags & 1) && record->unk_2C == 2) {
                continue;
            }
            excluded = 1;
            if (level_filter != -1) {
                if (level_plus_one == level_filter) excluded = 0;
            } else {
                excluded = 0;
            }
            if (excluded) {
                continue;
            }
            entries[*out_count].unk_10 = level_plus_one - 1;
            entries[*out_count].unk_00 = record->unk_08;
            entries[*out_count].unk_04 = record->unk_2C == 2;
            entries[*out_count].unk_06 = *(u8 *)record;
            p = &entries[*out_count];
            if (p->unk_04) {
                text = 0x8D4;
            } else {
                text = record->unk_1C[record->unk_2E];
            }
            p->text = text;
            h = record->unk_00;
            entries[*out_count].unk_05 = (u32)h >> 8;
            entries[*out_count].unk_0C = record->unk_1A;
            (*out_count)++;
        }
    }
    return *out_count > 0 && *out_count <= max_count;
}
/* localdecomp:end func_L01_00437B68 */

LINKER_REMNANT("asm/levels", func_L01_00437DC8);
