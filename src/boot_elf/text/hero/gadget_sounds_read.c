#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/hero/gadget_sounds_read.h"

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

/* localdecomp:start func_0039AB78 */
/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro), then with a section
   attribute, which keeps gcc's .extern size hint out of the assembly. */
extern s32 gadget_sound_bank_iop_base;
__asm__(".extern D_001D4B38_0039AB78, 16");
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; } GadgetDiscEntry;
typedef struct { u8 pad[0x458C]; s32 g458C; GadgetDiscEntry el[0x30]; } GadgetDiscToc;
typedef struct { s32 w0; s32 w4; s32 w8; s32 wC; } SifDmaData;
typedef struct { s32 f0; s32 f4; u8 *f8; } GadgetReadRequest;
extern GadgetDiscToc disc_toc;
extern void gadget_read_done();
extern void flush_cache_syscall();
extern s32 sif_set_dma_syscall();
extern s32 sif_dma_status_syscall();
extern s32 disc_read_start_callback();
/* Disc read callback for a gadget's sound data: sends it to the sound processor's buffer for the
   slot, waits for the transfer, then reads the gadget's own data. Cancels the request when the
   read failed. */
void gadget_sounds_read(GadgetReadRequest *request, s32 success) {
    s32 sound_sectors;
    s32 slot_offset;
    s32 base;
    s32 dma_id;
    u8 *buffer;
    s32 *sizes;
    SifDmaData dma;
    if (success == 0) {
        request->f0 = -1;
        return;
    }
    sound_sectors = disc_toc.el[request->f0].f10;
    if (sound_sectors != 0) {
        slot_offset = request->f4 * 0xC800;
        buffer = request->f8;
        base = gadget_sound_bank_iop_base + slot_offset;
        dma.w0 = (s32)buffer;
        dma.w4 = base;
        dma.w8 = sound_sectors << 11;
        dma.wC = 0;
        sizes = (s32 *)(buffer + 0x18);
        *(s32 *)(buffer + 0x14) = 0xC000;
        sizes[10] = 0xC000;
        sizes[11] = 0xC000;
        flush_cache_syscall(0);
        dma_id = sif_set_dma_syscall(&dma, 1);
        while (sif_dma_status_syscall(dma_id) >= 0) {
        }
    }
    disc_read_start_callback(request->f8, disc_toc.el[request->f0].f4 + disc_toc.g458C, disc_toc.el[request->f0].f8, gadget_read_done, request);
}
/* localdecomp:end func_0039AB78 */
