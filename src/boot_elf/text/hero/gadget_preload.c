#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/hero/gadget_preload.h"
#include "vu0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void gadget_prefetch(s32);
/* --- end of declarations from other files --- */

/* declarations of 39A9A8.c's earlier functions (tools/port_from_us.py) */
extern void fill_words(void *, s32, s32);
extern u8 gadget_buffer_area[];
extern s32 gadget_next_slot;
typedef struct { u8 pad[0x34]; s32 arr[8]; } GadgetResidentSlots;
extern GadgetResidentSlots gadget_buffer_area_0039AB28;
typedef struct { s32 f0; s32 f4; } GadgetReadJob;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; } GadgetTocEntry;
typedef struct { u8 pad[0x458C]; s32 g458C; GadgetTocEntry el[0x30]; } GadgetTocView;
typedef struct { s32 w0; s32 w4; s32 w8; s32 wC; } GadgetSoundDma;
typedef struct { s32 f0; s32 f4; u8 *f8; } GadgetReadRequest;
extern GadgetTocView disc_toc_0039AB78;
extern void gadget_read_done();
extern void flush_cache_syscall();
extern s32 sif_set_dma_syscall();
extern s32 sif_dma_status_syscall();
extern s32 disc_read_start_callback();
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; } GadgetReadTocEntry;
typedef struct { u8 pad[0x458C]; s32 g458C; GadgetReadTocEntry el[0x30]; } GadgetReadTocView;
extern GadgetReadTocView disc_toc_0039AC98;
typedef struct { u8 pad[0x34]; s32 f34[3]; } GadgetReadSlots;
extern GadgetReadSlots gadget_buffer_area_0039AC98;
extern s32 D_001D6000_0039AC98;
extern u8 D_001D6004_0039AC98;
extern u8 D_001D6008_0039AC98;
extern s32 disc_read_start_callback();
extern void gadget_read_done();
extern void gadget_sounds_read();

/* localdecomp:start func_0039AD90 */
typedef struct { s32 k; u8 pad[0x10]; } GadgetPreloadTocEntry;
typedef struct { u8 pad[0x4590]; GadgetPreloadTocEntry e[0x30]; } GadgetPreloadTocView;
typedef struct { u8 d[0xC800]; } GadgetSlotBuffer;
typedef struct { u8 pad[0x34]; s32 f34[3]; GadgetSlotBuffer blk[1]; } GadgetSlotArea;
extern GadgetPreloadTocView disc_toc_0039AD90;
extern GadgetSlotArea gadget_buffer_area_0039AD90;
/* Looks up the gadget with this id and reads it into the given slot, unless the slot already
   holds it. */
void gadget_preload(s32 gadget_id, s32 slot) {
    s32 index;
    for (index = 0; index < 0x30; index++) {
        if (disc_toc_0039AD90.e[index].k == gadget_id) break;
    }
    if (index == 0x30) return;
    if (gadget_buffer_area_0039AD90.f34[slot] == index) return;
    gadget_read(index, slot, &gadget_buffer_area_0039AD90.blk[slot], 0);
}
/* localdecomp:end func_0039AD90 */

/* localdecomp:start func_0039AE18 */
/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro), then with a section
   attribute, which keeps gcc's .extern size hint out of the assembly. */
extern s32 equipped_gun;
__asm__(".extern D_001D4C40_0039AE18, 16");
typedef struct { u8 pad[0x10]; s32 f10; u8 pad2[0xDC]; } WeaponGadgetEntry;
typedef struct { s32 id; s32 pad[4]; } GadgetPrefetchTocEntry;
typedef struct { u8 pad[0x4590]; GadgetPrefetchTocEntry e[0x30]; } GadgetPrefetchTocView;
typedef struct { u8 pad[0x34]; s32 v[3]; } GadgetPrefetchSlots;
typedef struct { u8 pad[0x25F8]; s32 f25F8; u8 pad2[0x18]; s32 f2614; } HeroGadgetView;
extern HeroGadgetView hero;
extern u8 item_weapon_rows[];
extern s32 recent_gun_second[];
extern s16 disc_read_state[];
extern WeaponGadgetEntry weapon_table[];
extern GadgetPrefetchTocView disc_toc_0039AE18;
extern GadgetPrefetchSlots gadget_buffer_area_0039AE18;
extern s32 gadget_is_ready(s32);
/* Returns the gadget id in an item's current weapon table row. */
static __inline__ s32 get_395C48(s32 item) {
    WeaponGadgetEntry *row = &weapon_table[item_weapon_rows[item]];
    return row->f10;
}
/* Loads a gadget ahead of time into one of the three slots, avoiding the slots that hold the
   gadgets the hero currently has out or selected. Does nothing when it is already resident. */
