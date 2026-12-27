#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_006B4A78 */
extern s32 mp_memcard_block_us[];
extern s32 D_001DDA04_sda;
extern s32 D_001DDA08_sda;
extern s32 D_001DDA34_sda;
extern u8 mp_profile_working_copy_us[];
extern void mp_profile_editor_snapshot(void);
extern void mp_profile_editor_defaults(void *);
extern void mp_profile_editor_transfer_us(void *, s32);

/*
 * Sets D_001DDA34_sda to 3 and, in mode 2 when `mp_memcard_block_us`[0x5B] is 0, runs
 * `mp_profile_editor_snapshot`, applies a pending `mp_profile_editor_defaults` entry, calls
 * `mp_profile_editor_transfer_us` and sets a byte.
 */
void mp_profile_editor_finish_load_us(struct MpProfileEditorScreen *object) {
    D_001DDA34_sda = 3;
    if (mp_memcard_block_us[2] == 2) {
        if (mp_memcard_block_us[0x5B] == 0) {
            mp_profile_editor_snapshot();
            if (D_001DDA08_sda != 0) {
                mp_profile_editor_defaults(mp_profile_working_copy_us + D_001DDA04_sda * 0x1F0);
                D_001DDA08_sda = 0;
            }
            mp_profile_editor_transfer_us(object, 0);
            object->unk_2BC = 1;
        }
    }
}
/* localdecomp:end func_L39_006B4A78 */
