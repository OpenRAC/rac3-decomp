#include "common.h"
#include "version.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/hero/gadget_preload.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/boot_elf_records.h"
#include "structs/globals_save.h"
#include "structs/weapon.h"
#include "structs/save_types.h"
#include "structs/hero_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void gadget_prefetch(s32);
/* --- end of declarations from other files --- */

/* declarations of 39A9A8.c's earlier functions (tools/port_from_us.py) */

/* localdecomp:start func_0039AD90 */
typedef struct {
    /* 0x0000 */ u8 pad[0x4590 + DISC_TOC_SHIFT];
    /* 0x4590 */ struct DiscTocGadgets e[0x30];
} GadgetPreloadTocView;
extern GadgetPreloadTocView disc_toc_0039AD90;
extern struct GadgetBufferArea gadget_buffer_area_0039AD90;
/* Looks up the gadget with this id and reads it into the given slot, unless the slot already
   holds it. */
void gadget_preload(s32 gadget_id, s32 slot) {
    s32 index;
    for (index = 0; index < 0x30; index++) {
        if (disc_toc_0039AD90.e[index].id == gadget_id) break;
    }
    if (index == 0x30) return;
    if (gadget_buffer_area_0039AD90.arr[slot] == index) return;
    gadget_read(index, slot, &((GadgetSlotBuffer *)&gadget_buffer_area_0039AD90.arr[3])[slot], 0);
}
/* localdecomp:end func_0039AD90 */

/* localdecomp:start func_0039AE18 */
/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro), then with a section
   attribute, which keeps gcc's .extern size hint out of the assembly. */
extern s32 equipped_gun;
__asm__(".extern D_001D4C40_0039AE18, 16");
typedef struct {
    /* 0x0000 */ u8 pad[0x4590 + DISC_TOC_SHIFT];
    /* 0x4590 */ struct DiscTocGadgets e[0x30];
} GadgetPrefetchTocView;
extern struct Hero hero;
extern u8 item_weapon_rows[];
extern s32 recent_gun_second[];
extern s16 disc_read_state[];
extern struct WeaponRow weapon_table[];
extern GadgetPrefetchTocView disc_toc_0039AE18;
extern struct GadgetBufferArea gadget_buffer_area_0039AE18;
extern s32 gadget_is_ready(s32);
/* Returns the gadget id in an item's current weapon table row. */
static __inline__ s32 get_395C48(s32 item) {
    struct WeaponRow *row = &weapon_table[item_weapon_rows[item]];
    return row->moby_class[0];
}
/* Loads a gadget ahead of time into one of the three slots, avoiding the slots that hold the
   gadgets the hero currently has out or selected. Does nothing when it is already resident. */
void gadget_prefetch(s32 gadget_id) {
    s32 held_id, gun_id, held_slot, gun_slot, slot, queued_item, queued_index;
    if (gadget_is_ready(gadget_id) != 0) return;
    if (disc_read_state[0] != 0) return;
    slot = 0;
    held_id = get_395C48(hero.selected_item_0);
    gun_id = get_395C48(equipped_gun); /* through $gp (a plain sized extern) it schedules differently */
    if (gun_id == held_id) {
        gun_id = get_395C48(recent_gun_second[0]);
    }
    gun_slot = -1;
    if (held_id == gadget_id) held_id = -1;
    if (gun_id == gadget_id) gun_id = -1;
    held_slot = -1;
    for (; slot < 3; slot++) {
        s32 resident_id = disc_toc_0039AE18.e[gadget_buffer_area_0039AE18.arr[slot]].id;
        if (held_id == resident_id) held_slot = slot;
        if (gun_id == resident_id) gun_slot = slot;
    }
    for (slot = 0; slot == held_slot || slot == gun_slot; slot++);
    queued_item = hero.pending_item_0;
    if (queued_item != 0) {
        queued_index = gadget_buffer_area_0039AE18.arr[slot];
        if (queued_index != -1) {
            if (get_395C48(queued_item) == disc_toc_0039AE18.e[queued_index].id) {
                hero.pending_item_0 = 0;
            }
        }
    }
    gadget_preload(gadget_id, slot);
}
/* localdecomp:end func_0039AE18 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0039AFE0);

/* localdecomp:start func_0039AFE8 */
extern GadgetPrefetchTocView disc_toc[];
extern struct GadgetBufferArea gadget_buffer_area[];
/* Returns 1 when the gadget is loaded in one of the three slots, or when the id is not a gadget
   that needs loading; otherwise 0. */
s32 gadget_is_ready(s32 gadget_id) {
    s32 index, slot;
    for (index = 0; index < 0x30; index++) if (disc_toc[0].e[index].id == gadget_id) break;
    if (index == 0x30) return 1;
    for (slot = 0; slot < 3; slot++) if (gadget_buffer_area[0].arr[slot] == index) break;
    return slot != 3;
}
/* localdecomp:end func_0039AFE8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0039B078);

extern s32 vram_alloc_ptr;
extern s32 texture_upload_count;
extern struct TextureUploadQueue texture_upload_queue[];
/* localdecomp:start func_0039B088 */
/*
 * Allocates VRAM for a 256-color texture, queues its palette and pixels for upload (at most 0x40
 * queued) and returns its TEX0 register value. image has the width at +8, the height, the palette
 * and the pixels.
 */
long texture_queue_upload(struct TextureQueueUploadImage *image) {
    GadgetPreloadTextureUploadSource tex;
    s32 w, h, buffer_width_shift, vram_addr, clut_block, tex_block;
    long tex0;
    struct TextureUploadQueue *entry;
    w = image->unk_08;
    w = plzcw_asm(w);
    h = image->unk_0C;
    h = plzcw_asm(h);
    tex.width = 0x1E - w;
    tex.height = 0x1E - h;
    buffer_width_shift = tex.width - 6;
    if (buffer_width_shift < 0) buffer_width_shift = 0;
    vram_addr = vram_alloc_ptr;
    clut_block = vram_addr >> 8;
    vram_addr += 0x400;
    tex_block = vram_addr >> 8;
    tex.palette = image->unk_20;
    tex.pixels = image->unk_420;
    tex.unk_14 = 0x400;
    vram_alloc_ptr = vram_addr + (1 << (tex.width + tex.height));
    tex0 = tex_block | ((long)(1 << buffer_width_shift) << 14) | (0x13UL << 20) | ((long)tex.width << 26) | ((long)tex.height << 30) | (1UL << 34) | ((long)clut_block << 37) | (4UL << 61);
    if (texture_upload_count < 0x40) {
        entry = &texture_upload_queue[texture_upload_count];
        *(u8 **)&entry->data = tex.palette;
        entry->clut_address = clut_block;
        entry->zero = 0;
        *(u8 **)&texture_upload_queue[texture_upload_count].clut = tex.pixels;
        entry->width = tex.width;
        entry->height = tex.height;
        entry->address = tex_block;
        texture_upload_count++;
    }
    return tex0;
}
/* localdecomp:end func_0039B088 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0039B1B0);

/* localdecomp:start func_0039B1B8 */
/* Save screen state 34: does nothing. */
void save_card_state_idle(void) {
}
/* localdecomp:end func_0039B1B8 */
