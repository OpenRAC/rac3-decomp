#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/moby/moby_class_update_set.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void moby_class_set_update();
extern void moby_class_set_update(int, int);
/* --- end of declarations from other files --- */

typedef struct { u8 p[0x24]; } ClassUpdateDataRecord;
typedef struct { s32 k; s32 f4; ClassUpdateDataRecord *f8; } ClassUpdateEntry;
extern ClassUpdateEntry moby_class_update_table[];
extern ClassUpdateDataRecord moby_class_update_data_records[];
extern s32 moby_class_count;
extern s32 empty_moby_class_count;
extern s32 moby_unloaded_class_update_funcs[];
extern u8 moby_unloaded_class_data_index[];
extern s32 moby_class_update_funcs[];
extern u8 moby_class_data_index[];
/* localdecomp:start func_003CCF60 */
/* from boot_elf's func_003CD318 */
void moby_class_set_update(s32 key, s32 flag) {
    s32 i = 0;
    while (moby_class_update_table[i].k != -1 && moby_class_update_table[i].k != key) i++;
    if (flag) {
        moby_unloaded_class_update_funcs[empty_moby_class_count] = moby_class_update_table[i].f4;
        moby_unloaded_class_data_index[empty_moby_class_count] = moby_class_update_table[i].f8 - moby_class_update_data_records;
    } else {
        moby_class_update_funcs[moby_class_count] = moby_class_update_table[i].f4;
        moby_class_data_index[moby_class_count] = moby_class_update_table[i].f8 - moby_class_update_data_records;
    }
}
/* localdecomp:end func_003CCF60 */
