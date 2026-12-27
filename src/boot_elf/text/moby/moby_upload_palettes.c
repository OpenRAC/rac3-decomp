#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/moby/moby_upload_palettes.h"
#include "structs/boot_elf_records.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_moby.h"
#include "structs/moby_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern int packet_write_ptr;

/* localdecomp:start func_003C3780 */
typedef struct {
    /* 0x00 */ u8 pB_[0xB];
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C[0x14];
    /* 0x20 */ s32 unk_20;
} PaletteUploadClass;
extern u8 *anim_texture_queue_end;
extern u8 anim_texture_queue[];
extern u8 palette_upload_gif_template[];
extern u8 gs_preset_gif_packet[];
extern void copy_qwords();

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ u32 packed;
} MobyUploadPalettesEntry;

/* Writes the DMA packets for every queued object in the list from `anim_texture_queue` to `anim_texture_queue_end`,
   uploading one frame (the low 4 bits of the entry) of each of its class's animated textures;
   probably palettes, at 1 KB a frame. */
void moby_upload_palettes(void) {
    struct PacketWritePtrRecord *skip_tag;
    u8 *entry;
    if (anim_texture_queue_end == anim_texture_queue) return;
    skip_tag = (struct PacketWritePtrRecord *)packet_write_ptr;
    packet_write_ptr = (int)(&skip_tag->unk_10);
    for (entry = anim_texture_queue; entry < anim_texture_queue_end; entry += 8) {
        struct MobyUploadPalettesPatch *patch = *(u32 **)entry;
        u32 packed = ((MobyUploadPalettesEntry *)entry)->packed;
        struct Moby *object;
        PaletteUploadClass *class_data;
        s32 frame_count, texture_count, frame;
        s32 base;
        s32 i;
        ((u32 *)patch)[0] = 0x20000000;
        frame = packed & 0xF;
        object = (struct Moby *)(packed & ~0xF);
        patch->packet_write = packet_write_ptr;
        patch->unk_0C = 0x11000000;
        class_data = object->pclass;
        texture_count = class_data->unk_0B >> 4;
        frame_count = class_data->unk_0B & 0xF;
        base = class_data->unk_20 - ((frame_count * texture_count) << 10) - 0x10;
        for (i = 0; i < texture_count; i++) {
            s16 h = ((s16 *)base)[i];
            copy_qwords(packet_write_ptr, palette_upload_gif_template, 0x70);
            ((s16 *)packet_write_ptr)[0x12] = h;
            *(u32 *) &((struct PacketWritePtrRecord *) packet_write_ptr)->unk_64 = base + (frame << 10) + 0x10 + ((i * frame_count) << 10);
            packet_write_ptr = packet_write_ptr + 0x70;
        }
        ((u32 *)packet_write_ptr)[0] = 0x30000003;
        ((u32 *)packet_write_ptr)[1] = (u32)gs_preset_gif_packet;
        ((u32 *)packet_write_ptr)[2] = 0;
        ((u32 *)packet_write_ptr)[3] = 0x50000003;
        packet_write_ptr = packet_write_ptr + 0x10;
        ((u32 *)packet_write_ptr)[0] = 0x20000000;
        ((u32 *)packet_write_ptr)[1] = (u32)(patch->unk_10);
        ((u32 *)packet_write_ptr)[2] = 0;
        ((u32 *)packet_write_ptr)[3] = 0;
        packet_write_ptr = packet_write_ptr + 0x10;
    }
    ((u32 *)skip_tag)[0] = 0x20000000;
    skip_tag->packet_write = packet_write_ptr;
    skip_tag->unk_08 = 0;
    skip_tag->unk_0C = 0;
}
/* localdecomp:end func_003C3780 */

/* localdecomp:start func_003C39A8 */
extern u8 D_00380250[];
extern s32 packet_soft_limit;
extern s32 packet_early_limit;
extern void flush_cache_syscall(s32);
extern void copy_qwords(u32 *, s32, s32);
extern void moby_anim_proc();
/* Flushes the data cache, copies 0x800 bytes from D_00380250 into scratchpad memory at
   0x70003800 and runs `moby_anim_proc`. */
void moby_anim_proc_run(void) {
    flush_cache_syscall(0);
    copy_qwords((u32 *)0x70003800, (s32)D_00380250, 0x800);
    moby_anim_proc(packet_soft_limit, packet_early_limit);
}
/* localdecomp:end func_003C39A8 */
