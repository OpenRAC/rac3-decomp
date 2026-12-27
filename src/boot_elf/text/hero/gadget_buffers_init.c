#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/hero/gadget_buffers_init.h"
#include "structs/globals_save.h"
#include "structs/gameplay_types.h"
#include "structs/hero_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void gadget_buffers_init(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0039AAC0 */
extern void fill_words(void *, s32, s32);
extern u8 gadget_buffer_area[];


/* Clears the gadget buffer area and marks its three resident-gadget slots empty (-1). */
void gadget_buffers_init(void) {
    s32 *slot_id;
    s32 i;
    fill_words(gadget_buffer_area, 0, 0x35840);
    ((struct GadgetBufferArea *)gadget_buffer_area)->current = -1;
    slot_id = (s32 *)(gadget_buffer_area + 0x3C);
    for (i = 2; i >= 0; i--) {
        *slot_id-- = -1;
    }
}
/* localdecomp:end func_0039AAC0 */

/* localdecomp:start func_0039AB28 */
extern s32 gadget_next_slot;
extern struct GadgetBufferArea gadget_buffer_area_0039AB28;

/* Disc read callback for a gadget: when the read succeeded, records the gadget as resident in
   its slot. Marks the request free either way. */
void gadget_read_done(GadgetReadJob *request, s32 success) {
    if (success != 0) {
        if (request->arr_index >= 0) {
            gadget_buffer_area_0039AB28.arr[request->arr_index] = request->unk_00;
            if (request->arr_index == gadget_next_slot) {
                gadget_next_slot = request->arr_index ^ 1;
            }
        }
    }
    request->unk_00 = -1;
}
/* localdecomp:end func_0039AB28 */
