#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/arena_init.h"
#include "structs/boot_elf_records.h"
#include "structs/mpeg_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void arena_rewind();
extern void arena_init();
extern s32 arena_save_mark();
extern s32 mpeg_stop_ipu_dma();
extern s32 mpeg_restart_ipu_dma();
/* --- end of declarations from other files --- */

/* declarations of 133BB8.c's earlier functions (tools/port_from_us.py) */
void mpeg_byte_align_boot(void *s);
void mpeg_skip_start_code_boot(void *s);
int mpeg_peek_bits_boot(void *s, int n);
int mpeg_get_bits_00133C58(void *s, int n);
void mpeg_skip_header_bits_boot(void *s, int n);
int mpeg_read_mb_address_increment(void *s);
void mpeg_error_format(void *s, char *fmt, int x);
extern s32 _Error();
extern u32 reserve_aligned_buffer_space();
int mpeg_get_bits_001345A8(void *s, int n);

/* localdecomp:start func_00135FD8 */
/* Sets up a bump allocator over `size` bytes at `base`: stores both, and puts the next free
   address and the saved mark at the base. */
void arena_init(struct ArenaRecord *arena, s32 base, s32 size) {
    arena->size = size;
    arena->unk_00 = base;
    arena->unk_08 = base;
    arena->unk_0C = base;
}
/* localdecomp:end func_00135FD8 */

/* localdecomp:start func_00135FF0 */
/* Saves the allocator's next free address as its mark. */
s32 arena_save_mark(s32 *arena) {
    arena[3] = arena[2];
}
/* localdecomp:end func_00135FF0 */

/* localdecomp:start func_00136000 */
/* Rewinds the allocator to its saved mark, releasing everything allocated since. */
void arena_rewind(s32 *arena) {
    arena[2] = arena[3];
}
/* localdecomp:end func_00136000 */

typedef struct {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
} MpegArena;
extern char mpeg_work_area_size_message[];
/* localdecomp:start func_00136010 */
/* from rac4-decomp's func_00142550 */
u32 reserve_aligned_buffer_space(s32 mp, MpegArena *arena, s32 size, u32 alignment) {
    s32 aligned;
    u32 end;
    /* Takes `size` bytes starting at the next multiple of `alignment`; returns that address, or
       0 after reporting that the allocator is full. */
    aligned = ((u32) ((arena->unk_08 + alignment) - 1) / alignment) * alignment;
    end = aligned + size;
    if ((u32) (arena->unk_00 + arena->unk_04) < end) {
        _Error(mp, mpeg_work_area_size_message);
        return 0;
    }
    arena->unk_08 = end;
    return aligned;
}
/* localdecomp:end func_00136010 */

/* localdecomp:start func_00136080 */
typedef struct {
    /* 0x00 */ u8 pad[0x40];
    /* 0x40 */ u8 *unk_40;
} MpegSuspendHandle;
extern void sce_ipu_stop_dma(u8 *);
/* Stops the IPU DMA channels, saving their state in the work area. Returns 1. */
s32 mpeg_stop_ipu_dma(MpegSuspendHandle *mpeg) {
    sce_ipu_stop_dma(mpeg->unk_40 + 0x68);
    return 1;
}
/* localdecomp:end func_00136080 */

/* localdecomp:start func_001360A8 */
extern void sce_ipu_restart_dma(u8 *);
/* Restarts the IPU DMA channels from the state saved in the work area. Returns 1. */
s32 mpeg_restart_ipu_dma(MpegSuspendHandle *mpeg) {
    sce_ipu_restart_dma(mpeg->unk_40 + 0x68);
    return 1;
}
/* localdecomp:end func_001360A8 */

LINKER_REMNANT("asm/boot_elf/nonmatchings/core", func_001360CC);
