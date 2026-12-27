#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "structs/multiplayer_menu_records.h"


/* localdecomp:start func_L39_0067BBE8 */
extern void *mp_name_field_source __attribute__((section(".data")));
extern u8 *mp_name_field_source_length __attribute__((section(".data")));
void mp_memset(void *, s32, s32);
void mp_memcpy(void *, void *, s32);

/* Clears the name in a record and fills in the stored one, if there is one. */
void mp_name_field_init(struct MpNameFieldRec *rec) {
    u8 *name = (u8 *)rec + 0x2D;
    mp_memset(name, 0, 0x20);
    *(s32 *)&rec->unk_28 = 0;
    if (mp_name_field_source != 0) {
        rec->unk_2C = *mp_name_field_source_length;
        mp_memcpy(name, mp_name_field_source, rec->unk_2C);
    }
}
/* localdecomp:end func_L39_0067BBE8 */
