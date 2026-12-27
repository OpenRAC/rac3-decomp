#include "common.h"
#include "names/frontbin.h"
#include "structs/globals_moby.h"
#include "structs/moby_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void moby_class_set_update();
extern void moby_class_set_update(int, int);
/* --- end of declarations from other files --- */

extern struct MobyClassUpdateTable moby_class_update_table[];
extern ClassUpdateDataRecord moby_class_update_data_records[];
extern s32 moby_class_count;
extern s32 empty_moby_class_count;
extern s32 moby_unloaded_class_update_funcs[];
extern u8 moby_unloaded_class_data_index[];
extern s32 moby_class_update_funcs[];
extern u8 moby_class_data_index[];
/* localdecomp:start func_003CCF60 */
/* from boot_elf's `moby_class_set_update` */
void moby_class_set_update(s32 key, s32 flag) {
    s32 i = 0;
    while (moby_class_update_table[i].unk_00 != -1 && moby_class_update_table[i].unk_00 != key) i++;
    if (flag) {
        moby_unloaded_class_update_funcs[empty_moby_class_count] = moby_class_update_table[i].unk_04;
        moby_unloaded_class_data_index[empty_moby_class_count] = (ClassUpdateDataRecord *)moby_class_update_table[i].unk_08 - moby_class_update_data_records;
    } else {
        moby_class_update_funcs[moby_class_count] = moby_class_update_table[i].unk_04;
        moby_class_data_index[moby_class_count] = (ClassUpdateDataRecord *)moby_class_update_table[i].unk_08 - moby_class_update_data_records;
    }
}
/* localdecomp:end func_003CCF60 */
