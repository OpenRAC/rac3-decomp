#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/hero/gadget_sounds_read.h"
#include "structs/globals_save.h"
#include "structs/save_types.h"
#include "structs/hero_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 39A9A8.c's earlier functions (tools/port_from_us.py) */

/* localdecomp:start func_0039AB78 */
/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro), then with a section
   attribute, which keeps gcc's .extern size hint out of the assembly. */
extern s32 gadget_sound_bank_iop_base;
__asm__(".extern D_001D4B38_0039AB78, 16");
extern GadgetDiscToc disc_toc;
extern void gadget_read_done();
extern void flush_cache_syscall();
extern s32 sif_set_dma_syscall();
extern s32 sif_dma_status_syscall();
extern s32 disc_read_start_callback();

typedef struct {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ s32 unk_14;
} GadgetSoundsReadBuffer;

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
        request->unk_00 = -1;
        return;
    }
    sound_sectors = disc_toc.el[request->unk_00].sound_bank;
    if (sound_sectors != 0) {
        slot_offset = request->unk_04 * 0xC800;
        buffer = request->unk_08;
        base = gadget_sound_bank_iop_base + slot_offset;
        dma.unk_00 = (s32)buffer;
        dma.unk_04 = base;
        dma.unk_08 = sound_sectors << 11;
        dma.unk_0C = 0;
        sizes = (s32 *)(buffer + 0x18);
        ((GadgetSoundsReadBuffer *)buffer)->unk_14 = 0xC000;
        sizes[10] = 0xC000;
        sizes[11] = 0xC000;
        flush_cache_syscall(0);
        dma_id = sif_set_dma_syscall(&dma, 1);
        while (sif_dma_status_syscall(dma_id) >= 0) {
        }
    }
    disc_read_start_callback(request->unk_08, disc_toc.el[request->unk_00].sector + disc_toc.unk_458C, disc_toc.el[request->unk_00].count, gadget_read_done, request);
}
/* localdecomp:end func_0039AB78 */
