#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_save.h"
#include "structs/save_types.h"

extern struct MpMemcardBlock mp_memcard_block_us;

/* localdecomp:start func_L39_005A6DE0 */
__asm__(".extern D_001D7978_sda, 4");
extern s32 D_001D7978_sda;
__asm__(".extern D_L39_002404A0, 16");
extern s32 mp_settings_save_clock_us;
extern u8 mp_card_io_buffer_us[];
extern void sce_cd_read_clock_us(void *);
extern void clock_to_local_time_us(void *);

/* Calls two setup functions on a global block, then, if a request is pending with a free slot,
 * starts a sound-like job (sets state 0x22) and returns 1 when that state is reached, else 0. */
s32 save_card_queue_write_mp_us(void) {
    sce_cd_read_clock_us(&mp_settings_save_clock_us);
    clock_to_local_time_us(&mp_settings_save_clock_us);
    if (((SaveCardQueueWriteView *)&mp_memcard_block_us)->unk_148 == -1) return 0;
    if (((SaveCardQueueWriteView *)&mp_memcard_block_us)->unk_17C != 0 && ((SaveCardQueueWriteView *)&mp_memcard_block_us)->unk_15C < 3 && ((SaveCardQueueWriteView *)&mp_memcard_block_us)->unk_164 < 0) {
        ((SaveCardQueueWriteView *)&mp_memcard_block_us)->unk_174 = (s32)mp_card_io_buffer_us;
        func_0039E7C8_005A6DE0(mp_card_io_buffer_us, 0, &D_001D7978_sda);
        if (((SaveCardQueueWriteView *)&mp_memcard_block_us)->unk_164 < 0) {
            ((SaveCardQueueWriteView *)&mp_memcard_block_us)->unk_164 = 0x22;
            ((SaveCardQueueWriteView *)&mp_memcard_block_us)->unk_168 = ((SaveCardQueueWriteView *)&mp_memcard_block_us)->unk_148;
        }
    }
    return ((SaveCardQueueWriteView *)&mp_memcard_block_us)->unk_164 == 0x22;
}
/* localdecomp:end func_L39_005A6DE0 */
