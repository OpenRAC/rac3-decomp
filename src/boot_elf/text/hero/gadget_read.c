#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/hero/gadget_read.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 39A9A8.c's earlier functions (tools/port_from_us.py) */
extern void fill_words(void *, s32, s32);
extern u8 gadget_buffer_area[];
extern s32 gadget_next_slot;
typedef struct { u8 pad[0x34]; s32 arr[8]; } GadgetResidentSlots;
extern GadgetResidentSlots gadget_buffer_area_0039AB28;
typedef struct { s32 f0; s32 f4; } GadgetReadJob;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; } GadgetDiscEntry;
typedef struct { u8 pad[0x458C]; s32 g458C; GadgetDiscEntry el[0x30]; } GadgetDiscToc;
typedef struct { s32 w0; s32 w4; s32 w8; s32 wC; } SifDmaData;
typedef struct { s32 f0; s32 f4; u8 *f8; } GadgetReadRequest;
extern GadgetDiscToc disc_toc_0039AB78;
extern void gadget_read_done();
extern void flush_cache_syscall();
extern s32 sif_set_dma_syscall();
extern s32 sif_dma_status_syscall();
extern s32 disc_read_start_callback();

/* localdecomp:start func_0039AC98 */
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; } GadgetReadTocEntry;
typedef struct { u8 pad[0x458C]; s32 g458C; GadgetReadTocEntry el[0x30]; } GadgetReadTocView;
extern GadgetReadTocView disc_toc_0039AC98;
typedef struct { u8 pad[0x34]; s32 f34[3]; } GadgetReadSlots;
extern GadgetReadSlots gadget_buffer_area_0039AC98;
__asm__(".extern D_001D6000_0039AC98, 4");
extern s32 D_001D6000_0039AC98;
extern u8 D_001D6004_0039AC98;
extern u8 D_001D6008_0039AC98;
extern s32 disc_read_start_callback();
extern void gadget_read_done();
extern void gadget_sounds_read();
/* Starts reading a gadget into buffer for a slot, its sound data first unless skip_sounds is
   set. Returns the read call's result, or 0 when the gadget has no data or another read is
   pending. */
s32 gadget_read(s32 gadget_index, s32 slot, s32 buffer, s32 skip_sounds) {
    s32 pending;
    if (disc_toc_0039AC98.el[gadget_index].f8 != 0) {
        pending = D_001D6000_0039AC98;
        if (pending == -1) {
            *(volatile s32 *)&D_001D6000_0039AC98 = gadget_index;
            *(volatile s32 *)&D_001D6004_0039AC98 = slot;
            *(volatile s32 *)&D_001D6008_0039AC98 = buffer;
            if (slot >= 0) {
                gadget_buffer_area_0039AC98.f34[slot] = pending;
            }
            if (disc_toc_0039AC98.el[gadget_index].f10 != 0 && skip_sounds == 0) {
                return disc_read_start_callback(buffer, disc_toc_0039AC98.el[gadget_index].fC + disc_toc_0039AC98.g458C, disc_toc_0039AC98.el[gadget_index].f10, gadget_sounds_read, &D_001D6000_0039AC98);
            }
            return disc_read_start_callback(buffer, disc_toc_0039AC98.el[gadget_index].f4 + disc_toc_0039AC98.g458C, disc_toc_0039AC98.el[gadget_index].f8, gadget_read_done, &D_001D6000_0039AC98);
        }
        return 0;
    }
    return 0;
}
/* localdecomp:end func_0039AC98 */
