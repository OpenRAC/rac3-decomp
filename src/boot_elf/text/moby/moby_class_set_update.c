#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/moby/moby_class_set_update.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void moby_class_set_update();
extern void moby_class_set_update(int, int);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003CD318 */
typedef struct { u8 p[0x24]; } ClassUpdateDataRecord;
typedef struct { s32 k; s32 f4; ClassUpdateDataRecord *f8; } ClassUpdateEntry;
extern ClassUpdateEntry moby_class_update_table[];
extern ClassUpdateDataRecord moby_class_data_records[];
extern s32 moby_class_count;
extern s32 moby_missing_class_count;
extern s32 moby_unloaded_class_update_funcs[];
extern u8 moby_unloaded_class_data_index[];
extern s32 moby_class_update_funcs[];
extern u8 moby_class_data_index[];
/* Looks class id key up in the `moby_class_update_table` table and records its update function and data index
   in the next class slot; flag selects the tables used for classes whose model is not loaded. */
void moby_class_set_update(s32 oclass, s32 not_loaded) {
    s32 i = 0;
    while (moby_class_update_table[i].k != -1 && moby_class_update_table[i].k != oclass) i++;
    if (not_loaded) {
        moby_unloaded_class_update_funcs[moby_missing_class_count] = moby_class_update_table[i].f4;
        moby_unloaded_class_data_index[moby_missing_class_count] = moby_class_update_table[i].f8 - moby_class_data_records;
    } else {
        moby_class_update_funcs[moby_class_count] = moby_class_update_table[i].f4;
        moby_class_data_index[moby_class_count] = moby_class_update_table[i].f8 - moby_class_data_records;
    }
}
/* localdecomp:end func_003CD318 */