void gadget_prefetch(s32 gadget_id) {
    s32 held_id, gun_id, held_slot, gun_slot, slot, queued_item, queued_index;
    if (gadget_is_ready(gadget_id) != 0) return;
    if (disc_read_state[0] != 0) return;
    slot = 0;
    held_id = get_395C48(hero.f2614);
    gun_id = get_395C48(equipped_gun); /* through $gp (a plain sized extern) it schedules differently */
    if (gun_id == held_id) {
        gun_id = get_395C48(recent_gun_second[0]);
    }
    gun_slot = -1;
    if (held_id == gadget_id) held_id = -1;
    if (gun_id == gadget_id) gun_id = -1;
    held_slot = -1;
    for (; slot < 3; slot++) {
        s32 resident_id = disc_toc_0039AE18.e[gadget_buffer_area_0039AE18.v[slot]].id;
        if (held_id == resident_id) held_slot = slot;
        if (gun_id == resident_id) gun_slot = slot;
    }
    for (slot = 0; slot == held_slot || slot == gun_slot; slot++);
    queued_item = hero.f25F8;
    if (queued_item != 0) {
        queued_index = gadget_buffer_area_0039AE18.v[slot];
        if (queued_index != -1) {
            if (get_395C48(queued_item) == disc_toc_0039AE18.e[queued_index].id) {
                hero.f25F8 = 0;
            }
        }
    }
    gadget_preload(gadget_id, slot);
}
/* localdecomp:end func_0039AE18 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0039AFE0);

/* localdecomp:start func_0039AFE8 */
typedef struct { s32 id; s32 pad[4]; } GadgetReadyTocEntry;
typedef struct { u8 pad[0x4590]; GadgetReadyTocEntry e[0x30]; } GadgetReadyTocView;
typedef struct { u8 pad[0x34]; s32 v[3]; } GadgetReadySlots;
extern GadgetReadyTocView disc_toc[];
extern GadgetReadySlots gadget_buffer_area_short[];
/* Returns 1 when the gadget is loaded in one of the three slots, or when the id is not a gadget
   that needs loading; otherwise 0. */
s32 gadget_is_ready(s32 gadget_id) {
    s32 index, slot;
    for (index = 0; index < 0x30; index++) if (disc_toc[0].e[index].id == gadget_id) break;
    if (index == 0x30) return 1;
    for (slot = 0; slot < 3; slot++) if (gadget_buffer_area_short[0].v[slot] == index) break;
    return slot != 3;
}
/* localdecomp:end func_0039AFE8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0039B078);

typedef struct { u8 *palette; u8 *pixels; u8 pad8[0xC]; s32 f14; u8 pad18[0x34]; s32 tw; s32 th; u8 pad54[4]; } TextureUploadSource;
typedef struct { u8 *palette; s16 f4; s16 f6; u8 *pixels; u8 tw; u8 th; s16 fE; } TextureUploadEntry;
extern s32 vram_alloc_ptr;
extern s32 texture_upload_count;
extern TextureUploadEntry texture_upload_queue[];
/* localdecomp:start func_0039B088 */
/* Allocates VRAM for a 256-color texture, queues its palette and pixels for upload (at most 0x40
   queued) and returns its TEX0 register value. image has the width at +8, the height at +0xC,
   the palette at +0x20 and the pixels at +0x420. */
long texture_queue_upload(u8 *image) {
    TextureUploadSource tex;
    s32 w, h, buffer_width_shift, vram_addr, clut_block, tex_block;
    long tex0;
    TextureUploadEntry *entry;
    w = *(s32 *)(image + 8);
    w = plzcw_asm(w);
    h = *(s32 *)(image + 0xC);
    h = plzcw_asm(h);
    tex.tw = 0x1E - w;
    tex.th = 0x1E - h;
    buffer_width_shift = tex.tw - 6;
    if (buffer_width_shift < 0) buffer_width_shift = 0;
    vram_addr = vram_alloc_ptr;
    clut_block = vram_addr >> 8;
    vram_addr += 0x400;
    tex_block = vram_addr >> 8;
    tex.palette = image + 0x20;
    tex.pixels = image + 0x420;
    tex.f14 = 0x400;
    vram_alloc_ptr = vram_addr + (1 << (tex.tw + tex.th));
    tex0 = (long)tex_block | ((long)(1 << buffer_width_shift) << 14) | (0x13UL << 20) | ((long)tex.tw << 26) | ((long)tex.th << 30) | (1UL << 34) | ((long)clut_block << 37) | (4UL << 61);
    if (texture_upload_count < 0x40) {
        entry = &texture_upload_queue[texture_upload_count];
        entry->palette = tex.palette;
        entry->f6 = clut_block;
        entry->f4 = 0;
        texture_upload_queue[texture_upload_count].pixels = tex.pixels;
        entry->tw = tex.tw;
        entry->th = tex.th;
        entry->fE = tex_block;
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
