#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
extern s32 mp_has_moby_class_entry(s32 a0);
extern void mp_register_moby_class_data(int, int);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_has_moby_class_entry */
typedef struct { s32 classId; s32 classData; s32 recordAddress; } MobyClassEntry;
extern MobyClassEntry mp_moby_class_entries[];
/* mp_has_moby_class_entry: Return 1 if the class ID occurs before the -1 sentinel in the
   registration table. Otherwise return 0. */
s32 mp_has_moby_class_entry(s32 classId) {
    s32 index;
    for (index = 0; mp_moby_class_entries[index].classId != -1; index++) {
        if (mp_moby_class_entries[index].classId == classId) return 1;
    }
    return 0;
}
/* localdecomp:end mp_has_moby_class_entry */

/* localdecomp:start mp_register_moby_class_data */
typedef struct { u8 bytes[0x24]; } MobyClassRecord;
typedef struct { s32 classId; s32 classData; MobyClassRecord *record; } MobyClassBinding;
extern MobyClassBinding mp_moby_class_entries_0029A6E0[];
extern MobyClassRecord mp_moby_class_records[];
extern s32 mp_moby_class_count;
extern s32 mp_missing_class_count;
extern s32 mp_missing_class_data[];
extern u8 mp_missing_class_record_indices[];
extern s32 mp_moby_class_data[];
extern u8 mp_moby_class_record_indices[];
/* mp_register_moby_class_data: Look up the class ID and copy its data and record index to the
   next class slot. The missing-model flag selects a second pair of arrays. */
void mp_register_moby_class_data(s32 classId, s32 missingModel) {
    s32 index = 0;
    while (mp_moby_class_entries_0029A6E0[index].classId != -1 && mp_moby_class_entries_0029A6E0[index].classId != classId) index++;
    /* An unknown class uses the sentinel entry's defaults. */
    if (missingModel) {
        mp_missing_class_data[mp_missing_class_count] = mp_moby_class_entries_0029A6E0[index].classData;
        mp_missing_class_record_indices[mp_missing_class_count] = mp_moby_class_entries_0029A6E0[index].record - mp_moby_class_records;
    } else {
        mp_moby_class_data[mp_moby_class_count] = mp_moby_class_entries_0029A6E0[index].classData;
        mp_moby_class_record_indices[mp_moby_class_count] = mp_moby_class_entries_0029A6E0[index].record - mp_moby_class_records;
    }
}
/* localdecomp:end mp_register_moby_class_data */

LINKER_REMNANT("asm/mp_core/remnants", func_0029A7C8);
