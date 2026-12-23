#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/hero/gadget_buffers_init.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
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
    *(s16 *)(gadget_buffer_area + 0x14) = -1;
    slot_id = (s32 *)(gadget_buffer_area + 0x3C);
    for (i = 2; i >= 0; i--) {
        *slot_id-- = -1;
    }
}
/* localdecomp:end func_0039AAC0 */

/* localdecomp:start func_0039AB28 */
extern s32 gadget_next_slot;
typedef struct { u8 pad[0x34]; s32 arr[8]; } GadgetResidentSlots;
extern GadgetResidentSlots gadget_buffer_area_0039AB28;
typedef struct { s32 f0; s32 f4; } GadgetReadJob;

/* Disc read callback for a gadget: when the read succeeded, records the gadget as resident in
   its slot. Marks the request free either way. */
void gadget_read_done(GadgetReadJob *request, s32 success) {
    if (success != 0) {
        if (request->f4 >= 0) {
            gadget_buffer_area_0039AB28.arr[request->f4] = request->f0;
            if (request->f4 == gadget_next_slot) {
                gadget_next_slot = request->f4 ^ 1;
            }
        }
    }
    request->f0 = -1;
}
/* localdecomp:end func_0039AB28 */
