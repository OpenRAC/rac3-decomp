#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_0044FC48 (src/levels/shared/L01_0044FC48.c): 150 -> 180 */
/* localdecomp:start func_L01_0044C9C8 */
typedef struct {
    s32 v[38];
} MessageTextIdTable;

extern MessageTextIdTable message_text_ids_us;
extern void message_show(s32, s32, s32);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);

void message_show_from_table_us(s32 i, u8 flag) {
    MessageTextIdTable t = message_text_ids_us;

    if (flag) {
        message_show(t.v[i], -1, 0);
    } else if (t.v[i] != 0) {
        message_slot_show(0, 15, t.v[i], 180, 0, 0, 0);
    }
}
/* localdecomp:end func_L01_0044C9C8 */
